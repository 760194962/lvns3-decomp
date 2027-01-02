/* Save/load encryption & file I/O, state snapshots, game_load, scenario
 * history/backlog, and bookmark slot UI.
 *
 * Addresses:
 *   0x404F40-0x405820  save_read_info, save_read_slot, save_write_slot,
 *                      save_encode, save_decode, save_inherit_flags,
 *                      sys_load_merge, sys_save_merge, save_update_names
 *   0x40E170-0x40E620  backlog_run, backlog_load_scn, history_push
 *   0x40FC20-0x40FD10  gs_save_tmp, gs_commit_prev, gs_prev_to_tmp,
 *                      gs_save_bookmark, gs_save_prev, game_load
 *   0x414980-0x414C30  save_slot_draw, save_slot_menu
 *
 * Hand-cleaned from src/auto/. Format notes: docs/save.md.
 */
#include "lvns3.h"
#include <stdlib.h>
#include <string.h>

/* Field byte offsets within the 9028-byte (0x2344) game state / save block:
 *   g_gs_now  (0x434C40), g_gs_prev (0x4392E0),
 *   g_gs_tmp  (0x432530), g_gs_save (0x436F90). */
#define GS_OFF_HERO_NAMES    0x0B4  /* WORD[5][6]: 5 name forms x 6 glyphs   */
#define GS_OFF_NAME_DISP     0x0CC  /* WORD[6]: form 2 (shown in slot box)   */
#define GS_OFF_WEATHER       0x0F0  /* BYTE: active weather overlay          */
#define GS_OFF_CHR_ORDER     0x0F2  /* WORD[6]: character draw Z-order       */
#define GS_OFF_SCRIPT_POS    0x0FE  /* WORD: bytecode offset                 */
#define GS_OFF_SCRIPT_NUM    0x100  /* WORD: scenario number (%04x.SCN)      */
#define GS_OFF_CD_CUR        0x102  /* BYTE: music track id (0xFF none)      */
#define GS_OFF_SE_CUR        0x103  /* BYTE: loaded SE id (0xFF none)        */
#define GS_OFF_SE_STATE      0x104  /* BYTE: SE state (1 = playing)          */
#define GS_OFF_SE_LOOPS      0x106  /* WORD: SE loop count                   */
#define GS_OFF_SE_PARAM      0x108  /* WORD: SE second playback parameter    */
#define GS_OFF_BG_SHOWN      0x10A  /* BYTE: currently shown BG (0xFF none)  */
#define GS_OFF_BG_STORED     0x10B  /* BYTE: cached BG id in g_bg_buf        */
#define GS_OFF_CG_V          0x10C  /* BYTE: vertical CG id (0xFF none)      */
#define GS_OFF_CG_H          0x10D  /* BYTE: horizontal CG id (0xFF none)    */
#define GS_OFF_CHR_ID        0x10E  /* WORD[6]: loaded character IDs         */
#define GS_OFF_COLOR_FILTER  0x11A  /* BYTE: active colour filter (0..6)     */
#define GS_OFF_CHECKSUM      0x11C  /* DWORD: plain byte-sum checksum        */
#define GS_OFF_VARS          0x120  /* BYTE[210]: saved script vars (0..0xD1)*/
#define GS_VARS_SAVE_SIZE    210    /* 52 dwords + 1 word (0x00..0xD1)       */
#define GS_OFF_SYS_MARK      0x1AF  /* BYTE: set to 1 in LVNS3_99.SAV        */
#define GS_OFF_TIMESTAMP     0x1B2  /* u16 year, u8 mon,day,hr,min,sec       */
#define GS_OFF_CLEAR_COUNT   0x1B9  /* BYTE: clear count (opcode 94 adds 1)  */
#define GS_OFF_NOT_BOOKMARK  0x1BA  /* BYTE: non-zero = not a bookmark slot  */
#define GS_OFF_SEEN_FLAGS    0x1FE  /* BYTE[512]: 4096-bit seen/event flags  */
#define GS_OFF_HIST_COUNT    0x3FE  /* WORD: backlog entry count (0..2000)   */
#define GS_OFF_HIST_CUR      0x400  /* WORD: backlog secondary field         */
#define GS_OFF_HIST          0x402  /* HistEntry[2000]: (scn, msg) ring      */
#define GS_OFF_TAIL_RAND     0x2343 /* BYTE: random salt byte set on encode  */

#define SAVE_TMP_ALLOC_SIZE  9043   /* SAVE_SIZE + 15 scratch allocation     */
#define SAVE_SLOT_SYS        99     /* LVNS3_99.SAV system progress file     */
#define SAVE_SLOT_COUNT      5      /* LVNS3_00..04.SAV player bookmarks     */

/* 22-byte bookmark summary filled by save_read_info (0x404F40) */
typedef struct SaveInfo {
    WORD name[6];    /* +0x00: hero name form 2 (from save +0xCC) */
    WORD year;       /* +0x0C: save year  (from save +0x1B2..1B3) */
    BYTE month;      /* +0x0E: save month (from save +0x1B4)      */
    BYTE day;        /* +0x0F: save day   (from save +0x1B5)      */
    BYTE hour;       /* +0x10: save hour  (from save +0x1B6)      */
    BYTE minute;     /* +0x11: save min   (from save +0x1B7)      */
    BYTE second;     /* +0x12: save sec   (from save +0x1B8)      */
    BYTE clears;     /* +0x13: clear count (+0x1B9)               */
    BYTE valid;      /* +0x14: 1 if valid bookmark, 0 if empty    */
    BYTE pad;        /* +0x15: pad to 22 bytes                    */
} SaveInfo;

/* Module globals with original LVNS3.EXE virtual addresses */
extern HGLOBAL    g_backlog_mes;           /* 0x43CC3C cached VIEW MES DATA */
extern WORD       g_backlog_scn;           /* 0x43CC40 cached backlog scn id */

/* Read-only UI strings and Shift-JIS date glyphs in .data / .rdata */
extern const char *g_slot_labels[SAVE_SLOT_COUNT]; /* 0x4290D8 slot 1..5 names */
extern const char *g_slot_menu_titles[];           /* 0x4294B8 load/save titles */
extern const char  g_str_slot_empty[];             /* 0x429BC0 empty slot label */
extern const BYTE  g_sjis_month[2];                /* 0x429BB2 Shift-JIS month */
extern const BYTE  g_sjis_day[2];                  /* 0x429BB4 Shift-JIS day */
extern const BYTE  g_sjis_hour[2];                 /* 0x429BB8 Shift-JIS hour */
extern const BYTE  g_sjis_min[2];                  /* 0x429BBA Shift-JIS minute */
extern const BYTE  g_msg_term;                     /* 0x429BD8 msg terminator 0xFF */

/* Cross-module prototypes */
HGLOBAL file_load(const char *name, DWORD *out_size);              /* 0x40C110 */
int     file_save(const char *name, const void *buf, DWORD size);  /* 0x40C1F0 */
HGLOBAL pak_load(const char *name, DWORD *out_size, int which);    /* 0x40C6B0 */
HGLOBAL lzss_decode_alloc(const void *src, const char *tag);       /* 0x41DCB0 */
void    str_format(char *dst, const char *fmt, ...);               /* 0x41DD20 */
void    rect_set(RECT *r, int left, int top, int right, int bottom); /* 0x403A70 */
void    buf_fill_rect(HGLOBAL dib, WORD x0, WORD y0,
                      WORD x1, WORD y1, WORD color);               /* 0x403B60 */
void    buf_clear_show(HGLOBAL dib);                               /* 0x403C40 */
void    fill_buffer(HGLOBAL dib);                                  /* 0x403CB0 */
void    blit_back_to_front(RECT *dirty);                           /* 0x404190 */
void    show_back(void);                                           /* 0x418F20 */
void    cd_play(BYTE n, int loop);                                 /* 0x401230 */
void    cd_mark_finish(void);                                      /* 0x401510 */
void    cd_fade_out(void);                                         /* 0x401520 */
void    se_play(WORD loops, WORD param);                           /* 0x4016B0 */
void    se_stop(void);                                             /* 0x401930 */
void    se_load(BYTE id);                                          /* 0x401A50 */
void    se_unload(void);                                           /* 0x401AA0 */
void    script_load(WORD scn_num, int reset_pos);                  /* 0x402C70 */
void    trans_out(short n);                                        /* 0x408EE0 */
void    trans_in(short n);                                         /* 0x408CA0 */
void    bg_load(BYTE id);                                          /* 0x417E10 */
void    cg_load_h(WORD id);                                        /* 0x418380 */
void    cg_load_v(WORD id);                                        /* 0x418560 */
void    chr_load(BYTE slot, WORD id);                              /* 0x418AE0 */
void    pal_save(void);                                            /* 0x405950 */
void    pal_apply_filter(BYTE filter, BYTE fade);                  /* 0x405BE0 */
void    pal_fade_black_to_dim(int units);                          /* 0x406050 */
void    weather_set(BYTE kind);                                    /* 0x415F70 */
void    weather_stop(void);                                        /* 0x416570 */
void    text_clear(void);                                          /* 0x416690 */
void    text_draw_glyph(WORD x, WORD y, short glyph,
                        WORD color, WORD shadow);                  /* 0x414540 */
char   *msg_run(WORD x, WORD y, const char *msg, WORD color,
                WORD shadow, DWORD flags, int param);              /* 0x4121A0 */
void    backlog_draw_msg(WORD x, WORD y, const char *msg,
                         int color, int shadow);                   /* 0x413E00 */

/* Internal prototypes */
void save_encode(BYTE *buf);
int  save_decode(BYTE *buf);
WORD save_read_slot(short slot);
void save_write_slot(short slot);
void backlog_load_scn(WORD scn_num);
void gs_prev_to_tmp(void);
void gs_save_bookmark(void);
void save_slot_draw(short slot, const SaveInfo *info, WORD color, WORD shadow);

/* ============================================================================
 * Save/load encryption & file I/O (0x404F40-0x405820)
 * ============================================================================ */

/* 0x404F40: read and decrypt LVNS3_%02d.SAV header into 22-byte bookmark
 * summary (name, timestamp, clear count) for save_slot_menu. */
void save_read_info(short slot, SaveInfo *info)
{
    char    filename[64];
    DWORD   size;
    HGLOBAL h;
    BYTE   *buf;
    int     i;

    str_format(filename, "LVNS3_%02d.SAV", slot);
    h = file_load(filename, &size);
    buf = (BYTE *)mem_lock(h);
    if (size != SAVE_SIZE || !save_decode(buf) || buf[GS_OFF_NOT_BOOKMARK]) {
        memset(&info->year, 0, 9);
    } else {
        for (i = 0; i < 6; i++)
            info->name[i] = *(WORD *)(buf + GS_OFF_NAME_DISP + i * 2);
        info->year     = (WORD)(buf[GS_OFF_TIMESTAMP + 1] * 0x100 +
                                buf[GS_OFF_TIMESTAMP + 0]);
        info->month    = buf[GS_OFF_TIMESTAMP + 2];
        info->day      = buf[GS_OFF_TIMESTAMP + 3];
        info->hour     = buf[GS_OFF_TIMESTAMP + 4];
        info->minute   = buf[GS_OFF_TIMESTAMP + 5];
        info->second   = buf[GS_OFF_TIMESTAMP + 6];
        info->clears   = buf[GS_OFF_CLEAR_COUNT];
        info->valid    = 1;
    }
    handle_free(&h);
}

/* 0x405060: read LVNS3_%02d.SAV into g_gs_prev and g_gs_save (and hero names
 * into all three state blocks). Returns 1 on success, 0 if missing/invalid. */
WORD save_read_slot(short slot)
{
    char    filename[64];
    DWORD   size;
    HGLOBAL h;
    BYTE   *buf;
    WORD    ok;
    int     form, i;

    str_format(filename, "LVNS3_%02d.SAV", slot);
    h = file_load(filename, &size);
    ok = 0;
    buf = (BYTE *)mem_lock(h);

    g_have_prev = 0;
    memset(g_vars, 0, GS_VARS_SAVE_SIZE);
    memset(g_seen_flags, 0, sizeof(g_seen_flags));
    g_hist_count = 0;
    g_color_filter = 0;
    g_hist_cur = 0;
    g_cd_current = 0xFF;

    if (size != SAVE_SIZE) {
        handle_free(&h);
        return 0;
    }
    if (save_decode(buf)) {
        /* Copy 5x6 hero name glyphs (+0xB4..+0xEF) to now, prev, and save */
        for (i = 0; i < 6; i++) {
            for (form = 0; form < 5; form++) {
                int  off = GS_OFF_HERO_NAMES + form * 12 + i * 2;
                WORD g = *(WORD *)(buf + off);
                *(WORD *)(g_gs_prev + off) = g;
                g_hero_names[form][i]      = g;
                *(WORD *)(g_gs_save + off) = g;
            }
        }
        if (!buf[GS_OFF_NOT_BOOKMARK] || slot == SAVE_SLOT_SYS) {
            for (i = 0; i < SAVE_SIZE; i++) {
                g_gs_prev[i] = buf[i];
                g_gs_save[i] = g_gs_prev[i];
            }
            ok = 1;
        }
    }
    handle_free(&h);
    return ok;
}

/* 0x405220: copy *g_gs_save, stamp GetLocalTime at +0x1B2, encrypt with
 * save_encode, and write LVNS3_%02d.SAV. */
void save_write_slot(short slot)
{
    char       filename[64];
    SYSTEMTIME st;
    HGLOBAL    h;
    BYTE      *buf;

    h = mem_alloc(SAVE_TMP_ALLOC_SIZE, "save tmp");
    buf = (BYTE *)mem_lock(h);
    memcpy(buf, g_gs_save, SAVE_SIZE);

    GetLocalTime(&st);
    buf[GS_OFF_TIMESTAMP + 0] = (BYTE)(st.wYear & 0xFF);
    buf[GS_OFF_TIMESTAMP + 1] = (BYTE)(st.wYear >> 8);
    buf[GS_OFF_TIMESTAMP + 2] = (BYTE)st.wMonth;
    buf[GS_OFF_TIMESTAMP + 3] = (BYTE)st.wDay;
    buf[GS_OFF_TIMESTAMP + 4] = (BYTE)st.wHour;
    buf[GS_OFF_TIMESTAMP + 5] = (BYTE)st.wMinute;
    buf[GS_OFF_TIMESTAMP + 6] = (BYTE)st.wSecond;

    save_encode(buf);
    str_format(filename, "LVNS3_%02d.SAV", slot);
    file_save(filename, buf, SAVE_SIZE);
    handle_free(&h);
}

/* 0x405300: encrypt 9028-byte save block in place.
 * Generates a 179-byte random key at 0..0xB2 and random tail byte at 0x2343,
 * sums all plain bytes with checksum (+0x11C) zeroed, encrypts bytes 179..9027
 * via plain[k] + key[k % 179] + (BYTE)k, then stores the checksum at +0x11C. */
void save_encode(BYTE *buf)
{
    DWORD sum;
    int   i;

    random_byte(1);
    for (i = 0; i < SAVE_KEY_LEN; i++)
        buf[i] = (BYTE)random_byte(2);

    random_byte(1);
    *(DWORD *)(buf + GS_OFF_CHECKSUM) = 0;
    buf[GS_OFF_TAIL_RAND] = (BYTE)random_byte(2);

    sum = 0;
    for (i = 0; i < SAVE_SIZE; i++)
        sum += buf[i];

    for (i = SAVE_KEY_LEN; i < SAVE_SIZE; i++)
        buf[i] = (BYTE)(buf[i] + buf[i % SAVE_KEY_LEN] + (BYTE)i);

    *(DWORD *)(buf + GS_OFF_CHECKSUM) = sum;
}

/* 0x405390: decrypt 9028-byte save block in place and verify the plain
 * byte-sum checksum stored at +0x11C. Returns 1 if valid, 0 otherwise. */
int save_decode(BYTE *buf)
{
    DWORD stored;
    DWORD sum;
    int   i;

    stored = *(DWORD *)(buf + GS_OFF_CHECKSUM);
    for (i = SAVE_KEY_LEN; i < SAVE_SIZE; i++)
        buf[i] = (BYTE)(buf[i] - (buf[i % SAVE_KEY_LEN] + (BYTE)i));

    *(DWORD *)(buf + GS_OFF_CHECKSUM) = 0;
    sum = 0;
    for (i = 0; i < SAVE_SIZE; i++)
        sum += buf[i];

    return (sum == stored) ? 1 : 0;
}

/* 0x4053F0: copy persistent/cleared vars (0x50..0xD1, zeroing 0x00..0x4F) and
 * 512-byte seen flags from loaded snapshot (g_gs_prev) to active state. */
void save_inherit_flags(void)
{
    memcpy(g_vars, g_gs_prev + GS_OFF_VARS, GS_VARS_SAVE_SIZE);
    memset(g_vars, 0, 0x50);
    memcpy(g_seen_flags, g_gs_prev + GS_OFF_SEEN_FLAGS, sizeof(g_seen_flags));
}

/* 0x405430: merge LVNS3_99.SAV cleared vars (0x50..0x8B), 512-byte seen flags,
 * and maximum clear count (+0x1B9) into g_gs_now, g_gs_prev, and g_gs_save. */
void sys_load_merge(void)
{
    HGLOBAL h_now, h_prev, h_save;
    BYTE   *now_tmp, *prev_tmp, *save_tmp;
    BYTE    max_clears;
    int     i;

    h_now  = mem_alloc(SAVE_SIZE, "load99 nowp");
    h_prev = mem_alloc(SAVE_SIZE, "load99 prep");
    h_save = mem_alloc(SAVE_SIZE, "load99 savp");
    now_tmp  = (BYTE *)mem_lock(h_now);
    prev_tmp = (BYTE *)mem_lock(h_prev);
    save_tmp = (BYTE *)mem_lock(h_save);

    memcpy(now_tmp,  g_gs_now,  SAVE_SIZE);
    memcpy(prev_tmp, g_gs_prev, SAVE_SIZE);
    memcpy(save_tmp, g_gs_save, SAVE_SIZE);

    if (save_read_slot(SAVE_SLOT_SYS) == 1) {
        for (i = 80; i < 140; i++) {
            BYTE v = g_gs_save[GS_OFF_VARS + i];
            now_tmp[GS_OFF_VARS + i]  |= v;
            prev_tmp[GS_OFF_VARS + i] |= v;
            save_tmp[GS_OFF_VARS + i] |= v;
        }
        for (i = 0; i < 512; i++) {
            BYTE v = g_gs_save[GS_OFF_SEEN_FLAGS + i];
            now_tmp[GS_OFF_SEEN_FLAGS + i]  |= v;
            prev_tmp[GS_OFF_SEEN_FLAGS + i] |= v;
            save_tmp[GS_OFF_SEEN_FLAGS + i] |= v;
        }
        max_clears = now_tmp[GS_OFF_CLEAR_COUNT];
        if (max_clears < prev_tmp[GS_OFF_CLEAR_COUNT])
            max_clears = prev_tmp[GS_OFF_CLEAR_COUNT];
        if (max_clears < save_tmp[GS_OFF_CLEAR_COUNT])
            max_clears = save_tmp[GS_OFF_CLEAR_COUNT];
        if (max_clears < g_gs_save[GS_OFF_CLEAR_COUNT])
            max_clears = g_gs_save[GS_OFF_CLEAR_COUNT];
        now_tmp[GS_OFF_CLEAR_COUNT]   = max_clears;
        prev_tmp[GS_OFF_CLEAR_COUNT]  = max_clears;
        save_tmp[GS_OFF_CLEAR_COUNT]  = max_clears;
        g_gs_save[GS_OFF_CLEAR_COUNT] = max_clears;
    }

    memcpy(g_gs_now,  now_tmp,  SAVE_SIZE);
    memcpy(g_gs_prev, prev_tmp, SAVE_SIZE);
    memcpy(g_gs_save, save_tmp, SAVE_SIZE);

    handle_free(&h_now);
    handle_free(&h_prev);
    handle_free(&h_save);
}

/* 0x405630: merge current cleared vars (0x50..0x8B), 512-byte seen flags, and
 * maximum clear count (+0x1B9) into LVNS3_99.SAV and write it back. */
void sys_save_merge(void)
{
    HGLOBAL h_now, h_prev, h_save;
    BYTE   *now_tmp, *prev_tmp, *save_tmp;
    BYTE    saved_have_prev;
    BYTE    max_clears;
    int     i;

    saved_have_prev = g_have_prev;
    h_now  = mem_alloc(SAVE_SIZE, "save99 nowp");
    h_prev = mem_alloc(SAVE_SIZE, "save99 prep");
    h_save = mem_alloc(SAVE_SIZE, "save99 savp");
    now_tmp  = (BYTE *)mem_lock(h_now);
    prev_tmp = (BYTE *)mem_lock(h_prev);
    save_tmp = (BYTE *)mem_lock(h_save);

    memcpy(now_tmp,  g_gs_now,  SAVE_SIZE);
    memcpy(prev_tmp, g_gs_prev, SAVE_SIZE);
    memcpy(save_tmp, g_gs_save, SAVE_SIZE);

    if (save_read_slot(SAVE_SLOT_SYS) == 1) {
        for (i = 80; i < 140; i++)
            g_gs_save[GS_OFF_VARS + i] |= save_tmp[GS_OFF_VARS + i];
        for (i = 0; i < 512; i++)
            g_gs_save[GS_OFF_SEEN_FLAGS + i] |= save_tmp[GS_OFF_SEEN_FLAGS + i];
        g_gs_save[GS_OFF_SYS_MARK]     = 1;
        g_gs_save[GS_OFF_NOT_BOOKMARK] = 1;

        max_clears = now_tmp[GS_OFF_CLEAR_COUNT];
        if (max_clears < prev_tmp[GS_OFF_CLEAR_COUNT])
            max_clears = prev_tmp[GS_OFF_CLEAR_COUNT];
        if (max_clears < save_tmp[GS_OFF_CLEAR_COUNT])
            max_clears = save_tmp[GS_OFF_CLEAR_COUNT];
        if (max_clears < g_gs_save[GS_OFF_CLEAR_COUNT])
            max_clears = g_gs_save[GS_OFF_CLEAR_COUNT];
        now_tmp[GS_OFF_CLEAR_COUNT]   = max_clears;
        prev_tmp[GS_OFF_CLEAR_COUNT]  = max_clears;
        save_tmp[GS_OFF_CLEAR_COUNT]  = max_clears;
        g_gs_save[GS_OFF_CLEAR_COUNT] = max_clears;

        save_write_slot(SAVE_SLOT_SYS);
    }

    memcpy(g_gs_now,  now_tmp,  SAVE_SIZE);
    memcpy(g_gs_prev, prev_tmp, SAVE_SIZE);
    memcpy(g_gs_save, save_tmp, SAVE_SIZE);
    g_have_prev = saved_have_prev;

    handle_free(&h_now);
    handle_free(&h_prev);
    handle_free(&h_save);
}

/* 0x405820: read LVNS3_%02d.SAV, overwrite the 5x6 hero name glyphs
 * (+0xB4..+0xEF) from g_hero_names, re-encode, and write back. */
int save_update_names(int slot)
{
    char    filename[64];
    DWORD   size;
    HGLOBAL h;
    BYTE   *buf;
    int     ok, form, i;

    ok = 0;
    str_format(filename, "LVNS3_%02d.SAV", slot);
    h = file_load(filename, &size);
    buf = (BYTE *)mem_lock(h);
    if (size != SAVE_SIZE) {
        handle_free(&h);
        return 0;
    }
    if (save_decode(buf)) {
        for (i = 0; i < 6; i++) {
            for (form = 0; form < 5; form++)
                *(WORD *)(buf + GS_OFF_HERO_NAMES + form * 12 + i * 2) =
                    g_hero_names[form][i];
        }
        save_encode(buf);
        ok = 1;
        file_save(filename, buf, SAVE_SIZE);
    }
    handle_free(&h);
    return ok;
}

/* ============================================================================
 * Scenario history & backlog viewer (0x40E170-0x40E620)
 * ============================================================================ */

/* 0x40E170: scenario recollection (シナリオ回想) viewer; browses the
 * 2000-entry history ring buffer (g_hist_count @ 0x43503E). */
void backlog_run(void)
{
    WORD  idx, prev_idx;
    BYTE  btn, prev_btn;
    WORD  col_up, col_down;
#ifndef PORT_EXTRAS
    WORD  cur_x, cur_y, target_y_fb;
    int   i;
#endif

    text_clear();
    if (g_hist_count < 2)
        return;

    prev_idx = 0xFFFF;
    prev_btn = 1;
    ShowCursor(TRUE);
    g_backlog_mes = NULL;
    btn = 0;
    idx = (WORD)(g_hist_count - 2);
    g_backlog_scn = 0xFFFF;

    for (;;) {
        if (idx != prev_idx) {
            const BYTE *mes;
            WORD        msg_off;

            show_back();
            backlog_load_scn(g_hist[idx].scn);
            mes = (const BYTE *)mem_wire(g_backlog_mes);
            msg_off = *(const WORD *)(mes + g_hist[idx].msg * 2 + 2);
            backlog_draw_msg(16, 10, (const char *)(mes + msg_off),
                             PAL_TEXT_WHITE, PAL_TEXT_BLACK);

#ifdef PORT_EXTRAS
            /* Always end on the up arrow (see menu_run), so that OK turns back from there */
            if (prev_idx == 0xFFFF && g_auto_cursor)
                port_cursor_glide((int)(g_client_w * 620) / g_fb_width,
                                  (int)(g_client_h * 16) / g_fb_height);
#else
            if (prev_idx == 0xFFFF && g_auto_cursor && GetFocus() == g_hwnd) {
                cur_x = g_mouse_x;
                cur_y = g_mouse_y;
                /* Fullscreen (40000) aims 8 px lower to avoid menu drop-down */
                target_y_fb = (g_window_mode == 40000) ? 24 : 16;
                for (i = 0; i < 16; i++) {
                    int tx = (int)(g_client_w * 620) / g_fb_width;
                    int ty = (int)(g_client_h * target_y_fb) / g_fb_height;
                    if (cur_x != g_mouse_x || cur_y != g_mouse_y)
                        break;
                    if (abs((int)g_mouse_x - tx) <= 1 &&
                        abs((int)g_mouse_y - ty) <= 1)
                        break;
                    cur_x = (WORD)(((int)g_mouse_x + tx) / 2);
                    cur_y = (WORD)(((int)g_mouse_y + ty) / 2);
                    cursor_set_pos(cur_x, cur_y);
                    wait_ticks(1);
                }
                if (i >= 16)
                    cursor_set_pos((int)(g_client_w * 620) / g_fb_width,
                                   (int)(g_client_h * target_y_fb) / g_fb_height);
            }
#endif
            prev_idx = idx;
            prev_btn = 0xFF;
        }

        if (prev_btn != btn) {
            /* Up arrow (glyph 251) at (608, 4); down arrow (glyph 252) at (608, 452) */
            col_up = (btn == 0) ? PAL_TEXT_WHITE : PAL_TEXT_GREY;
            if (idx == 0)
                col_up = PAL_TEXT_BLACK;
            text_draw_glyph(608, 4, 251, col_up, PAL_TEXT_BLACK);

            col_down = (btn == 0) ? PAL_TEXT_GREY : PAL_TEXT_WHITE;
            if (idx >= g_hist_count - 2)
                col_down = PAL_TEXT_BLACK;
            text_draw_glyph(608, 452, 252, col_down, PAL_TEXT_BLACK);

            prev_btn = btn;
            blit_back_to_front(&g_dirty_rect);
        }

        wait_ticks(2);
        btn = (g_mouse_y < (g_client_h >> 1)) ? 0 : 1;

#ifdef PORT_EXTRAS
        if (g_input_flags & (INP_CANCEL | INP_SPACE | INP_BACKLOG))
            break;
        /* The OK button is a click where the pointer is, so it turns the page only while
         * there is one to see. Up and down set INP_OK below. */
        if (g_port_ok_from_pad && !port_pointer_shown())
            g_input_flags &= (WORD)~INP_OK;
#else
        if (g_input_flags & (INP_CANCEL | INP_SPACE))
            break;
#endif

        if (g_input_flags & INP_UP) {
            if (idx != 0) {
                cursor_set_pos(620, 16);
                btn = 0;
                g_input_flags |= INP_OK;
            }
            g_input_flags &= (WORD)~INP_UP;
        } else if (g_input_flags & INP_DOWN) {
            if (idx < g_hist_count - 2) {
                cursor_set_pos(620, 464);
                btn = 1;
                g_input_flags |= INP_OK;
            }
            g_input_flags &= (WORD)~INP_DOWN;
        }

        if (g_input_flags & INP_OK) {
            if (btn == 0) {
                if (idx != 0)
                    idx--;
            } else {
                if (idx < g_hist_count - 2)
                    idx++;
            }
            input_clear();
        }
        pump_messages();
    }

    if (g_backlog_mes) {
        mem_unwire(g_backlog_mes);
        mem_free(g_backlog_mes);
        g_backlog_mes = NULL;
    }
    ShowCursor(FALSE);
    text_clear();
}

/* 0x40E550: load and cache LZSS message data from %04x.SCN for backlog view. */
void backlog_load_scn(WORD scn_num)
{
    char        filename[32];
    DWORD       size;
    HGLOBAL     h_scn;
    const WORD *hdr;

    if (scn_num == g_backlog_scn && g_backlog_mes)
        return;
    if (g_backlog_mes) {
        mem_unwire(g_backlog_mes);
        mem_free(g_backlog_mes);
        g_backlog_mes = NULL;
    }
    str_format(filename, "%04x.SCN", scn_num);
    h_scn = pak_load(filename, &size, 1);
    hdr = (const WORD *)mem_lock(h_scn);
    g_backlog_mes = lzss_decode_alloc((const BYTE *)hdr + 16 * hdr[1],
                                      "VIEW MES DATA");
    mem_unlock(h_scn);
    mem_free(h_scn);
    g_backlog_scn = scn_num;
}

/* 0x40E620: append (g_script_num, msg_id) to the 2000-entry history buffer,
 * suppressing consecutive duplicates and shifting off the oldest 500 at 2000. */
void history_push(WORD msg_id)
{
    int i;

    if (g_hist_count &&
        g_hist[g_hist_count - 1].scn == g_script_num &&
        g_hist[g_hist_count - 1].msg == msg_id)
        return;

    if (g_hist_count >= HIST_MAX) {
        for (i = 0; i < 1500; i++)
            g_hist[i] = g_hist[i + 500];
        g_hist_count = 1500;
    }
    g_hist[g_hist_count].scn = g_script_num;
    g_hist[g_hist_count].msg = msg_id;
    g_hist_count++;
}

/* ============================================================================
 * State snapshots & game_load (0x40FC20-0x40FD10)
 * ============================================================================ */

/* 0x40FC20: copy current game state (g_gs_now) to temporary buffer (g_gs_tmp). */
void gs_save_tmp(void)
{
    memcpy(g_gs_tmp, g_gs_now, SAVE_SIZE);
}

/* 0x40FC50: commit temporary buffer (g_gs_tmp) to previous-choice snapshot
 * (g_gs_prev @ 0x4392E0). */
void gs_commit_prev(void)
{
    memcpy(g_gs_prev, g_gs_tmp, SAVE_SIZE);
}

/* 0x40FC80: copy previous/loaded snapshot (g_gs_prev) to temporary buffer
 * (g_gs_tmp). */
void gs_prev_to_tmp(void)
{
    memcpy(g_gs_tmp, g_gs_prev, SAVE_SIZE);
}

/* 0x40FCB0: copy current game state (g_gs_now) to save-slot output buffer
 * (g_gs_save @ 0x436F90). */
void gs_save_bookmark(void)
{
    memcpy(g_gs_save, g_gs_now, SAVE_SIZE);
}

/* 0x40FCE0: bytecode 26: snapshot current state as previous choice. */
void gs_save_prev(void)
{
    memcpy(g_gs_prev, g_gs_now, SAVE_SIZE);
    g_have_prev = 1;
}

/* 0x40FD10: restore full game state (vars, flags, history, script, music,
 * BG/CG, characters in Z-order, SE, palette/filter, weather) from g_gs_prev.
 * fade_out != 0 runs trans_out(6) before clearing. */
void game_load(int fade_out)
{
    const HistEntry *prev_hist;
    const WORD      *prev_chr_order;
    const WORD      *prev_chr_id;
    int              k, z, slot;

    gs_prev_to_tmp();
    g_have_prev = 0;
    cd_mark_finish();
    if (fade_out)
        trans_out(6);
    cd_fade_out();
    weather_stop();
    fill_buffer(g_back_buffer);
    buf_clear_show(g_front_buffer);
    se_stop();
    se_unload();
    handle_free(&g_bg_buf);

    /* Restore script vars (0x00..0xD1), 512-byte seen flags, and history */
    memcpy(g_vars, g_gs_prev + GS_OFF_VARS, GS_VARS_SAVE_SIZE);
    memcpy(g_seen_flags, g_gs_prev + GS_OFF_SEEN_FLAGS, sizeof(g_seen_flags));
    g_hist_count = *(const WORD *)(g_gs_prev + GS_OFF_HIST_COUNT);
    g_hist_cur   = *(const WORD *)(g_gs_prev + GS_OFF_HIST_CUR);
    prev_hist    = (const HistEntry *)(g_gs_prev + GS_OFF_HIST);
    for (k = 0; k < HIST_MAX; k++)
        g_hist[k] = prev_hist[k];

    /* Invalidate cached resource IDs so loaders reload cleanly */
    g_bg_shown   = 0xFF;
    g_bg_stored  = 0xFF;
    g_cg_v       = 0xFF;
    g_cg_h       = 0xFF;
    g_script_num = 0xFFFF;

    /* Load scenario without resetting position, then restore saved PC and BGM */
    script_load(*(const WORD *)(g_gs_prev + GS_OFF_SCRIPT_NUM), 0);
    g_script_pos = *(const WORD *)(g_gs_prev + GS_OFF_SCRIPT_POS);
    cd_play(g_gs_prev[GS_OFF_CD_CUR], 1);

    /* Restore background or vertical/horizontal CG */
    if (g_gs_prev[GS_OFF_BG_SHOWN] != 0xFF) {
        bg_load(g_gs_prev[GS_OFF_BG_STORED]);
    } else {
        g_bg_shown  = 0xFF;
        g_bg_stored = 0xFF;
        if (g_gs_prev[GS_OFF_CG_V] != 0xFF)
            cg_load_v(g_gs_prev[GS_OFF_CG_V]);
        else if (g_gs_prev[GS_OFF_CG_H] != 0xFF)
            cg_load_h(g_gs_prev[GS_OFF_CG_H]);
    }

    /* Reload characters in saved Z-order (0..5) */
    prev_chr_order = (const WORD *)(g_gs_prev + GS_OFF_CHR_ORDER);
    prev_chr_id    = (const WORD *)(g_gs_prev + GS_OFF_CHR_ID);
    for (z = 0; z < 6; z++) {
        for (slot = 0; slot < 6; slot++) {
            if (prev_chr_order[slot] == (WORD)z &&
                prev_chr_id[slot] != 0xFFFF)
                chr_load((BYTE)slot, prev_chr_id[slot]);
        }
    }

    /* Restore sound effect */
    if (g_gs_prev[GS_OFF_SE_CUR] != 0xFF) {
        se_load(g_gs_prev[GS_OFF_SE_CUR]);
        if (g_gs_prev[GS_OFF_SE_STATE] == 1)
            se_play(*(const WORD *)(g_gs_prev + GS_OFF_SE_LOOPS),
                    *(const WORD *)(g_gs_prev + GS_OFF_SE_PARAM));
    } else {
        se_unload();
    }

    pal_save();
    if (g_gs_prev[GS_OFF_COLOR_FILTER])
        pal_apply_filter(g_gs_prev[GS_OFF_COLOR_FILTER], 0);
    weather_set(g_gs_prev[GS_OFF_WEATHER]);
    g_vars[0xC9] = 0;  /* clear queued next-weather var (0x434E29) */
    trans_in(0);
    gs_save_bookmark();
    input_clear();
    wait_ticks(30);
}

/* ============================================================================
 * Bookmark slot UI (0x414980-0x414C30)
 * ============================================================================ */

/* 0x414980: draw one bookmark slot box (4 px border + drop shadow, slot label,
 * hero name glyphs, and fullwidth timestamp or empty-slot message). */
void save_slot_draw(short slot, const SaveInfo *info, WORD color, WORD shadow)
{
    char buf[80];
    WORD y_base, y_text;
    WORD top, bot, vtop, vbot, btop, bbot;
    WORD x;
    int  i;

    y_base = (WORD)(slot * 86);

    /* Top border */
    top = (WORD)(y_base + 40);
    bot = (WORD)(top + 3);
    if (shadow != 0xFFFF)
        buf_fill_rect(g_front_buffer, 66, (WORD)(top + 2), 577, (WORD)(bot + 2), shadow);
    buf_fill_rect(g_front_buffer, 64, top, 575, bot, color);

    /* Left and right borders */
    vtop = (WORD)(y_base + 44);
    vbot = (WORD)(vtop + 77);
    if (shadow != 0xFFFF)
        buf_fill_rect(g_front_buffer, 66, (WORD)(vtop + 2), 69, (WORD)(vbot + 2), shadow);
    buf_fill_rect(g_front_buffer, 64, vtop, 67, vbot, color);
    if (shadow != 0xFFFF)
        buf_fill_rect(g_front_buffer, 574, (WORD)(vtop + 2), 577, (WORD)(vbot + 2), shadow);
    buf_fill_rect(g_front_buffer, 572, vtop, 575, vbot, color);

    /* Bottom border */
    btop = (WORD)(y_base + 118);
    bbot = (WORD)(btop + 3);
    if (shadow != 0xFFFF)
        buf_fill_rect(g_front_buffer, 66, (WORD)(btop + 2), 577, (WORD)(bbot + 2), shadow);
    buf_fill_rect(g_front_buffer, 64, btop, 575, bbot, color);

    /* Slot label ("しおり１".."しおり５") */
    y_text = (WORD)(y_base + 56);
    msg_run(96, y_text, g_slot_labels[slot], color, shadow, 0, 0);

    if (!info->valid) {
        msg_run(272, (WORD)((slot + 1) * 86), g_str_slot_empty,
                color, shadow, 0, 0);
        return;
    }

    /* 6 hero name glyphs (24 px pitch) */
    x = 272;
    for (i = 0; i < 6; i++) {
        if (info->name[i] != 0xFFFF)
            text_draw_glyph(x, y_text, (short)info->name[i], color, shadow);
        x = (WORD)(x + 24);
    }

    /* Fullwidth MM月DD日HH時MM分 formatted as a Leaf message (0xB6 0x00 .. 0xFF) */
    str_format(buf, "%c%c%!2d%c%c%!2d%c%c%!2d%c%c%!2d%c%c%c",
               0xB6, 0x00,
               info->month,  g_sjis_month[0], g_sjis_month[1],
               info->day,    g_sjis_day[0],   g_sjis_day[1],
               info->hour,   g_sjis_hour[0],  g_sjis_hour[1],
               info->minute, g_sjis_min[0],   g_sjis_min[1],
               g_msg_term);
    msg_run(272, (WORD)((slot + 1) * 86), buf, color, shadow, 0, 0);
}

/* The original steps from the slot drawn last (prev_sel). If the pointer moved
 * in the same poll as UP/DOWN that is not the slot under it, and the result can
 * be -2, -1 or 5: an out-of-bounds read. The port steps from the pointer. */
#ifdef PORT_EXTRAS
#define SLOT_STEP_FROM hover
#else
#define SLOT_STEP_FROM prev_sel
#endif

#ifdef PORT_EXTRAS
/* Copying and deleting bookmarks: an addition of the port, opened with the backlog
 * button on a used slot. The texts are the game's messages: 0xB6 0 (no delay), glyph
 * number + 1 for each character, 0xB0 (new line), 0xAF (end). */
extern const BYTE  g_confirm_enabled[2];                   /* 0x42783C {1, 1} */
int     confirm_dialog(const BYTE *question);              /* 0x410240 */
WORD    menu_run(const BYTE **items, WORD count, const BYTE *enabled,
                 WORD init_cur, WORD allow_cancel, WORD in_choice, WORD auto_move); /* 0x4157D0 */
void    name_load_default(WORD *dst, int idx);             /* 0x41FC10 */
WORD    save_slot_menu(short mode);

static const BYTE s_txt_copy[]   = { 0xB6,0, 0,0x9A, 0,0xD4, 0,0xED, 0xB0,0xAF };      /* コピー */
static const BYTE s_txt_delete[] = { 0xB6,0, 0x03,0xB2, 0x04,0x89, 0xB0,0xAF };               /* 削除 */
static const BYTE s_txt_back[]   = { 0xB6,0, 0x08,0x22, 0,0x68, 0xB0,0xAF };               /* 戻る */
/* コピー先のしおりを選択して下さい */
static const BYTE s_txt_copy_to[] = {
    0xB6,0, 0,0x9A, 0,0xD4, 0,0xED, 0x05,0x4E, 0,0x58, 0,0x4B, 0,0x44, 0,0x67, 0,0x6C,
    0x05,0x66, 0x05,0xD8, 0,0x4B, 0,0x52, 0x01,0x83, 0,0x4A, 0,0x41, 0xB0,0xAF
};
/* after the slot's name: に上書きします / を削除します */
static const BYTE s_txt_overwrite[]  = { 0,0x55, 0x04,0xBB, 0x04,0x82, 0,0x46, 0,0x4B, 0,0x5E, 0,0x4C, 0xB0,0xAF };
static const BYTE s_txt_delete_it[]  = { 0,0x6C, 0x03,0xB2, 0x04,0x89, 0,0x4B, 0,0x5E, 0,0x4C, 0xB0,0xAF };

static int s_slot_copying = 0;          /* the slot menu asks where to copy to */

/* "しおり n" + tail, then はい / いいえ as when saving */
static int slot_confirm(short slot, const BYTE *tail, int tail_len)
{
    BYTE        q[64];
    const BYTE *label = (const BYTE *)g_slot_labels[slot];
    int         n = 2;

    memcpy(q, label, 2);
    while (label[n] != 0xB0 && label[n] != 0xAF && n < 32) {
        q[n]     = label[n];
        q[n + 1] = label[n + 1];
        n += 2;
    }
    memcpy(q + n, tail, tail_len);
    show_back();
    return confirm_dialog(q);
}

/* The file goes over as it is: nothing in it depends on the slot, and the names and
 * the time belong to the bookmark. */
static void slot_copy(short from, short to)
{
    char    filename[64];
    DWORD   size;
    HGLOBAL h;

    str_format(filename, "LVNS3_%02d.SAV", from);
    h = file_load(filename, &size);
    if (size == SAVE_SIZE) {
        str_format(filename, "LVNS3_%02d.SAV", to);
        file_save(filename, mem_lock(h), SAVE_SIZE);
    }
    handle_free(&h);
}

/* Write what しおりの初期化 (0x406A40) writes to a slot: the original has no empty file,
 * it marks one as not a bookmark. During the story the names must stay the ones in use,
 * because opcode 94 takes them back from the current slot, empty or not. */
static void slot_delete(short slot)
{
    HGLOBAL h    = mem_alloc(SAVE_SIZE, "slot delete");
    BYTE   *keep = (BYTE *)mem_lock(h);
    int     k;

    memcpy(keep, g_gs_save, SAVE_SIZE);
    memset(g_gs_save, 0, SAVE_SIZE);
    g_gs_save[GS_OFF_SYS_MARK]     = 1;
    g_gs_save[GS_OFF_NOT_BOOKMARK] = 1;
    for (k = 0; k < 5; k++) {
        WORD *names = (WORD *)(g_gs_save + GS_OFF_HERO_NAMES + k * 12);
        if (g_game_mode == 4)
            memcpy(names, g_hero_names[k], 12);
        else
            name_load_default(names, k);
    }
    save_write_slot(slot);
    memcpy(g_gs_save, keep, SAVE_SIZE);
    handle_free(&h);
}

/* コピー / 削除 / 戻る for a used slot */
static void slot_manage(short slot)
{
    static const BYTE *items[3] = { s_txt_copy, s_txt_delete, s_txt_back };
    static const BYTE  enabled[3] = { 1, 1, 1 };
    BYTE     keep = g_save_slot;
    SaveInfo info;
    WORD     sel, to;

    show_back();
    g_msg_x = 224;
    g_msg_y = 144;
    msg_run(224, 144, g_slot_labels[slot], PAL_TEXT_WHITE, PAL_TEXT_BLACK, 0, 0);
    blit_back_to_front(&g_dirty_rect);
    g_msg_x = 272;
    g_msg_y = (WORD)(g_msg_y + 8);
    sel = menu_run(items, 3, enabled, 0, 1, 0, 1);

    if (sel == 0) {
        g_save_slot = (BYTE)((slot + 1) % SAVE_SLOT_COUNT);
        for (;;) {
            show_back();
            s_slot_copying = 1;
            to = save_slot_menu(0);
            s_slot_copying = 0;
            if (to == 0xFFFF)
                break;
            if (to == (WORD)slot)
                continue;
            save_read_info((short)to, &info);
            if (!info.valid || slot_confirm((short)to, s_txt_overwrite, sizeof s_txt_overwrite)) {
                slot_copy(slot, (short)to);
                break;
            }
        }
        g_save_slot = keep;             /* the story stays with the slot it had */
    } else if (sel == 1) {
        if (slot_confirm(slot, s_txt_delete_it, sizeof s_txt_delete_it))
            slot_delete(slot);
    }
    show_back();
}
#endif

/* 0x414C30: interactive 5-slot bookmark selection menu.
 * mode selects the header prompt string (g_slot_menu_titles[mode]).
 * Returns selected slot 0..4 (updating g_save_slot) or 0xFFFF on cancel. */
WORD save_slot_menu(short mode)
{
    SaveInfo info[SAVE_SLOT_COUNT];
    RECT     rects[SAVE_SLOT_COUNT];
    WORD     sel, prev_sel, hover;
    WORD     cur_x, cur_y, target_x, target_y;
    short    i;
#ifdef PORT_EXTRAS
    short    managed = -1;              /* the slot whose copy / delete menu was open */
#endif

    ShowCursor(TRUE);
    sel = 0;
#ifdef PORT_EXTRAS
redraw:
    msg_run(64, 8, s_slot_copying ? (const char *)s_txt_copy_to : g_slot_menu_titles[mode],
            PAL_TEXT_WHITE, PAL_TEXT_BLACK, 0, 0);
#else
    msg_run(64, 8, g_slot_menu_titles[mode],
            PAL_TEXT_WHITE, PAL_TEXT_BLACK, 0, 0);
#endif
    if (g_save_slot < SAVE_SLOT_COUNT)
        sel = g_save_slot;
#ifdef PORT_EXTRAS
    if (managed >= 0)
        sel = (WORD)managed;
#endif

    for (i = 0; i < SAVE_SLOT_COUNT; i++) {
        save_read_info(i, &info[i]);
        save_slot_draw(i, &info[i],
                       (WORD)((i == (short)sel) ? PAL_TEXT_WHITE : PAL_TEXT_GREY),
                       PAL_TEXT_BLACK);
        rect_set(&rects[i], 64, i * 86 + 40, 576, i * 86 + 126);
    }
    blit_back_to_front(NULL);

#ifdef PORT_EXTRAS
    /* Always end on the default slot (see menu_run) */
    if (g_auto_cursor) {
        i = (sel == 0xFFFF) ? 0 : (short)sel;
        port_cursor_glide((int)((rects[i].right - 16) * g_client_w) / g_fb_width,
                          (int)((rects[i].top + 32) * g_client_h) / g_fb_height);
    }
#else
    /* Smoothly glide cursor to the default slot when auto-cursor is enabled */
    if (g_auto_cursor && GetFocus() == g_hwnd) {
        cur_x = g_mouse_x;
        cur_y = g_mouse_y;
        if (sel == 0xFFFF) {
            target_x = 32;
            target_y = 32;
        } else {
            target_x = (WORD)(rects[sel].right - 16);
            target_y = (WORD)(rects[sel].top + 32);
        }
        for (i = 0; i < 16; i++) {
            int tx = (int)(target_x * g_client_w) / g_fb_width;
            int ty = (int)(target_y * g_client_h) / g_fb_height;
            if (cur_x != g_mouse_x || cur_y != g_mouse_y)
                break;
            if (abs((int)g_mouse_x - tx) <= 1 &&
                abs((int)g_mouse_y - ty) <= 1)
                break;
            cur_x = (WORD)((tx + (int)g_mouse_x) / 2);
            cur_y = (WORD)((ty + (int)g_mouse_y) / 2);
            cursor_set_pos(cur_x, cur_y);
            wait_ticks(1);
        }
        if (i >= 16)
            cursor_set_pos((int)(target_x * g_client_w) / g_fb_width,
                           (int)(target_y * g_client_h) / g_fb_height);
    }
#endif

    if (g_disp_state == DISP_BLACK)
        pal_fade_black_to_dim(1);

    prev_sel = sel;
    for (;;) {
        if (prev_sel != sel) {
            if (prev_sel != 0xFFFF)
                save_slot_draw((short)prev_sel, &info[prev_sel],
                               PAL_TEXT_GREY, 0xFFFF);
            if (sel != 0xFFFF)
                save_slot_draw((short)sel, &info[sel],
                               PAL_TEXT_WHITE, 0xFFFF);
            blit_back_to_front(NULL);
        }
        prev_sel = sel;

        hover = 0xFFFF;
        for (i = 0; i < SAVE_SLOT_COUNT; i++) {
            int x0 = (int)(g_client_w * rects[i].left)   / g_fb_width;
            int x1 = (int)(g_client_w * rects[i].right)  / g_fb_width;
            int y0 = (int)(g_client_h * rects[i].top)    / g_fb_height;
            int y1 = (int)(g_client_h * rects[i].bottom) / g_fb_height;
            if (x0 <= (int)g_mouse_x && x1 >= (int)g_mouse_x &&
                y0 <= (int)g_mouse_y && y1 >= (int)g_mouse_y) {
                hover = (WORD)i;
                break;
            }
        }

        if (g_input_flags & INP_CANCEL) {
            hover = 0xFFFF;
            input_clear();
            break;
        }
#ifdef PORT_EXTRAS
        if (g_input_flags & INP_BACKLOG) {
            input_clear();
            if (!s_slot_copying && hover != 0xFFFF && info[hover].valid) {
                managed = (short)hover;
                slot_manage(managed);
                goto redraw;
            }
        }
#endif
        if (g_input_flags & INP_OK) {
            input_clear();
            sel = hover;
            if (sel != 0xFFFF)
                break;
#ifdef PORT_EXTRAS
            if (g_port_ok_from_pad) {   /* nothing highlighted: move there first */
                i = (g_save_slot < 5) ? g_save_slot : 0;
                cursor_set_pos((int)(g_client_w * (rects[i].right - 16)) / g_fb_width,
                               (int)(g_client_h * (rects[i].top + 32)) / g_fb_height);
            }
#endif
        } else if (g_input_flags & INP_UP) {
            sel = ((short)hover <= 0) ? 4 : (WORD)(SLOT_STEP_FROM - 1);
            cursor_set_pos((int)(g_client_w * (rects[sel].right - 16)) / g_fb_width,
                           (int)(g_client_h * (rects[sel].top + 32)) / g_fb_height);
            pump_messages();
            continue;
        } else {
            sel = hover;
            if (g_input_flags & INP_DOWN) {
                sel = ((short)hover < 4) ? (WORD)(SLOT_STEP_FROM + 1) : 0;
                cursor_set_pos((int)(g_client_w * (rects[sel].right - 16)) / g_fb_width,
                               (int)(g_client_h * (rects[sel].top + 32)) / g_fb_height);
            }
        }
        pump_messages();
    }

    if (hover != 0xFFFF)
        g_save_slot = (BYTE)hover;
    ShowCursor(FALSE);
    return hover;
}
