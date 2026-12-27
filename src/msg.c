/* Message interpreter, redraw/backlog renderer, wait icon, and wavy overlay messages.
 *
 * Address ranges:
 *   0x401ED0-0x402B50  wave_blit_line_h, msg_show_wave_v, msg_show, buf_clear_hi_bit
 *   0x4121A0-0x414270  msg_run, msg_redraw, backlog_draw_msg, wait_icon_draw
 *   0x416690           text_clear
 *   0x41CEE0-0x41D490  msg_overlay_init, msg_overlay_step, msg_overlay_wait_icon
 *
 * Hand-cleaned from src/auto/. Behaviour notes: docs/messages.md.
 * In message streams, bytes < 0x20 lead a 2-byte big-endian glyph index (0x1FFF
 * maps to glyph 0 = dirty-rect blank); bytes >= 0x20 are control codes ending
 * at 0xAF. Wavy overlay messages (msg_show / msg_show_wave_v) draw glyphs with
 * bit 7 set (pixel value 0x80) and remap DIB_PAL_COLORS indices 128..227 and
 * 236..255 to PAL_TEXT_WHITE (0xE5) so text stays solid white over the moving
 * 7-bit background.
 */
#include <stdlib.h>
#include "lvns3.h"

/* Module-specific globals */
extern short        g_wave_v_phase;           /* 0x4250F0 vertical wave sine phase (0..359) */
extern short        g_wave_v_amp;             /* 0x4250F4 vertical wave amplitude (0..128) */
extern short        g_wave_h_phase;           /* 0x4250F8 horizontal wave sine phase (0..359) */
extern short        g_wave_h_amp;             /* 0x4250FC horizontal wave amplitude (0..128) */
extern const BYTE   g_kinsoku[37 * 2];        /* 0x4279F8..0x427A42 hanging punctuation table */
extern const BYTE   g_ov_kinsoku[37 * 2];     /* 0x42A350..0x42A39A overlay kinsoku table */

extern WORD         g_ov_shadow;              /* 0x430732 overlay text shadow colour */
extern WORD         g_ov_wait_glyph;          /* 0x430734 overlay wait icon glyph (250 / 253) */
extern WORD         g_ov_blink_cnt;           /* 0x430736 overlay wait icon blink countdown */
extern WORD         g_ov_col;                 /* 0x430738 overlay text colour */
extern WORD         g_ov_wrapped;             /* 0x43073A overlay auto-wrap flag */
extern WORD         g_ov_icon_on;             /* 0x43073C overlay wait icon currently drawn */
extern WORD         g_ov_margin_x;            /* 0x43073E overlay left margin x */
extern WORD         g_ov_x;                   /* 0x430740 overlay cursor x */
extern WORD         g_ov_y;                   /* 0x430742 overlay cursor y */
extern WORD         g_ov_start_y;             /* 0x430744 overlay saved y */
extern WORD         g_ov_offset;              /* 0x430746 overlay byte offset in g_msg_data */
extern BYTE         g_ov_speed;               /* 0x430748 overlay frame delay per glyph */
extern WORD         g_ov_waiting;             /* 0x43074A overlay waiting on B2/B3 icon */
extern BYTE         g_ov_delay;               /* 0x43074C overlay frame delay countdown */

extern BYTE         g_text_speed;             /* 0x434878 x 10 ms per character (default 1) */
extern DWORD        g_cd_state;               /* 0x434880 0 stopped, 1 playing, 2 finish */

extern void       (*g_ov_step_cb)(void);      /* 0x43B634 frame step callback -> msg_overlay_step */
extern DWORD        g_chr_pal_locked[2];      /* 0x43B638 locked character palette bank IDs */
extern BYTE         g_msg_overlay_active;     /* 0x43B645 non-zero while overlay msg runs */
extern BITMAPINFO  *g_front_bmi;              /* 0x43C62C locked front BITMAPINFO pointer */
extern WORD        *g_front_pal_idx;          /* 0x43C63C front DIB_PAL_COLORS table (+40) */

/* Cross-module prototypes */
void    cd_play(BYTE n, int loop);                                      /* 0x401230 */
void    cd_stop(void);                                                  /* 0x401490 */
void    cd_mark_finish(void);                                           /* 0x401510 */
void    cd_fade_out(void);                                              /* 0x401520 */
void    cd_wait_end(void);                                              /* 0x401610 */

void    se_play(WORD loops, WORD param);                                /* 0x4016B0 */
void    se_stop(void);                                                  /* 0x401930 */
void    se_load(BYTE id);                                               /* 0x401A20 */
void    se_unload(void);                                                /* 0x401A90 */
void    se_nop_a4(BYTE arg);                                            /* 0x401AD0 */
void    se_nop_a5(BYTE arg);                                            /* 0x401AE0 */
void    se_wait_end(void);                                              /* 0x401AF0 */
void    se_fade_in(WORD loops, WORD param);                             /* 0x401D00 */
void    se_fade_out(void);                                              /* 0x401D20 */

void    pal_copy_all(PALETTEENTRY *dst, PALETTEENTRY *src);             /* 0x4039E0 */
void    buf_clear_show(HGLOBAL buf);                                    /* 0x403C40 */
void    buf_copy(HGLOBAL dst, HGLOBAL src);                             /* 0x403D00 */
void    buf_grab_rect(HGLOBAL dst, HGLOBAL src, short x, short y, WORD w, WORD h); /* 0x403E30 */
void    buf_put_rect(HGLOBAL dst, HGLOBAL src, short x, short y, WORD w, WORD h);  /* 0x403ED0 */
void    blit_back_to_front(RECT *r);                                    /* 0x404190 */

void    time_set(BYTE t);                                               /* 0x4042F0 */
void    date_set(BYTE d);                                               /* 0x404650 */
void    bg_load(BYTE id);                                               /* 0x405930 */
void    bg_erase(BYTE mode);                                            /* 0x405C40 */
void    bg_free(void);                                                  /* 0x405DB0 */
void    screen_fill(BYTE col);                                          /* 0x405DD0 */
void    pal_apply_filter(BYTE filter, int immediate);                   /* 0x406160 */

void    screen_quake(BYTE param);                                       /* 0x408280 */
void    blood_slash(int mode);                                          /* 0x4086A0 */
void    claw_effect(void);                                              /* 0x408920 */
void    zoom_punch(BYTE mode);                                          /* 0x408A20 */
void    trans_out(WORD fx);                                             /* 0x408EE0 */
void    blood_drip(int mode);                                           /* 0x40B230 */

void    pal_set_entry(PALETTEENTRY *pe, BYTE r, BYTE g, BYTE b);        /* 0x40E770 */
void    pal_fade_black_to_dim(int units);                               /* 0x40EB40 */
void    pal_fade_dim_to_black(int units);                               /* 0x40EC20 */
void    pal_dim(void);                                                  /* 0x40ED00 */
void    pal_undim(void);                                                /* 0x40EFA0 */
void    pal_scale(short scale, short white);                            /* 0x40F230 */
void    pal_scale_all(short scale, short white);                        /* 0x40F360 */
void    pal_fade_from_black(short units);                               /* 0x40F550 */
void    pal_fade_to_black(short units);                                 /* 0x40F6C0 */
void    pal_fade_from_white(short units);                               /* 0x40F830 */
void    pal_fade_to_white(short units);                                 /* 0x40F9B0 */
void    pal_restore(void);                                              /* 0x40FB30 */
void    pal_set_black(void);                                            /* 0x40FB80 */
void    pal_save(void);                                                 /* 0x40FBE0 */
void    pal_load_saved(void);                                           /* 0x40FC00 */

void    gs_save_bookmark(void);                                         /* 0x40FCB0 */
void    cg_load_h(WORD id);                                             /* 0x40FF70 */
void    cg_load_v(WORD id);                                             /* 0x410090 */
void    text_draw_glyph(WORD x, WORD y, short g, WORD colour, WORD shadow); /* 0x414540 */
void    rclick_menu(void);                                              /* 0x415110 */
void    weather_set(BYTE kind);                                         /* 0x415F70 */

void    show_back(void);                                                /* 0x418BB0 */
void    show_back_col(BYTE slot);                                       /* 0x418C10 */
void    chr_wipe_all(void);                                             /* 0x418D40 */
void    chr_wipe_col(BYTE slot);                                        /* 0x418F50 */
void    chr_fade_a(int delay);                                          /* 0x4193A0 */
void    chr_fade_b(BYTE slot, int delay);                               /* 0x419820 */
void    chr_blinds_all(void);                                           /* 0x419D10 */
void    chr_blinds_col(BYTE slot);                                      /* 0x419F30 */
void    trans_in(WORD fx);                                              /* 0x41A180 */
void    trans_in_push(BYTE dir, BYTE units);                            /* 0x41C180 */
short   sin_deg(short deg);                                             /* 0x41C9E0 */
void    chr_load(WORD slot, WORD id);                                   /* 0x421560 */
void    chr_pal_lock(int lock);                                         /* 0x4218C0 */
#ifdef PORT_EXTRAS
void    backlog_run(void);                                              /* 0x40E170 */
int     port_auto_is_active(void);
void    port_auto_set_active(int on);
int     port_auto_speed_ms(void);
int     debug_menu_is_open(void);
#endif

/* Internal forward declarations */
void msg_redraw(const BYTE *end);
int  wait_icon_draw(WORD x, WORD y, WORD glyph, WORD col, WORD shadow, int allow_rclick);
#ifdef PORT_EXTRAS
/* Story text has no use for the arrows: down goes on like A */
static void text_down_is_ok(void)
{
#ifndef LVNS3_CROSSCHECK        /* tools/cross presses down in the original too */
    if (g_game_mode == 4 && (g_input_flags & INP_DOWN))
        g_input_flags = (WORD)((g_input_flags & ~INP_DOWN) | INP_OK);
#endif
}
#endif
void buf_clear_hi_bit(HGLOBAL buf);
void msg_overlay_init(WORD x, WORD y, const BYTE *src, WORD col, WORD shadow);
void msg_overlay_step(void);
void msg_overlay_wait_icon(void);

/* Shared helper: check if glyph is in a 37-entry big-endian kinsoku table */
static int is_kinsoku(const BYTE *table, WORD glyph)
{
    int i;
    for (i = 0; i < 37; i++) {
        if ((WORD)((table[i * 2] << 8) | table[i * 2 + 1]) == glyph)
            return 1;
    }
    return 0;
}

/* Overlay variant (0x41D2B7): the original compares only the low byte of each
 * entry with the whole glyph, so the entries 0x100 and 0x101 never match. */
static int is_ov_kinsoku(WORD glyph)
{
    int i;
    for (i = 0; i < 37; i++) {
        if (g_ov_kinsoku[i * 2 + 1] == glyph)
            return 1;
    }
    return 0;
}

/* Shared helper: map hero-name control code (0xD1..0xF2) to g_hero_names glyph.
 * Returns 1 if code is a hero-name slot (with *out_glyph set, possibly 0xFFFF). */
static int lookup_hero_name(BYTE code, WORD *out_glyph)
{
    if (code >= 0xD1 && code <= 0xD6) {
        *out_glyph = g_hero_names[0][code - 0xD1];
        return 1;
    }
    if (code >= 0xD8 && code <= 0xDD) {
        *out_glyph = g_hero_names[1][code - 0xD8];
        return 1;
    }
    if (code >= 0xDF && code <= 0xE4) {
        *out_glyph = g_hero_names[2][code - 0xDF];
        return 1;
    }
    if (code >= 0xE6 && code <= 0xEB) {
        *out_glyph = g_hero_names[3][code - 0xE6];
        return 1;
    }
    if (code >= 0xED && code <= 0xF2) {
        *out_glyph = g_hero_names[4][code - 0xED];
        return 1;
    }
    return 0;
}

/* =========================================================================
 * Wavy distorted overlay messages (0x401ED0-0x402B50)
 * ========================================================================= */

/* 0x401ED0: copy a 640-px scanline with signed horizontal shift, preserving
 * bit 7 (0x80) of each destination pixel for the overlay text mask. */
void wave_blit_line_h(BYTE *dst, const BYTE *src, int shift)
{
    int i, n;

    if (shift < 0) {
        n = -shift;
        for (i = 0; i < n; i++)
            dst[i] &= 0x80;
        for (i = 0; i < LVNS3_WIDTH - n; i++)
            dst[n + i] = (BYTE)((dst[n + i] & 0x80) | src[i]);
    } else if (shift == 0) {
        for (i = 0; i < LVNS3_WIDTH; i++)
            dst[i] = (BYTE)((dst[i] & 0x80) | src[i]);
    } else {
        n = LVNS3_WIDTH - shift;
        for (i = 0; i < n; i++)
            dst[i] = (BYTE)((dst[i] & 0x80) | src[shift + i]);
        for (i = 0; i < shift; i++)
            dst[n + i] &= 0x80;
    }
}

/* 0x401FF0: bytecode 21 02 / CC + 69/6A -- display message msg_id over a
 * vertically sine-wave distorted background (g_wave_v_phase, g_wave_v_amp).
 * in_mode/out_mode: 0 immediate, 1 palette fade, 2 wave amplitude ramp. */
void msg_show_wave_v(short msg_id, WORD in_mode, WORD out_mode)
{
    PALETTEENTRY saved_pal[PAL_COUNT];
    BYTE *front_pix, *back_pix;
    const BYTE *msg_base;
    int slow_wave;
    WORD phase, did_pal_blit;
    short scale, target;
    DWORD t0;
    int i, y, x;

    /* Remap DIB_PAL_COLORS indices with bit 7 set (except text 0xE4..0xEB) to white */
    g_front_bmi     = (BITMAPINFO *)mem_lock(g_front_buffer);
    g_front_pal_idx = (WORD *)((BYTE *)g_front_bmi + sizeof(BITMAPINFOHEADER));
    for (i = 128; i < 228; i++)
        g_front_pal_idx[i] = PAL_TEXT_WHITE;
    for (i = 236; i < 256; i++)
        g_front_pal_idx[i] = PAL_TEXT_WHITE;
    mem_unlock(g_front_buffer);

    pal_copy_all(saved_pal, g_pal_cur);
    pal_set_entry(&g_pal_cur[PAL_CHR_BANK0], 0, 0, 0); /* 0x434A80: out-of-bounds fill = black */
    if (in_mode == 1)
        pal_set_black();
    else
        pal_scale((short)(g_pal_steps * 10 / 15), 0);

    slow_wave = (g_force_fade == 0);
    if (g_bpp > 8)
        slow_wave = 0;

    front_pix = (BYTE *)mem_lock(g_front_buffer) + LVNS3_DIB_PIXELS;
    back_pix  = (BYTE *)mem_lock(g_back_buffer)  + LVNS3_DIB_PIXELS;
    msg_base  = (const BYTE *)mem_wire(g_msg_data);
    msg_overlay_init(16, 10, msg_base + ((const WORD *)msg_base)[msg_id + 1],
                     PAL_TEXT_WHITE, PAL_TEXT_BLACK);

    phase = (WORD)(in_mode == 0 ? 1 : 0);
    scale = (in_mode == 1) ? 0 : (short)(g_pal_steps * 10 / 15);
    if (in_mode == 2) {
        g_wave_v_amp   = 0;
        g_wave_v_phase = 0;
    } else {
        g_wave_v_amp = 128;
    }

    for (;;) {
        t0 = tick();
        did_pal_blit = 0;

        for (y = 0; y < LVNS3_HEIGHT; y++) {
            int dy    = (g_wave_v_amp * (int)sin_deg((short)(y * 2 + g_wave_v_phase))) / 262144;
            int src_y = y + dy;
            DWORD *dst = (DWORD *)(front_pix + y * LVNS3_WIDTH);

            if (src_y >= 0 && src_y < LVNS3_HEIGHT) {
                const DWORD *src = (const DWORD *)(back_pix + src_y * LVNS3_WIDTH);
                for (x = 0; x < LVNS3_WIDTH / 4; x++)
                    dst[x] = (dst[x] & 0x80808080u) | src[x];
            } else {
                for (x = 0; x < LVNS3_WIDTH / 4; x++)
                    dst[x] = (dst[x] & 0x80808080u) | 0x7C7C7C7Cu; /* index 124 = black */
            }
        }

        g_wave_v_phase = (short)(g_wave_v_phase + 3);
        if (g_wave_v_phase >= 360)
            g_wave_v_phase = (short)(g_wave_v_phase - 360);

        if (phase == 0) {
            if (in_mode == 1) {
                target = (short)(g_pal_steps * 10 / 15);
                if (scale < target) {
                    scale = (short)(scale + (g_bpp <= 8 ? 3 : 6));
                    if (scale >= (short)g_pal_steps)
                        scale = target;
                    pal_scale(scale, 0);
                    if (g_bpp > 8)
                        did_pal_blit = 1;
                } else {
                    phase = 1;
                }
            } else if (in_mode != 2) {
                phase = 1;
            } else if (g_wave_v_amp >= 128) {
                g_wave_v_amp = 128;
                phase = 1;
            } else {
                g_wave_v_amp = (short)(g_wave_v_amp + (slow_wave ? 1 : 4));
            }
        } else {
            if (!g_msg_overlay_active && phase == 1) {
                buf_clear_hi_bit(g_front_buffer);
                phase = 2;
            } else if (phase == 2) {
                if (out_mode == 1) {
                    if (scale == 0)
                        break;
                    scale = (short)(scale - (g_bpp <= 8 ? 3 : 6));
                    if (scale < 0)
                        scale = 0;
                    pal_scale_all(scale, 0);
                    if (g_bpp > 8)
                        did_pal_blit = 1;
                } else {
                    if (out_mode != 2)
                        break;
                    if (g_wave_v_amp <= 0) {
                        g_wave_v_amp = 0;
                        break;
                    }
                    g_wave_v_amp = (short)(g_wave_v_amp - (slow_wave ? 2 : 8));
                }
            }
        }

        if (g_msg_overlay_active) {
            msg_overlay_step();
        } else if (g_skip == 1 || (g_auto_skip == 1 && g_can_skip == 1)) {
            break;
        }

        if (!did_pal_blit)
            blit_back_to_front(NULL);
        wait_since(t0, 1);
    }

    mem_unwire(g_msg_data);
    mem_unlock(g_front_buffer);
    mem_unlock(g_back_buffer);

    /* Restore default identity DIB_PAL_COLORS mapping */
    g_front_bmi     = (BITMAPINFO *)mem_lock(g_front_buffer);
    g_front_pal_idx = (WORD *)((BYTE *)g_front_bmi + sizeof(BITMAPINFOHEADER));
    for (i = 128; i < 228; i++)
        g_front_pal_idx[i] = (WORD)i;
    for (i = 236; i < 256; i++)
        g_front_pal_idx[i] = 0;
    mem_unlock(g_front_buffer);

    if (out_mode == 0) {
        pal_copy_all(g_pal_cur, saved_pal);
        buf_clear_hi_bit(g_front_buffer);
        g_disp_state = DISP_DIM;
        blit_back_to_front(NULL);
    } else if (out_mode == 1) {
        pal_copy_all(g_pal_cur, saved_pal);
        pal_set_black();
        bg_load(0);
        buf_clear_show(g_front_buffer);
        pal_fade_black_to_dim(1);
    } else if (out_mode == 2) {
        buf_copy(g_front_buffer, g_back_buffer);
        pal_copy_all(g_pal_cur, saved_pal);
        pal_scale((short)(g_pal_steps * 10 / 15), 0);
        g_disp_state = DISP_DIM;
        blit_back_to_front(NULL);
    }
}

/* 0x4025C0: bytecode 21 01 / C8 + 69/6A -- display message msg_id over a
 * horizontally sine-wave distorted background (g_wave_h_phase, g_wave_h_amp).
 * in_mode/out_mode: 0 immediate, 1 palette fade, 2 wave amplitude ramp. */
void msg_show(short msg_id, WORD in_mode, WORD out_mode)
{
    PALETTEENTRY saved_pal[PAL_COUNT];
    BYTE *front_pix, *back_pix;
    const BYTE *msg_base;
    int slow_wave;
    WORD phase, did_pal_blit;
    short scale;
    DWORD t0;
    int i, y;

    /* Remap DIB_PAL_COLORS indices with bit 7 set (except text 0xE4..0xEB) to white */
    g_front_bmi     = (BITMAPINFO *)mem_lock(g_front_buffer);
    g_front_pal_idx = (WORD *)((BYTE *)g_front_bmi + sizeof(BITMAPINFOHEADER));
    for (i = 128; i < 228; i++)
        g_front_pal_idx[i] = PAL_TEXT_WHITE;
    for (i = 236; i < 256; i++)
        g_front_pal_idx[i] = PAL_TEXT_WHITE;
    mem_unlock(g_front_buffer);

    pal_copy_all(saved_pal, g_pal_cur);
    pal_set_entry(&g_pal_cur[PAL_CHR_BANK0], 0, 0, 0);
    if (in_mode == 1)
        pal_set_black();
    else
        pal_scale((short)(g_pal_steps * 10 / 15), 0);

    slow_wave = (g_force_fade == 0);
    if (g_bpp > 8)
        slow_wave = 0;

    front_pix = (BYTE *)mem_lock(g_front_buffer) + LVNS3_DIB_PIXELS;
    back_pix  = (BYTE *)mem_lock(g_back_buffer)  + LVNS3_DIB_PIXELS;
    msg_base  = (const BYTE *)mem_wire(g_msg_data);
    msg_overlay_init(16, 10, msg_base + ((const WORD *)msg_base)[msg_id + 1],
                     PAL_TEXT_WHITE, PAL_TEXT_BLACK);

    phase = (WORD)(in_mode == 0 ? 1 : 0);
    scale = (in_mode == 1) ? 0 : (short)(g_pal_steps * 10 / 15);
    if (in_mode == 2) {
        g_wave_h_amp   = 0;
        g_wave_h_phase = 0;
    } else {
        g_wave_h_amp = 128;
    }

    for (;;) {
        t0 = tick();
        did_pal_blit = 0;

        for (y = 0; y < LVNS3_HEIGHT; y++) {
            short shift = (short)((g_wave_h_amp * (int)sin_deg((short)(g_wave_h_phase + y))) >> 15);
            wave_blit_line_h(front_pix + y * LVNS3_WIDTH, back_pix + y * LVNS3_WIDTH, shift);
        }

        g_wave_h_phase = (short)(g_wave_h_phase + 2);
        if (g_wave_h_phase >= 360)
            g_wave_h_phase = (short)(g_wave_h_phase - 360);

        if (phase == 0) {
            if (in_mode == 1) {
                if (scale < (short)g_pal_steps) {
                    scale = (short)(scale + (g_bpp <= 8 ? 3 : 6));
                    if (scale >= (short)g_pal_steps)
                        scale = (short)g_pal_steps;
                    pal_scale(scale, 0);
                    if (g_bpp > 8)
                        did_pal_blit = 1;
                } else {
                    phase = 1;
                }
            } else if (in_mode != 2) {
                phase = 1;
            } else if (g_wave_h_amp >= 128) {
                g_wave_h_amp = 128;
                phase = 1;
            } else {
                g_wave_h_amp = (short)(g_wave_h_amp + (slow_wave ? 1 : 4));
            }
        } else {
            if (!g_msg_overlay_active && phase == 1) {
                buf_clear_hi_bit(g_front_buffer);
                phase = 2;
            } else if (phase == 2) {
                if (out_mode == 1) {
                    if (scale == 0)
                        break;
                    scale = (short)(scale - (g_bpp <= 8 ? 3 : 6));
                    if (scale < 0)
                        scale = 0;
                    pal_scale_all(scale, 0);
                    if (g_bpp > 8)
                        did_pal_blit = 1;
                } else {
                    if (out_mode != 2)
                        break;
                    if (g_wave_h_amp <= 0) {
                        g_wave_h_amp = 0;
                        break;
                    }
                    g_wave_h_amp = (short)(g_wave_h_amp - (slow_wave ? 2 : 8));
                }
            }
        }

        if (g_msg_overlay_active) {
            msg_overlay_step();
        } else if (g_skip == 1 || (g_auto_skip == 1 && g_can_skip == 1)) {
            break;
        }

        if (!did_pal_blit)
            blit_back_to_front(NULL);
        wait_since(t0, 1);
    }

    mem_unwire(g_msg_data);
    mem_unlock(g_front_buffer);
    mem_unlock(g_back_buffer);

    /* Restore default identity DIB_PAL_COLORS mapping */
    g_front_bmi     = (BITMAPINFO *)mem_lock(g_front_buffer);
    g_front_pal_idx = (WORD *)((BYTE *)g_front_bmi + sizeof(BITMAPINFOHEADER));
    for (i = 128; i < 228; i++)
        g_front_pal_idx[i] = (WORD)i;
    for (i = 236; i < 256; i++)
        g_front_pal_idx[i] = 0;
    mem_unlock(g_front_buffer);

    if (out_mode == 0) {
        pal_copy_all(g_pal_cur, saved_pal);
        buf_clear_hi_bit(g_front_buffer);
        g_disp_state = DISP_DIM;
        blit_back_to_front(NULL);
    } else if (out_mode == 1) {
        pal_copy_all(g_pal_cur, saved_pal);
        pal_set_black();
        bg_load(0);
        buf_clear_show(g_front_buffer);
        pal_fade_black_to_dim(1);
    } else if (out_mode == 2) {
        buf_copy(g_front_buffer, g_back_buffer);
        pal_copy_all(g_pal_cur, saved_pal);
        pal_scale((short)(g_pal_steps * 10 / 15), 0);
        g_disp_state = DISP_DIM;
        blit_back_to_front(NULL);
    }
}

/* 0x402B50: clear bit 7 (&= 0x7F7F7F7F) across all 640x480 pixels of DIB buf
 * to erase the wavy-message text overlay. */
void buf_clear_hi_bit(HGLOBAL buf)
{
    DWORD *pix = (DWORD *)((BYTE *)mem_lock(buf) + LVNS3_DIB_PIXELS);
    int i;

    for (i = 0; i < (LVNS3_WIDTH * LVNS3_HEIGHT) / 4; i++) /* 0x12C00 dwords */
        pix[i] &= 0x7F7F7F7Fu;
    mem_unlock(buf);
}

/* =========================================================================
 * Main message interpreter & redraw / backlog / wait icon (0x4121A0-0x416690)
 * ========================================================================= */

/* 0x4121A0: message bytecode interpreter (text loop from 0x4122C9, control
 * code switch at 0x4136CC). Returns pointer past terminating 0xAF, or NULL if
 * g_script_stop was triggered during a wait icon. */
const BYTE *msg_run(WORD margin_x, WORD start_y, const BYTE *src,
                    WORD col, WORD shadow, int allow_typing, int is_scenario)
{
    PALETTEENTRY saved_pal[PAL_COUNT];
    const BYTE *msg_base = NULL;
    const BYTE *p = src;
    BYTE speed, typing, no_skip;
    WORD wrapped = 0;
    int pump_cnt = 0;

    if (!g_skip)
        input_clear();

    if (is_scenario) {
        msg_base = (const BYTE *)mem_lock_once(g_msg_data);
        g_msg_offset      = (WORD)(p - msg_base);
        g_msg_page_offset = g_msg_offset;
        g_msg_page_x      = margin_x;
        g_msg_page_y      = start_y;
        g_msg_page_col    = col;
        g_msg_page_shadow = shadow;
        gs_save_bookmark();
    }

    speed        = g_text_speed;
    typing       = 1;
    no_skip      = 0;
    g_msg_x      = margin_x;
    g_msg_y      = start_y;
    g_msg_col    = col;
    g_msg_shadow = shadow;

    for (;;) {
        BYTE code;
        WORD glyph = 0;
        int is_glyph = 0;

        if (g_skip != 1) {
#ifdef PORT_EXTRAS
            if (is_scenario) {
                text_down_is_ok();
                if (port_skip_then())
                    typing = 0;
            }
#endif
            if (!no_skip && speed && (g_input_flags & (INP_OK | INP_CANCEL))) {
                typing = 0;
                input_clear();
            }
            if (g_force_fade == 1)
                typing = 0;
        }

        code = *p++;
        if (code == 0xAF)
            break;

        if (code < 0x20) {
            glyph = (WORD)((code << 8) | *p++);
            is_glyph = 1;
        } else {
            switch (code) {
            case 0x25: /* wait for click */
                wait_confirm();
                break;

            case 0x3C: /* load background */
                bg_load(*p++);
                break;
            case 0x3D: /* erase characters */
                bg_erase(*p++);
                break;
            case 0x3E: /* free cached raw background */
                bg_free();
                break;
            case 0x3F: /* fill screen immediately */
                screen_fill(*p++);
                if (!g_skip) input_clear();
                typing = 1;
                break;
            case 0x40: /* out transition */
                trans_out(*p++);
                if (!g_skip) input_clear();
                typing = 1;
                break;
            case 0x41: /* load H CG */
                cg_load_h(*p++);
                if (!g_skip) input_clear();
                typing = 1;
                break;
            case 0x42: /* load V CG */
                cg_load_v(*p++);
                if (!g_skip) input_clear();
                typing = 1;
                break;
            case 0x43: { /* load character sprite */
                WORD slot = p[0];
                WORD id   = (WORD)((p[1] << 8) | p[2]);
                p += 3;
                chr_load(slot, id);
                if (!g_skip) input_clear();
                typing = 1;
                break;
            }
            case 0x44: { /* show / wipe / dissolve / blinds back-to-front */
                BYTE mode = p[0];
                BYTE arg  = p[1];
                p += 2;
                switch (mode) {
                case 0:
                    if (!arg) show_back();
                    else      show_back_col((BYTE)(arg - 1));
                    break;
                case 1:
                    if (!arg) chr_wipe_all();
                    else      chr_wipe_col((BYTE)(arg - 1));
                    break;
                case 2:
                    if (!arg) chr_fade_a(4);
                    else      chr_fade_b((BYTE)(arg - 1), 4);
                    break;
                case 3:
                    if (!arg) chr_blinds_all();
                    else      chr_blinds_col((BYTE)(arg - 1));
                    break;
                }
                if (!g_skip) input_clear();
                typing = 1;
                break;
            }
            case 0x45: /* in transition */
                trans_in(*p++);
                if (!g_skip) input_clear();
                typing = 1;
                break;
            case 0x46: /* apply colour filter immediately */
                blit_back_to_front(&g_dirty_rect);
                pal_apply_filter(*p++, 1);
                if (!g_skip) input_clear();
                typing = 1;
                break;
            case 0x47: /* queue colour filter for next BG/CG (0x434DEE) */
                g_vars[0x8E] = *p++;
                break;
            case 0x48: /* apply colour filter to logical palette */
                pal_apply_filter(*p++, 0);
                if (!g_skip) input_clear();
                typing = 1;
                break;

            case 0x61: /* set script variable */
                g_vars[p[0]] = p[1];
                p += 2;
                break;
            case 0x62: /* add to script variable */
                g_vars[p[0]] = (BYTE)(g_vars[p[0]] + p[1]);
                p += 2;
                break;

            case 0x70: /* restore normal palette */
                pal_restore();
                break;
            case 0x71: /* set black immediately */
                pal_set_black();
                break;
            case 0x72: /* fade to black */
                pal_fade_to_black(*p++);
                if (!g_skip) input_clear();
                typing = 1;
                break;
            case 0x73: /* fade from black */
                pal_fade_from_black(*p++);
                if (!g_skip) input_clear();
                typing = 1;
                break;
            case 0x74: /* save current palette */
                pal_save();
                break;
            case 0x75: /* load saved palette */
                pal_load_saved();
                break;
            case 0x76: { /* set entries 0..227 to white immediately */
                int i;
                for (i = 0; i < 228; i++) {
                    g_pal_cur[i].peRed   = 0xFF;
                    g_pal_cur[i].peGreen = 0xFF;
                    g_pal_cur[i].peBlue  = 0xFF;
                }
                pal_restore();
                g_disp_state = DISP_WHITE;
                break;
            }
            case 0x77: /* fade to white */
                pal_fade_to_white(*p++);
                if (!g_skip) input_clear();
                typing = 1;
                break;
            case 0x78: /* fade from white */
                pal_fade_from_white(*p++);
                if (!g_skip) input_clear();
                typing = 1;
                break;
            case 0x79: /* undim palette */
                pal_undim();
                if (!g_skip) input_clear();
                typing = 1;
                break;
            case 0x7A: /* dim palette to 2/3 */
                pal_dim();
                if (!g_skip) input_clear();
                typing = 1;
                break;
            case 0x7B: /* fade black to dim */
                pal_fade_black_to_dim(*p++);
                if (!g_skip) input_clear();
                typing = 1;
                break;
            case 0x7C: /* fade dim to black */
                pal_fade_dim_to_black(*p++);
                if (!g_skip) input_clear();
                typing = 1;
                break;

            case 0x80: { /* play looping CD music */
                BYTE track = *p++;
                if (g_cd_current != track) {
                    if (g_cd_current != 0xFF) {
                        cd_mark_finish();
                        cd_fade_out();
                        cd_stop();
                    }
                    cd_play(track, 1);
                }
                break;
            }
            case 0x81: /* mark current CD track finish */
                cd_mark_finish();
                break;
            case 0x82: /* stop CD */
                cd_stop();
                break;
            case 0x83:
            case 0x84: /* unused 1-byte CD codes */
                p++;
                break;
            case 0x85: /* fade out CD */
                cd_fade_out();
                if (!g_skip) input_clear();
                typing = 1;
                break;
            case 0x86: /* wait for one-shot CD track to end */
                cd_wait_end();
                if (!g_skip) input_clear();
                typing = 1;
                break;
            case 0x87: { /* queue CD music for next scene change */
                BYTE track = *p++;
                if (g_cd_current != track) {
                    g_cd_queued = track;
                } else {
                    g_cd_queued = 0;
                    if (g_cd_state == 2)
                        g_cd_state = 1;
                }
                break;
            }
            case 0x88: { /* play one-shot CD music */
                BYTE track = *p++;
                if (g_cd_current != track) {
                    if (g_cd_current != 0xFF) {
                        cd_mark_finish();
                        cd_fade_out();
                        cd_stop();
                    }
                    cd_play(track, 0);
                }
                break;
            }

            case 0xA0: /* load SE */
                se_load(*p++);
                break;
            case 0xA1: /* unload SE */
                se_unload();
                break;
            case 0xA2: { /* play SE */
                WORD loops = p[0];
                WORD param = (WORD)(p[1] * 20);
                p += 2;
                se_play(loops, param);
                break;
            }
            case 0xA3: /* stop SE */
                se_stop();
                break;
            case 0xA4: /* SE no-op A4 */
                se_nop_a4(*p++);
                break;
            case 0xA5: /* SE no-op A5 */
                se_nop_a5(*p++);
                break;
            case 0xA6: /* wait for SE to end */
                blit_back_to_front(&g_dirty_rect);
                se_wait_end();
                if (!g_skip) input_clear();
                typing = 1;
                break;
            case 0xA7: { /* fade in SE */
                WORD loops = p[0];
                WORD param = (WORD)(p[1] * 20);
                p += 2;
                se_fade_in(loops, param);
                break;
            }
            case 0xA8: /* fade out SE */
                se_fade_out();
                break;

            case 0xB0: /* newline to left margin */
                if (!wrapped) {
                    g_msg_y = (WORD)(g_msg_y + 30);
                    g_msg_x = margin_x;
                }
                break;
            case 0xB1: /* newline to x = 0 */
                g_msg_x = 0;
                if (!wrapped)
                    g_msg_y = (WORD)(g_msg_y + 30);
                break;
            case 0xB2: /* line wait icon (glyph 250) */
                if (!g_force_fade) {
                    int redraw;
                    blit_back_to_front(&g_dirty_rect);
                    redraw = wait_icon_draw(g_msg_x, g_msg_y, 250,
                                            g_msg_col, g_msg_shadow, is_scenario);
                    if (g_script_stop)
                        return NULL;
                    if (redraw) {
                        p--;
                        msg_redraw(p);
                    }
                    typing = 1;
                }
                break;
            case 0xB3: { /* page wait icon (glyph 253) */
                int redraw;
                blit_back_to_front(&g_dirty_rect);
                redraw = wait_icon_draw(g_msg_x, g_msg_y, 253,
                                        g_msg_col, g_msg_shadow, is_scenario);
                if (g_script_stop)
                    return NULL;
                if (redraw) {
                    p--;
                    msg_redraw(p);
                } else {
                    typing = 1;
                    if (is_scenario) {
                        g_msg_offset      = (WORD)(p - msg_base);
                        g_msg_page_offset = g_msg_offset;
                        g_msg_x           = 16;
                        g_msg_page_x      = 16;
                        g_msg_y           = 10;
                        g_msg_page_y      = 10;
                        g_msg_page_col    = g_msg_col;
                        g_msg_page_shadow = g_msg_shadow;
                    }
                }
                break;
            }
            case 0xB4: { /* set text colour */
                BYTE c = *p++;
                g_msg_col = (WORD)(c < 8 ? 0xE4 + c : PAL_TEXT_WHITE);
                break;
            }
            case 0xB5: { /* set shadow colour */
                BYTE c = *p++;
                g_msg_shadow = (WORD)(c < 8 ? 0xE4 + c : PAL_TEXT_WHITE);
                break;
            }
            case 0xB6: /* per-character delay (0 = instant) */
                speed = *p++;
                break;
            case 0xB7: { /* wait n x 10 ms while typing */
                BYTE ticks = *p++;
                if (typing) {
                    if (g_can_skip != 1 || g_auto_skip != 1)
                        wait_ticks(ticks);
                    if (!g_skip)
                        input_clear();
                }
                break;
            }
            case 0xB8: /* disable click-to-finish */
                no_skip = 1;
                break;
            case 0xB9: /* set x and margin = n * 8 */
                g_msg_x  = (WORD)(*p++ * 8);
                margin_x = g_msg_x;
                break;
            case 0xBA: { /* set y (16-bit little-endian) */
                BYTE lo = p[0], hi = p[1];
                p += 2;
                g_msg_y = (WORD)(lo + (hi << 8));
                break;
            }
            case 0xBB: { /* white flash (500 ms) returning to dim */
                int i;
                blit_back_to_front(&g_dirty_rect);
                pal_copy_all(saved_pal, g_pal_cur);
                for (i = 0; i < 15; i++) {
                    g_pal_cur[i].peRed   = (BYTE)(g_pal_cur[i].peRed   * 10 / 15);
                    g_pal_cur[i].peGreen = (BYTE)(g_pal_cur[i].peGreen * 10 / 15);
                    g_pal_cur[i].peBlue  = (BYTE)(g_pal_cur[i].peBlue  * 10 / 15);
                }
                pal_fade_to_white(1);
                wait_ticks(50);
                pal_fade_from_white(1);
                pal_copy_all(g_pal_cur, saved_pal);
                g_disp_state = DISP_DIM;
                if (!g_skip) input_clear();
                typing = 1;
                break;
            }
            case 0xBC: /* screen quake */
                screen_quake(*p++);
                if (!g_skip) input_clear();
                typing = 1;
                break;

            case 0xBD: /* scene change: BG (skip if same) */
            case 0xBE: /* scene change: BG (always) */
            case 0xBF: /* scene change: V CG */
            case 0xC0: { /* scene change: H CG */
                BYTE id     = p[0];
                BYTE out_fx = p[1];
                BYTE in_fx  = p[2];
                p += 3;
                if ((code != 0xBD || id != g_bg_shown) &&
                    (code != 0xBF || id != g_cg_v) &&
                    (code != 0xC0 || id != g_cg_h)) {
                    show_back();
                    if (out_fx != 0 && out_fx != 11) {
                        pal_undim();
                        wait_ticks(20);
                    }
                    if (out_fx != 0xFF)
                        trans_out(!g_cg_v ? 11 : out_fx);
                    switch (code) {
                    case 0xBD:
                    case 0xBE: bg_load(id);   break;
                    case 0xBF: cg_load_v(id); break;
                    case 0xC0: cg_load_h(id); break;
                    }
                    if (g_cd_state == 2) {
                        cd_fade_out();
                        if (g_cd_queued)
                            cd_play(g_cd_queued, 1);
                    }
                    g_cd_queued = 0;
                    weather_set(g_vars[0xC9]); /* queued next-scene weather (0x434E29) */
                    g_vars[0xC9] = 0;
                    if (in_fx != 0xFF)
                        trans_in(!g_cg_v ? 11 : in_fx);
                    if (id != 0 && (g_can_skip != 1 || g_auto_skip != 1))
                        wait_ticks(100);
                    pal_dim();
                    msg_redraw(p);
                    if (!g_skip) input_clear();
                    typing = 1;
                }
                break;
            }

            case 0xC1: /* character change: replace slot */
            case 0xC2: /* character change: overlay */
            case 0xC3: { /* character change: clear all first */
                BYTE slot_byte = p[0];
                BYTE hi        = p[1];
                BYTE lo        = p[2];
                BYTE full      = (BYTE)(slot_byte & 0x80);
                WORD slot      = (WORD)(slot_byte & 0x0F);
                WORD id        = (WORD)((hi << 8) | lo);
                p += 3;
                chr_pal_lock(1);
                if (code == 0xC3 || g_chr_id[slot] != id) {
                    show_back();
                    pal_undim();
                    wait_ticks(20);
                    if (code == 0xC3) {
                        if (id != 0xFFFF && g_chr_id[slot] != 0xFFFF &&
                            (g_chr_id[slot] >> 8) != (id >> 8)) {
                            bg_erase(0);
                            full = 0x80;
                            chr_fade_a(4);
                            chr_pal_lock(0);
                        } else {
                            full = 0x80;
                            bg_erase(0);
                        }
                    } else if (code == 0xC1) {
                        if (id != 0xFFFF && g_chr_id[slot] != 0xFFFF &&
                            (g_chr_id[slot] >> 8) != (id >> 8)) {
                            bg_erase((BYTE)(slot + 1));
                            chr_fade_b((BYTE)slot, 4);
                            chr_pal_lock(0);
                        } else {
                            bg_erase((BYTE)(slot + 1));
                        }
                    }
                    chr_load(slot, id);
                    if (!full) chr_fade_b((BYTE)slot, 4);
                    else       chr_fade_a(4);
                    if (lo != 0xFF && (g_can_skip != 1 || g_auto_skip != 1))
                        wait_ticks(50);
                    pal_dim();
                    msg_redraw(p);
                    if (!g_skip) input_clear();
                    typing = 1;
                    chr_pal_lock(0);
                }
                break;
            }

            case 0xC4: { /* simultaneous background + character scene change */
                WORD slot   = p[0];
                WORD id     = (WORD)((p[1] << 8) | p[2]);
                BYTE bg_id  = p[3];
                BYTE out_fx = p[4];
                BYTE in_fx  = p[5];
                p += 6;
                show_back();
                if (out_fx != 0 && out_fx != 11) {
                    pal_undim();
                    wait_ticks(20);
                }
                if (out_fx != 0xFF)
                    trans_out(!g_cg_v ? 11 : out_fx);
                bg_load(bg_id);
                chr_load(slot, id);
                if (g_cd_state == 2) {
                    cd_fade_out();
                    if (g_cd_queued)
                        cd_play(g_cd_queued, 1);
                }
                g_cd_queued = 0;
                weather_set(g_vars[0xC9]);
                g_vars[0xC9] = 0;
                if (in_fx != 0xFF)
                    trans_in(!g_cg_v ? 11 : in_fx);
                if (g_can_skip != 1 || g_auto_skip != 1)
                    wait_ticks(100);
                pal_dim();
                msg_redraw(p);
                if (!g_skip) input_clear();
                typing = 1;
                break;
            }

            case 0xC5: /* 3 characters sequential */
            case 0xC6: { /* 3 characters palette-bank batched */
                int i;
                chr_pal_lock(1);
                show_back();
                pal_undim();
                wait_ticks(20);
                bg_erase(0);
                if (code == 0xC5) {
                    chr_fade_a(4);
                    for (i = 0; i < 3; i++) {
                        BYTE sb   = p[0];
                        WORD slot = (WORD)(sb & 0x0F);
                        WORD id   = (WORD)((p[1] << 8) | p[2]);
                        p += 3;
                        chr_load(slot, id);
                        if (!(sb & 0x80)) chr_fade_b((BYTE)slot, 4);
                        else              chr_fade_a(4);
                    }
                } else {
                    int loaded[3] = { 0, 0, 0 };
                    int any_second = 0;
                    const BYTE *base3 = p;
                    /* Pass 1: characters sharing already-locked palette banks */
                    for (i = 0; i < 3; i++) {
                        WORD slot = (WORD)(p[0] & 0x0F);
                        WORD id   = (WORD)((p[1] << 8) | p[2]);
                        DWORD grp = (DWORD)(id & 0xFF00);
                        p += 3;
                        if (grp == g_chr_pal_locked[0] || grp == g_chr_pal_locked[1]) {
                            chr_load(slot, id);
                            loaded[i] = 1;
                        }
                    }
                    chr_fade_a(4);
                    chr_pal_lock(1);
                    /* Pass 2: remaining characters requiring new palette banks */
                    p = base3;
                    for (i = 0; i < 3; i++) {
                        WORD slot = (WORD)(p[0] & 0x0F);
                        BYTE hi   = p[1];
                        BYTE lo   = p[2];
                        WORD id   = (WORD)((hi << 8) | lo);
                        p += 3;
                        if (lo != 0xFF && !loaded[i]) {
                            any_second = 1;
                            chr_load(slot, id);
                        }
                    }
                    if (any_second)
                        chr_fade_a(4);
                }
                if (g_can_skip != 1 || g_auto_skip != 1)
                    wait_ticks(50);
                pal_dim();
                msg_redraw(p);
                if (!g_skip) input_clear();
                typing = 1;
                chr_pal_lock(0);
                break;
            }

            case 0xC7: /* re-enable click-to-finish */
                no_skip = 0;
                break;
            case 0xC8: /* arm horizontal wave msg_show for next 69/6A (0x434DFD..0x434DFF) */
                g_vars[0x9D] = 1;
                g_vars[0x9E] = p[0];
                g_vars[0x9F] = p[1];
                p += 2;
                break;
            case 0xC9: /* redraw text so far */
                msg_redraw(p);
                break;
            case 0xCA: /* claw slash effect */
                claw_effect();
                if (!g_skip) input_clear();
                typing = 1;
                break;
            case 0xCB: /* blood drip effect */
                blood_drip(1);
                if (!g_skip) input_clear();
                typing = 1;
                break;
            case 0xCC: /* arm vertical wave msg_show_wave_v for next 69/6A (0x434E00..0x434E02) */
                g_vars[0xA0] = 1;
                g_vars[0xA1] = p[0];
                g_vars[0xA2] = p[1];
                p += 2;
                break;
            case 0xCD: /* diagonal blood slash effect */
                blood_slash(1);
                if (!g_skip) input_clear();
                typing = 1;
                break;
            case 0xCE: { /* push-scroll transition */
                BYTE dir   = p[0];
                BYTE units = p[1];
                p += 2;
                trans_in_push(dir, units);
                if (!g_skip) input_clear();
                typing = 1;
                break;
            }
            case 0xCF: /* set weather immediately */
                weather_set(*p++);
                if (!g_skip) input_clear();
                typing = 1;
                break;

            case 0xF3: /* lock/unlock character palette banks */
                chr_pal_lock(*p++);
                break;
            case 0xF4: /* mark text skippable */
                g_can_skip = 1;
                break;
            case 0xF5: /* date calendar transition */
                date_set(*p++);
                if (!g_skip) input_clear();
                typing = 1;
                break;
            case 0xF6: /* time-of-day clock transition */
                time_set(*p++);
                if (!g_skip) input_clear();
                typing = 1;
                break;
            case 0xF7: /* queue weather for next scene change (0x434E29) */
                g_vars[0xC9] = *p++;
                break;
            case 0xF8: /* zoom punch effect */
                zoom_punch(*p++);
                if (!g_skip) input_clear();
                typing = 1;
                break;

            default:
                if (lookup_hero_name(code, &glyph) && glyph != 0xFFFF)
                    is_glyph = 1;
                break;
            }
        }

        if (is_glyph) {
            wrapped = 0;
            if (g_msg_x >= 592) {
                int hang = (g_msg_x < 616) && is_kinsoku(g_kinsoku, glyph);
                if (!hang) {
                    wrapped = 1;
                    g_msg_y = (WORD)(g_msg_y + 30);
                    g_msg_x = margin_x;
                }
            }
            if (glyph) {
                if (glyph == 0x1FFF)
                    glyph = 0;
                text_draw_glyph(g_msg_x, g_msg_y, (short)glyph, g_msg_col, g_msg_shadow);
            }
            g_msg_x = (WORD)(g_msg_x + 24);
            if (g_msg_x >= 616) {
                wrapped = 1;
                g_msg_y = (WORD)(g_msg_y + 30);
                g_msg_x = margin_x;
            }
            if (typing && g_skip != 1) {
                if ((g_auto_skip != 1 || !g_can_skip) && allow_typing) {
                    blit_back_to_front(&g_dirty_rect);
                    wait_ticks(speed);
                }
            }
        }

        /* Pump Win32 messages on every control code, or at the 102nd glyph in a row */
        if (!is_glyph || pump_cnt++ > 100) {
            pump_messages();
            pump_cnt = 0;
            if (g_skip == 1 && (g_input_flags & (INP_OK | INP_CANCEL))) {
                g_skip = 0;
                input_clear();
            }
        }
    }

    if (g_skip && allow_typing)
        blit_back_to_front(&g_dirty_rect);
    return p;
}

/* 0x413920: msg C9 / after right-click menu -- redraw current message text from
 * saved page start (g_msg_page_*) up to pointer end without re-running effects. */
void msg_redraw(const BYTE *end)
{
    const BYTE *p;
    WORD wrapped = 0;

    p = (const BYTE *)mem_lock(g_msg_data) + g_msg_page_offset;
    mem_unlock(g_msg_data);

    g_msg_offset = g_msg_page_offset;
    g_msg_x      = g_msg_page_x;
    g_msg_y      = g_msg_page_y;
    g_msg_col    = g_msg_page_col;
    g_msg_shadow = g_msg_page_shadow;

    while (p != end) {
        BYTE code = *p++;
        WORD glyph = 0;
        int is_glyph = 0;

        if (code == 0xAF)
            break;

        if (code < 0x20) {
            glyph = (WORD)((code << 8) | *p++);
            is_glyph = 1;
        } else {
            switch (code) {
            case 0x3C: case 0x3D: case 0x3F: case 0x40: case 0x41: case 0x42:
            case 0x45: case 0x46: case 0x47: case 0x48:
            case 0x72: case 0x73: case 0x77: case 0x78: case 0x7B: case 0x7C:
            case 0x80: case 0x83: case 0x84: case 0x87:
            case 0xA0: case 0xA4: case 0xA5:
            case 0xB6: case 0xB7: case 0xBC: case 0xCF:
            case 0xF3: case 0xF5: case 0xF6: case 0xF7: case 0xF8:
                p += 1;
                break;
            case 0x44: case 0x61: case 0x62:
            case 0xA2: case 0xA7:
            case 0xC8: case 0xCC: case 0xCE:
                p += 2;
                break;
            case 0x43:
            case 0xBD: case 0xBE: case 0xBF: case 0xC0:
            case 0xC1: case 0xC2: case 0xC3:
                p += 3;
                break;
            case 0xC4:
                p += 6;
                break;
            case 0xC5: case 0xC6:
                p += 9;
                break;

            case 0xB0:
                if (!wrapped) {
                    g_msg_y = (WORD)(g_msg_y + 30);
                    g_msg_x = g_msg_page_x;
                }
                break;
            case 0xB1:
                g_msg_x = 0;
                if (!wrapped)
                    g_msg_y = (WORD)(g_msg_y + 30);
                break;
            case 0xB4: {
                BYTE c = *p++;
                g_msg_col = (WORD)(c < 8 ? 0xE4 + c : PAL_TEXT_WHITE);
                break;
            }
            case 0xB5: {
                BYTE c = *p++;
                g_msg_shadow = (WORD)(c < 8 ? 0xE4 + c : PAL_TEXT_WHITE);
                break;
            }
            case 0xB9:
                g_msg_x = (WORD)(*p++ * 8);
                break;
            case 0xBA: {
                BYTE lo = p[0], hi = p[1];
                p += 2;
                g_msg_y = (WORD)(lo + (hi << 8));
                break;
            }
            default:
                if (lookup_hero_name(code, &glyph) && glyph != 0xFFFF)
                    is_glyph = 1;
                break;
            }
        }

        if (is_glyph) {
            wrapped = 0;
            if (g_msg_x >= 592) {
                int hang = (g_msg_x < 616) && is_kinsoku(g_kinsoku, glyph);
                if (!hang) {
                    wrapped = 1;
                    g_msg_y = (WORD)(g_msg_y + 30);
                    g_msg_x = g_msg_page_x;
                }
            }
            if (glyph) {
                if (glyph == 0x1FFF)
                    glyph = 0;
                text_draw_glyph(g_msg_x, g_msg_y, (short)glyph, g_msg_col, g_msg_shadow);
            }
            g_msg_x = (WORD)(g_msg_x + 24);
            if (g_msg_x >= 616) {
                wrapped = 1;
                g_msg_y = (WORD)(g_msg_y + 30);
                g_msg_x = g_msg_page_x;
            }
        }
    }

    InvalidateRect(g_hwnd, NULL, FALSE);
}

/* 0x413E00: render a historical message instantaneously for the scenario backlog
 * viewer, skipping all media / transition / wait control codes. */
void backlog_draw_msg(WORD margin_x, WORD start_y, const BYTE *src, WORD col, WORD shadow)
{
    const BYTE *p = src;
    WORD x = margin_x;
    WORD y = start_y;
    WORD wrapped = 0;
    BYTE code;

    while ((code = *p++) != 0xAF) {
        WORD glyph = 0;
        int is_glyph = 0;

        if (code < 0x20) {
            glyph = (WORD)((code << 8) | *p++);
            is_glyph = 1;
        } else {
            switch (code) {
            case 0x3C: case 0x3D: case 0x3F: case 0x40: case 0x41: case 0x42:
            case 0x45: case 0x46: case 0x47: case 0x48:
            case 0x72: case 0x73: case 0x77: case 0x78: case 0x7B: case 0x7C:
            case 0x80: case 0x83: case 0x84: case 0x87:
            case 0xA0: case 0xA4: case 0xA5:
            case 0xB6: case 0xB7: case 0xBC: case 0xCF:
            case 0xF3: case 0xF5: case 0xF6: case 0xF7: case 0xF8:
                p += 1;
                break;
            case 0x44: case 0x61: case 0x62:
            case 0xA2: case 0xA7:
            case 0xC8: case 0xCC: case 0xCE:
                p += 2;
                break;
            case 0x43:
            case 0xBD: case 0xBE: case 0xBF: case 0xC0:
            case 0xC1: case 0xC2: case 0xC3:
                p += 3;
                break;
            case 0xC4:
                p += 6;
                break;
            case 0xC5: case 0xC6:
                p += 9;
                break;

            case 0xB0:
                if (!wrapped) {
                    y = (WORD)(y + 30);
                    x = margin_x;
                }
                break;
            case 0xB1:
                x = 0;
                if (!wrapped)
                    y = (WORD)(y + 30);
                break;
            case 0xB4: {
                BYTE c = *p++;
                col = (WORD)(c < 8 ? 0xE4 + c : PAL_TEXT_WHITE);
                break;
            }
            case 0xB5: {
                BYTE c = *p++;
                shadow = (WORD)(c < 8 ? 0xE4 + c : PAL_TEXT_WHITE);
                break;
            }
            case 0xB9:
                margin_x = (WORD)(*p++ * 8);
                x = margin_x;
                break;
            case 0xBA: {
                BYTE lo = p[0], hi = p[1];
                p += 2;
                y = (WORD)(lo + (hi << 8));
                break;
            }
            default:
                if (lookup_hero_name(code, &glyph) && glyph != 0xFFFF)
                    is_glyph = 1;
                break;
            }
        }

        if (is_glyph) {
            wrapped = 0;
            if (x >= 592) {
                int hang = (x < 616) && is_kinsoku(g_kinsoku, glyph);
                if (!hang) {
                    wrapped = 1;
                    y = (WORD)(y + 30);
                    x = margin_x;
                }
            }
            if (glyph) {
                if (glyph == 0x1FFF)
                    glyph = 0;
                text_draw_glyph(x, y, (short)glyph, col, shadow);
            }
            x = (WORD)(x + 24);
            if (x >= 616) {
                wrapped = 1;
                y = (WORD)(y + 30);
                x = margin_x;
            }
        }
    }

    InvalidateRect(g_hwnd, NULL, FALSE);
}

/* 0x414270: blinking wait (glyph 250) or page-end (glyph 253) icon at (x, y).
 * Returns 1 if the text needs redrawing (right-click menu or Space CG-view),
 * 0 on normal advance or skip. */
int wait_icon_draw(WORD x, WORD y, WORD glyph, WORD col, WORD shadow, int allow_rclick)
{
    HGLOBAL bg_save, fg_save;
    int need_redraw = 0;
    WORD blink = 0;
    short auto_timer = 0;
#ifdef PORT_EXTRAS
    DWORD auto_t0 = GetTickCount();
    int auto_was_on = port_auto_is_active();
#endif

    if (g_skip == 1)
        return 0;
    if (g_auto_skip == 1 && g_can_skip == 1 && glyph != 253)
        return 0;

    bg_save = mem_alloc(26 * 26, "cursor buf 1");
    fg_save = mem_alloc(26 * 26, "cursor buf 2");
    buf_grab_rect(bg_save, g_back_buffer, x, y, 26, 26);
    text_draw_glyph(x, y, (short)glyph, col, shadow);
    blit_back_to_front(&g_dirty_rect);
    buf_grab_rect(fg_save, g_front_buffer, x, y, 26, 26);
    input_clear();
#ifdef PORT_EXTRAS
    if (allow_rclick && g_game_mode == 4)
        g_input_flags |= (WORD)port_skip_then_take();
#endif

    while (g_skip != 1) {
        DWORD t0;

        if ((blink & 3) == 3) {
            if (blink & ~3)
                text_draw_glyph(x, y, (short)glyph, col, shadow);
            else
                buf_put_rect(g_front_buffer, bg_save, x, y, 26, 26);
            blit_back_to_front(&g_dirty_rect);
        }

        t0 = GetTickCount();
#ifdef PORT_EXTRAS
        g_port_in_dialogue = (allow_rclick && g_game_mode == 4) ? 1 : 0;
#endif
        do {
            pump_messages();
#ifdef PORT_EXTRAS
            if (allow_rclick)
                text_down_is_ok();
            if (g_input_flags & (INP_CANCEL | INP_OK | INP_SPACE | INP_BACKLOG))
                break;
#else
            if (g_input_flags & (INP_CANCEL | INP_OK | INP_SPACE)) /* 0x70 */
                break;
#endif
        } while (abs((int)(GetTickCount() - t0)) <= 30 && g_skip != 1);

        if (g_game_mode == 8) { /* auto-demo advance */
            g_input_flags = 0;
            if (auto_timer >= (glyph == 253 ? 36 : 24))
                g_input_flags = INP_OK;
        }

        if (g_input_flags & INP_OK) {
#ifdef PORT_EXTRAS
            if (allow_rclick && g_game_mode == 4)
                port_auto_set_active(0);
#endif
            break;
        }

        if (g_input_flags & INP_CANCEL) {
            if (!allow_rclick || g_game_mode != 4)
                break;
#ifdef PORT_EXTRAS
            port_auto_set_active(0);
            g_port_in_dialogue = 0;
#endif
            rclick_menu();
            need_redraw = 1;
            break;
        }

#ifdef PORT_EXTRAS
        if (g_input_flags & INP_BACKLOG) {
            input_clear();
            if (allow_rclick && g_game_mode == 4 && g_hist_count >= 2) {
                port_auto_set_active(0);
                g_port_in_dialogue = 0;
                backlog_run();
                g_msg_x = 16;
                g_msg_y = 10;
                need_redraw = 1;
                break;
            }
        }
#endif

        if (g_input_flags & INP_SPACE) {
#ifdef PORT_EXTRAS
            if (allow_rclick && g_game_mode == 4)
                port_auto_set_active(0);
#endif
            /* Hide text to view full CG, wait for click, then re-dim */
            buf_copy(g_front_buffer, g_back_buffer);
            if (!g_weather)
                blit_back_to_front(NULL);
            pal_undim();
            wait_confirm();
            pal_dim();
            need_redraw = 1;
            break;
        }

#ifdef PORT_EXTRAS
        {
            int auto_now = (allow_rclick && g_game_mode == 4) ? port_auto_is_active() : 0;
            if (debug_menu_is_open() || (auto_now && !auto_was_on))
                auto_t0 = GetTickCount();
            auto_was_on = auto_now;
            if (auto_now && !debug_menu_is_open() &&
                (int)(GetTickCount() - auto_t0) >= port_auto_speed_ms())
                break;
        }
#endif

        blink = (WORD)((blink + 1) & 7);
        auto_timer++;
        pump_messages();
    }

#ifdef PORT_EXTRAS
    g_port_in_dialogue = 0;
#endif

    if (!need_redraw) {
        buf_put_rect(g_front_buffer, bg_save, x, y, 26, 26);
        blit_back_to_front(&g_dirty_rect);
    }
    handle_free(&bg_save);
    handle_free(&fg_save);
    input_clear();
    return need_redraw;
}

/* 0x416690: clear front-buffer text/UI overlay by copying the back buffer */
void text_clear(void)
{
    show_back();
}

/* =========================================================================
 * Frame-stepped overlay message engine (0x41CEE0-0x41D490)
 * ========================================================================= */

/* 0x41CEE0: initialise frame-stepped overlay message state for msg_show / msg_show_wave_v */
void msg_overlay_init(WORD x, WORD y, const BYTE *src, WORD col, WORD shadow)
{
    g_ov_offset          = (WORD)(src - (const BYTE *)mem_lock_once(g_msg_data));
    g_ov_x               = x;
    g_ov_margin_x        = x;
    g_ov_y               = y;
    g_ov_start_y         = y;
    g_ov_col             = col;
    g_ov_speed           = 0;
    g_ov_shadow          = shadow;
    g_ov_delay           = 0;
    g_ov_wrapped         = 0;
    g_ov_step_cb         = msg_overlay_step;
    g_msg_overlay_active = 1;
    g_ov_waiting         = 0;
    g_ov_wait_glyph      = 0;
    g_ov_icon_on         = 0;
    g_ov_blink_cnt       = 0;
    input_clear();
}

/* 0x41CF80: advance frame-stepped overlay message by 1 (8 bpp) or 4 (>8 bpp)
 * glyphs/codes, drawing with bit 7 set (colour 128, no shadow). */
void msg_overlay_step(void)
{
    const BYTE *base, *p;
    WORD step_cnt = 0;
    WORD stop_now = 0;
    WORD fast = 0;

#ifdef PORT_EXTRAS
    text_down_is_ok();
#endif
    if (g_ov_delay) {
        g_ov_delay--;
        return;
    }
    if (g_ov_waiting) {
        if (g_skip == 1 || (g_auto_skip == 1 && g_can_skip == 1))
            g_input_flags |= INP_OK;
        msg_overlay_wait_icon();
        return;
    }

    base = (const BYTE *)mem_lock_once(g_msg_data);
    p = base + g_ov_offset;

    for (;;) {
        BYTE code;
        WORD glyph = 0;
        int is_glyph = 0;

        if (g_input_flags & INP_OK) {
            fast = 1;
            g_input_flags &= (WORD)~INP_OK;
        }

        code = *p++;
        if (code == 0xAF) {
            g_msg_overlay_active = 0;
        } else if (code < 0x20) {
            glyph = (WORD)((code << 8) | *p++);
            is_glyph = 1;
        } else {
            switch (code) {
            case 0xB0:
                if (!g_ov_wrapped) {
                    g_ov_y = (WORD)(g_ov_y + 30);
                    g_ov_x = g_ov_margin_x;
                }
                break;
            case 0xB1:
                g_ov_x = 0;
                if (!g_ov_wrapped)
                    g_ov_y = (WORD)(g_ov_y + 30);
                break;
            case 0xB2:
                fast = 0;
                if (!g_skip && (!g_auto_skip || !g_can_skip)) {
                    g_ov_blink_cnt  = 4;
                    g_ov_wait_glyph = 250;
                    g_ov_waiting    = 1;
                    input_clear();
                    stop_now = 1;
                }
                break;
            case 0xB3:
                fast = 0;
                if (!g_skip) {
                    g_ov_blink_cnt  = 4;
                    g_ov_wait_glyph = 253;
                    g_ov_waiting    = 1;
                    input_clear();
                    stop_now = 1;
                }
                break;
            case 0xB4:
                g_ov_col = *p++;
                break;
            case 0xB5:
                g_ov_shadow = *p++;
                break;
            case 0xB6:
                g_ov_speed = *p++;
                break;
            case 0xB9:
                g_ov_x        = (WORD)(*p++ * 8);
                g_ov_margin_x = g_ov_x;
                break;
            case 0xBA: {
                BYTE lo = p[0], hi = p[1];
                p += 2;
                g_ov_y       = (WORD)(lo + (hi << 8));
                g_ov_start_y = g_ov_y;
                break;
            }
            case 0xC8:
                g_vars[0x9D] = 1;
                g_vars[0x9E] = p[0];
                g_vars[0x9F] = p[1];
                p += 2;
                break;
            case 0xCC:
                g_vars[0xA0] = 1;
                g_vars[0xA1] = p[0];
                g_vars[0xA2] = p[1];
                p += 2;
                break;
            case 0xF3:
                chr_pal_lock(*p++);
                break;
            case 0xF4:
                g_can_skip = 1;
                break;
            case 0xF5:
            case 0xF6:
            case 0xF7:
                p++;
                break;
            default:
                if (lookup_hero_name(code, &glyph) && glyph != 0xFFFF)
                    is_glyph = 1;
                break;
            }
        }

        if (is_glyph) {
            g_ov_wrapped = 0;
            if (g_ov_x >= 592) {
                int hang = (g_ov_x < 616) && is_ov_kinsoku(glyph);
                if (!hang) {
                    g_ov_wrapped = 1;
                    g_ov_y = (WORD)(g_ov_y + 30);
                    g_ov_x = g_ov_margin_x;
                }
            }
            if (glyph) {
                if (glyph == 0x1FFF)
                    glyph = 0;
                text_draw_glyph(g_ov_x, g_ov_y, (short)glyph, 0x80, 0xFFFF);
                g_ov_delay = g_ov_speed;
            }
            g_ov_x = (WORD)(g_ov_x + 24);
            if (g_ov_x >= 616) {
                g_ov_wrapped = 1;
                g_ov_y = (WORD)(g_ov_y + 30);
                g_ov_x = g_ov_margin_x;
            }
        }

        if (!g_msg_overlay_active || stop_now == 1)
            break;
        if (g_bpp <= 8) {
            if (!fast && !g_skip && (!g_auto_skip || !g_can_skip))
                break;
        } else {
            if (step_cnt >= 3 && !fast && !g_skip && (!g_auto_skip || !g_can_skip))
                break;
        }
        step_cnt++;
    }

    g_ov_offset = (WORD)(p - (const BYTE *)mem_lock_once(g_msg_data));
}

/* Helper for msg_overlay_wait_icon: clear bit 7 in the 26x26 icon box on g_front_buffer */
static void overlay_clear_icon_box(void)
{
    BYTE *row;
    int r, c;

    g_front_bmi     = (BITMAPINFO *)mem_lock(g_front_buffer);
    g_front_pal_idx = (WORD *)((BYTE *)g_front_bmi + sizeof(BITMAPINFOHEADER));
    g_front_pixels  = (BYTE *)g_front_bmi + LVNS3_DIB_PIXELS;
    row = g_front_pixels + (g_fb_height - g_ov_y - 1) * g_fb_width + g_ov_x;
    for (r = 0; r < 26; r++, row -= g_fb_width) {
        for (c = 0; c < 26; c++)
            row[c] &= 0x7F;
    }
    mem_unlock(g_front_buffer);
}

/* 0x41D490: blink and clear the 26x26 overlay wait/page icon by masking bit 7 */
void msg_overlay_wait_icon(void)
{
    if (g_input_flags & (INP_OK | INP_CANCEL)) {
        overlay_clear_icon_box();
        g_ov_waiting = 0;
        g_ov_icon_on = 0;
        input_clear();
        return;
    }
    if (g_ov_blink_cnt) {
        g_ov_blink_cnt--;
        return;
    }
    if (!g_ov_icon_on) {
        text_draw_glyph(g_ov_x, g_ov_y, (short)g_ov_wait_glyph, 0x80, 0xFFFF);
        g_ov_blink_cnt = 4;
        g_ov_icon_on   = 1;
    } else {
        overlay_clear_icon_box();
        g_ov_blink_cnt = 4;
        g_ov_icon_on   = 0;
    }
}
