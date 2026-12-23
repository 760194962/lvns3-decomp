/* Global storage & runtime .data loader for lvns3-decomp (-DLVNS3_PORT).
 *
 * Defines every BSS and .data global referenced by the 13 decompiled game
 * modules, and populates all .data tables/strings/relocated pointers at
 * startup directly from the user's original 1997 LVNS3.EXE so no copyrighted
 * game text or data tables ever need to be checked into git.
 */
#include "lvns3.h"
#include "exe_data.h"
#include <string.h>
#include <stdio.h>

/* =========================================================================
 * 1. BSS / Runtime Globals (0x42F400..0x43FDB0)
 * ========================================================================= */

HINSTANCE    g_hinst;
HWND         g_hwnd;
HPALETTE     g_hpal;
HGLOBAL      g_front_buffer;
HGLOBAL      g_back_buffer;
BYTE        *g_front_pixels;
BYTE        *g_back_pixels;
BITMAPINFO  *g_front_bmi;
WORD        *g_front_pal_idx;

WORD         g_fb_width    = LVNS3_WIDTH;
WORD         g_fb_height   = LVNS3_HEIGHT;
WORD         g_bpp         = 8;
WORD         g_client_w    = LVNS3_WIDTH;
WORD         g_client_h    = LVNS3_HEIGHT;
WORD         g_screen_w    = LVNS3_WIDTH;
WORD         g_screen_h    = LVNS3_HEIGHT;
short        g_menu_height = 0;
short        g_frame_h     = 0;
short        g_frame_w     = 0;
short        g_caption_h   = 0;
RECT         g_dirty_rect;
RECT         g_invalid_rect;

PALETTEENTRY g_pal_cur[PAL_COUNT];
PALETTEENTRY g_pal_base[PAL_COUNT];
PALETTEENTRY g_pal_saved[PAL_COUNT];
PALETTEENTRY g_pal_bg[PAL_COUNT];
PALETTEENTRY g_pal_prev[PAL_COUNT];
PALETTEENTRY g_pal_disp[PAL_COUNT];
BYTE         g_disp_state = DISP_BLACK;
WORD         g_pal_steps  = 256;

WORD         g_input_flags;
WORD         g_mouse_x;
WORD         g_mouse_y;
WORD         g_mouse_down;
BYTE         g_key_state;

/* 8-byte aligned packed backing blocks for GameState (SAVE_SIZE) & Album */
#if defined(__GNUC__) || defined(__clang__)
#define LVNS3_ALIGN8 __attribute__((aligned(8)))
#else
#define LVNS3_ALIGN8
#endif

BYTE LVNS3_ALIGN8 g_gs_now_buf[SAVE_SIZE];
BYTE LVNS3_ALIGN8 g_gs_prev_buf[SAVE_SIZE];
BYTE LVNS3_ALIGN8 g_gs_tmp_buf[SAVE_SIZE];
BYTE LVNS3_ALIGN8 g_gs_save_buf[SAVE_SIZE];
BYTE LVNS3_ALIGN8 g_album_buf[ALBUM_SIZE];

BYTE *g_gs_now  = g_gs_now_buf;
BYTE *g_gs_prev = g_gs_prev_buf;
BYTE *g_gs_tmp  = g_gs_tmp_buf;
BYTE *g_gs_save = g_gs_save_buf;

WORD         g_skip;
WORD         g_can_skip;
WORD         g_auto_skip;
WORD         g_force_fade;
WORD         g_in_transition;
BYTE         g_have_prev;
BYTE         g_ninomae;
WORD         g_script_stop;
WORD         g_game_mode;
BYTE         g_save_slot;

HGLOBAL      g_event_data;
HGLOBAL      g_msg_data;
HGLOBAL      g_bg_buf;
HGLOBAL      g_chr_pal;
HGLOBAL      g_font;
DWORD        g_font_choice;
BYTE         g_font_present[7];

WORD         g_cd_present     = 1;
WORD         g_se_enabled     = 1;
WORD         g_auto_cursor    = 0;
WORD         g_weather_enable = 1;
WORD         g_fast_datetime  = 0;
WORD         g_window_mode    = 0;

/* PAK & LZSS state */
char         g_game_dir[256];
HGLOBAL      g_dat_pak_index;
WORD         g_dat_pak_count;
HGLOBAL      g_scn_pak_index;
WORD         g_scn_pak_count;
BYTE         g_lzss_ring[0x1012];
BYTE         g_lf2_lzss_ring[0x1012];
BYTE         g_fmt_digits[12];
BYTE        *g_fmt_va;
short        g_fmt_out_pos;
short        g_fmt_in_pos;

/* Character palette banks */
DWORD        g_chr_pal_locked[2] = { 0xFFFFFFFFu, 0xFFFFFFFFu };
DWORD        g_chr_pal_slot[2]   = { 0xFFFFFFFFu, 0xFFFFFFFFu };

/* Weather state */
typedef struct WeatherPos { int x, y; } WeatherPos;
HANDLE       g_weather_sem;
HGLOBAL      g_weather_buf;
WeatherPos   g_weather_pos[60];
WORD         g_weather_erase;
WORD         g_weather_draw_only;
DWORD        g_weather_frame;
DWORD        g_weather_tick;
DWORD        g_weather_anim;
WORD         g_432500;

/* Script / CD / Message / Overlay state */
BYTE         g_4324f9;
DWORD        g_cd_state;
DWORD        g_op21_clock;
BYTE         g_text_speed = 1;
WORD         g_ov_shadow;
WORD         g_ov_wait_glyph;
WORD         g_ov_blink_cnt;
WORD         g_ov_col;
WORD         g_ov_wrapped;
WORD         g_ov_icon_on;
WORD         g_ov_margin_x;
WORD         g_ov_x;
WORD         g_ov_y;
WORD         g_ov_start_y;
WORD         g_ov_offset;
BYTE         g_ov_speed;
WORD         g_ov_waiting;
BYTE         g_ov_delay;
void       (*g_ov_step_cb)(void);
BYTE         g_msg_overlay_active;

/* Backlog cache */
HGLOBAL      g_backlog_mes;
WORD         g_backlog_scn = 0xFFFF;

/* Opening / Name entry / Staff roll BSS state */
Lf2Header    g_op_name_hdr;
HGLOBAL      g_op_flares[3];
int          g_op_credit_step;
HGLOBAL      g_op_name_buf;
DWORD        g_op_clock;
DWORD        g_cd_drive_idx;
WORD         g_43c258;
WORD         g_name_lower_grid[60];
WORD         g_name_char_grid[8 * 21];
const BYTE  *g_staff_last_lyric;
int          g_staff_lyric_idx;
DWORD        g_staff_clock;

/* =========================================================================
 * 2. Initialized .data Globals (populated at runtime from LVNS3.EXE)
 * ========================================================================= */

typedef struct ShortPair { short x, y; } ShortPair;

#define EXE_DATA_VA    0x425000u
#define EXE_DATA_RAW   0x23000u
#define EXE_DATA_SIZE  0xA000u

static BYTE g_exe_data[EXE_DATA_SIZE];

/* Wave text state (0x4250F0..0x4250FF) */
short        g_wave_v_phase;
short        g_wave_v_amp;
short        g_wave_h_phase;
short        g_wave_h_amp;

/* Calendar / clock format pointers & coords (0x4252F8..0x425337) */
const char  *s_fmt_clock;
const char  *s_fmt_cal_base;
const char  *s_fmt_cal_flip;
const char  *s_fmt_cal_month;
const char  *s_fmt_cal_wday;
const char  *s_fmt_cal_digit1;
const char  *s_fmt_cal_digit2;
ShortPair    g_cal_flip_pos[8];

/* BG suffix, start menu enable, logo deltas, music tables (0x425B60..0x425BEF) */
char         g_bg_time_suffix[16];
BYTE         g_start_menu_en[3];
short        g_logo_deltas[5][3];
short        g_music_composer_idx[34];
BYTE         g_music_menu_en[4];

/* Opening timeline & flare tables (0x425C00..0x425F5F) */
DWORD        g_op_t1[8];
DWORD        g_op_t2_start;
DWORD        g_op_t2_title;
DWORD        g_op_t2_end;
DWORD        g_op_t3[8][5];
DWORD        g_op_t4[7][2];
DWORD        g_op_t5_reveal;
int          g_op_heroines[8][7];
int          g_op_event_cgs[8];
int          g_op_flare_wh[3][2];
int          g_op_flare_src[3][2];
int          g_op_flare_vel[3][2];
DWORD        g_op_flare_whitened;
DWORD        g_op_credit_mask[16][4];

/* Quake offset tables (0x425F88..0x426007) */
ShortPair    g_quake_tbl_none[2];
ShortPair    g_quake_tbl_0[14];
ShortPair    g_quake_tbl_1[8];
ShortPair    g_quake_tbl_2[4];
ShortPair    g_quake_tbl_3[4];

/* Blood masks, tile spiral path, curves (0x426008..0x4275FF) */
BYTE         g_blood_mask_0[1824];
BYTE         g_blood_mask_1[1456];
BYTE         g_blood_mask_2[2048];
BYTE         g_tile_path[60][2];
signed char  g_tile_path_in[60][2];
int          g_blood_curve[20];
int          g_melt_curve[20];

/* PAK / LF2 / LFG strings & key (0x427600..0x427707) */
char         s_lf2_magic[8];
char         s_err_lf2_title[20];
char         s_err_lf2_size[20];
char         s_err_lf2_colors[24];
char         s_err_img_magic[16];
char         s_pak_magic[8];
BYTE         g_pak_key[11];
char         s_err_mem_alloc[20];
char         s_err_file_open[68];
char         s_err_pak_magic[32];
char         s_err_pak_not_found[36];

/* Misc UI tables, V80 palette, album CG lists, kinsoku (0x427708..0x427A7F) */
BYTE         g_flag_table[8];
BYTE         g_title_menu_en[6];
char         g_cd_check_file[12];
char         g_str_no_cd_msg[64];
char         g_str_no_cd_title[64];
BYTE         g_v80_pal[7][21];
BYTE         g_confirm_enabled[2];
BYTE         g_album_menu_en[6];
int          g_album_ghost_idx;
const BYTE  *g_album_v_lists[9];
const BYTE  *g_album_h_lists[9];
BYTE         g_kinsoku[37 * 2];
WORD         g_rclick_cursor;
BYTE         g_rclick_enabled[10];

/* Sakura petals, music room list, default palette, font reg, LFG LUT */
BYTE         g_petal_sprite_16[8][256];
BYTE         g_petal_sprite_8[8][64];
BYTE         g_music_room_list[40];
BYTE         g_music_to_track[36];
PALETTEENTRY g_pal_default[PAL_COUNT];
char         s_font_value[32];
BYTE         g_lfg_nibble_tbl[256];

/* Menu / Dialog / Album / Music strings & pointer arrays (0x429028..0x429DBF) */
BYTE         g_str_alb_title[24];
const BYTE  *g_title_items[6];
const char  *g_slot_labels[5];
const BYTE  *g_start_items[3];
BYTE         g_str_aff_title[24];
const BYTE  *g_rclick_items[10];
BYTE         g_str_load_q[16];
BYTE         g_str_save_q[16];
BYTE         g_str_prev_q[32];
BYTE         g_str_quit_q[24];
BYTE         g_str_saved[24];
BYTE         g_str_alb_add_q[32];
BYTE         g_str_alb_added[32];
BYTE         g_str_alb_full[32];
BYTE         g_str_alb_init_q[32];
BYTE         g_str_alb_init_done[32];
BYTE         g_str_alb_dup[32];
BYTE         g_str_confirm_ask[24];
const BYTE  *g_confirm_items[2];
BYTE         g_str_clear_q[40];
BYTE         g_str_clear_done[24];
const char  *g_slot_menu_titles[2];
BYTE         g_str_alb_sort_title[24];
const BYTE  *g_alb_main_items[6];
const BYTE  *g_alb_viewer_items[6];
const BYTE  *g_alb_sort_items[3];
BYTE         g_str_alb_info_title[16];
BYTE         g_str_alb_slash[16];
BYTE         g_str_alb_unit[8];
BYTE         g_str_alb_dedup_q[32];
BYTE         g_str_alb_date_q[24];
BYTE         g_str_alb_del_q[32];
BYTE         g_str_alb_del_done[32];
BYTE         g_str_alb_sort_done[28];
BYTE         g_glyph_slash[2];
BYTE         g_str_alb_lbl_date[16];
BYTE         g_str_alb_lbl_type[16];
BYTE         g_str_alb_lbl_char[16];
BYTE         g_str_alb_type_bg[16];
BYTE         g_str_alb_type_v[16];
BYTE         g_str_alb_type_h[16];
BYTE         g_str_alb_other[16];
BYTE         g_str_alb_view_btn[8];
BYTE         g_str_music_title[16];
BYTE         g_str_music_no[16];
BYTE         g_str_music_playing[16];
BYTE         g_str_music_select[16];
BYTE         g_str_music_composer[16];
const BYTE  *g_music_composers[8];
const BYTE  *g_music_controls[4];
const BYTE  *g_music_titles[34];
WORD         g_fmt_fw_digits[18];
BYTE         g_fullwidth_zero_lo;
BYTE         g_sjis_month[2];
BYTE         g_sjis_day[2];
BYTE         g_sjis_hour[2];
BYTE         g_sjis_min[2];
BYTE         g_glyph_month[2];
BYTE         g_glyph_day[2];
char         g_str_slot_empty[24];
BYTE         g_msg_term;
BYTE         g_glyph_end;
const BYTE  *g_aff_names[8];
const BYTE  *g_weekday_names[7];
BYTE         g_str_rate_total[16];
BYTE         g_str_rate_pct[16];

/* Graphics offsets, trig, overlay kinsoku, LFG strings, kana tables */
WORD         g_col_x_show[3];
WORD         g_col_x_wipe[3];
WORD         g_dither4x4[16];
WORD         g_col_x_fade[3];
WORD         g_col_x_blinds[3];
WORD         g_sin_table[361];
BYTE         g_ov_kinsoku[37 * 2];
char         s_err_lfg_title[24];
char         s_lfg_magic[8];
char         s_err_lfg_mode[24];
char         s_err_lzss_alloc[32];
WORD         g_fmt_kana_mode;
WORD         g_hira_table[64];
WORD         g_kata_table[64];
char         g_fmt_ascii_digits[18];

/* Staff roll & Name entry tables (0x42A528..0x42E55A) */
BYTE         g_staff_credits[880];
BYTE         g_staff_lyrics[512];
BYTE         g_staff_bgs[13];
DWORD        g_staff_lyric_times[14];
DWORD        g_staff_shrink_time;
DWORD        g_staff_page_times[14][3];
DWORD        g_staff_leaf_time;
BYTE         g_str_name_lbl_0[24];
BYTE         g_str_name_lbl_1[24];
BYTE         g_str_name_lbl_2[24];
BYTE         g_str_name_lbl_3[24];
const BYTE  *g_name_prompts[4];
const BYTE  *g_name_buttons[4];
const BYTE  *g_name_tabs[4];
const BYTE  *g_default_names[5];
BYTE         g_kana_table[720];
BYTE         g_reading_headers[120];
DWORD        g_reading_lens[60];
const BYTE  *g_reading_ptrs[60];
DWORD        g_stroke_lens[24];
const BYTE  *g_stroke_ptrs[24];
WORD         g_chr_pos_x[3];

/* =========================================================================
 * 3. Minimal SHA-1 for verifying the 1997 LVNS3.EXE image
 * ========================================================================= */

static uint32_t rol32(uint32_t v, int n) { return (v << n) | (v >> (32 - n)); }

static void sha1_compute(const uint8_t *data, size_t len, uint8_t out[20])
{
    uint32_t h0 = 0x67452301u, h1 = 0xEFCDAB89u, h2 = 0x98BADCFEu;
    uint32_t h3 = 0x10325476u, h4 = 0xC3D2E1F0u;
    uint64_t bits = (uint64_t)len * 8u;
    size_t total = ((len + 9 + 63) / 64) * 64;
    size_t off;

    for (off = 0; off < total; off += 64) {
        uint8_t blk[64];
        uint32_t w[80], a, b, c, d, e;
        int i;

        for (i = 0; i < 64; i++) {
            size_t pos = off + (size_t)i;
            if (pos < len)            blk[i] = data[pos];
            else if (pos == len)      blk[i] = 0x80;
            else if (pos >= total - 8) blk[i] = (uint8_t)(bits >> (8 * (total - 1 - pos)));
            else                      blk[i] = 0;
        }
        for (i = 0; i < 16; i++)
            w[i] = ((uint32_t)blk[i * 4] << 24) | ((uint32_t)blk[i * 4 + 1] << 16) |
                   ((uint32_t)blk[i * 4 + 2] << 8) | (uint32_t)blk[i * 4 + 3];
        for (i = 16; i < 80; i++)
            w[i] = rol32(w[i - 3] ^ w[i - 8] ^ w[i - 14] ^ w[i - 16], 1);

        a = h0; b = h1; c = h2; d = h3; e = h4;
        for (i = 0; i < 80; i++) {
            uint32_t f, k, tmp;
            if (i < 20)      { f = (b & c) | ((~b) & d); k = 0x5A827999u; }
            else if (i < 40) { f = b ^ c ^ d;            k = 0x6ED9EBA1u; }
            else if (i < 60) { f = (b & c) | (b & d) | (c & d); k = 0x8F1BBCDCu; }
            else             { f = b ^ c ^ d;            k = 0xCA62C1D6u; }
            tmp = rol32(a, 5) + f + e + k + w[i];
            e = d; d = c; c = rol32(b, 30); b = a; a = tmp;
        }
        h0 += a; h1 += b; h2 += c; h3 += d; h4 += e;
    }

    uint32_t hs[5] = { h0, h1, h2, h3, h4 };
    for (int i = 0; i < 5; i++) {
        out[i * 4 + 0] = (uint8_t)(hs[i] >> 24);
        out[i * 4 + 1] = (uint8_t)(hs[i] >> 16);
        out[i * 4 + 2] = (uint8_t)(hs[i] >> 8);
        out[i * 4 + 3] = (uint8_t)(hs[i]);
    }
}

/* =========================================================================
 * 4. Little-endian .data readers & 32-bit VA relocation helpers
 * ========================================================================= */

static const BYTE *va_ptr(DWORD va)
{
    if (va < EXE_DATA_VA || va >= EXE_DATA_VA + EXE_DATA_SIZE)
        return NULL;
    return g_exe_data + (va - EXE_DATA_VA);
}

static BYTE rd_u8(DWORD va) { return *va_ptr(va); }

static WORD rd_u16(DWORD va)
{
    const BYTE *p = va_ptr(va);
    return (WORD)((WORD)p[0] | ((WORD)p[1] << 8));
}

static short rd_i16(DWORD va) { return (short)rd_u16(va); }

static DWORD rd_u32(DWORD va)
{
    const BYTE *p = va_ptr(va);
    return (DWORD)p[0] | ((DWORD)p[1] << 8) | ((DWORD)p[2] << 16) | ((DWORD)p[3] << 24);
}

static int rd_i32(DWORD va) { return (int)rd_u32(va); }

static void cp_bytes(void *dst, DWORD va, size_t n)
{
    memcpy(dst, va_ptr(va), n);
}

static void cp_u16(WORD *dst, DWORD va, int n)
{
    for (int i = 0; i < n; i++) dst[i] = rd_u16(va + (DWORD)i * 2);
}

static void cp_i16(short *dst, DWORD va, int n)
{
    for (int i = 0; i < n; i++) dst[i] = rd_i16(va + (DWORD)i * 2);
}

static void cp_u32(DWORD *dst, DWORD va, int n)
{
    for (int i = 0; i < n; i++) dst[i] = rd_u32(va + (DWORD)i * 4);
}

static void cp_i32(int *dst, DWORD va, int n)
{
    for (int i = 0; i < n; i++) dst[i] = rd_i32(va + (DWORD)i * 4);
}

static void cp_pairs(ShortPair *dst, DWORD va, int n)
{
    for (int i = 0; i < n; i++) {
        dst[i].x = rd_i16(va + (DWORD)i * 4);
        dst[i].y = rd_i16(va + (DWORD)i * 4 + 2);
    }
}

static const BYTE *reloc_bptr(DWORD va)
{
    DWORD target = rd_u32(va);
    return target ? va_ptr(target) : NULL;
}

static const char *reloc_cptr(DWORD va)
{
    return (const char *)reloc_bptr(va);
}

static void cp_bptrs(const BYTE **dst, DWORD va, int n)
{
    for (int i = 0; i < n; i++) dst[i] = reloc_bptr(va + (DWORD)i * 4);
}

static void cp_cptrs(const char **dst, DWORD va, int n)
{
    for (int i = 0; i < n; i++) dst[i] = reloc_cptr(va + (DWORD)i * 4);
}

/* =========================================================================
 * Mouse pointer from the EXE's resource section
 * ========================================================================= */
ExeCursor g_exe_cursor;

static uint32_t le_at(const uint8_t *exe, size_t len, size_t off, int n)
{
    uint32_t v = 0;
    if (off > len || len - off < (size_t)n) return 0;
    while (n--) v = (v << 8) | exe[off + (size_t)n];
    return v;
}

/* First entry of the resource directory at `dir` (or the one with numeric id
 * `want`): returns its target offset inside the section, 0 if there is none. */
static uint32_t rsrc_entry(const uint8_t *exe, size_t len, size_t rsrc, uint32_t dir, uint32_t want)
{
    uint32_t n = le_at(exe, len, rsrc + dir + 12, 2) + le_at(exe, len, rsrc + dir + 14, 2);
    uint32_t i;
    for (i = 0; i < n; i++) {
        size_t e = rsrc + dir + 16 + (size_t)i * 8;
        if (!want || le_at(exe, len, e, 4) == want)
            return le_at(exe, len, e + 4, 4) & 0x7FFFFFFFu;
    }
    return 0;
}

/* The EXE has one RT_CURSOR: hotspot (2 words), BITMAPINFOHEADER, 2 colours,
 * then the XOR and AND masks, both bottom-up. */
static void load_cursor(const uint8_t *exe, size_t len)
{
    size_t   pe   = le_at(exe, len, 0x3C, 4);
    uint32_t nsec = le_at(exe, len, pe + 6, 2);
    size_t   sec  = pe + 24 + le_at(exe, len, pe + 20, 2);
    uint32_t rva  = le_at(exe, len, pe + 24 + 96 + 16, 4);
    uint32_t type, name, data, i;
    size_t   rsrc = 0, p;
    int      y;

    memset(&g_exe_cursor, 0, sizeof g_exe_cursor);
    for (i = 0; i < nsec && rva; i++) {
        if (le_at(exe, len, sec + i * 40 + 12, 4) == rva)
            rsrc = le_at(exe, len, sec + i * 40 + 20, 4);
    }
    if (!rsrc) return;
    type = rsrc_entry(exe, len, rsrc, 0, 1 /* RT_CURSOR */);
    name = type ? rsrc_entry(exe, len, rsrc, type, 0) : 0;
    data = name ? rsrc_entry(exe, len, rsrc, name, 0) : 0;
    if (!data) return;

    p = rsrc + (size_t)le_at(exe, len, rsrc + data, 4) - rva;
    if (p > len || len - p < 4 + 40 + 8 + 256) return;
    if (le_at(exe, len, p + 4, 4) != 40 || le_at(exe, len, p + 8, 4) != 32 ||
        le_at(exe, len, p + 12, 4) != 64 || le_at(exe, len, p + 18, 2) != 1)
        return;
    g_exe_cursor.hot_x = (int)le_at(exe, len, p, 2);
    g_exe_cursor.hot_y = (int)le_at(exe, len, p + 2, 2);
    p += 4 + 40 + 8;
    for (y = 0; y < 32; y++) {
        memcpy(g_exe_cursor.xor_bits + y * 4, exe + p + (size_t)(31 - y) * 4, 4);
        memcpy(g_exe_cursor.and_bits + y * 4, exe + p + 128 + (size_t)(31 - y) * 4, 4);
    }
    g_exe_cursor.valid = 1;
}

/* =========================================================================
 * 5. exe_data_load: verify LVNS3.EXE & populate every .data symbol
 * ========================================================================= */

int exe_data_load(const uint8_t *exe, size_t len, char *errbuf, size_t errlen)
{
    static const uint8_t want_sha1[20] = {
        0xd0, 0xaf, 0x21, 0xcf, 0x49, 0xba, 0xa8, 0x31, 0x75, 0x9d,
        0x46, 0xc7, 0x7c, 0xc4, 0x12, 0xc1, 0x86, 0x22, 0x8e, 0x4b
    };
    uint8_t got[20];

    if (!exe || len < EXE_DATA_RAW + EXE_DATA_SIZE) {
        snprintf(errbuf, errlen, "LVNS3.EXE is missing or truncated (%u bytes)", (unsigned)len);
        return -1;
    }

    sha1_compute(exe, len, got);
    if (memcmp(got, want_sha1, 20) != 0) {
        /* Allow patched EXEs (e.g. _inmm / NoCD) ONLY if they share the exact
         * PE .data magic signatures at 0x427600 ("LEAF256") and 0x427658 ("LEAFPACK"). */
        if (memcmp(exe + EXE_DATA_RAW + (0x427600u - EXE_DATA_VA), "LEAF256\0", 8) != 0 ||
            memcmp(exe + EXE_DATA_RAW + (0x427658u - EXE_DATA_VA), "LEAFPACK", 8) != 0) {
            snprintf(errbuf, errlen,
                     "Unrecognized LVNS3.EXE (need original 1997 CD LVNS3.EXE / LVNS3.org)");
            return -1;
        }
    }

    memcpy(g_exe_data, exe + EXE_DATA_RAW, EXE_DATA_SIZE);
    load_cursor(exe, len);

    /* Wave text state */
    g_wave_v_phase = rd_i16(0x4250F0u);
    g_wave_v_amp   = rd_i16(0x4250F4u);
    g_wave_h_phase = rd_i16(0x4250F8u);
    g_wave_h_amp   = rd_i16(0x4250FCu);

    /* Clock / Calendar format strings & flip positions */
    s_fmt_clock      = reloc_cptr(0x4252F8u);
    s_fmt_cal_base   = reloc_cptr(0x4252FCu);
    s_fmt_cal_flip   = reloc_cptr(0x425300u);
    s_fmt_cal_month  = reloc_cptr(0x425304u);
    s_fmt_cal_wday   = reloc_cptr(0x425308u);
    s_fmt_cal_digit1 = reloc_cptr(0x42530Cu);
    s_fmt_cal_digit2 = reloc_cptr(0x425310u);
    cp_pairs(g_cal_flip_pos, 0x425318u, 8);

    /* BG suffix, start menu, logo deltas, music composer map */
    cp_bytes(g_bg_time_suffix,     0x425B60u, sizeof g_bg_time_suffix);
    cp_bytes(g_start_menu_en,      0x425B78u, sizeof g_start_menu_en);
    cp_i16(&g_logo_deltas[0][0],   0x425B80u, 5 * 3);
    cp_i16(g_music_composer_idx,   0x425BA8u, 34);
    cp_bytes(g_music_menu_en,      0x425BECu, sizeof g_music_menu_en);

    /* Opening timeline & flare tables */
    cp_u32(g_op_t1,                0x425C00u, 8);
    g_op_t2_start  = rd_u32(0x425C20u);
    g_op_t2_title  = rd_u32(0x425C28u);
    g_op_t2_end    = rd_u32(0x425C2Cu);
    cp_u32(&g_op_t3[0][0],         0x425C30u, 8 * 5);
    cp_u32(&g_op_t4[0][0],         0x425CD0u, 7 * 2);
    g_op_t5_reveal = rd_u32(0x425D08u);
    cp_i32(&g_op_heroines[0][0],   0x425D10u, 8 * 7);
    cp_i32(g_op_event_cgs,         0x425DF0u, 8);
    cp_i32(&g_op_flare_wh[0][0],   0x425E10u, 3 * 2);
    cp_i32(&g_op_flare_src[0][0],  0x425E28u, 3 * 2);
    cp_i32(&g_op_flare_vel[0][0],  0x425E40u, 3 * 2);
    g_op_flare_whitened = rd_u32(0x425E58u);
    cp_u32(&g_op_credit_mask[0][0],0x425E60u, 16 * 4);

    /* Quake tables */
    cp_pairs(g_quake_tbl_none,     0x425F88u, 2);
    cp_pairs(g_quake_tbl_0,        0x425F90u, 14);
    cp_pairs(g_quake_tbl_1,        0x425FC8u, 8);
    cp_pairs(g_quake_tbl_2,        0x425FE8u, 4);
    cp_pairs(g_quake_tbl_3,        0x425FF8u, 4);

    /* Blood splatter masks, tile path, curves */
    cp_bytes(g_blood_mask_0,       0x426008u, sizeof g_blood_mask_0);
    cp_bytes(g_blood_mask_1,       0x426728u, sizeof g_blood_mask_1);
    cp_bytes(g_blood_mask_2,       0x426CD8u, sizeof g_blood_mask_2);
    cp_bytes(g_tile_path,          0x4274E8u, sizeof g_tile_path);
    cp_bytes(g_tile_path_in,       0x429FD8u, sizeof g_tile_path_in);
    cp_i32(g_blood_curve,          0x427560u, 20);
    cp_i32(g_melt_curve,           0x4275B0u, 20);

    /* PAK / LF2 strings & key */
    cp_bytes(s_lf2_magic,          0x427600u, sizeof s_lf2_magic);
    cp_bytes(s_err_lf2_title,      0x427608u, sizeof s_err_lf2_title);
    cp_bytes(s_err_lf2_size,       0x42761Cu, sizeof s_err_lf2_size);
    cp_bytes(s_err_lf2_colors,     0x427630u, sizeof s_err_lf2_colors);
    cp_bytes(s_err_img_magic,      0x427648u, sizeof s_err_img_magic);
    cp_bytes(s_pak_magic,          0x427658u, sizeof s_pak_magic);
    cp_bytes(g_pak_key,            0x427660u, sizeof g_pak_key);
    cp_bytes(s_err_mem_alloc,      0x42766Cu, sizeof s_err_mem_alloc);
    cp_bytes(s_err_file_open,      0x427680u, sizeof s_err_file_open);
    cp_bytes(s_err_pak_magic,      0x4276C4u, sizeof s_err_pak_magic);
    cp_bytes(s_err_pak_not_found,  0x4276E4u, sizeof s_err_pak_not_found);

    /* Misc tables, CD check string, V80 palette, album lists, kinsoku */
    cp_bytes(g_flag_table,         0x427708u, sizeof g_flag_table);
    cp_bytes(g_title_menu_en,      0x427710u, sizeof g_title_menu_en);
    cp_bytes(g_cd_check_file,      0x427718u, sizeof g_cd_check_file);
    cp_bytes(g_str_no_cd_msg,      0x427724u, sizeof g_str_no_cd_msg);
    cp_bytes(g_str_no_cd_title,    0x427764u, sizeof g_str_no_cd_title);
    cp_bytes(g_v80_pal,            0x4277A8u, sizeof g_v80_pal);
    cp_bytes(g_confirm_enabled,    0x42783Cu, sizeof g_confirm_enabled);
    cp_bytes(g_album_menu_en,      0x427840u, sizeof g_album_menu_en);
    g_album_ghost_idx = rd_i32(0x42784Cu);
    cp_bptrs(g_album_v_lists,      0x4278C0u, 9);
    cp_bptrs(g_album_h_lists,      0x427938u, 9);
    cp_bytes(g_kinsoku,            0x4279F8u, sizeof g_kinsoku);
    g_rclick_cursor = rd_u16(0x427A68u);
    cp_bytes(g_rclick_enabled,     0x427A70u, sizeof g_rclick_enabled);

    /* Sakura petals, music list, default palette, font reg, LFG LUT */
    cp_bytes(g_petal_sprite_16,    0x427AC0u, sizeof g_petal_sprite_16);
    cp_bytes(g_petal_sprite_8,     0x4282C0u, sizeof g_petal_sprite_8);
    cp_bytes(g_music_room_list,    0x428518u, sizeof g_music_room_list);
    cp_bytes(g_music_to_track,     0x428540u, sizeof g_music_to_track);
    cp_bytes(g_pal_default,        0x4285B8u, sizeof g_pal_default);
    cp_bytes(s_font_value,         0x428D8Cu, sizeof s_font_value);
    cp_bytes(g_lfg_nibble_tbl,     0x428EF8u, sizeof g_lfg_nibble_tbl);

    /* Menu / Dialog / Album / Music strings & pointer arrays */
    cp_bytes(g_str_alb_title,      0x429028u, sizeof g_str_alb_title);
    cp_bptrs(g_title_items,        0x429070u, 6);
    cp_cptrs(g_slot_labels,        0x4290D8u, 5);
    cp_bptrs(g_start_items,        0x429150u, 3);
    cp_bytes(g_str_aff_title,      0x429200u, sizeof g_str_aff_title);
    cp_bptrs(g_rclick_items,       0x429218u, 10);
    cp_bytes(g_str_load_q,         0x429240u, sizeof g_str_load_q);
    cp_bytes(g_str_save_q,         0x429250u, sizeof g_str_save_q);
    cp_bytes(g_str_prev_q,         0x429260u, sizeof g_str_prev_q);
    cp_bytes(g_str_quit_q,         0x429280u, sizeof g_str_quit_q);
    cp_bytes(g_str_saved,          0x429298u, sizeof g_str_saved);
    cp_bytes(g_str_alb_add_q,      0x4292B0u, sizeof g_str_alb_add_q);
    cp_bytes(g_str_alb_added,      0x4292D0u, sizeof g_str_alb_added);
    cp_bytes(g_str_alb_full,       0x4292F0u, sizeof g_str_alb_full);
    cp_bytes(g_str_alb_init_q,     0x429310u, sizeof g_str_alb_init_q);
    cp_bytes(g_str_alb_init_done,  0x429330u, sizeof g_str_alb_init_done);
    cp_bytes(g_str_alb_dup,        0x429350u, sizeof g_str_alb_dup);
    cp_bytes(g_str_confirm_ask,    0x429370u, sizeof g_str_confirm_ask);
    cp_bptrs(g_confirm_items,      0x4293A0u, 2);
    cp_bytes(g_str_clear_q,        0x429478u, sizeof g_str_clear_q);
    cp_bytes(g_str_clear_done,     0x4294A0u, sizeof g_str_clear_done);
    cp_cptrs(g_slot_menu_titles,   0x4294B8u, 2);
    cp_bytes(g_str_alb_sort_title, 0x4294E0u, sizeof g_str_alb_sort_title);
    cp_bptrs(g_alb_main_items,     0x429548u, 6);
    cp_bptrs(g_alb_viewer_items,   0x4295D0u, 6);
    cp_bptrs(g_alb_sort_items,     0x429620u, 3);
    cp_bytes(g_str_alb_info_title, 0x429630u, sizeof g_str_alb_info_title);
    cp_bytes(g_str_alb_slash,      0x429640u, sizeof g_str_alb_slash);
    cp_bytes(g_str_alb_unit,       0x429650u, sizeof g_str_alb_unit);
    cp_bytes(g_str_alb_dedup_q,    0x429658u, sizeof g_str_alb_dedup_q);
    cp_bytes(g_str_alb_date_q,     0x429678u, sizeof g_str_alb_date_q);
    cp_bytes(g_str_alb_del_q,      0x429690u, sizeof g_str_alb_del_q);
    cp_bytes(g_str_alb_del_done,   0x4296B0u, sizeof g_str_alb_del_done);
    cp_bytes(g_str_alb_sort_done,  0x4296D0u, sizeof g_str_alb_sort_done);
    cp_bytes(g_glyph_slash,        0x4296ECu, sizeof g_glyph_slash);
    cp_bytes(g_str_alb_lbl_date,   0x4296F0u, sizeof g_str_alb_lbl_date);
    cp_bytes(g_str_alb_lbl_type,   0x429700u, sizeof g_str_alb_lbl_type);
    cp_bytes(g_str_alb_lbl_char,   0x429710u, sizeof g_str_alb_lbl_char);
    cp_bytes(g_str_alb_type_bg,    0x429720u, sizeof g_str_alb_type_bg);
    cp_bytes(g_str_alb_type_v,     0x429730u, sizeof g_str_alb_type_v);
    cp_bytes(g_str_alb_type_h,     0x429740u, sizeof g_str_alb_type_h);
    cp_bytes(g_str_alb_other,      0x429750u, sizeof g_str_alb_other);
    cp_bytes(g_str_alb_view_btn,   0x429760u, sizeof g_str_alb_view_btn);
    cp_bytes(g_str_music_title,    0x429768u, sizeof g_str_music_title);
    cp_bytes(g_str_music_no,       0x429778u, sizeof g_str_music_no);
    cp_bytes(g_str_music_playing,  0x429788u, sizeof g_str_music_playing);
    cp_bytes(g_str_music_select,   0x429798u, sizeof g_str_music_select);
    cp_bytes(g_str_music_composer, 0x4297A8u, sizeof g_str_music_composer);
    memset(g_music_composers, 0, sizeof g_music_composers);
    cp_bptrs(g_music_composers,    0x429808u, 5);
    cp_bptrs(g_music_controls,     0x429860u, 4);
    cp_bptrs(g_music_titles,       0x429AF8u, 34);
    cp_u16(g_fmt_fw_digits,        0x429B80u, 18);
    g_fullwidth_zero_lo = rd_u8(0x429B81u);
    cp_bytes(g_sjis_month,         0x429BB2u, 2);
    cp_bytes(g_sjis_day,           0x429BB4u, 2);
    cp_bytes(g_sjis_hour,          0x429BB8u, 2);
    cp_bytes(g_sjis_min,           0x429BBAu, 2);
    cp_bytes(g_glyph_month,        0x429BB2u, 2);
    cp_bytes(g_glyph_day,          0x429BB4u, 2);
    cp_bytes(g_str_slot_empty,     0x429BC0u, sizeof g_str_slot_empty);
    g_msg_term  = rd_u8(0x429BD8u);
    g_glyph_end = rd_u8(0x429BD8u);
    cp_bptrs(g_aff_names,          0x429CB0u, 8);
    cp_bptrs(g_weekday_names,      0x429D80u, 7);
    cp_bytes(g_str_rate_total,     0x429DA0u, sizeof g_str_rate_total);
    cp_bytes(g_str_rate_pct,       0x429DB0u, sizeof g_str_rate_pct);

    /* Graphics offsets, trig, overlay kinsoku, LFG strings, kana tables */
    cp_u16(g_col_x_show,           0x429F90u, 3);
    cp_u16(g_col_x_wipe,           0x429F98u, 3);
    cp_u16(g_dither4x4,            0x429FA0u, 16);
    cp_u16(g_col_x_fade,           0x429FC8u, 3);
    cp_u16(g_col_x_blinds,         0x429FD0u, 3);
    cp_u16(g_sin_table,            0x42A050u, 361);
    cp_bytes(g_ov_kinsoku,         0x42A350u, sizeof g_ov_kinsoku);
    cp_bytes(s_err_lfg_title,      0x42A3A0u, sizeof s_err_lfg_title);
    cp_bytes(s_lfg_magic,          0x42A3B8u, sizeof s_lfg_magic);
    cp_bytes(s_err_lfg_mode,       0x42A3C0u, sizeof s_err_lfg_mode);
    cp_bytes(s_err_lzss_alloc,     0x42A3D8u, sizeof s_err_lzss_alloc);
    g_fmt_kana_mode = rd_u16(0x42A3F8u);
    cp_u16(g_hira_table,           0x42A400u, 64);
    cp_u16(g_kata_table,           0x42A488u, 64);
    cp_bytes(g_fmt_ascii_digits,   0x42A510u, sizeof g_fmt_ascii_digits);

    /* Staff roll & Name entry tables */
    cp_bytes(g_staff_credits,      0x42A528u, sizeof g_staff_credits);
    cp_bytes(g_staff_lyrics,       0x42A898u, sizeof g_staff_lyrics);
    cp_bytes(g_staff_bgs,          0x42AA98u, sizeof g_staff_bgs);
    cp_u32(g_staff_lyric_times,    0x42AAA8u, 14);
    g_staff_shrink_time = rd_u32(0x42AAE0u);
    cp_u32(&g_staff_page_times[0][0], 0x42AAE4u, 14 * 3);
    g_staff_leaf_time   = rd_u32(0x42AB88u);
    cp_bytes(g_str_name_lbl_0,     0x42AB9Du, sizeof g_str_name_lbl_0);
    cp_bytes(g_str_name_lbl_1,     0x42ABB5u, sizeof g_str_name_lbl_1);
    cp_bytes(g_str_name_lbl_2,     0x42ABCDu, sizeof g_str_name_lbl_2);
    cp_bytes(g_str_name_lbl_3,     0x42ABE5u, sizeof g_str_name_lbl_3);
    cp_bptrs(g_name_prompts,       0x42ABF8u, 4);
    cp_bptrs(g_name_buttons,       0x42AC48u, 4);
    cp_bptrs(g_name_tabs,          0x42AC98u, 4);
    cp_bptrs(g_default_names,      0x42ACF8u, 5);
    cp_bytes(g_kana_table,         0x42AD10u, sizeof g_kana_table);
    cp_bytes(g_reading_headers,    0x42AFE0u, sizeof g_reading_headers);
    memset(g_reading_lens, 0, sizeof g_reading_lens);
    memset(g_reading_ptrs, 0, sizeof g_reading_ptrs);
    cp_u32(g_reading_lens,         0x42CDB8u, 50);
    cp_bptrs(g_reading_ptrs,       0x42CE80u, 50);
    cp_u32(g_stroke_lens,          0x42E488u, 24);
    cp_bptrs(g_stroke_ptrs,        0x42E4E8u, 24);
    cp_u16(g_chr_pos_x,            0x42E554u, 3);

    return 0;
}
