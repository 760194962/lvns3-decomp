/* Visual effects: weather (rain & sakura petals), clock/calendar flip
 * animations, screen quake, zoom punch, and claw/blood effects.
 *
 * Address ranges:
 *   0x4042F0-0x404C80  time_set, date_set, date_draw_flip_frame, date_render_page
 *   0x405F80           weather_set_palette
 *   0x408280-0x408A20  screen_quake, blood_splat, blood_slash, claw_effect, zoom_punch
 *   0x40B230           blood_drip
 *   0x415F70-0x416990  weather_set, weather_stop, weather_redraw,
 *                      weather_rain_step, weather_petals_step
 *
 * Hand-cleaned from src/auto/. Framebuffers are 640x480 8-bit bottom-up DIBs
 * in tracked GlobalAlloc handles with pixels starting at +LVNS3_DIB_PIXELS
 * (0x428). Weather particles use palette entries 0xDC..0xE3 (220..227) and
 * save overwritten pixels into g_weather_buf (60 x 256-byte slots).
 */
#include "lvns3.h"

/* Coordinate pair types matching original data tables */
typedef struct WeatherPos {
    int x;
    int y;
} WeatherPos;

typedef struct ShortPair {
    short x;
    short y;
} ShortPair;

/* ---- Module globals not declared in lvns3.h ---- */

/* Weather state & sprite data */
extern HANDLE      g_weather_sem;                 /* 0x43BE6C "sWtr" semaphore */
extern HGLOBAL     g_weather_buf;                 /* 0x43CA30 saved under-particle pixels (0x3C00) */
extern WeatherPos  g_weather_pos[60];             /* 0x43CA50..0x43CC30 particle positions */
extern WORD        g_weather_erase;               /* 0x43B652 weather_redraw: erase only */
extern WORD        g_weather_draw_only;           /* 0x43CA08 weather_redraw: draw without restore */
extern DWORD       g_weather_frame;               /* 0x43CC30 weather step counter */
extern DWORD       g_weather_tick;                /* 0x43CC34 last particle advance GetTickCount */
extern DWORD       g_weather_anim;                /* 0x43CC38 particle animation phase counter */
extern WORD        g_432500;                      /* 0x432500 weather dirty flag */

/* The original asks for an 80 ms timer, but GetTickCount only moves every
 * 15.6 ms there, so a step really takes 93.8 ms (measured 94.0 on average).
 * The port's clock has 1 ms resolution, so use the real figure. */
#ifdef LVNS3_PORT
#define WEATHER_STEP_MS 93
#else
#define WEATHER_STEP_MS 80
#endif
extern const BYTE  g_petal_sprite_16[8][256];     /* 0x427AC0 8 frames of 16x16 sakura petal */
extern const BYTE  g_petal_sprite_8[8][64];       /* 0x4282C0 8 frames of 8x8 sakura petal */

/* Clock & calendar format string pointers and flip coordinates */
extern const char     *s_fmt_clock;               /* 0x4252F8 clock LF2 format string */
extern const char     *s_fmt_cal_base;            /* 0x4252FC calendar base LF2 format */
extern const char     *s_fmt_cal_flip;            /* 0x425300 calendar flip frame LF2 format */
extern const char     *s_fmt_cal_month;           /* 0x425304 calendar month LF2 format */
extern const char     *s_fmt_cal_wday;            /* 0x425308 calendar weekday LF2 format */
extern const char     *s_fmt_cal_digit1;          /* 0x42530C calendar 1-digit day LF2 format */
extern const char     *s_fmt_cal_digit2;          /* 0x425310 calendar 2-digit day LF2 format */
extern const ShortPair g_cal_flip_pos[8];         /* 0x425318 calendar page-flip coordinates */

/* Quake offset tables (zero-terminated {dx, dy} pairs) & window geometry */
extern const ShortPair g_quake_tbl_none[];        /* 0x425F88 single {0, 0} terminator */
extern const ShortPair g_quake_tbl_0[];           /* 0x425F90 quake pattern 0 */
extern const ShortPair g_quake_tbl_1[];           /* 0x425FC8 quake pattern 1 */
extern const ShortPair g_quake_tbl_2[];           /* 0x425FE8 quake pattern 2 */
extern const ShortPair g_quake_tbl_3[];           /* 0x425FF8 quake pattern 3 */
extern BITMAPINFO     *g_front_bmi;               /* 0x43C62C locked front DIB header pointer */
extern short           g_frame_h;                 /* 0x43B640 SM_CYFIXEDFRAME */
extern short           g_frame_w;                 /* 0x43B642 SM_CXFIXEDFRAME */
extern short           g_caption_h;               /* 0x43BE90 SM_CYCAPTION */

/* Blood splatter masks, drip easing curve, and CG/character palette slots */
extern const BYTE  g_blood_mask_0[];              /* 0x426008 152x96 1-bpp splatter (1824 bytes) */
extern const BYTE  g_blood_mask_1[];              /* 0x426728 104x112 1-bpp splatter (1456 bytes) */
extern const BYTE  g_blood_mask_2[];              /* 0x426CD8 128x128 1-bpp splatter (2048 bytes) */
extern const int   g_blood_curve[20];             /* 0x427560..0x4275B0 Q16 drip segment curve */
extern DWORD       g_chr_pal_slot[2];             /* 0x43BE28 active character palette bank IDs */

/* ---- Cross-module prototypes ---- */
void    pal_set_entry(PALETTEENTRY *pe, BYTE r, BYTE g, BYTE b);              /* 0x40E770 */
void    pal_copy_all(PALETTEENTRY *dst, PALETTEENTRY *src);                   /* 0x4039E0 */
void    pal_copy_range(PALETTEENTRY *dst, PALETTEENTRY *src, int start, int count); /* 0x403A20 */
void    pal_restore(void);                                                    /* 0x40FB30 */
void    pal_set_black(void);                                                  /* 0x40FB80 */
void    pal_scale(short scale, short white);                                  /* 0x40F230 */
void    pal_dim(void);                                                        /* 0x40ED00 */
void    pal_undim(void);                                                      /* 0x40EFA0 */
void    pal_fade_to_black(short units);                                       /* 0x40F6C0 */
void    pal_fade_dim_to_black(int units);                                     /* 0x40EC20 */
void    rect_set(RECT *r, int left, int top, int right, int bottom);          /* 0x403A70 */
void    rect_expand(RECT *r, int left, int top, int right, int bottom);       /* 0x403A90 */
void    buf_clear_show(HGLOBAL dib);                                          /* 0x403C40 */
void    fill_buffer(HGLOBAL dib);                                             /* 0x403CB0 */
void    buf_copy(HGLOBAL dst, HGLOBAL src);                                   /* 0x403D00 */
void    blit_back_to_front(RECT *dirty);                                      /* 0x404190 */
int     lf2_draw(HGLOBAL dib, HGLOBAL lf2, short x, short y, int pal_base);   /* 0x40BCC0 */
int     lf2_draw_abs(HGLOBAL dib, HGLOBAL lf2, short x, short y, int pal_base); /* 0x40BD30 */
int     lfg_decode_handle(HGLOBAL dib, HGLOBAL lfg, short x, short y);        /* 0x41D690 */
HGLOBAL pak_load(const char *name, DWORD *out_size, int which);               /* 0x40C6B0 */
void    str_format(char *dst, const char *fmt, ...);                          /* 0x41DD20 */
short   sin_deg(WORD deg);                                                    /* 0x41C9E0 */
short   cos_deg(WORD deg);                                                    /* 0x41CA40 */
void    se_load(BYTE id);                                                     /* 0x401A20 */
void    se_play(WORD loops, WORD param);                                      /* 0x4016B0 */
void    se_wait_end(void);                                                    /* 0x401AF0 */
void    se_unload(void);                                                      /* 0x401A90 */
void    show_back(void);                                                      /* 0x418BB0 */
void    show_back_col(BYTE slot);                                             /* 0x418C10 */
void    chr_fade_b(BYTE slot, int delay);                                     /* 0x419820 */
void    bg_backup(HGLOBAL dst_raw, HGLOBAL src_dib);                          /* 0x405E40 */
void    bg_free(void);                                                        /* 0x405DB0 */
void    bg_load(BYTE id);                                                     /* 0x405930 */
void    bg_erase(BYTE mode);                                                  /* 0x405C40 */
void    screen_fill(WORD colour);                                             /* 0x405DD0 */
void    trans_out(short n);                                                   /* 0x408EE0 */
void    trans_in(short n);                                                    /* 0x41A180 */

/* Internal forward declarations */
void weather_stop(void);
void weather_redraw(void);
void weather_rain_step(void);
void weather_petals_step(int light);
void date_draw_flip_frame(HGLOBAL flip_lf2, int frame);
void date_render_page(int day, int slot);
void blood_splat(int cx, int cy, BYTE *fb_pixels, int idx);

/* =========================================================================
 * Weather overlay: rain & sakura petals (0x405F80, 0x415F70-0x416990)
 * ========================================================================= */

/* 0x405F80: when g_weather == 1 (rain), set palette entries 0xDC..0xE3 for
 * day/evening (g_bg_shown / 50 < 2) vs night (called by bg_load). */
void weather_set_palette(void)
{
    if (g_weather != 1)
        return;

    if ((g_bg_shown / 50) < 2) {
        pal_set_entry(&g_pal_cur[PAL_WEATHER + 0], 255, 255, 255);
        pal_set_entry(&g_pal_cur[PAL_WEATHER + 1], 239, 247, 255);
        pal_set_entry(&g_pal_cur[PAL_WEATHER + 2], 223, 239, 255);
        pal_set_entry(&g_pal_cur[PAL_WEATHER + 3], 207, 231, 255);
        pal_set_entry(&g_pal_cur[PAL_WEATHER + 4], 191, 223, 255);
        pal_set_entry(&g_pal_cur[PAL_WEATHER + 5], 175, 215, 255);
        pal_set_entry(&g_pal_cur[PAL_WEATHER + 6], 159, 207, 255);
        pal_set_entry(&g_pal_cur[PAL_WEATHER + 7], 143, 199, 255);
    } else {
        pal_set_entry(&g_pal_cur[PAL_WEATHER + 0], 159, 159, 159);
        pal_set_entry(&g_pal_cur[PAL_WEATHER + 1], 149, 154, 159);
        pal_set_entry(&g_pal_cur[PAL_WEATHER + 2], 139, 149, 159);
        pal_set_entry(&g_pal_cur[PAL_WEATHER + 3], 129, 144, 159);
        pal_set_entry(&g_pal_cur[PAL_WEATHER + 4], 119, 139, 159);
        pal_set_entry(&g_pal_cur[PAL_WEATHER + 5], 109, 134, 159);
        pal_set_entry(&g_pal_cur[PAL_WEATHER + 6],  99, 129, 159);
        pal_set_entry(&g_pal_cur[PAL_WEATHER + 7],  89, 124, 159);
    }
}

/* 0x415F70: bytecode 4A / msg CF: start, drain, or stop weather overlay.
 *   0    : stop immediately
 *   1-3  : rain (1 steady, 2 start from above -> 1, 3 drain out)
 *   4-6  : dense sakura petals, 30 sprites (4 steady, 5 enter -> 4, 6 drain)
 *   7-9  : light sakura petals, 10 sprites (7 steady, 8 enter -> 7, 9 drain)
 *   0xFF : wait for draining rain/petals (3/6) to finish, or stop otherwise */
void weather_set(BYTE mode)
{
    int i, y_steady, y_enter;

    if (!g_weather_buf)
        return;
    if (g_weather == mode)
        return;
    if (mode == 0) {
        weather_stop();
        return;
    }

    if (g_skip == 1 || (g_auto_skip == 1 && g_can_skip == 1)) {
        if (g_weather == 3 || g_weather == 6)
            weather_stop();
        if (mode == 0xFF || mode == 3 || mode == 6) {
            weather_stop();
            return;
        }
    }

    if (mode == 0xFF) {
        if (g_weather != 3 && g_weather != 6) {
            weather_stop();
            return;
        }
        if (!g_weather)
            return;
        while (g_weather_enable) {
            pump_messages();
            if (!g_weather)
                return;
        }
        return;
    }

    switch (mode) {
    case 1:
    case 2:
    case 3:
        if ((g_bg_shown / 50) < 2) {
            pal_set_entry(&g_pal_cur[PAL_WEATHER + 0], 255, 255, 255);
            pal_set_entry(&g_pal_cur[PAL_WEATHER + 1], 239, 247, 255);
            pal_set_entry(&g_pal_cur[PAL_WEATHER + 2], 223, 239, 255);
            pal_set_entry(&g_pal_cur[PAL_WEATHER + 3], 207, 231, 255);
            pal_set_entry(&g_pal_cur[PAL_WEATHER + 4], 191, 223, 255);
            pal_set_entry(&g_pal_cur[PAL_WEATHER + 5], 175, 215, 255);
            pal_set_entry(&g_pal_cur[PAL_WEATHER + 6], 159, 207, 255);
            pal_set_entry(&g_pal_cur[PAL_WEATHER + 7], 143, 199, 255);
        } else {
            pal_set_entry(&g_pal_cur[PAL_WEATHER + 0], 159, 159, 159);
            pal_set_entry(&g_pal_cur[PAL_WEATHER + 1], 149, 154, 159);
            pal_set_entry(&g_pal_cur[PAL_WEATHER + 2], 139, 149, 159);
            pal_set_entry(&g_pal_cur[PAL_WEATHER + 3], 129, 144, 159);
            pal_set_entry(&g_pal_cur[PAL_WEATHER + 4], 119, 139, 159);
            pal_set_entry(&g_pal_cur[PAL_WEATHER + 5], 109, 134, 159);
            pal_set_entry(&g_pal_cur[PAL_WEATHER + 6],  99, 129, 159);
            pal_set_entry(&g_pal_cur[PAL_WEATHER + 7],  89, 124, 159);
        }
        random_byte(1);
        if (mode == 3)
            goto set_mode_only;

        y_steady = 0;
        y_enter  = 0;
        for (i = 0; i < 60; i++) {
            int r = random_byte(2);
            g_weather_pos[i].x = (r * 352) / 256 + ((i & 1) * 320) - 32;
            g_weather_pos[i].y = (mode == 2) ? y_enter : y_steady;
            y_steady += 16;
            y_enter  -= 496;
        }
        /* 0x4162AA: both mode 1 and mode 2 normalize to 1 and jump to init_flags. */
        if (mode == 2)
            mode = 1;
        goto init_flags;

    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
        pal_set_entry(&g_pal_cur[PAL_WEATHER + 0], 228, 152, 178);
        pal_set_entry(&g_pal_cur[PAL_WEATHER + 1], 231, 154, 190);
        pal_set_entry(&g_pal_cur[PAL_WEATHER + 2], 235, 166, 200);
        pal_set_entry(&g_pal_cur[PAL_WEATHER + 3], 239, 179, 211);
        pal_set_entry(&g_pal_cur[PAL_WEATHER + 4], 243, 192, 222);
        pal_set_entry(&g_pal_cur[PAL_WEATHER + 5], 247, 205, 233);
        pal_set_entry(&g_pal_cur[PAL_WEATHER + 6], 251, 218, 244);
        pal_set_entry(&g_pal_cur[PAL_WEATHER + 7], 255, 231, 255);
        random_byte(1);

        if (mode == 4 || mode == 5) {
            y_enter  = 0;
            y_steady = 0;
            for (i = 0; i < 60; i++) {
                int r = random_byte(2);
                g_weather_pos[i].x = (r * 352) / 256 + (((i & 4) == 0) ? 320 : 0) - 32;
                g_weather_pos[i].y = (mode == 5) ? y_enter : y_steady;
                y_steady += 16;
                y_enter  -= 40;
            }
            if (mode == 5)
                mode = 4;
        } else if (mode == 7 || mode == 8) {
            y_steady = 0;
            y_enter  = 0;
            for (i = 0; i < 60; i++) {
                int r = random_byte(2);
                g_weather_pos[i].x = (r * 352) / 256 + (((i & 4) == 0) ? 320 : 0) - 32;
                g_weather_pos[i].y = (mode == 8) ? y_enter : y_steady;
                y_steady += 48;
                y_enter  -= 40;
            }
            if (mode == 8)
                mode = 7;
        } else {
            goto set_mode_only;
        }

    init_flags:
        g_weather_draw_only = 1;
        g_weather_erase     = 0;
        g_weather_anim      = 0;
        g_weather_frame     = 0;
    set_mode_only:
        g_weather = mode;
        break;
    }

    pal_copy_range(g_pal_base, g_pal_cur, PAL_WEATHER, 8);
    if (g_disp_state != DISP_BLACK) {
        if (g_disp_state == DISP_NORMAL)
            pal_restore();
        if (g_disp_state == DISP_DIM)
            pal_scale((short)(g_pal_steps * 10 / 15), 0);
    }
    g_weather_tick = GetTickCount();
}

/* 0x416570: stop active weather overlay and wait for its final erase pass */
void weather_stop(void)
{
    if (!g_weather_enable) {
        g_weather_erase     = 0;
        g_weather_draw_only = 0;
        g_weather           = 0;
        return;
    }
    g_weather_erase = 1;
    if (!g_weather)
        return;
    while (g_weather_enable) {
        pump_messages();
        if (!g_weather)
            return;
    }
}

/* 0x4165D0: advance/redraw/erase weather overlay (serialized via g_weather_sem) */
void weather_redraw(void)
{
    if (!g_weather_buf || !g_weather)
        return;
    if (!g_weather_enable) {
        if (g_weather == 3 || g_weather == 6)
            g_weather = 0;
        g_weather_erase     = 0;
        g_weather_draw_only = 0;
        return;
    }

    WaitForSingleObject(g_weather_sem, INFINITE);
    switch (g_weather) {
    case 1:
    case 2:
    case 3:
        weather_rain_step();
        break;
    case 4:
    case 5:
    case 6:
        weather_petals_step(0);
        break;
    case 7:
    case 8:
    case 9:
        weather_petals_step(1);
        break;
    }
    ReleaseSemaphore(g_weather_sem, 1, NULL);
}

/* 0x4166A0: weather_redraw helper for rain (modes 1-3): erase, advance, and
 * draw 60 diagonal streaks (32 x 2-pixel vertical pairs, dx=1, dy=2). */
void weather_rain_step(void)
{
    BYTE *save_buf, *front;
    int i, step, any_visible, do_advance;

    save_buf    = (BYTE *)mem_lock(g_weather_buf);
    front       = (BYTE *)mem_lock(g_front_buffer) + LVNS3_DIB_PIXELS;
    any_visible = 0;

    /* Erase previously saved pixels under each streak */
    if (g_weather_draw_only != 1) {
        for (i = 0; i < 60; i++) {
            int   px   = g_weather_pos[i].x;
            int   py   = g_weather_pos[i].y;
            BYTE *dst  = front + (479 - py) * LVNS3_WIDTH + px;
            BYTE *save = save_buf + i * 256;

            for (step = 32; step > 0; step--) {
                if ((unsigned int)px < LVNS3_WIDTH && (unsigned int)py < LVNS3_HEIGHT &&
                    save[0] < PAL_WEATHER && dst[0] >= PAL_WEATHER && dst[0] < PAL_WEATHER + 8)
                    dst[0] = save[0];
                if ((unsigned int)px < LVNS3_WIDTH && (unsigned int)(py + 1) < LVNS3_HEIGHT &&
                    save[1] < PAL_WEATHER && dst[-LVNS3_WIDTH] >= PAL_WEATHER &&
                    dst[-LVNS3_WIDTH] < PAL_WEATHER + 8)
                    dst[-LVNS3_WIDTH] = save[1];
                save += 2;
                dst  -= LVNS3_WIDTH * 2 - 1; /* down 2 rows (bottom-up), right 1 px */
                px   += 1;
                py   += 2;
            }
        }
    }

    /* Advance particle positions (throttled to >80 ms during transitions) */
    do_advance = 0;
    if (!g_in_transition) {
        do_advance     = 1;
        g_weather_tick = GetTickCount();
    } else {
        DWORD now = GetTickCount();
        if (now - g_weather_tick > WEATHER_STEP_MS) {
            do_advance     = 1;
            g_weather_tick = now;
        }
    }
    if (do_advance) {
        for (i = 0; i < 60; i++) {
            int px = g_weather_pos[i].x + 32;
            int py = g_weather_pos[i].y + 64;
            if (px >= 672)
                px -= 704; /* wrap to -32 */
            if (g_weather != 3 && py >= 544)
                py -= 608; /* wrap to -64 */
            g_weather_pos[i].x = px;
            g_weather_pos[i].y = py;
        }
        g_weather_anim++;
    }

    /* Draw new streaks (or clear g_weather if erase-only) */
    if (g_weather_erase == 1) {
        g_weather = 0;
    } else {
        for (i = 0; i < 60; i++) {
            int   px   = g_weather_pos[i].x;
            int   py   = g_weather_pos[i].y;
            BYTE *dst  = front + (479 - py) * LVNS3_WIDTH + px;
            BYTE *save = save_buf + i * 256;

            for (step = 32; step > 0; step--) {
                BYTE colour = (BYTE)(PAL_WEATHER + ((step - 1) >> 2)); /* 227 tail -> 220 tip */
                if ((unsigned int)px < LVNS3_WIDTH && (unsigned int)py < LVNS3_HEIGHT) {
                    BYTE orig = dst[0];
                    any_visible = 1;
                    save[0]     = orig;
                    if (orig < PAL_WEATHER)
                        dst[0] = colour;
                }
                if ((unsigned int)px < LVNS3_WIDTH && (unsigned int)(py + 1) < LVNS3_HEIGHT) {
                    BYTE orig = dst[-LVNS3_WIDTH];
                    any_visible = 1;
                    save[1]     = orig;
                    if (orig < PAL_WEATHER)
                        dst[-LVNS3_WIDTH] = colour;
                }
                save += 2;
                dst  -= LVNS3_WIDTH * 2 - 1;
                px   += 1;
                py   += 2;
            }
        }
    }

    g_weather_frame++;
    g_weather_draw_only = 0;
    g_weather_erase     = 0;
    if (!any_visible && g_weather == 3)
        g_weather = 0;
    g_432500 = 1;
    if (!g_in_transition)
        blit_back_to_front(NULL);
    mem_unlock(g_front_buffer);
    mem_unlock(g_weather_buf);
}

/* 0x416990: weather_redraw helper for sakura petals (modes 4-9; light: 0=30, 1=10).
 * Even indices draw 16x16 foreground petals (in front of characters, index < 228);
 * odd indices draw 8x8 background petals (background only, index < 124). */
void weather_petals_step(int light)
{
    BYTE *save_buf, *front;
    int count, i, row, col, do_advance, any_visible;

    save_buf = (BYTE *)mem_lock(g_weather_buf);
    front    = (BYTE *)mem_lock(g_front_buffer) + LVNS3_DIB_PIXELS;
    count    = (light < 1) ? 30 : 10;

    /* Erase previous petal sprites */
    if (g_weather_draw_only != 1) {
        for (i = 0; i < count; i += 2) {
            /* Even petal: 16x16 */
            int   px   = g_weather_pos[i].x;
            int   py   = g_weather_pos[i].y;
            BYTE *dst  = front + (479 - py) * LVNS3_WIDTH + px;
            BYTE *save = save_buf + i * 256;

            for (row = 0; row < 16; row++) {
                for (col = 0; col < 16; col++) {
                    if ((unsigned int)px < LVNS3_WIDTH && (unsigned int)py < LVNS3_HEIGHT &&
                        *save < PAL_WEATHER && *dst >= PAL_WEATHER && *dst < PAL_WEATHER + 8)
                        *dst = *save;
                    save++;
                    dst++;
                    px++;
                }
                dst -= LVNS3_WIDTH + 16;
                px  -= 16;
                py  += 1;
            }

            /* Odd petal: 8x8 */
            px   = g_weather_pos[i + 1].x;
            py   = g_weather_pos[i + 1].y;
            dst  = front + (479 - py) * LVNS3_WIDTH + px;
            save = save_buf + (i + 1) * 256;

            for (row = 0; row < 8; row++) {
                for (col = 0; col < 8; col++) {
                    if ((unsigned int)px < LVNS3_WIDTH && (unsigned int)py < LVNS3_HEIGHT &&
                        *save < PAL_WEATHER && *dst >= PAL_WEATHER && *dst < PAL_WEATHER + 8)
                        *dst = *save;
                    save++;
                    dst++;
                    px++;
                }
                dst -= LVNS3_WIDTH + 8;
                px  -= 8;
                py  += 1;
            }
        }
    }

    /* Advance petal positions (throttled to >80 ms during transitions) */
    do_advance = 0;
    if (!g_in_transition) {
        do_advance     = 1;
        g_weather_tick = GetTickCount();
    } else {
        DWORD now = GetTickCount();
        if (now - g_weather_tick > WEATHER_STEP_MS) {
            do_advance     = 1;
            g_weather_tick = now;
        }
    }
    if (do_advance) {
        static const int dx_tbl[4] = { 16,  6, 12,  4 };
        static const int dy_tbl[4] = {  8,  3,  6,  2 };
        static const int ph_tbl[4] = {  0, 90, 45, 135 };
        static const int kx_tbl[4] = { 20,  8, 15,  5 };
        static const int ky_tbl[4] = {  4,  2,  3,  1 };

        for (i = 0; i < count; i++) {
            int px = g_weather_pos[i].x;
            int py = g_weather_pos[i].y;
            int g  = i & 3;

            /* 4-entry jump table at 0x416FC0 dispatches on (i & 3):
             * 3/4 of petals drift steadily; 1/4 sway along sin_deg(). */
            if ((i >> 2) & 3) {
                px += dx_tbl[g];
                py += dy_tbl[g];
            } else {
                int ang = (int)(((g_weather_anim + (DWORD)(i >> 4) * 10u) * 4u
                                 + (DWORD)ph_tbl[g]) % 180u);
                int sv  = sin_deg((WORD)ang);
                px += (sv * kx_tbl[g]) / 32768;
                py += (sv * ky_tbl[g]) / 32768 + ky_tbl[g];
            }
            if (g_weather != 6) {
                if (px >= 656)
                    px -= 672;
                if (py >= 496)
                    py -= 512;
            } else {
                px += 8;
                py += 4;
            }
            g_weather_pos[i].x = px;
            g_weather_pos[i].y = py;
        }
        g_weather_anim++;
    }

    /* Draw petal sprites (or clear g_weather on erase-only) */
    any_visible = 0;
    if (g_weather_erase == 1) {
        g_weather = 0;
    } else {
        int base_frame = (int)g_weather_anim / 2;
        for (i = 0; i < count; i += 2) {
            /* Even petal: 16x16 foreground (draws over bg & characters, < 228) */
            int         px   = g_weather_pos[i].x;
            int         py   = g_weather_pos[i].y;
            BYTE       *dst  = front + (479 - py) * LVNS3_WIDTH + px;
            BYTE       *save = save_buf + i * 256;
            const BYTE *spr  = g_petal_sprite_16[(base_frame + i) & 7];

            for (row = 0; row < 16; row++) {
                for (col = 0; col < 16; col++) {
                    if ((unsigned int)px < LVNS3_WIDTH && (unsigned int)py < LVNS3_HEIGHT) {
                        BYTE orig = *dst;
                        *save = orig;
                        if (orig < PAL_WEATHER + 8 && *spr) {
                            *dst        = (BYTE)(*spr + (PAL_WEATHER - 1));
                            any_visible = 1;
                        }
                    }
                    save++;
                    dst++;
                    px++;
                    spr++;
                }
                dst -= LVNS3_WIDTH + 16;
                px  -= 16;
                py  += 1;
            }

            /* Odd petal: 8x8 background (draws over background only, < 124) */
            px   = g_weather_pos[i + 1].x;
            py   = g_weather_pos[i + 1].y;
            dst  = front + (479 - py) * LVNS3_WIDTH + px;
            save = save_buf + (i + 1) * 256;
            spr  = g_petal_sprite_8[(base_frame + i + 1) & 7];

            for (row = 0; row < 8; row++) {
                for (col = 0; col < 8; col++) {
                    if ((unsigned int)px < LVNS3_WIDTH && (unsigned int)py < LVNS3_HEIGHT) {
                        BYTE orig = *dst;
                        *save = orig;
                        if (orig < PAL_CHR_BANK0 && *spr) {
                            *dst        = (BYTE)(*spr + (PAL_WEATHER - 1));
                            any_visible = 1;
                        }
                    }
                    save++;
                    dst++;
                    px++;
                    spr++;
                }
                dst -= LVNS3_WIDTH + 8;
                px  -= 8;
                py  += 1;
            }
        }
    }

    g_weather_frame++;
    g_weather_draw_only = 0;
    g_weather_erase     = 0;
    if (!any_visible && g_weather == 6)
        g_weather = 0;
    g_432500 = 1;
    if (!g_in_transition)
        blit_back_to_front(NULL);
    mem_unlock(g_front_buffer);
    mem_unlock(g_weather_buf);
}

/* =========================================================================
 * Clock & calendar page-flip animations (0x4042F0-0x404C80)
 * ========================================================================= */

/* 0x4042F0: bytecode 33 / msg F6: time-of-day clock display (var 0xAE).
 *   240 : reset vars 0xAE/0xAF to 0
 *   241 : show current clock face with optional chime (SE 23)
 *   n   : advance var 0xAE from previous value to n, stepping clock faces */
void time_set(int t)
{
    char    name[80];
    DWORD   len;
    HGLOBAL h;
    HMENU   hmenu;
    WORD    saved_can_skip;
    int     prev, i, play_chime;

    if (t == 240) {
        g_vars[0xAE] = 0;
        g_vars[0xAF] = 0;
        return;
    }

    if (t == 241) {
        BYTE cur = g_vars[0xAE];
        saved_can_skip = g_can_skip;
        g_can_skip     = 1;
        hmenu          = GetMenu(g_hwnd);
        EnableMenuItem(hmenu, 40030, MF_ENABLED);
        DrawMenuBar(g_hwnd);
        pal_undim();

        str_format(name, s_fmt_clock, cur);
        h = pak_load(name, &len, 0);
        lf2_draw(g_back_buffer, h, 160, 0, PAL_CHR_BANK0);
        handle_free(&h);

        play_chime = 1;
        if (cur == 1 || cur == 4 || cur == 7 || cur == 10 ||
            cur == 12 || cur == 14 || cur == 17)
            play_chime = 0;
        if (play_chime) {
            se_load(23);
            se_play(1, 0);
        }
        chr_fade_b(2, 4);
        wait_ticks_or_click(120);
        if (play_chime) {
            se_wait_end();
            se_unload();
        }
        bg_erase(3);
        chr_fade_b(2, 4);

        g_can_skip = saved_can_skip;
        if (!saved_can_skip) {
            g_skip = 0;
            EnableMenuItem(hmenu, 40030, MF_GRAYED | MF_DISABLED);
            DrawMenuBar(g_hwnd);
        }
        return;
    }

    prev         = g_vars[0xAE];
    g_vars[0xAE] = (BYTE)t;
    if (prev >= t)
        return;

    saved_can_skip = g_can_skip;
    g_can_skip     = 1;
    hmenu          = GetMenu(g_hwnd);
    EnableMenuItem(hmenu, 40030, MF_ENABLED);
    DrawMenuBar(g_hwnd);
    pal_undim();

    if (g_fast_datetime)
        prev = t;
    for (i = prev; i <= t; i++) {
        str_format(name, s_fmt_clock, i);
        h = pak_load(name, &len, 0);
        lf2_draw(g_back_buffer, h, 160, 0, PAL_CHR_BANK0);
        handle_free(&h);

        if (i == prev) {
            chr_fade_b(2, 4);
            wait_ticks_or_click(30);
        } else if (g_fast_datetime) {
            show_back_col(2);
        } else {
            chr_fade_b(2, 1);
        }

        if (g_skip == 1) {
            pump_messages();
            if (g_input_flags & (INP_OK | INP_CANCEL)) {
                g_skip = 0;
                input_clear();
            }
        }
    }

    play_chime = 1;
    if (t == 1 || t == 4 || t == 7 || t == 10 || t == 12 || t == 14 || t == 17)
        play_chime = 0;
    if (play_chime) {
        se_load(23);
        se_play(1, 0);
    }
    wait_ticks_or_click(120);
    if (play_chime) {
        se_wait_end();
        se_unload();
    }
    bg_erase(3);
    chr_fade_b(2, 4);

    g_can_skip = saved_can_skip;
    if (!saved_can_skip) {
        g_skip = 0;
        EnableMenuItem(hmenu, 40030, MF_GRAYED | MF_DISABLED);
        DrawMenuBar(g_hwnd);
    }
}

/* 0x404650: bytecode 32 / msg F5: calendar date display & page-flip (var 0xAB).
 *   240 : reset date to March 3 (day=3, sub=0, weekday=Monday)
 *   0   : show current date without flipping
 *   241 : advance by 1 day
 *   n   : advance to day n with 8-frame page-flip animation + SE 5 */
void date_set(int day)
{
    char    name[32];
    HGLOBAL flip_frames[8];
    HGLOBAL h;
    DWORD   len;
    HMENU   hmenu;
    WORD    saved_can_skip;
    BYTE    saved_se;
    int     prev, cur, k, frame;

    if (day == 240) {
        g_vars[0xAB] = 3;
        g_vars[0xAC] = 0;
        g_vars[0xAD] = 1;
        return;
    }

    if (day == 0) {
        saved_can_skip = g_can_skip;
        g_can_skip     = 1;
        hmenu          = GetMenu(g_hwnd);
        EnableMenuItem(hmenu, 40030, MF_ENABLED);
        DrawMenuBar(g_hwnd);
        pal_set_black();
        buf_clear_show(g_front_buffer);
        fill_buffer(g_back_buffer);

        date_render_page(g_vars[0xAB], 0);
        str_format(name, s_fmt_cal_base, 0);
        h = pak_load(name, &len, 0);
        lf2_draw(g_front_buffer, h, 0, 0, 0);
        handle_free(&h);

        str_format(name, s_fmt_cal_flip, 0);
        flip_frames[0] = pak_load(name, &len, 0);
        date_draw_flip_frame(flip_frames[0], 0);
        handle_free(&flip_frames[0]);

        blit_back_to_front(NULL);
        buf_copy(g_back_buffer, g_front_buffer);
        trans_in(30);
        wait_ticks_or_click(120);
        trans_out(30);
        buf_clear_show(g_front_buffer);
        fill_buffer(g_back_buffer);
        pal_restore();

        g_can_skip = saved_can_skip;
        if (!saved_can_skip) {
            g_skip = 0;
            EnableMenuItem(hmenu, 40030, MF_GRAYED | MF_DISABLED);
            DrawMenuBar(g_hwnd);
        }
        return;
    }

    prev = g_vars[0xAB];
    if (day == 241)
        day = prev + 1;
    g_vars[0xAB] = (BYTE)day;
    g_vars[0xAD] = (BYTE)((day + 5) % 7);

    if (prev >= day) {
        buf_clear_show(g_front_buffer);
        fill_buffer(g_back_buffer);
        pal_restore();
        return;
    }

    saved_can_skip = g_can_skip;
    g_can_skip     = 1;
    hmenu          = GetMenu(g_hwnd);
    EnableMenuItem(hmenu, 40030, MF_ENABLED);
    DrawMenuBar(g_hwnd);
    pal_set_black();
    buf_clear_show(g_front_buffer);
    fill_buffer(g_back_buffer);

    for (k = 0; k < 8; k++) {
        str_format(name, s_fmt_cal_flip, k);
        flip_frames[k] = pak_load(name, &len, 0);
    }

    if (g_fast_datetime)
        prev = g_vars[0xAB];

    date_render_page(prev, 0);
    str_format(name, s_fmt_cal_base, 0);
    h = pak_load(name, &len, 0);
    lf2_draw(g_front_buffer, h, 0, 0, 0);
    handle_free(&h);
    date_draw_flip_frame(flip_frames[0], 0);
    blit_back_to_front(NULL);
    buf_copy(g_back_buffer, g_front_buffer);
    trans_in(30);
    fill_buffer(g_back_buffer);

    if (!g_fast_datetime) {
        saved_se = 0xFF;
        if (!g_se_state) {
            saved_se = g_se_current;
            se_load(5);
        }
        for (cur = prev; cur < day; cur++) {
            date_render_page(cur, 0);
            date_render_page(cur + 1, 1);
            for (frame = 0; frame < 8; frame++) {
                DWORD t0;
                if (frame == 3)
                    se_play(1, 0);
                t0 = tick();
                if (frame < 6) {
                    date_draw_flip_frame(flip_frames[frame], frame);
                } else {
                    lf2_draw(g_front_buffer, flip_frames[frame],
                             g_cal_flip_pos[frame].x, g_cal_flip_pos[frame].y, 0);
                }
                blit_back_to_front(&g_dirty_rect);
                wait_since(t0, 10);
            }
        }
        if (g_se_current != 0xFF) {
            se_wait_end();
            se_unload();
        }
        if (saved_se != 0xFF)
            se_load(saved_se);
    }

    wait_ticks_or_click(120);
    buf_copy(g_back_buffer, g_front_buffer);
    trans_out(30);
    buf_clear_show(g_front_buffer);
    fill_buffer(g_back_buffer);
    for (k = 0; k < 8; k++)
        handle_free(&flip_frames[k]);
    pal_restore();

    g_can_skip = saved_can_skip;
    if (!saved_can_skip) {
        g_skip = 0;
        EnableMenuItem(hmenu, 40030, MF_GRAYED | MF_DISABLED);
        DrawMenuBar(g_hwnd);
    }
}

/* 0x404BB0: composite calendar page-flip frame onto g_front_buffer, replacing
 * mask index 0xD1 (209) with current-day page (back x=0) and 0xD3 (211) with
 * next-day page (back x=242) over the 242x306 calendar window at (199, 88). */
void date_draw_flip_frame(HGLOBAL flip_lf2, int frame)
{
    BYTE *dst, *src;
    int row, col;

    lf2_draw(g_front_buffer, flip_lf2,
             g_cal_flip_pos[frame].x, g_cal_flip_pos[frame].y, 0);

    /* Front offset 251503 = LVNS3_DIB_PIXELS + (479 - 88) * 640 + 199 */
    dst = (BYTE *)mem_lock(g_front_buffer) + LVNS3_DIB_PIXELS + 391 * LVNS3_WIDTH + 199;
    /* Back offset 307624  = LVNS3_DIB_PIXELS + 479 * 640 + 0 */
    src = (BYTE *)mem_lock(g_back_buffer)  + LVNS3_DIB_PIXELS + 479 * LVNS3_WIDTH;

    for (row = 0; row < 306; row++) {
        for (col = 0; col < 242; col++) {
            if (*dst == 0xD1)
                *dst = *src;
            else if (*dst == 0xD3)
                *dst = src[242];
            dst++;
            src++;
        }
        dst -= LVNS3_WIDTH + 242; /* 882: next row down in bottom-up DIB */
        src -= LVNS3_WIDTH + 242;
    }

    mem_unlock(g_back_buffer);
    mem_unlock(g_front_buffer);
}

/* 0x404C80: render a 242x306 calendar page (month, digits, weekday, and
 * Sunday/holiday +26 or Saturday +52 palette shift) into g_back_buffer at x = slot * 242. */
void date_render_page(int day, int slot)
{
    char    name[128];
    DWORD   len;
    HGLOBAL h;
    int     d, month, mday, wday, tens, ones, holiday, shift, x0;

    d       = day - 1;
    holiday = 0;
    if (d < 31) {
        month = 3;
        mday  = d + 1;
        if (mday == 20) /* Vernal Equinox Day */
            holiday = 1;
    } else if (d - 31 < 30) {
        month = 4;
        mday  = (d - 31) + 1;
        if (mday == 29) /* Greenery Day */
            holiday = 1;
    } else {
        month = 5;
        mday  = (d - 31) - 29;
        if (mday == 3 || mday == 5) /* Constitution / Children's Day */
            holiday = 1;
    }

    wday = (d + 6) % 7;
    tens = mday / 10;
    ones = mday % 10;
    if (tens > 3)
        tens = 0;

    x0 = slot * 242;

    str_format(name, s_fmt_cal_month, month);
    h = pak_load(name, &len, 0);
    lf2_draw(g_back_buffer, h, (short)x0, 0, 0);
    handle_free(&h);

    if (tens == 0) {
        str_format(name, s_fmt_cal_digit1, ones);
        h = pak_load(name, &len, 0);
        lf2_draw_abs(g_back_buffer, h, (short)(x0 + 65), 106, 0);
        handle_free(&h);
    } else {
        str_format(name, s_fmt_cal_digit2, tens);
        h = pak_load(name, &len, 0);
        lf2_draw_abs(g_back_buffer, h, (short)(x0 + 36), 108, 0);
        handle_free(&h);

        str_format(name, s_fmt_cal_digit2, ones);
        h = pak_load(name, &len, 0);
        lf2_draw_abs(g_back_buffer, h, (short)(x0 + 122), 108, 0);
        handle_free(&h);
    }

    str_format(name, s_fmt_cal_wday, wday);
    h = pak_load(name, &len, 0);
    lf2_draw_abs(g_back_buffer, h, (short)(x0 + 82), 257, 0);
    handle_free(&h);

    shift = 0;
    if (wday == 0 || holiday)
        shift = 26; /* red */
    else if (wday == 6)
        shift = 52; /* blue */
    if (!shift)
        return;

    /* Shift indices 0..25 to the holiday/weekend palette bank (original omits mem_unlock) */
    {
        BYTE *p = (BYTE *)mem_lock(g_back_buffer) + LVNS3_DIB_PIXELS + 479 * LVNS3_WIDTH + x0;
        int row, col;
        for (row = 0; row < 306; row++) {
            for (col = 0; col < 242; col++) {
                if (*p < 26)
                    *p = (BYTE)(*p + shift);
                p++;
            }
            p -= LVNS3_WIDTH + 242;
        }
    }
}

/* =========================================================================
 * Screen quake & zoom punch (0x408280, 0x408A20)
 * ========================================================================= */

/* 0x408280: bytecode 92 / msg BC: screen shake using offset table (mode % 10)
 * and sound effect (mode / 10). */
void screen_quake(int mode)
{
    const ShortPair *tbl, *step;
    HGLOBAL quake_h;
    BYTE   *quake_buf;
    BYTE    saved_weather, saved_se, se_id;
    DWORD  *dst32, *src32;
    int     n;

    g_in_transition = 1;
    saved_weather   = g_weather;
    if (g_weather) {
        g_weather_erase = 1;
        weather_redraw();
    }

    g_front_bmi    = (BITMAPINFO *)mem_lock(g_front_buffer);
    g_front_pixels = (BYTE *)g_front_bmi + LVNS3_DIB_PIXELS;
    quake_h        = mem_alloc(LVNS3_WIDTH * LVNS3_HEIGHT, "quake buf");
    quake_buf      = (BYTE *)mem_lock(quake_h);

    src32 = (DWORD *)g_front_pixels;
    dst32 = (DWORD *)quake_buf;
    for (n = (LVNS3_WIDTH * LVNS3_HEIGHT) / 4; n > 0; n--)
        *dst32++ = *src32++;

    if (g_skip == 1) {
        tbl = g_quake_tbl_none;
    } else {
        switch (mode % 10) {
        case 0:  tbl = g_quake_tbl_0;    break;
        case 1:  tbl = g_quake_tbl_1;    break;
        case 2:  tbl = g_quake_tbl_2;    break;
        case 3:  tbl = g_quake_tbl_3;    break;
        default: tbl = g_quake_tbl_none; break;
        }
    }

    if (g_skip == 1) {
        se_id = 0xFF;
    } else {
        switch (mode / 10) {
        case 0:  se_id = 0xFF; break;
        case 1:  se_id = 18;   break;
        case 2:  se_id = 31;   break;
        case 3:  se_id = 3;    break;
        case 4:  se_id = 2;    break;
        case 5:  se_id = 1;    break;
        default: se_id = 39;   break;
        }
    }

    saved_se = 0xFF;
    if (!g_se_state && se_id != 0xFF) {
        saved_se = g_se_current;
        se_load(se_id);
        se_play(1, 0);
    }

    for (step = tbl; ; step++) {
        DWORD t0  = tick();
        int   dx  = step->x;
        int   dy  = step->y;
        int   off = dy * LVNS3_WIDTH + dx;
        int   count;

        if (off >= 0) {
            dst32 = (DWORD *)g_front_pixels;
            src32 = (DWORD *)(quake_buf + off);
            count = 0x12C00 - (off >> 2);
        } else {
            int neg = -off;
            dst32 = (DWORD *)(g_front_pixels + neg);
            src32 = (DWORD *)quake_buf;
            count = 0x12C00 - (neg >> 2);
        }
        while (count--)
            *dst32++ = *src32++;

        /* Mask 16-pixel side border with black (0xE4) */
        if (dx != 0) {
            int    row;
            DWORD *p = (DWORD *)g_front_pixels;
            if (dx >= 0)
                p += 156; /* byte offset 624 (right 16 pixels) */
            for (row = 0; row < LVNS3_HEIGHT; row++) {
                p[0] = 0xE4E4E4E4u;
                p[1] = 0xE4E4E4E4u;
                p[2] = 0xE4E4E4E4u;
                p[3] = 0xE4E4E4E4u;
                p   += 160;
            }
        }

        /* Mask 16-row top/bottom border with black (0xE4) */
        if (dy != 0) {
            DWORD *p = (DWORD *)g_front_pixels;
            int    k = 0xA00; /* 16 * 640 / 4 dwords */
            if (dy >= 0)
                p += 0x12200; /* (480 - 16) * 160 dwords */
            while (k--)
                *p++ = 0xE4E4E4E4u;
        }

        if (saved_weather) {
            g_weather_draw_only = 1;
            g_weather           = saved_weather;
            weather_redraw();
        }
        blit_back_to_front(NULL);
        if (saved_weather) {
            g_weather_erase = 1;
            g_weather       = saved_weather;
            weather_redraw();
        }

        if (dx == 0 && dy == 0)
            break;
        wait_since(t0, 4);
    }

    mem_unlock(g_front_buffer);
    mem_unlock(quake_h);
    mem_free(quake_h);

    if (saved_weather) {
        g_weather_draw_only = 1;
        g_weather           = saved_weather;
        weather_redraw();
    }
    g_in_transition = 0;
    if (g_se_current != 0xFF) {
        se_wait_end();
        se_unload();
    }
    if (saved_se != 0xFF)
        se_load(saved_se);
}

/* 0x408A20: bytecode 9A / msg F8: sine-eased StretchDIBits zoom punch.
 *   mode 0 : 1200 ms (120 ms skip) centred zoom + SE 24
 *   mode 1..5 : 2000 ms (200 ms skip) directional/centred zoom + SE 40 */
void zoom_punch(int mode)
{
    HDC   hdc;
    DWORD start, t0;
    BYTE  saved_weather, saved_se;
    int   duration, running;
    int   src_x = 0, src_y = 0, src_w = g_fb_width, src_h = g_fb_height;

    if (mode == 0)
        duration = (g_skip == 1) ? 120 : 1200;
    else
        duration = (g_skip == 1) ? 200 : 2000;

    g_in_transition = 1;
    saved_weather   = g_weather;
    if (g_weather) {
        g_weather_erase = 1;
        weather_redraw();
    }

    hdc = (g_window_mode == 40000) ? GetWindowDC(g_hwnd) : GetDC(g_hwnd);
    SelectPalette(hdc, g_hpal, FALSE);
    RealizePalette(hdc);

    g_front_bmi    = (BITMAPINFO *)mem_lock(g_front_buffer);
    g_front_pixels = (BYTE *)g_front_bmi + LVNS3_DIB_PIXELS;

    saved_se = 0xFF;
    if (!g_se_state) {
        saved_se = g_se_current;
        se_load((BYTE)(mode == 0 ? 24 : 40));
        se_play(1, 0);
    }

    running = 1;
    start   = GetTickCount();
    do {
        int elapsed = (int)(GetTickCount() - start);
        int s, dx, dy, dst_x, dst_y;

        t0 = tick();
        if (elapsed > duration) {
            s       = 0;
            running = 0;
        } else {
            s = sin_deg((WORD)(elapsed * 180 / duration));
        }

        switch (mode) {
        case 0: /* centred */
            src_x = (s * 160) / 32768;
            src_y = (s * 120) / 32768;
            src_w = g_fb_width  - src_x * 2;
            src_h = g_fb_height - src_y * 2;
            break;
        case 1: /* top-left (bottom-up DIB: high YSrc = top) */
            src_x = 0;
            src_y = (s * 240) / 32768;
            src_w = g_fb_width  - (s * 320) / 32768;
            src_h = g_fb_height - src_y;
            break;
        case 2: /* top-right */
            src_x = (s * 320) / 32768;
            src_w = g_fb_width  - src_x;
            src_y = (s * 240) / 32768;
            src_h = g_fb_height - src_y;
            break;
        case 3: /* top-centre */
            dx    = (s * 320) / 32768;
            dy    = (s * 240) / 32768;
            src_x = dx / 2;
            src_y = dy;
            src_w = g_fb_width  - dx;
            src_h = g_fb_height - dy;
            break;
        case 4: /* bottom-centre */
            dx    = (s * 320) / 32768;
            src_x = dx / 2;
            src_y = 0;
            src_w = g_fb_width  - dx;
            src_h = g_fb_height - (s * 240) / 32768;
            break;
        case 5: /* centred */
            dx    = (s * 320) / 32768;
            dy    = (s * 240) / 32768;
            src_x = dx / 2;
            src_y = dy / 2;
            src_w = g_fb_width  - dx;
            src_h = g_fb_height - dy;
            break;
        }

        if (saved_weather) {
            g_weather_draw_only = 1;
            g_weather           = saved_weather;
            weather_redraw();
        }

        if (g_window_mode == 40000) {
            dst_x = g_frame_w;
            dst_y = g_frame_h + g_caption_h;
        } else {
            dst_x = 0;
            dst_y = 0;
        }
        StretchDIBits(hdc, dst_x, dst_y, g_client_w, g_client_h,
                      src_x, src_y, src_w, src_h,
                      g_front_pixels, g_front_bmi, DIB_PAL_COLORS, SRCCOPY);
        wait_since(t0, 2);

        if (saved_weather) {
            g_weather_erase = 1;
            g_weather       = saved_weather;
            weather_redraw();
        }
    } while (running);

    mem_unlock(g_front_buffer);
    ReleaseDC(g_hwnd, hdc);
    DrawMenuBar(g_hwnd);

    if (saved_weather) {
        g_weather_draw_only = 1;
        g_weather           = saved_weather;
        weather_redraw();
    }
    g_in_transition = 0;
    if (g_se_current != 0xFF) {
        se_wait_end();
        se_unload();
    }
    if (saved_se != 0xFF)
        se_load(saved_se);
}

/* =========================================================================
 * Claw & blood effects (0x408550, 0x4086A0, 0x408920, 0x40B230)
 * ========================================================================= */

/* 0x408550: stamp 1-bpp splatter mask idx (0..2) centred at bottom-up (cx, cy)
 * onto fb_pixels using palette index 0 (red), expanding g_dirty_rect. */
void blood_splat(int cx, int cy, BYTE *fb_pixels, int idx)
{
    static const int dims[3][2] = {
        { 152,  96 }, /* 0x426008: 19 bytes/row x 96 */
        { 104, 112 }, /* 0x426728: 13 bytes/row x 112 */
        { 128, 128 }  /* 0x426CD8: 16 bytes/row x 128 */
    };
    const BYTE *mask = NULL;
    BYTE       *row_dst;
    int         w, h, stride, x0, y0, row, py;

    w      = dims[idx][0];
    h      = dims[idx][1];
    stride = w / 8;
    if (idx == 0)
        mask = g_blood_mask_0;
    else if (idx == 1)
        mask = g_blood_mask_1;
    else if (idx == 2)
        mask = g_blood_mask_2;

    x0      = cx - w / 2;
    y0      = cy - h / 2;
    row_dst = fb_pixels + y0 * LVNS3_WIDTH + x0;

    for (row = 0, py = y0; row < h; row++, py++) {
        if (py >= LVNS3_HEIGHT)
            break;
        if (py < 0) {
            mask += stride;
        } else {
            BYTE *dst = row_dst;
            int   px  = x0;
            int   col_byte;

            for (col_byte = 0; col_byte < stride; col_byte++) {
                BYTE bits;
                int  bit;

                if (px >= LVNS3_WIDTH) {
                    mask += stride - col_byte;
                    break;
                }
                bits = *mask++;
                for (bit = 0; bit < 8; bit++) {
                    if (px >= LVNS3_WIDTH)
                        break;
                    if (px >= 0 && (bits & 0x80))
                        *dst = 0;
                    dst++;
                    px++;
                    bits <<= 1;
                }
            }
        }
        row_dst += LVNS3_WIDTH;
    }

    rect_expand(&g_dirty_rect, x0, LVNS3_HEIGHT - h - y0, x0 + w, LVNS3_HEIGHT - y0);
}

/* 0x4086A0: bytecode 99 / msg CD / bg 252: diagonal red blood splatter from
 * top-right (640, 480) to bottom-left (0, 0). animate == 1 fades out current
 * scene, blits each step, caches bg 252, and dims; animate == 0 builds bg 252
 * silently for bg_load(252). */
void blood_slash(int animate)
{
    BYTE *fb;
    DWORD t0;
    int   i, radius, y, x100;

    if (animate == 1) {
        show_back();
        pal_fade_dim_to_black(1);
        bg_free();
        g_cg_v = 0xFF;
        g_cg_h = 0xFF;
        for (i = 0; i < 6; i++) {
            g_chr_order[i] = 0xFFFF;
            g_chr_id[i]    = 0xFFFF;
        }
        g_color_filter    = 0;
        g_chr_pal_slot[1] = 0xFFFFFFFFu;
        g_chr_pal_slot[0] = 0xFFFFFFFFu;
    }

    buf_clear_show(g_front_buffer);
    pal_set_entry(&g_pal_cur[0], 0xFF, 0, 0);
    pal_restore();

    radius = 100;
    y      = 480;
    x100   = 64000;
    fb     = (BYTE *)mem_lock(g_front_buffer) + LVNS3_DIB_PIXELS;
    t0     = tick();

    do {
        int j, splats = radius / 25 + 1;
        for (j = 0; j < splats; j++) {
            int   r_idx   = random_byte(2);
            int   r_ang_y = random_byte(2);
            short c       = cos_deg((WORD)((r_ang_y * 360) / 256));
            int   r_ang_x = random_byte(2);
            short s       = sin_deg((WORD)((r_ang_x * 360) / 256));
            int   sx      = (radius * (s >> 8)) / 100 + x100 / 100;
            int   sy      = (radius * (c >> 8)) / 100 + y;
            blood_splat(sx, sy, fb, (r_idx * 3) / 256);
        }
        x100   -= 6400;
        radius -= 10;
        if (animate == 1) {
            wait_since(t0, 1);
            blit_back_to_front(&g_dirty_rect);
            t0 = tick();
        }
        y -= 48;
    } while (y >= 0);

    mem_unlock(g_front_buffer);
    buf_copy(g_back_buffer, g_front_buffer);

    if (animate == 1) {
        g_bg_buf = mem_alloc(LVNS3_WIDTH * LVNS3_HEIGHT, "BACK GRP");
        bg_backup(g_bg_buf, g_back_buffer);
        g_bg_shown  = 252;
        g_bg_stored = 252;
        pal_copy_all(g_pal_bg, g_pal_cur);
        pal_copy_range(g_pal_base, g_pal_cur, 0, 124);
        wait_ticks(30);
        pal_dim();
    }
}

/* 0x408920: bytecode 97 / msg CA: 4-frame claw slash (CLAW01W..04W.LFG) + SE 18 */
void claw_effect(void)
{
    char    name[80];
    DWORD   len;
    HGLOBAL h;
    int     i;

    show_back();
    pal_fade_dim_to_black(3);
    bg_free();
    buf_clear_show(g_front_buffer);
    se_load(18);
    se_play(1, 0);

    for (i = 0; i < 4; i++) {
        DWORD t0 = tick();
        str_format(name, "CLAW%02dW.LFG", i + 1);
        h = pak_load(name, &len, 0);
        lfg_decode_handle(g_front_buffer, h, 0, 0);
        handle_free(&h);
        pal_restore();
        wait_since(t0, 2);
        blit_back_to_front(NULL);
    }

    pal_fade_to_black(1);
    se_wait_end();
    se_unload();
    bg_load(0);
    buf_clear_show(g_front_buffer);
    pal_scale((short)g_pal_steps, 0);
}

/* 0x40B230: bytecode 98 / msg CB (keep_red=1) and trans_out (keep_red=0):
 * procedural red blood wave dripping from top of screen using 17 control columns
 * and 32 x 20-pixel segments eased by g_blood_curve (0x427560). */
void blood_drip(int keep_red)
{
    short ctrl_y[33];
    short vel[17];
    short col_y[17];
    BYTE *fb;
    BYTE  saved_weather;
    int   i, still_dripping;

    g_in_transition = 1;
    saved_weather   = g_weather;
    if (g_weather) {
        g_weather_erase = 1;
        weather_redraw();
    }

    pal_set_entry(&g_pal_cur[PAL_WEATHER], 0xFF, 0, 0);
    pal_restore();

    fb = (BYTE *)mem_lock(g_front_buffer) + LVNS3_DIB_PIXELS;
    for (i = 0; i < 17; i++) {
        vel[i]   = 1;
        col_y[i] = 0;
    }

    do {
        DWORD t0    = tick();
        int   max_y = 0;
        int   min_y = LVNS3_HEIGHT;
        int   m, seg;

        random_byte(1);
        still_dripping = 0;

        /* Randomly accelerate 4 of the 17 control columns */
        for (m = 0; m < 4; m++) {
            int idx = (random_byte(2) * 17) / 256;
            vel[idx]++;
        }

        /* Advance control columns and compute midpoints */
        for (i = 0; i < 17; i++) {
            int y = col_y[i];
            if (y < min_y)
                min_y = y;
            y += vel[i];
            if (y > max_y)
                max_y = y;
            col_y[i]      = (short)y;
            ctrl_y[i * 2] = (short)y;
        }
        for (i = 0; i < 16; i++)
            ctrl_y[i * 2 + 1] = (short)((col_y[i] + col_y[i + 1]) / 2);

        /* Interpolate 32 x 20-px segments and fill vertical red columns */
        for (seg = 0; seg < 32; seg++) {
            int dx;
            for (dx = 0; dx < 20; dx++) {
                int   x = seg * 20 + dx;
                int   base, diff, curve, y_end, y_clamped, rows;
                BYTE *dst;

                if (seg & 1) {
                    base  = ctrl_y[seg];
                    diff  = ctrl_y[seg + 1] - base;
                    curve = g_blood_curve[dx];
                } else {
                    base  = ctrl_y[seg + 1];
                    diff  = ctrl_y[seg] - base;
                    curve = g_blood_curve[19 - dx];
                }
                y_end = ((curve * diff) >> 16) + base;
                if (y_end < LVNS3_HEIGHT) {
                    still_dripping = 1;
                    y_clamped      = y_end;
                } else {
                    y_clamped = LVNS3_HEIGHT - 1;
                }

                dst = fb + (479 - min_y) * LVNS3_WIDTH + x;
                for (rows = y_clamped - min_y + 1; rows > 0; rows--) {
                    *dst = PAL_WEATHER;
                    dst -= LVNS3_WIDTH;
                }
            }
        }

        if (saved_weather) {
            g_weather_draw_only = 1;
            g_weather           = saved_weather;
            weather_redraw();
            blit_back_to_front(NULL);
            g_weather_erase = 1;
            g_weather       = saved_weather;
            weather_redraw();
        } else {
            rect_set(&g_dirty_rect, 0, min_y, LVNS3_WIDTH - 1, max_y);
            blit_back_to_front(&g_dirty_rect);
        }
        wait_since(t0, 2);
    } while (still_dripping);

    mem_unlock(g_front_buffer);
    if (saved_weather) {
        g_weather_draw_only = 1;
        g_weather           = saved_weather;
        weather_redraw();
    }
    g_in_transition = 0;

    if (!keep_red) {
        fill_buffer(g_back_buffer);
        pal_fade_to_black(1);
        buf_clear_show(g_front_buffer);
    } else {
        pal_set_entry(&g_pal_cur[0], 0xFF, 0, 0);
        pal_restore();
        screen_fill(0);
        buf_copy(g_back_buffer, g_front_buffer);
        g_cg_v     = 0xFF;
        g_bg_shown = 253;
        g_cg_h     = 0xFF;
    }

    for (i = 0; i < 6; i++) {
        g_chr_order[i] = 0xFFFF;
        g_chr_id[i]    = 0xFFFF;
    }
    g_chr_pal_slot[1] = 0xFFFFFFFFu;
    g_chr_pal_slot[0] = 0xFFFFFFFFu;
}
