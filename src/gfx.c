/* Palette engine, colour filters, backgrounds/CGs, and character sprites.
 *
 * Address ranges:
 *   0x403430, 0x4039E0-0x403A20   palette text defaults & copy helpers
 *   0x405930-0x405F00             backgrounds (S%02d%c.LF2), raw backup/restore
 *   0x406160                      palette colour filters (sepia/mono/neg/dim)
 *   0x40E6D0-0x40FC00             palette fading, dimming, scaling, save/load
 *   0x40FF70-0x410090             event CGs (H%02x.LF2, V%02x.LF2)
 *   0x418BB0-0x419F30             back-to-front blits & character transitions
 *   0x41EE80-0x41EFF0             staff-roll white fades (preserving text palette)
 *   0x421560-0x4218F0             character loading (C%04x.LF2) & palette banks
 *
 * Hand-cleaned from src/auto/. Buffers are 640x480 8-bit bottom-up DIBs in
 * tracked GlobalAlloc handles with pixels at +LVNS3_DIB_PIXELS (0x428).
 * Palette has 236 logical entries (0x00..0xEB):
 *   0x00..0x7B (  0..123) background
 *   0x7C..0xAB (124..171) character palette bank 0 (48 entries)
 *   0xAC..0xDB (172..219) character palette bank 1 (48 entries)
 *   0xDC..0xE3 (220..227) weather particles (rain / sakura)
 *   0xE4..0xEB (228..235) UI / text colours (preserved by pal_scale / dim)
 */
#include "lvns3.h"

/* Module-specific globals */
extern PALETTEENTRY g_pal_default[PAL_COUNT]; /* 0x4285B8 default palette (text at 0xE4..0xEB) */
extern DWORD        g_chr_pal_locked[2];      /* 0x43B638 locked char bank IDs across fades */
extern DWORD        g_chr_pal_slot[2];        /* 0x43BE28 active char bank IDs (0xFFFFFFFF free) */
extern WORD         g_weather_erase;          /* 0x43B652 weather_redraw: erase only */
extern WORD         g_weather_draw_only;      /* 0x43CA08 weather_redraw: draw without restore */

extern const char   g_bg_time_suffix[];       /* 0x425B60 time-of-day letter for S%02d%c.LF2 */
extern const BYTE   g_v80_pal[7][21];         /* 0x4277A8 (= 0x426D28 + 21*0x80) V80..V86 BGR */
extern const WORD   g_col_x_show[3];          /* 0x429F90 column x offsets for show_back_col */
extern const WORD   g_col_x_wipe[3];          /* 0x429F98 column x offsets for chr_wipe_col */
extern const WORD   g_dither4x4[16];          /* 0x429FA0 4x4 ordered dither byte offsets */
extern const WORD   g_col_x_fade[3];          /* 0x429FC8 column x offsets for chr_fade_b */
extern const WORD   g_col_x_blinds[3];        /* 0x429FD0 column x offsets for chr_blinds_col */
extern const WORD   g_chr_pos_x[3];           /* 0x42E554 character slot x: 0, 320, 160 */

/* Cross-module prototypes */
void    blit_back_to_front(RECT *r);                                  /* 0x404190 */
void    rect_set(RECT *r, int l, int t, int ri, int b);               /* 0x403A70 */
void    rect_expand(RECT *r, int l, int t, int ri, int b);            /* 0x403A90 */
void    buf_fill_rect(HGLOBAL h, int x0, int y0, int x1, int y1, WORD col); /* 0x403B60 */
void    fill_buffer(HGLOBAL h);                                       /* 0x403CB0 */
void    buf_copy(HGLOBAL dst, HGLOBAL src);                           /* 0x403D00 */
void    weather_set_palette(void);                                    /* 0x405F80 */
void    weather_redraw(void);                                         /* 0x4165D0 */
void    blood_slash(int mode);                                        /* 0x4086A0 */
void    lf2_read_header(HGLOBAL h, Lf2Header *hdr);                   /* 0x40BC90 */
int     lf2_draw(HGLOBAL dst, HGLOBAL lf2, short x, short y, int pal_base); /* 0x40BCC0 */
HGLOBAL pak_load(const char *name, DWORD *len, int pak);              /* 0x40C6B0 */
int     album_add(int mode);                                          /* 0x410930 */
int     album_save(void);                                             /* 0x4108F0 */
void    str_format(char *dst, const char *fmt, ...);                  /* 0x41DD20 */

/* Internal forward declarations */
void pal_crossfade(PALETTEENTRY *from, PALETTEENTRY *to, int units);
void pal_fade_from_black(short units);
void pal_fade_to_black(short units);
void pal_fade_dim_to_black(int units);
void pal_restore(void);
void pal_set_black(void);
void pal_scale(short scale, short white);
void pal_scale_all(short scale, short white);
void chr_pal_gc(void);
void chr_pal_lock(int lock);
void chr_palette(PALETTEENTRY *dst, int char_group);
void chr_compact_order(void);
void show_back(void);
void show_back_col(BYTE slot);

/* =========================================================================
 * Palette core & helpers
 * ========================================================================= */

/* 0x40E770: set a single PALETTEENTRY (r, g, b, peFlags = PC_RESERVED) */
void pal_set_entry(PALETTEENTRY *pe, BYTE r, BYTE g, BYTE b)
{
    pe->peRed   = r;
    pe->peGreen = g;
    pe->peBlue  = b;
    pe->peFlags = PC_RESERVED;
}

/* 0x403430: initialise the 8 fixed text/UI colours at 0xE4..0xEB in g_pal_default (0x428948..0x428964) */
void pal_set_text_colors(void)
{
    pal_set_entry(&g_pal_default[0xE4], 0x00, 0x00, 0x00); /* black / shadow */
    pal_set_entry(&g_pal_default[0xE5], 0xFF, 0xFF, 0xFF); /* white / normal text */
    pal_set_entry(&g_pal_default[0xE6], 127,  127,  127);  /* overwritten immediately below */
    pal_set_entry(&g_pal_default[0xE6], 159,  159,  159);  /* grey / dimmed menu item */
    pal_set_entry(&g_pal_default[0xE7],  63,   63,   63);  /* dark grey / disabled item */
    pal_set_entry(&g_pal_default[0xE8], 0xFF, 0x00, 0x00); /* red / cursor */
    pal_set_entry(&g_pal_default[0xE9], 0x00, 127,  0xFF); /* sky blue */
    pal_set_entry(&g_pal_default[0xEA], 0x00, 0xFF, 0x00); /* green */
    pal_set_entry(&g_pal_default[0xEB], 0xFF, 0xFF, 0x00); /* yellow */
}

/* 0x4039E0: copy all 236 palette entries from src to dst, setting peFlags = PC_RESERVED on both */
void pal_copy_all(PALETTEENTRY *dst, PALETTEENTRY *src)
{
    int i;
    for (i = 0; i < PAL_COUNT; i++) {
        dst[i].peRed   = src[i].peRed;
        dst[i].peGreen = src[i].peGreen;
        dst[i].peBlue  = src[i].peBlue;
        src[i].peFlags = PC_RESERVED;
        dst[i].peFlags = PC_RESERVED;
    }
}

/* 0x403A20: copy count palette entries starting at start from src to dst with peFlags = PC_RESERVED */
void pal_copy_range(PALETTEENTRY *dst, PALETTEENTRY *src, int start, int count)
{
    int i;
    if (count <= 0)
        return;
    for (i = start; i < start + count; i++) {
        dst[i].peRed   = src[i].peRed;
        dst[i].peGreen = src[i].peGreen;
        dst[i].peBlue  = src[i].peBlue;
        src[i].peFlags = PC_RESERVED;
        dst[i].peFlags = PC_RESERVED;
    }
}

/* 0x40FBE0: bytecode 74 / out 32: save g_pal_cur to g_pal_saved */
void pal_save(void)
{
    pal_copy_all(g_pal_saved, g_pal_cur);
}

/* 0x40FC00: bytecode 75: restore g_pal_cur from g_pal_saved */
void pal_load_saved(void)
{
    pal_copy_all(g_pal_cur, g_pal_saved);
}

/* 0x40FB30: realise g_pal_cur immediately onto the display (disp_state = DISP_NORMAL) */
void pal_restore(void)
{
    pal_copy_all(g_pal_disp, g_pal_cur);
    AnimatePalette(g_hpal, 0, PAL_COUNT, g_pal_disp);
    if (g_bpp > 8)
        blit_back_to_front(NULL);
    g_disp_state = DISP_NORMAL;
}

/* 0x40FB80: bytecode 71: zero RGB of all 236 display palette entries immediately (disp_state = DISP_BLACK) */
void pal_set_black(void)
{
    int i;
    for (i = 0; i < PAL_COUNT; i++) {
        g_pal_disp[i].peRed   = 0;
        g_pal_disp[i].peGreen = 0;
        g_pal_disp[i].peBlue  = 0;
    }
    AnimatePalette(g_hpal, 0, PAL_COUNT, g_pal_disp);
    if (g_bpp > 8)
        blit_back_to_front(NULL);
    g_disp_state = DISP_BLACK;
}

/* 0x40F230: scale/whiten entries 0x00..0xE3 (keeping text palette 0xE4..0xEB intact), animate & blit */
void pal_scale(short scale, short white)
{
    int i, v;
    for (i = 0; i < 228; i++) {
        v = (scale * g_pal_cur[i].peRed) / g_pal_steps;
        if (white)
            v += (white * (255 - v)) / g_pal_steps;
        g_pal_disp[i].peRed = (BYTE)v;

        v = (scale * g_pal_cur[i].peGreen) / g_pal_steps;
        if (white)
            v += (white * (255 - v)) / g_pal_steps;
        g_pal_disp[i].peGreen = (BYTE)v;

        v = (scale * g_pal_cur[i].peBlue) / g_pal_steps;
        if (white)
            v += (white * (255 - v)) / g_pal_steps;
        g_pal_disp[i].peBlue = (BYTE)v;
    }
    for (i = 228; i < PAL_COUNT; i++) {
        g_pal_disp[i].peRed   = g_pal_cur[i].peRed;
        g_pal_disp[i].peGreen = g_pal_cur[i].peGreen;
        g_pal_disp[i].peBlue  = g_pal_cur[i].peBlue;
    }
    AnimatePalette(g_hpal, 0, PAL_COUNT, g_pal_disp);
    if (g_bpp > 8)
        blit_back_to_front(NULL);
}

/* 0x40F360: scale/whiten all 236 palette entries (0x00..0xEB), animate & blit if > 8 bpp */
void pal_scale_all(short scale, short white)
{
    int i, v;
    for (i = 0; i < PAL_COUNT; i++) {
        v = (scale * g_pal_cur[i].peRed) / g_pal_steps;
        if (white)
            v += (white * (255 - v)) / g_pal_steps;
        g_pal_disp[i].peRed = (BYTE)v;

        v = (scale * g_pal_cur[i].peGreen) / g_pal_steps;
        if (white)
            v += (white * (255 - v)) / g_pal_steps;
        g_pal_disp[i].peGreen = (BYTE)v;

        v = (scale * g_pal_cur[i].peBlue) / g_pal_steps;
        if (white)
            v += (white * (255 - v)) / g_pal_steps;
        g_pal_disp[i].peBlue = (BYTE)v;
    }
    AnimatePalette(g_hpal, 0, PAL_COUNT, g_pal_disp);
    if (g_bpp > 8)
        blit_back_to_front(NULL);
}

/* 0x40F460: scale/whiten all 236 entries and animate palette without triggering a >8 bpp blit */
void pal_whiten(short scale, short white)
{
    int i, v;
    for (i = 0; i < PAL_COUNT; i++) {
        v = (scale * g_pal_cur[i].peRed) / g_pal_steps;
        if (white)
            v += (white * (255 - v)) / g_pal_steps;
        g_pal_disp[i].peRed = (BYTE)v;

        v = (scale * g_pal_cur[i].peGreen) / g_pal_steps;
        if (white)
            v += (white * (255 - v)) / g_pal_steps;
        g_pal_disp[i].peGreen = (BYTE)v;

        v = (scale * g_pal_cur[i].peBlue) / g_pal_steps;
        if (white)
            v += (white * (255 - v)) / g_pal_steps;
        g_pal_disp[i].peBlue = (BYTE)v;
    }
    AnimatePalette(g_hpal, 0, PAL_COUNT, g_pal_disp);
}

/* =========================================================================
 * Palette colour filter
 * ========================================================================= */

/* 0x406160: bytecode 46/48: apply colour filter to g_pal_base[0..227] into g_pal_cur and g_pal_bg.
 * filter: 0 none, 1 sepia, 2 red mono, 3 green mono, 4 blue mono, 5 negative, 6 dark (2/3).
 * If fade != 0, crossfades from g_pal_cur to the filtered palette over 800 ms. */
void pal_apply_filter(BYTE filter, BYTE fade)
{
    PALETTEENTRY tmp[PAL_COUNT];
    int i, y;

    pal_copy_all(tmp, g_pal_base);
    switch (filter) {
    case 0:
        break;
    case 1: /* sepia */
        for (i = 0; i < 228; i++) {
            y = (tmp[i].peGreen * 59 + tmp[i].peBlue * 11 + tmp[i].peRed * 30 + 50) / 100;
            tmp[i].peRed   = (BYTE)(y * 255 / 255);
            tmp[i].peGreen = (BYTE)(y * 230 / 255);
            tmp[i].peBlue  = (BYTE)(y * 150 / 255);
        }
        break;
    case 2: /* red monochrome */
        for (i = 0; i < 228; i++) {
            y = (tmp[i].peGreen * 59 + tmp[i].peBlue * 11 + tmp[i].peRed * 30 + 50) / 100;
            tmp[i].peRed   = (BYTE)y;
            tmp[i].peGreen = 0;
            tmp[i].peBlue  = 0;
        }
        break;
    case 3: /* green monochrome */
        for (i = 0; i < 228; i++) {
            y = (tmp[i].peGreen * 59 + tmp[i].peBlue * 11 + tmp[i].peRed * 30 + 50) / 100;
            tmp[i].peRed   = 0;
            tmp[i].peGreen = (BYTE)y;
            tmp[i].peBlue  = 0;
        }
        break;
    case 4: /* blue monochrome */
        for (i = 0; i < 228; i++) {
            y = (tmp[i].peGreen * 59 + tmp[i].peBlue * 11 + tmp[i].peRed * 30 + 50) / 100;
            tmp[i].peRed   = 0;
            tmp[i].peGreen = 0;
            tmp[i].peBlue  = (BYTE)y;
        }
        break;
    case 5: /* negative */
        for (i = 0; i < 228; i++) {
            tmp[i].peRed   = (BYTE)(255 - tmp[i].peRed);
            tmp[i].peGreen = (BYTE)(255 - tmp[i].peGreen);
            tmp[i].peBlue  = (BYTE)(255 - tmp[i].peBlue);
        }
        break;
    case 6: /* darkened 2/3 */
        for (i = 0; i < 228; i++) {
            tmp[i].peRed   = (BYTE)(tmp[i].peRed   * 10 / 15);
            tmp[i].peGreen = (BYTE)(tmp[i].peGreen * 10 / 15);
            tmp[i].peBlue  = (BYTE)(tmp[i].peBlue  * 10 / 15);
        }
        break;
    default:
        g_color_filter = filter;
        return;
    }
    if (fade)
        pal_crossfade(g_pal_cur, tmp, 1);
    pal_copy_range(g_pal_cur, tmp, 0, 228);
    pal_copy_range(g_pal_bg, tmp, 0, 228);
    g_color_filter = filter;
}

/* =========================================================================
 * Palette fades & dimming
 * ========================================================================= */

/* 0x40E6D0: fade any display state (normal / white / dim) to black over units x 800 ms */
void pal_fade_any_to_black(int units)
{
    PALETTEENTRY saved[PAL_COUNT];
    int i;

    if (g_disp_state == DISP_NORMAL) {
        pal_fade_to_black((short)units);
    } else if (g_disp_state == DISP_WHITE) {
        pal_copy_all(saved, g_pal_cur);
        for (i = 0; i < PAL_COUNT; i++) {
            g_pal_cur[i].peRed   = 0xFF;
            g_pal_cur[i].peGreen = 0xFF;
            g_pal_cur[i].peBlue  = 0xFF;
        }
        pal_fade_to_black((short)units);
        pal_copy_all(g_pal_cur, saved);
    } else if (g_disp_state == DISP_DIM) {
        pal_fade_dim_to_black(units);
    } else {
        pal_set_black();
    }
}

/* 0x40E790: crossfade entries 0x00..0xE3 from -> to over units x 800 ms (respects DISP_DIM) */
void pal_crossfade(PALETTEENTRY *from, PALETTEENTRY *to, int units)
{
    BYTE saved_weather;
    DWORD t0, total_ms, elapsed;
    int running, prev_step, step, inv, i, r, g, b;

    if (g_skip == 1 || !units || (g_auto_skip == 1 && g_can_skip == 1)) {
        pal_copy_all(g_pal_cur, to);
        pal_restore();
        return;
    }

    if (g_bpp > 8) {
        g_in_transition = 1;
        saved_weather = g_weather;
        if (g_weather) {
            g_weather_erase = 1;
            weather_redraw();
        }
    } else {
        saved_weather = 0;
    }

    prev_step = 0;
    running = 1;
    total_ms = (DWORD)(units * 800);
    t0 = GetTickCount();
    do {
        elapsed = GetTickCount() - t0;
        if (g_skip)
            elapsed = total_ms;
        if ((int)elapsed >= (int)total_ms) {
            running = 0;
            elapsed = total_ms;
        }
        step = (int)(g_pal_steps * elapsed) / (int)total_ms;
        if (prev_step != step || !running) {
            if (saved_weather) {
                g_weather_draw_only = 1;
                g_weather = saved_weather;
                weather_redraw();
            }
            inv = g_pal_steps - step;
            for (i = 0; i < 228; i++) {
                r = (inv * from[i].peRed   + step * to[i].peRed)   / g_pal_steps;
                g = (inv * from[i].peGreen + step * to[i].peGreen) / g_pal_steps;
                b = (inv * from[i].peBlue  + step * to[i].peBlue)  / g_pal_steps;
                if (g_disp_state == DISP_DIM) {
                    r = (r * 10) / 15;
                    g = (g * 10) / 15;
                    b = (b * 10) / 15;
                }
                g_pal_disp[i].peRed   = (BYTE)r;
                g_pal_disp[i].peGreen = (BYTE)g;
                g_pal_disp[i].peBlue  = (BYTE)b;
            }
            AnimatePalette(g_hpal, 0, PAL_COUNT, g_pal_disp);
            if (g_bpp > 8)
                blit_back_to_front(NULL);
            if (saved_weather) {
                g_weather_erase = 1;
                g_weather = saved_weather;
                weather_redraw();
            }
        }
        prev_step = step;
        pump_messages();
    } while (running);

    if (saved_weather) {
        g_weather_draw_only = 1;
        g_weather = saved_weather;
        weather_redraw();
    }
    g_in_transition = 0;
}

/* 0x40EB40: bytecode 7B: fade from black to dimmed (2/3 brightness on 0x00..0xE3) */
void pal_fade_black_to_dim(int units)
{
    PALETTEENTRY saved[PAL_COUNT];
    int i;

    if (g_disp_state != DISP_BLACK)
        return;
    pal_copy_all(saved, g_pal_cur);
    for (i = 0; i < 228; i++) {
        g_pal_cur[i].peRed   = (BYTE)(g_pal_cur[i].peRed   * 10 / 15);
        g_pal_cur[i].peGreen = (BYTE)(g_pal_cur[i].peGreen * 10 / 15);
        g_pal_cur[i].peBlue  = (BYTE)(g_pal_cur[i].peBlue  * 10 / 15);
    }
    if (g_skip != 1 && (g_auto_skip != 1 || g_can_skip != 1))
        pal_fade_from_black((short)units);
    else
        pal_restore();
    pal_copy_all(g_pal_cur, saved);
    g_disp_state = DISP_DIM;
}

/* 0x40EC20: bytecode 7C: fade from dimmed (2/3 brightness) to black */
void pal_fade_dim_to_black(int units)
{
    PALETTEENTRY saved[PAL_COUNT];
    int i;

    if (g_disp_state == DISP_BLACK)
        return;
    pal_copy_all(saved, g_pal_cur);
    for (i = 0; i < 228; i++) {
        g_pal_cur[i].peRed   = (BYTE)(g_pal_cur[i].peRed   * 10 / 15);
        g_pal_cur[i].peGreen = (BYTE)(g_pal_cur[i].peGreen * 10 / 15);
        g_pal_cur[i].peBlue  = (BYTE)(g_pal_cur[i].peBlue  * 10 / 15);
    }
    if (g_skip != 1 && (g_auto_skip != 1 || g_can_skip != 1))
        pal_fade_to_black((short)units);
    else
        pal_set_black();
    pal_copy_all(g_pal_cur, saved);
    g_disp_state = DISP_BLACK;
}

/* 0x40ED00: bytecode 7A: dim entries 0x00..0xE3 from full to 2/3 over 300 ms */
void pal_dim(void)
{
    BYTE saved_weather;
    DWORD t0;
    int i, running, prev_step, elapsed, step;

    if (g_disp_state != DISP_NORMAL && g_disp_state != DISP_WHITE)
        return;
    for (i = 228; i < PAL_COUNT; i++) {
        g_pal_disp[i].peRed   = g_pal_cur[i].peRed;
        g_pal_disp[i].peGreen = g_pal_cur[i].peGreen;
        g_pal_disp[i].peBlue  = g_pal_cur[i].peBlue;
    }
    if (g_skip != 1 && (g_auto_skip != 1 || g_can_skip != 1)) {
        if (g_bpp > 8) {
            g_in_transition = 1;
            saved_weather = g_weather;
            if (g_weather) {
                g_weather_erase = 1;
                weather_redraw();
            }
        } else {
            saved_weather = 0;
        }
        running = 1;
        prev_step = g_pal_steps;
        t0 = GetTickCount();
        do {
            elapsed = (int)(GetTickCount() - t0);
            if (g_skip)
                elapsed = 300;
            if (elapsed >= 300) {
                elapsed = 300;
                running = 0;
            }
            step = (g_pal_steps * (900 - elapsed) / 300) / 3;
            if (prev_step != step || !running) {
                if (saved_weather) {
                    g_weather = saved_weather;
                    g_weather_draw_only = 1;
                    weather_redraw();
                }
                for (i = 0; i < 228; i++) {
                    g_pal_disp[i].peRed   = (BYTE)((step * g_pal_cur[i].peRed)   / g_pal_steps);
                    g_pal_disp[i].peGreen = (BYTE)((step * g_pal_cur[i].peGreen) / g_pal_steps);
                    g_pal_disp[i].peBlue  = (BYTE)((step * g_pal_cur[i].peBlue)  / g_pal_steps);
                }
                AnimatePalette(g_hpal, 0, PAL_COUNT, g_pal_disp);
                if (g_bpp > 8)
                    blit_back_to_front(NULL);
                if (saved_weather) {
                    g_weather_erase = 1;
                    g_weather = saved_weather;
                    weather_redraw();
                }
            }
            prev_step = step;
            pump_messages();
        } while (running);
        if (saved_weather) {
            g_weather_draw_only = 1;
            g_weather = saved_weather;
            weather_redraw();
        }
        g_in_transition = 0;
    } else {
        pal_scale((short)(g_pal_steps * 10 / 15), 0);
    }
    g_disp_state = DISP_DIM;
}

/* 0x40EFA0: bytecode 79: undim entries 0x00..0xE3 from 2/3 to full over 300 ms */
void pal_undim(void)
{
    BYTE saved_weather;
    DWORD t0;
    int i, running, prev_step, elapsed, step;

    if (g_disp_state != DISP_DIM)
        return;
    for (i = 228; i < PAL_COUNT; i++) {
        g_pal_disp[i].peRed   = g_pal_cur[i].peRed;
        g_pal_disp[i].peGreen = g_pal_cur[i].peGreen;
        g_pal_disp[i].peBlue  = g_pal_cur[i].peBlue;
    }
    if (g_skip != 1 && (g_auto_skip != 1 || g_can_skip != 1)) {
        if (g_bpp > 8) {
            g_in_transition = 1;
            saved_weather = g_weather;
            if (g_weather) {
                g_weather_erase = 1;
                weather_redraw();
            }
        } else {
            saved_weather = 0;
        }
        running = 1;
        prev_step = g_pal_steps * 10 / 15;
        t0 = GetTickCount();
        do {
            elapsed = (int)(GetTickCount() - t0);
            if (g_skip)
                elapsed = 300;
            if (elapsed >= 300) {
                elapsed = 300;
                running = 0;
            }
            step = (g_pal_steps * (elapsed + 600) / 300) / 3;
            if (prev_step != step || !running) {
                if (saved_weather) {
                    g_weather = saved_weather;
                    g_weather_draw_only = 1;
                    weather_redraw();
                }
                for (i = 0; i < 228; i++) {
                    g_pal_disp[i].peRed   = (BYTE)((step * g_pal_cur[i].peRed)   / g_pal_steps);
                    g_pal_disp[i].peGreen = (BYTE)((step * g_pal_cur[i].peGreen) / g_pal_steps);
                    g_pal_disp[i].peBlue  = (BYTE)((step * g_pal_cur[i].peBlue)  / g_pal_steps);
                }
                AnimatePalette(g_hpal, 0, PAL_COUNT, g_pal_disp);
                if (g_bpp > 8)
                    blit_back_to_front(NULL);
                if (saved_weather) {
                    g_weather_erase = 1;
                    g_weather = saved_weather;
                    weather_redraw();
                }
            }
            prev_step = step;
            pump_messages();
        } while (running);
        if (saved_weather) {
            g_weather_draw_only = 1;
            g_weather = saved_weather;
            weather_redraw();
        }
        g_in_transition = 0;
    } else {
        pal_restore();
    }
    g_disp_state = DISP_NORMAL;
}

#ifdef PORT_EXTRAS
int g_port_fade_skip = 0;
static int s_cut_level = 0;     /* brightness a cut fade-in had reached; the next fade-out starts there */
#endif

/* 0x40F550: bytecode 73: fade palette from black to normal over units x 800 ms */
void pal_fade_from_black(short units)
{
    BYTE saved_weather;
    DWORD t0, total_ms, elapsed;
    int running, prev_step, step;

    if (g_disp_state == DISP_NORMAL)
        return;
    if (g_skip != 1 && units && (g_auto_skip != 1 || g_can_skip != 1)) {
        if (g_bpp > 8) {
            g_in_transition = 1;
            saved_weather = g_weather;
            if (g_weather) {
                g_weather_erase = 1;
                weather_redraw();
            }
        } else {
            saved_weather = 0;
        }
        running = 1;
        prev_step = 0;
        total_ms = (DWORD)(units * 800);
        t0 = GetTickCount();
        do {
            elapsed = GetTickCount() - t0;
            if (g_skip)
                elapsed = total_ms;
            if ((int)elapsed >= (int)total_ms) {
                elapsed = total_ms;
                running = 0;
            }
            step = (int)(elapsed * g_pal_steps) / (int)total_ms;
            if (prev_step != step || !running) {
                if (saved_weather) {
                    g_weather_draw_only = 1;
                    g_weather = saved_weather;
                    weather_redraw();
                    pal_scale_all((short)step, 0);
                    g_weather = saved_weather;
                    g_weather_erase = 1;
                    weather_redraw();
                } else {
                    pal_scale_all((short)step, 0);
                }
            }
            prev_step = step;
            pump_messages();
        } while (running && !FADE_CUT());
#ifdef PORT_EXTRAS
        s_cut_level = running ? step : 0;
#endif
        if (saved_weather) {
            g_weather_draw_only = 1;
            g_weather = saved_weather;
            weather_redraw();
        }
        g_in_transition = 0;
    } else {
        pal_restore();
    }
    g_disp_state = DISP_NORMAL;
}

/* 0x40F6C0: bytecode 72: fade palette from normal to black over units x 800 ms */
void pal_fade_to_black(short units)
{
    BYTE saved_weather;
    DWORD t0, total_ms, elapsed;
    int running, prev_step, step;

    if (g_disp_state == DISP_BLACK)
        return;
    if (g_skip != 1 && units && (g_auto_skip != 1 || g_can_skip != 1)) {
        if (g_bpp > 8) {
            g_in_transition = 1;
            saved_weather = g_weather;
            if (g_weather) {
                g_weather_erase = 1;
                weather_redraw();
            }
        } else {
            saved_weather = 0;
        }
        running = 1;
        prev_step = g_pal_steps;
        total_ms = (DWORD)(units * 800);
        t0 = GetTickCount();
#ifdef PORT_EXTRAS
        if (s_cut_level)
            t0 -= total_ms * (DWORD)(g_pal_steps - s_cut_level) / (DWORD)g_pal_steps;
        s_cut_level = 0;
#endif
        do {
            elapsed = GetTickCount() - t0;
            if (g_skip)
                elapsed = total_ms;
            if ((int)elapsed >= (int)total_ms) {
                elapsed = total_ms;
                running = 0;
            }
            step = (int)(g_pal_steps * (total_ms - elapsed)) / (int)total_ms;
            if (prev_step != step || !running) {
                if (saved_weather) {
                    g_weather_draw_only = 1;
                    g_weather = saved_weather;
                    weather_redraw();
                    pal_scale_all((short)step, 0);
                    g_weather = saved_weather;
                    g_weather_erase = 1;
                    weather_redraw();
                } else {
                    pal_scale_all((short)step, 0);
                }
            }
            prev_step = step;
            pump_messages();
        } while (running && !FADE_CUT());
        if (running)
            pal_scale_all(0, 0);
        if (saved_weather) {
            g_weather_draw_only = 1;
            g_weather = saved_weather;
            weather_redraw();
        }
        g_in_transition = 0;
    } else {
        pal_set_black();
    }
    g_disp_state = DISP_BLACK;
}

/* 0x40F830: bytecode 78: fade palette from white to normal over units x 800 ms */
void pal_fade_from_white(short units)
{
    BYTE saved_weather;
    DWORD t0, total_ms, elapsed;
    int running, prev_step, step;

    if (g_disp_state == DISP_NORMAL)
        return;
    if (g_skip != 1 && units && (g_auto_skip != 1 || g_can_skip != 1)) {
        if (g_bpp > 8) {
            g_in_transition = 1;
            saved_weather = g_weather;
            if (g_weather) {
                g_weather_erase = 1;
                weather_redraw();
            }
        } else {
            saved_weather = 0;
        }
        running = 1;
        prev_step = g_pal_steps;
        total_ms = (DWORD)(units * 800);
        t0 = GetTickCount();
        do {
            elapsed = GetTickCount() - t0;
            if (g_skip)
                elapsed = total_ms;
            if ((int)elapsed >= (int)total_ms) {
                elapsed = total_ms;
                running = 0;
            }
            step = (int)(g_pal_steps * (total_ms - elapsed)) / (int)total_ms;
            if (prev_step != step || !running) {
                if (saved_weather) {
                    g_weather_draw_only = 1;
                    g_weather = saved_weather;
                    weather_redraw();
                    pal_scale_all((short)g_pal_steps, (short)step);
                    g_weather = saved_weather;
                    g_weather_erase = 1;
                    weather_redraw();
                } else {
                    pal_scale_all((short)g_pal_steps, (short)step);
                }
            }
            prev_step = step;
            pump_messages();
        } while (running && !FADE_CUT());
        if (running)
            pal_restore();
        if (saved_weather) {
            g_weather_draw_only = 1;
            g_weather = saved_weather;
            weather_redraw();
        }
        g_in_transition = 0;
    } else {
        pal_restore();
    }
    g_disp_state = DISP_NORMAL;
}

/* 0x40F9B0: bytecode 77: fade palette from normal to white over units x 800 ms */
void pal_fade_to_white(short units)
{
    BYTE saved_weather;
    DWORD t0, total_ms, elapsed;
    int running, prev_step, step;

    if (g_disp_state == DISP_WHITE)
        return;
    if (g_skip != 1 && units && (g_auto_skip != 1 || g_can_skip != 1)) {
        if (g_bpp > 8) {
            g_in_transition = 1;
            saved_weather = g_weather;
            if (g_weather) {
                g_weather_erase = 1;
                weather_redraw();
            }
        } else {
            saved_weather = 0;
        }
        running = 1;
        prev_step = 0;
        total_ms = (DWORD)(units * 800);
        t0 = GetTickCount();
        do {
            elapsed = GetTickCount() - t0;
            if (g_skip)
                elapsed = total_ms;
            if ((int)elapsed >= (int)total_ms) {
                elapsed = total_ms;
                running = 0;
            }
            step = (int)(elapsed * g_pal_steps) / (int)total_ms;
            if (prev_step != step || !running) {
                if (saved_weather) {
                    g_weather_draw_only = 1;
                    g_weather = saved_weather;
                    weather_redraw();
                    pal_scale_all((short)g_pal_steps, (short)step);
                    g_weather = saved_weather;
                    g_weather_erase = 1;
                    weather_redraw();
                } else {
                    pal_scale_all((short)g_pal_steps, (short)step);
                }
            }
            prev_step = step;
            pump_messages();
        } while (running && !FADE_CUT());
        if (running)
            pal_scale_all((short)g_pal_steps, (short)g_pal_steps);
        if (saved_weather) {
            g_weather_draw_only = 1;
            g_weather = saved_weather;
            weather_redraw();
        }
        g_in_transition = 0;
    } else {
        pal_scale_all(0, (short)g_pal_steps);
    }
    g_disp_state = DISP_WHITE;
}

/* 0x41EE80: staff roll fade from white over units x 800 ms via pal_scale (keeps 0xE4..0xEB intact) */
void staff_fade_from_white(short units)
{
    BYTE saved_weather;
    DWORD t0, total_ms, elapsed;
    int running, prev_step, step;

    if (g_disp_state == DISP_NORMAL)
        return;
    if (g_skip != 1 && units && (g_auto_skip != 1 || g_can_skip != 1)) {
        if (g_bpp > 8) {
            g_in_transition = 1;
            saved_weather = g_weather;
            if (g_weather) {
                g_weather_erase = 1;
                weather_redraw();
            }
        } else {
            saved_weather = 0;
        }
        running = 1;
        prev_step = g_pal_steps;
        total_ms = (DWORD)(units * 800);
        t0 = GetTickCount();
        do {
            elapsed = GetTickCount() - t0;
            if ((int)elapsed > (int)total_ms) {
                elapsed = total_ms;
                running = 0;
            }
            step = (int)(g_pal_steps * (total_ms - elapsed)) / (int)total_ms;
            if (prev_step != step || !running) {
                if (saved_weather) {
                    g_weather_draw_only = 1;
                    g_weather = saved_weather;
                    weather_redraw();
                    pal_scale((short)g_pal_steps, (short)step);
                    g_weather = saved_weather;
                    g_weather_erase = 1;
                    weather_redraw();
                } else {
                    pal_scale((short)g_pal_steps, (short)step);
                }
            }
            prev_step = step;
            pump_messages();
        } while (running);
        if (saved_weather) {
            g_weather_draw_only = 1;
            g_weather = saved_weather;
            weather_redraw();
        }
        g_in_transition = 0;
    } else {
        pal_restore();
    }
    g_disp_state = DISP_NORMAL;
}

/* 0x41EFF0: staff roll fade to white over units x 800 ms via pal_scale (keeps 0xE4..0xEB intact) */
void staff_fade_to_white(short units)
{
    BYTE saved_weather;
    DWORD t0, total_ms, elapsed;
    int running, prev_step, step;

    if (g_disp_state == DISP_WHITE)
        return;
    if (g_skip != 1 && units && (g_auto_skip != 1 || g_can_skip != 1)) {
        if (g_bpp > 8) {
            g_in_transition = 1;
            saved_weather = g_weather;
            if (g_weather) {
                g_weather_erase = 1;
                weather_redraw();
            }
        } else {
            saved_weather = 0;
        }
        running = 1;
        prev_step = 0;
        total_ms = (DWORD)(units * 800);
        t0 = GetTickCount();
        do {
            elapsed = GetTickCount() - t0;
            if ((int)elapsed > (int)total_ms) {
                elapsed = total_ms;
                running = 0;
            }
            step = (int)(elapsed * g_pal_steps) / (int)total_ms;
            if (prev_step != step || !running) {
                if (saved_weather) {
                    g_weather_draw_only = 1;
                    g_weather = saved_weather;
                    weather_redraw();
                    pal_scale((short)g_pal_steps, (short)step);
                    g_weather = saved_weather;
                    g_weather_erase = 1;
                    weather_redraw();
                } else {
                    pal_scale((short)g_pal_steps, (short)step);
                }
            }
            prev_step = step;
            pump_messages();
        } while (running);
        if (saved_weather) {
            g_weather_draw_only = 1;
            g_weather = saved_weather;
            weather_redraw();
        }
        g_in_transition = 0;
    } else {
        pal_scale(0, (short)g_pal_steps);
    }
    g_disp_state = DISP_WHITE;
}

/* =========================================================================
 * Backgrounds & event CGs
 * ========================================================================= */

/* 0x405E40: copy 640x480 pixels from DIB buffer src (+0x428) into raw buffer dst (BACK GRP) */
void bg_backup(HGLOBAL dst_raw, HGLOBAL src_dib)
{
    DWORD *dst = (DWORD *)mem_lock(dst_raw);
    DWORD *src = (DWORD *)((BYTE *)mem_lock(src_dib) + LVNS3_DIB_PIXELS);
    int n;

    for (n = 0; n < (LVNS3_WIDTH * LVNS3_HEIGHT) / 4; n++) /* 0x12C00 dwords */
        dst[n] = src[n];
    mem_unlock(dst_raw);
    mem_unlock(src_dib);
}

/* 0x405EA0: copy 640x480 pixels from raw buffer src (BACK GRP) back into DIB buffer dst (+0x428) */
void bg_restore(HGLOBAL dst_dib, HGLOBAL src_raw)
{
    DWORD *dst = (DWORD *)((BYTE *)mem_lock(dst_dib) + LVNS3_DIB_PIXELS);
    DWORD *src = (DWORD *)mem_lock(src_raw);
    int n;

    for (n = 0; n < (LVNS3_WIDTH * LVNS3_HEIGHT) / 4; n++) /* 0x12C00 dwords */
        dst[n] = src[n];
    mem_unlock(dst_dib);
    mem_unlock(src_raw);
}

/* 0x405F00: copy 320x480 vertical strip at x_off (0 / 160 / 320) from raw buffer to DIB buffer */
void bg_restore_col(HGLOBAL dst_dib, HGLOBAL src_raw, short x_off)
{
    DWORD *dst = (DWORD *)((BYTE *)mem_lock(dst_dib) + LVNS3_DIB_PIXELS + x_off);
    DWORD *src = (DWORD *)((BYTE *)mem_lock(src_raw) + x_off);
    int row, col;

    for (row = 0; row < LVNS3_HEIGHT; row++) {
        for (col = 0; col < 80; col++) /* 80 dwords = 320 pixels */
            *dst++ = *src++;
        dst += 80; /* skip remaining 320 pixels of 640-pixel stride */
        src += 80;
    }
    mem_unlock(dst_dib);
    mem_unlock(src_raw);
}

/* 0x405DD0: bytecode 3F: clear character state and fill back buffer with palette index colour */
void screen_fill(WORD colour)
{
    int i;
    for (i = 0; i < 6; i++) {
        g_chr_order[i] = 0xFFFF;
        g_chr_id[i]    = 0xFFFF;
    }
    chr_pal_lock(0);
    g_chr_pal_slot[1] = 0xFFFFFFFF;
    g_chr_pal_slot[0] = 0xFFFFFFFF;
    buf_fill_rect(g_back_buffer, 0, 0, LVNS3_WIDTH - 1, LVNS3_HEIGHT - 1, colour);
    pal_copy_range(g_pal_base, g_pal_cur, 0, 124);
}

/* 0x405DB0: bytecode 3E: free cached raw background handle g_bg_buf (BACK GRP) */
void bg_free(void)
{
    handle_free(&g_bg_buf);
    g_bg_stored = 0xFF;
}

/* 0x405930: load background S%02d%c.LF2 (or special solid/effect IDs 0, 251..254) into g_back_buffer */
void bg_load(BYTE id)
{
    char name[32];
    HGLOBAL h;
    DWORD len;
    int i;
    short scene;

    pal_copy_all(g_pal_prev, g_pal_cur);
    g_cg_v = 0xFF;
    g_cg_h = 0xFF;
    for (i = 0; i < 6; i++) {
        g_chr_order[i] = 0xFFFF;
        g_chr_id[i]    = 0xFFFF;
    }
    g_chr_pal_slot[1] = 0xFFFFFFFF;
    g_chr_pal_slot[0] = 0xFFFFFFFF;
    g_color_filter = 0;
    g_bg_stored = id;
    if (g_bg_buf)
        handle_free(&g_bg_buf);

    if (id == 0) {
        g_pal_cur[0].peRed   = 0x00;
        g_pal_cur[0].peGreen = 0x00;
        g_pal_cur[0].peBlue  = 0x00;
        screen_fill(0);
    } else if (id == 254) {
        g_pal_cur[0].peRed   = 0xFF;
        g_pal_cur[0].peGreen = 0xFF;
        g_pal_cur[0].peBlue  = 0xFF;
        screen_fill(0);
    } else if (id == 253) {
        g_pal_cur[0].peRed   = 0xFF;
        g_pal_cur[0].peGreen = 0x00;
        g_pal_cur[0].peBlue  = 0x00;
        screen_fill(0);
    } else if (id == 252) {
        blood_slash(0);
    } else if (id == 251) {
        g_pal_cur[0].peRed   = 0xFF;
        g_pal_cur[0].peGreen = 120;
        g_pal_cur[0].peBlue  = 0x00;
        screen_fill(0);
    } else {
        scene = (short)(id % 50);
        if (g_game_mode == 4) {
            /* Seasonal sakura bloom swap by day counter g_vars[0xAB] (0x434E0B),
             * setting next-weather g_vars[0xC9] (0x434E29) to 0 / 4 / 7 petals. */
            BYTE day = g_vars[0xAB];
            if (scene == 17 || scene == 18 || scene == 33 || scene == 34) {
                if (day <= 31)      { scene = 34; g_vars[0xC9] = 0; }
                else if (day <= 46) { scene = 17; g_vars[0xC9] = 4; }
                else if (day <= 58) { scene = 33; g_vars[0xC9] = 7; }
                else                { scene = 18; g_vars[0xC9] = 0; }
            } else if (scene == 20 || scene == 32 || scene == 35 || scene == 36) {
                if (day <= 31)      { scene = 36; g_vars[0xC9] = 0; }
                else if (day <= 46) { scene = 32; g_vars[0xC9] = 4; }
                else if (day <= 58) { scene = 20; g_vars[0xC9] = 7; }
                else                { scene = 35; g_vars[0xC9] = 0; }
            }
        }
        str_format(name, "S%02d%c.LF2", scene, g_bg_time_suffix[id / 50]);
        h = pak_load(name, &len, 0);
        fill_buffer(g_back_buffer);
        lf2_draw(g_back_buffer, h, 0, 0, 0);
        handle_free(&h);
        weather_set_palette();
    }

    g_bg_buf = mem_alloc(LVNS3_WIDTH * LVNS3_HEIGHT, "BACK GRP");
    bg_backup(g_bg_buf, g_back_buffer);
    g_bg_shown  = id;
    g_bg_stored = id;
    pal_copy_all(g_pal_bg, g_pal_cur);
    pal_copy_range(g_pal_base, g_pal_cur, 0, 124);
    if (g_vars[0x8E]) { /* queued colour filter (0x434DEE) */
        pal_apply_filter(g_vars[0x8E], 0);
        g_vars[0x8E] = 0;
    }
}

/* 0x405C40: bytecode 3D: erase character(s) from g_back_buffer by restoring from g_bg_buf.
 * mode: 0 all, 1 left (x=0, slots 0 & 3), 2 right (x=320, slots 1 & 4), 3 centre (x=160, all slots). */
void bg_erase(BYTE mode)
{
    int i;

    pal_copy_range(g_pal_cur, g_pal_bg, 0, 124);
    if (!g_bg_buf) {
        fill_buffer(g_back_buffer);
        return;
    }
    switch (mode) {
    case 0:
        bg_restore(g_back_buffer, g_bg_buf);
        g_bg_shown = g_bg_stored;
        for (i = 0; i < 6; i++) {
            g_chr_order[i] = 0xFFFF;
            g_chr_id[i]    = 0xFFFF;
        }
        g_chr_pal_slot[1] = 0xFFFFFFFF;
        g_chr_pal_slot[0] = 0xFFFFFFFF;
        break;
    case 1:
        bg_restore_col(g_back_buffer, g_bg_buf, 0);
        for (i = 0; i < 6; i += 3) {
            g_chr_order[i] = 0xFFFF;
            g_chr_id[i]    = 0xFFFF;
        }
        chr_pal_gc();
        break;
    case 2:
        bg_restore_col(g_back_buffer, g_bg_buf, 320);
        for (i = 1; i < 6; i += 3) {
            g_chr_order[i] = 0xFFFF;
            g_chr_id[i]    = 0xFFFF;
        }
        chr_pal_gc();
        break;
    case 3:
        bg_restore_col(g_back_buffer, g_bg_buf, 160);
        for (i = 0; i < 6; i++) {
            g_chr_order[i] = 0xFFFF;
            g_chr_id[i]    = 0xFFFF;
        }
        g_chr_pal_slot[1] = 0xFFFFFFFF;
        g_chr_pal_slot[0] = 0xFFFFFFFF;
        break;
    }
    pal_copy_range(g_pal_cur, g_pal_bg, 0, 124);
}

/* 0x40FF70: load H-event CG H%02x.LF2 into g_back_buffer and record in album */
void cg_load_h(WORD id)
{
    char name[32];
    HGLOBAL h;
    DWORD len;

    chr_pal_lock(0);
    g_chr_pal_slot[1] = 0xFFFFFFFF;
    g_chr_pal_slot[0] = 0xFFFFFFFF;
    g_vars[0xC9] = 0;
    g_bg_shown = 0xFF;
    bg_free();
    g_cg_v = 0xFF;
    if (g_cg_h == (BYTE)id)
        return;
    g_cg_h = (BYTE)id;
    g_color_filter = 0;
    fill_buffer(g_back_buffer);
    if (id) {
        str_format(name, "H%02x.LF2", id);
        h = pak_load(name, &len, 0);
        lf2_draw(g_back_buffer, h, 0, 0, 0);
        handle_free(&h);
    }
    pal_copy_range(g_pal_base, g_pal_cur, 0, 220);
    if (g_vars[0x8E]) {
        pal_apply_filter(g_vars[0x8E], 0);
        g_vars[0x8E] = 0;
    }
    if (g_game_mode == 4) {
        album_add(0);
        album_save();
    }
}

/* 0x410090: load V-event CG V%02x.LF2 into g_back_buffer.
 * IDs 0x80..0x86 load V80.LF2 and patch palette entries 210..216 from g_v80_pal (0x4277A8).
 * In-game IDs 0x11/0x12 select summer/winter uniform via g_vars[1] & 1 (0x434D61). */
void cg_load_v(WORD id)
{
    char name[32];
    HGLOBAL h;
    DWORD len;
    int i;

    chr_pal_lock(0);
    g_chr_pal_slot[1] = 0xFFFFFFFF;
    g_chr_pal_slot[0] = 0xFFFFFFFF;
    g_vars[0xC9] = 0;
    g_bg_shown = 0xFF;
    bg_free();
    g_cg_h = 0xFF;
    if (g_cg_v == (BYTE)id)
        return;
    g_cg_v = (BYTE)id;
    g_color_filter = 0;
    fill_buffer(g_back_buffer);
    if (id) {
        if (id >= 0x80 && id <= 0x86) {
            str_format(name, "V%02x.LF2", 0x80);
        } else {
            if (g_game_mode == 4 && (id == 0x11 || id == 0x12))
                id = (g_vars[1] & 1) ? 0x12 : 0x11;
            str_format(name, "V%02x.LF2", id);
        }
        h = pak_load(name, &len, 0);
        lf2_draw(g_back_buffer, h, 0, 0, 0);
        handle_free(&h);
        if (id >= 0x80 && id <= 0x86) {
            const BYTE *bgr = g_v80_pal[id - 0x80];
            for (i = 0; i < 7; i++, bgr += 3)
                pal_set_entry(&g_pal_cur[210 + i], bgr[2], bgr[1], bgr[0]);
        }
        if (g_game_mode == 4) {
            album_add(0);
            album_save();
        }
    }
    pal_copy_range(g_pal_base, g_pal_cur, 0, 220);
    if (g_vars[0x8E]) {
        pal_apply_filter(g_vars[0x8E], 0);
        g_vars[0x8E] = 0;
    }
}

/* =========================================================================
 * Character palette banks & sprite loading
 * ========================================================================= */

/* 0x421800: compact active g_chr_order[0..5] Z-order ranks to contiguous 0..n-1 */
void chr_compact_order(void)
{
    int i, active = 0, rank, found;

    for (i = 0; i < 6; i++)
        if (g_chr_order[i] != 0xFFFF)
            active++;
    if (!active)
        return;
    for (rank = 0; rank < active; ) {
        found = 0;
        for (i = 0; i < 6; i++)
            if (g_chr_order[i] == (WORD)rank)
                found++;
        if (!found) {
            for (i = 0; i < 6; i++)
                if (g_chr_order[i] > (WORD)rank && g_chr_order[i] != 0xFFFF)
                    g_chr_order[i]--;
        } else {
            rank++;
        }
    }
}

/* 0x421870: free any character palette bank slot no longer referenced by g_chr_id[0..5] */
void chr_pal_gc(void)
{
    int bank, slot, used;

    for (bank = 0; bank < 2; bank++) {
        if (g_chr_pal_slot[bank] == 0xFFFFFFFF)
            continue;
        used = 0;
        for (slot = 0; slot < 6; slot++) {
            if ((DWORD)(g_chr_id[slot] & 0xFF00) == g_chr_pal_slot[bank]) {
                used = 1;
                break;
            }
        }
        if (!used)
            g_chr_pal_slot[bank] = 0xFFFFFFFF;
    }
}

/* 0x4218C0: bytecode 7D / msg F3: snapshot (lock != 0) or clear (lock == 0) character palette banks */
void chr_pal_lock(int lock)
{
    if (lock) {
        g_chr_pal_locked[0] = g_chr_pal_slot[0];
        g_chr_pal_locked[1] = g_chr_pal_slot[1];
    } else {
        g_chr_pal_locked[0] = 0xFFFFFFFF;
        g_chr_pal_locked[1] = 0xFFFFFFFF;
    }
}

/* 0x4218F0: load 48-entry character palette (BGR triples) from CHR_PAL.DAT for char_group & time of day */
void chr_palette(PALETTEENTRY *dst, int char_group)
{
    int tod   = g_bg_shown / 50;
    int scene = g_bg_shown % 50;
    DWORD size, offset;
    const BYTE *src;
    int i;

    if (scene == 25 || ((scene == 27 || scene == 28 || scene == 37) && tod == 3))
        tod = 0;
    if (char_group < 0)
        return;
    size = mem_size(g_chr_pal);
    offset = (DWORD)((char_group * 5 + tod) * 144); /* 48 entries x 3 bytes BGR */
    if (!size || (int)(offset + 144) > (int)size)
        return;

    src = (const BYTE *)mem_lock(g_chr_pal) + offset;
    for (i = 0; i < 48; i++, src += 3) {
        dst[i].peBlue  = src[0];
        dst[i].peGreen = src[1];
        dst[i].peRed   = src[2];
    }
    mem_unlock(g_chr_pal);
}

/* 0x421560: load character sprite C%04x.LF2 into g_back_buffer at slot (0..5) and assign palette bank */
void chr_load(BYTE slot, WORD id)
{
    DWORD char_hi;
    int bank_off, found = 0;
    WORD file_id, x;
    char name[32];
    HGLOBAL h;
    DWORD len;
    Lf2Header hdr;
    int pal_idx;

    if ((BYTE)id == 0xFF)
        return;
    char_hi = id & 0xFF00;

    /* Select character palette bank (0 -> offset 0, 1 -> offset 48) in strict priority order:
     * 1) already active in bank 0/1, 2) matches locked bank 0/1 while free,
     * 3) free & unlocked bank 0/1, 4) any free bank 0/1. */
    if (g_chr_pal_slot[0] != 0xFFFFFFFF && g_chr_pal_slot[0] == char_hi) {
        bank_off = 0;  found = 1;
    } else if (g_chr_pal_slot[1] != 0xFFFFFFFF && g_chr_pal_slot[1] == char_hi) {
        bank_off = 48; found = 1;
    } else if (g_chr_pal_locked[0] == char_hi && g_chr_pal_slot[0] == 0xFFFFFFFF) {
        bank_off = 0;  found = 1; g_chr_pal_slot[0] = char_hi;
    } else if (g_chr_pal_locked[1] == char_hi && g_chr_pal_slot[1] == 0xFFFFFFFF) {
        bank_off = 48; found = 1; g_chr_pal_slot[1] = char_hi;
    } else if (g_chr_pal_locked[0] == 0xFFFFFFFF && g_chr_pal_slot[0] == 0xFFFFFFFF) {
        bank_off = 0;  found = 1; g_chr_pal_slot[0] = char_hi;
    } else if (g_chr_pal_locked[1] == 0xFFFFFFFF && g_chr_pal_slot[1] == 0xFFFFFFFF) {
        bank_off = 48; found = 1; g_chr_pal_slot[1] = char_hi;
    } else if (g_chr_pal_slot[0] == 0xFFFFFFFF) {
        bank_off = 0;  found = 1; g_chr_pal_slot[0] = char_hi;
    } else if (g_chr_pal_slot[1] == 0xFFFFFFFF) {
        bank_off = 48; found = 1; g_chr_pal_slot[1] = char_hi;
    }
    if (!found)
        return;

    /* Group 0x00 (Akari) maps to C01xx.LF2; bit 7 (0x80) selects hair ribbon via g_vars[1] & 1 */
    file_id = id;
    if (char_hi == 0) {
        file_id = (g_vars[1] & 1) ? (WORD)(id | 0x0080) : (WORD)(id & 0xFF7F);
        file_id |= 0x0100;
    }
    str_format(name, "C%04x.LF2", file_id);
    h = pak_load(name, &len, 0);
    lf2_read_header(h, &hdr);

    x = g_chr_pos_x[slot % 3];
    if ((int)(x + hdr.x + hdr.w) > LVNS3_WIDTH)
        x = (WORD)(LVNS3_WIDTH - hdr.x - hdr.w);

    pal_idx = PAL_CHR_BANK0 + bank_off;
    lf2_draw(g_back_buffer, h, x, 0, pal_idx);
    handle_free(&h);

    chr_palette(&g_pal_cur[pal_idx], id >> 8);
    pal_copy_range(g_pal_base, g_pal_cur, pal_idx, 48);
    if (g_color_filter)
        pal_apply_filter(g_color_filter, 0);

    g_chr_id[slot] = id;
    g_chr_order[slot] = 0xFFFF;
    chr_compact_order();
    g_chr_order[slot] = 5;
}

/* =========================================================================
 * Back-to-front blitting & character transitions
 * ========================================================================= */

/* 0x418BB0: bytecode 44 00 00: copy entire back buffer to front buffer and present at once */
void show_back(void)
{
    g_in_transition = 1;
    buf_copy(g_front_buffer, g_back_buffer);
    if (g_weather) {
        g_weather_draw_only = 1;
        weather_redraw();
    }
    blit_back_to_front(NULL);
    g_in_transition = 0;
}

/* 0x418C10: bytecode 44 00 n: copy 320x480 character column (slot % 3, x from g_col_x_show) at once */
void show_back_col(BYTE slot)
{
    BYTE saved_weather;
    WORD col_x;
    DWORD *dst, *src;
    int row, col;

    g_in_transition = 1;
    saved_weather = g_weather;
    if (g_weather) {
        g_weather_erase = 1;
        weather_redraw();
    }
    col_x = g_col_x_show[slot % 3];
    dst = (DWORD *)((BYTE *)mem_lock(g_front_buffer) + LVNS3_DIB_PIXELS + col_x);
    src = (DWORD *)((BYTE *)mem_lock(g_back_buffer)  + LVNS3_DIB_PIXELS + col_x);
    for (row = 0; row < LVNS3_HEIGHT; row++) {
        for (col = 0; col < 80; col++)
            *dst++ = *src++;
        dst += 80;
        src += 80;
    }
    mem_unlock(g_back_buffer);
    mem_unlock(g_front_buffer);

    if (saved_weather) {
        g_weather_draw_only = 1;
        g_weather = saved_weather;
        weather_redraw();
        blit_back_to_front(NULL);
    } else {
        rect_set(&g_dirty_rect, col_x, 0, col_x + 320, LVNS3_HEIGHT);
        blit_back_to_front(&g_dirty_rect);
    }
    g_in_transition = 0;
}

/* 0x418D40: bytecode 44 01 00: full-screen interlaced scanline wipe (even from top, odd from bottom) */
void chr_wipe_all(void)
{
    BYTE saved_weather;
    DWORD *front_bot, *back_bot, *front_top, *back_top;
    DWORD t0;
    int top_y, bot_y, col;

    if (g_skip == 1 || g_force_fade == 1 || (g_auto_skip == 1 && g_can_skip == 1)) {
        show_back();
        return;
    }
    g_in_transition = 1;
    saved_weather = g_weather;
    if (g_weather) {
        g_weather_erase = 1;
        weather_redraw();
    }
    front_bot = (DWORD *)((BYTE *)mem_lock(g_front_buffer) + LVNS3_DIB_PIXELS);
    back_bot  = (DWORD *)((BYTE *)mem_lock(g_back_buffer)  + LVNS3_DIB_PIXELS);
    front_top = front_bot + 479 * 160; /* 76640 dwords = top scanline (y = 0) in bottom-up DIB */
    back_top  = back_bot  + 479 * 160;

    bot_y = LVNS3_HEIGHT;
    for (top_y = 1; top_y < LVNS3_HEIGHT + 1; top_y += 2, bot_y -= 2) {
        t0 = tick();
        for (col = 0; col < 160; col++)
            front_bot[col] = back_bot[col];
        for (col = 0; col < 160; col++)
            front_top[col] = back_top[col];
        front_bot += 320; /* +2 scanlines up */
        back_bot  += 320;
        front_top -= 320; /* -2 scanlines down */
        back_top  -= 320;

        if (saved_weather) {
            g_weather_draw_only = 1;
            g_weather = saved_weather;
            weather_redraw();
            blit_back_to_front(NULL);
            wait_since(t0, 1);
            g_weather_erase = 1;
            g_weather = saved_weather;
            weather_redraw();
        } else {
            rect_set(&g_dirty_rect, 0, top_y - 1, LVNS3_WIDTH, top_y);
            blit_back_to_front(&g_dirty_rect);
            rect_set(&g_dirty_rect, 0, bot_y - 1, LVNS3_WIDTH, bot_y);
            blit_back_to_front(&g_dirty_rect);
            wait_since(t0, 1);
        }
    }
    mem_unlock(g_front_buffer);
    mem_unlock(g_back_buffer);
    if (saved_weather) {
        g_weather_draw_only = 1;
        g_weather = saved_weather;
        weather_redraw();
    }
    g_in_transition = 0;
}

/* 0x418F50: bytecode 44 01 n: 320x480 character column interlaced scanline wipe (x from g_col_x_wipe) */
void chr_wipe_col(BYTE slot)
{
    BYTE saved_weather;
    WORD col_x;
    DWORD *front_bot, *back_bot, *front_top, *back_top;
    DWORD t0;
    int top_y, bot_y, col;

    if (g_skip == 1 || g_force_fade == 1 || (g_auto_skip == 1 && g_can_skip == 1)) {
        show_back_col(slot);
        return;
    }
    g_in_transition = 1;
    saved_weather = g_weather;
    if (g_weather) {
        g_weather_erase = 1;
        weather_redraw();
    }
    col_x = g_col_x_wipe[slot % 3];
    front_bot = (DWORD *)((BYTE *)mem_lock(g_front_buffer) + LVNS3_DIB_PIXELS + col_x);
    back_bot  = (DWORD *)((BYTE *)mem_lock(g_back_buffer)  + LVNS3_DIB_PIXELS + col_x);
    front_top = front_bot + 479 * 160;
    back_top  = back_bot  + 479 * 160;

    bot_y = LVNS3_HEIGHT;
    for (top_y = 1; top_y < LVNS3_HEIGHT + 1; top_y += 2, bot_y -= 2) {
        t0 = tick();
        for (col = 0; col < 80; col++)
            front_bot[col] = back_bot[col];
        for (col = 0; col < 80; col++)
            front_top[col] = back_top[col];
        front_bot += 320;
        back_bot  += 320;
        front_top -= 320;
        back_top  -= 320;

        if (saved_weather) {
            g_weather_draw_only = 1;
            g_weather = saved_weather;
            weather_redraw();
            blit_back_to_front(NULL);
            wait_since(t0, 1);
            g_weather_erase = 1;
            g_weather = saved_weather;
            weather_redraw();
        } else {
            rect_set(&g_dirty_rect, col_x, top_y - 1, col_x + 320, top_y);
            blit_back_to_front(&g_dirty_rect);
            rect_set(&g_dirty_rect, col_x, bot_y - 1, col_x + 320, bot_y);
            blit_back_to_front(&g_dirty_rect);
            wait_since(t0, 1);
        }
    }
    mem_unlock(g_front_buffer);
    mem_unlock(g_back_buffer);
    if (saved_weather) {
        g_weather_draw_only = 1;
        g_weather = saved_weather;
        weather_redraw();
    }
    g_in_transition = 0;
}

/* 0x4193A0: bytecode 44 02 00: full-screen 4x4 dither fade with simultaneous character palette crossfade */
void chr_fade_a(int delay)
{
    PALETTEENTRY pal_from[96], pal_to[96];
    BYTE saved_weather;
    BYTE *front_pix, *back_pix, *dst, *src;
    DWORD t0;
    int need_pal_fade = 0;
    int step, row, col, k, inv;

    if (g_skip == 1 || g_force_fade == 1 || (g_auto_skip == 1 && g_can_skip == 1)) {
        pal_restore();
        show_back();
        return;
    }
    if (g_bpp > 8)
        delay *= 2;
    g_in_transition = 1;
    saved_weather = g_weather;
    if (g_weather) {
        g_weather_erase = 1;
        weather_redraw();
    }
    front_pix = (BYTE *)mem_lock(g_front_buffer) + LVNS3_DIB_PIXELS;
    back_pix  = (BYTE *)mem_lock(g_back_buffer)  + LVNS3_DIB_PIXELS;
#ifdef PORT_EXTRAS
    /* When only one bank changes and the other has no character, the original mixes
     * the other from uninitialised memory: random colours (0A91 and 0A93 when jumped to directly). */
    memcpy(pal_from, &g_pal_cur[PAL_CHR_BANK0], sizeof pal_from);
    memcpy(pal_to, &g_pal_cur[PAL_CHR_BANK0], sizeof pal_to);
#endif

    /* Prepare source/destination palettes for character banks 0 (0..47) and 1 (48..95) */
    if (g_chr_pal_locked[0] != 0xFFFFFFFF) {
        chr_palette(&pal_from[0], (int)g_chr_pal_locked[0] / 256);
        if (g_chr_pal_slot[0] != 0xFFFFFFFF && g_chr_pal_slot[0] != g_chr_pal_locked[0]) {
            chr_palette(&pal_to[0], (int)g_chr_pal_slot[0] / 256);
            need_pal_fade = 1;
        } else {
            chr_palette(&pal_to[0], (int)g_chr_pal_locked[0] / 256);
        }
    } else if (g_chr_pal_slot[0] != 0xFFFFFFFF) {
        int grp = (int)g_chr_pal_slot[0] / 256;
        chr_palette(&pal_from[0], grp);
        chr_palette(&pal_to[0], grp);
        pal_copy_range(&g_pal_cur[PAL_CHR_BANK0], pal_from, 0, 48);
    }

    if (g_chr_pal_locked[1] != 0xFFFFFFFF) {
        chr_palette(&pal_from[48], (int)g_chr_pal_locked[1] / 256);
        if (g_chr_pal_slot[1] != 0xFFFFFFFF && g_chr_pal_slot[1] != g_chr_pal_locked[1]) {
            chr_palette(&pal_to[48], (int)g_chr_pal_slot[1] / 256);
            need_pal_fade = 1;
        } else {
            chr_palette(&pal_to[48], (int)g_chr_pal_locked[1] / 256);
        }
    } else if (g_chr_pal_slot[1] != 0xFFFFFFFF) {
        int grp = (int)g_chr_pal_slot[1] / 256;
        chr_palette(&pal_from[48], grp);
        chr_palette(&pal_to[48], grp);
        pal_copy_range(&g_pal_cur[PAL_CHR_BANK0], pal_from, 48, 48);
    }

    if (!need_pal_fade) {
        if (g_color_filter)
            pal_apply_filter(g_color_filter, 0);
        pal_restore();
    }

    GetTickCount();
    for (step = 0; step < 16; step++) {
        t0 = GetTickCount();
        dst = front_pix + g_dither4x4[step];
        src = back_pix  + g_dither4x4[step];
        for (row = 0; row < 120; row++) {
            for (col = 0; col < 160; col++) {
                *dst = *src;
                dst += 4;
                src += 4;
            }
            dst += 1920; /* advance to next 4-row band (4 * 640 - 640) */
            src += 1920;
        }
        if (saved_weather) {
            g_weather_draw_only = 1;
            g_weather = saved_weather;
            weather_redraw();
        }
        if (g_bpp <= 8 || (step & 1)) {
            if (need_pal_fade) {
                inv = 15 - step;
                for (k = 0; k < 96; k++) {
                    g_pal_cur[PAL_CHR_BANK0 + k].peRed =
                        (BYTE)((inv * pal_from[k].peRed   + step * pal_to[k].peRed)   / 15);
                    g_pal_cur[PAL_CHR_BANK0 + k].peGreen =
                        (BYTE)((inv * pal_from[k].peGreen + step * pal_to[k].peGreen) / 15);
                    g_pal_cur[PAL_CHR_BANK0 + k].peBlue =
                        (BYTE)((inv * pal_from[k].peBlue  + step * pal_to[k].peBlue)  / 15);
                }
                pal_restore();
                if (g_bpp <= 8)
                    blit_back_to_front(NULL);
            } else {
                blit_back_to_front(NULL);
            }
        }
        if (saved_weather) {
            g_weather_erase = 1;
            g_weather = saved_weather;
            weather_redraw();
        }
        if (g_bpp <= 8 || (step & 1))
            wait_since(t0, delay);
        if (FADE_CUT())
            break;
    }

    mem_unlock(g_front_buffer);
    mem_unlock(g_back_buffer);
    if (saved_weather) {
        g_weather_draw_only = 1;
        g_weather = saved_weather;
        weather_redraw();
    }
    g_in_transition = 0;
}

/* 0x419820: bytecode 44 02 n: 320x480 column 4x4 dither fade with character palette crossfade (x from g_col_x_fade) */
void chr_fade_b(BYTE slot, int delay)
{
    PALETTEENTRY pal_from[96], pal_to[96];
    BYTE saved_weather;
    BYTE *front_pix, *back_pix, *dst, *src;
    WORD col_x;
    DWORD t0;
    int need_pal_fade = 0;
    int step, row, col, k, inv;

    if (g_skip == 1 || g_force_fade == 1 || (g_auto_skip == 1 && g_can_skip == 1)) {
        pal_restore();
        show_back_col(slot);
        return;
    }
    if (g_bpp > 8)
        delay *= 2;
    g_in_transition = 1;
    saved_weather = g_weather;
    if (g_weather) {
        g_weather_erase = 1;
        weather_redraw();
    }
    front_pix = (BYTE *)mem_lock(g_front_buffer) + LVNS3_DIB_PIXELS;
    back_pix  = (BYTE *)mem_lock(g_back_buffer)  + LVNS3_DIB_PIXELS;
#ifdef PORT_EXTRAS
    memcpy(pal_from, &g_pal_cur[PAL_CHR_BANK0], sizeof pal_from);
    memcpy(pal_to, &g_pal_cur[PAL_CHR_BANK0], sizeof pal_to);
#endif

    if (g_chr_pal_locked[0] != 0xFFFFFFFF) {
        chr_palette(&pal_from[0], (int)g_chr_pal_locked[0] / 256);
        if (g_chr_pal_slot[0] != 0xFFFFFFFF && g_chr_pal_slot[0] != g_chr_pal_locked[0]) {
            chr_palette(&pal_to[0], (int)g_chr_pal_slot[0] / 256);
            need_pal_fade = 1;
        } else {
            chr_palette(&pal_to[0], (int)g_chr_pal_locked[0] / 256);
        }
    } else if (g_chr_pal_slot[0] != 0xFFFFFFFF) {
        int grp = (int)g_chr_pal_slot[0] / 256;
        chr_palette(&pal_from[0], grp);
        chr_palette(&pal_to[0], grp);
        pal_copy_range(&g_pal_cur[PAL_CHR_BANK0], pal_from, 0, 48);
    }

    if (g_chr_pal_locked[1] != 0xFFFFFFFF) {
        chr_palette(&pal_from[48], (int)g_chr_pal_locked[1] / 256);
        if (g_chr_pal_slot[1] != 0xFFFFFFFF && g_chr_pal_slot[1] != g_chr_pal_locked[1]) {
            chr_palette(&pal_to[48], (int)g_chr_pal_slot[1] / 256);
            need_pal_fade = 1;
        } else {
            chr_palette(&pal_to[48], (int)g_chr_pal_locked[1] / 256);
        }
    } else if (g_chr_pal_slot[1] != 0xFFFFFFFF) {
        int grp = (int)g_chr_pal_slot[1] / 256;
        chr_palette(&pal_from[48], grp);
        chr_palette(&pal_to[48], grp);
        pal_copy_range(&g_pal_cur[PAL_CHR_BANK0], pal_from, 48, 48);
    }

    if (!need_pal_fade) {
        if (g_color_filter)
            pal_apply_filter(g_color_filter, 0);
        pal_restore();
    }

    col_x = g_col_x_fade[slot % 3];
    for (step = 0; step < 16; step++) {
        t0 = tick();
        dst = front_pix + g_dither4x4[step] + col_x;
        src = back_pix  + g_dither4x4[step] + col_x;
        for (row = 0; row < 120; row++) {
            for (col = 0; col < 80; col++) {
                *dst = *src;
                dst += 4;
                src += 4;
            }
            dst += 2240; /* advance to next 4-row band (4 * 640 - 320) */
            src += 2240;
        }
        if (saved_weather) {
            g_weather_draw_only = 1;
            g_weather = saved_weather;
            weather_redraw();
        }
        if (g_bpp <= 8 || (step & 1)) {
            rect_set(&g_dirty_rect, col_x, 0, col_x + 320, LVNS3_HEIGHT);
            if (need_pal_fade) {
                inv = 15 - step;
                for (k = 0; k < 96; k++) {
                    g_pal_cur[PAL_CHR_BANK0 + k].peRed =
                        (BYTE)((step * pal_to[k].peRed   + inv * pal_from[k].peRed)   / 15);
                    g_pal_cur[PAL_CHR_BANK0 + k].peGreen =
                        (BYTE)((step * pal_to[k].peGreen + inv * pal_from[k].peGreen) / 15);
                    g_pal_cur[PAL_CHR_BANK0 + k].peBlue =
                        (BYTE)((step * pal_to[k].peBlue  + inv * pal_from[k].peBlue)  / 15);
                }
                pal_restore();
                if (g_bpp <= 8)
                    blit_back_to_front(saved_weather ? NULL : &g_dirty_rect);
            } else {
                blit_back_to_front(saved_weather ? NULL : &g_dirty_rect);
            }
        }
        if (saved_weather) {
            g_weather_erase = 1;
            g_weather = saved_weather;
            weather_redraw();
        }
        if (g_bpp <= 8 || (step & 1))
            wait_since(t0, delay);
    }

    mem_unlock(g_front_buffer);
    mem_unlock(g_back_buffer);
    if (saved_weather) {
        g_weather_draw_only = 1;
        g_weather = saved_weather;
        weather_redraw();
    }
    g_in_transition = 0;
}

/* 0x419D10: bytecode 44 03 00 / trans_in_6 / trans_out_6: full-screen 16-band horizontal blinds wipe */
void chr_blinds_all(void)
{
    BYTE saved_weather;
    BYTE *front_pix, *back_pix;
    DWORD *dst, *src;
    DWORD t0;
    int i, band, y, col;

    if (g_skip == 1 || g_force_fade == 1 || (g_auto_skip == 1 && g_can_skip == 1)) {
        show_back();
        return;
    }
    g_in_transition = 1;
    saved_weather = g_weather;
    if (g_weather) {
        g_weather_erase = 1;
        weather_redraw();
    }
    front_pix = (BYTE *)mem_lock(g_front_buffer) + LVNS3_DIB_PIXELS;
    back_pix  = (BYTE *)mem_lock(g_back_buffer)  + LVNS3_DIB_PIXELS;

    for (i = 0; i < 736; i += 16) {
        t0 = tick();
        y = i;
        dst = (DWORD *)front_pix + (479 - i) * 160;
        src = (DWORD *)back_pix  + (479 - i) * 160;
        rect_set(&g_dirty_rect, LVNS3_WIDTH, LVNS3_HEIGHT, 0, 0);
        for (band = 0; band < 16; band++) {
            if (y >= 0 && y < LVNS3_HEIGHT) {
                for (col = 0; col < 160; col++)
                    dst[col] = src[col];
                rect_expand(&g_dirty_rect, 0, y, LVNS3_WIDTH, y + 1);
            }
            dst += 2720; /* +17 scanlines up in bottom-up DIB (17 * 640 / 4) */
            src += 2720;
            y   -= 17;
        }
        if (saved_weather) {
            g_weather_draw_only = 1;
            g_weather = saved_weather;
            weather_redraw();
            blit_back_to_front(NULL);
            wait_since(t0, 2);
            g_weather_erase = 1;
            g_weather = saved_weather;
            weather_redraw();
        } else {
            blit_back_to_front(&g_dirty_rect);
            wait_since(t0, 2);
        }
    }
    mem_unlock(g_front_buffer);
    mem_unlock(g_back_buffer);
    if (saved_weather) {
        g_weather_draw_only = 1;
        g_weather = saved_weather;
        weather_redraw();
    }
    g_in_transition = 0;
}

/* 0x419F30: bytecode 44 03 n: 320x480 character column 16-band horizontal blinds wipe (x from g_col_x_blinds) */
void chr_blinds_col(BYTE slot)
{
    BYTE saved_weather;
    BYTE *front_pix, *back_pix;
    WORD col_x;
    DWORD *dst, *src;
    DWORD t0;
    int i, band, y, col;

    if (g_skip == 1 || g_force_fade == 1 || (g_auto_skip == 1 && g_can_skip == 1)) {
        show_back_col(slot);
        return;
    }
    g_in_transition = 1;
    saved_weather = g_weather;
    if (g_weather) {
        g_weather_erase = 1;
        weather_redraw();
    }
    front_pix = (BYTE *)mem_lock(g_front_buffer) + LVNS3_DIB_PIXELS;
    back_pix  = (BYTE *)mem_lock(g_back_buffer)  + LVNS3_DIB_PIXELS;
    col_x = g_col_x_blinds[slot % 3];

    for (i = 0; i < 736; i += 16) {
        t0 = tick();
        y = i;
        dst = (DWORD *)front_pix + (col_x >> 2) + (479 - i) * 160;
        src = (DWORD *)back_pix  + (col_x >> 2) + (479 - i) * 160;
        rect_set(&g_dirty_rect, LVNS3_WIDTH, LVNS3_HEIGHT, 0, 0);
        for (band = 0; band < 16; band++) {
            if (y >= 0 && y < LVNS3_HEIGHT) {
                for (col = 0; col < 80; col++)
                    dst[col] = src[col];
                rect_expand(&g_dirty_rect, col_x, y, col_x + 320, y + 1);
            }
            dst += 2720; /* +17 scanlines up in bottom-up DIB (17 * 640 / 4) */
            src += 2720;
            y   -= 17;
        }
        if (saved_weather) {
            g_weather_draw_only = 1;
            g_weather = saved_weather;
            weather_redraw();
            blit_back_to_front(NULL);
            wait_since(t0, 2);
            g_weather_erase = 1;
            g_weather = saved_weather;
            weather_redraw();
        } else {
            blit_back_to_front(&g_dirty_rect);
            wait_since(t0, 2);
        }
    }
    mem_unlock(g_front_buffer);
    mem_unlock(g_back_buffer);
    if (saved_weather) {
        g_weather_draw_only = 1;
        g_weather = saved_weather;
        weather_redraw();
    }
    g_in_transition = 0;
}
