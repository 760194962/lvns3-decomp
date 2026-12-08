/* Music Room & Ending Staff Rolls (0x406B60-0x406C70, 0x41E470-0x41E4F0,
 * 0x41F160-0x41F770).
 *
 * Hand-cleaned from src/auto/. Behaviour notes: docs/extras-and-endings.md.
 */
#include "lvns3.h"

/* Music room tables */
extern const short  g_music_composer_idx[34]; /* 0x425BA8 track -> composer index */
extern const BYTE   g_music_menu_en[4];       /* 0x425BEC {1, 1, 1, 1} */
extern const BYTE   g_music_room_list[40];    /* 0x428518 music number per slot */
extern const BYTE   g_str_music_title[];      /* 0x429768 */
extern BYTE         g_str_music_no[];         /* 0x429778 "NO.xx" template (+9/+11 patched) */
extern const BYTE   g_str_music_playing[];    /* 0x429788 */
extern const BYTE   g_str_music_select[];     /* 0x429798 */
extern const BYTE   g_str_music_composer[];   /* 0x4297A8 */
extern const BYTE  *g_music_composers[];      /* 0x429808 */
extern const BYTE  *g_music_controls[4];      /* 0x429860 Prev / Play / Fade / Next */
extern const BYTE  *g_music_titles[34];       /* 0x429AF8 */
extern const BYTE   g_fullwidth_zero_lo;      /* 0x429B81 low byte of fullwidth '0' */

/* Staff roll tables & state */
extern const PALETTEENTRY g_pal_default[PAL_COUNT]; /* 0x4285B8 */
extern const BYTE   g_staff_credits[];        /* 0x42A528 14 credit pages (0xAF-terminated) */
extern const BYTE   g_staff_lyrics[];         /* 0x42A898 14 Brand-new Heart lyric lines */
extern const BYTE   g_staff_bgs[13];          /* 0x42AA98 13 background IDs */
extern const DWORD  g_staff_lyric_times[14];  /* 0x42AAA8 ms timestamps for lyrics */
extern const DWORD  g_staff_shrink_time;      /* 0x42AAE0 5000 ms */
extern const DWORD  g_staff_page_times[14][3];/* 0x42AAE4 {t_in, t_white, t_next} per page */
extern const DWORD  g_staff_leaf_time;        /* 0x42AB88 ms timestamp for leaf.lf2 */
extern const BYTE  *g_staff_last_lyric;       /* 0x42F710 lyric 12 pointer (re-drawn over leaf.lf2) */
extern int          g_staff_lyric_idx;        /* 0x42F714 0..14 */
extern DWORD        g_staff_clock;            /* 0x42F718 GetTickCount base */

extern BYTE         g_cg_v;                   /* 0x434D4C active V CG id */
extern WORD         g_weather_erase;          /* 0x43B652 */
extern WORD         g_weather_draw_only;      /* 0x43CA08 */

/* Cross-module prototypes */
void    cd_play(BYTE n, int loop);                                        /* 0x401230 */
void    cd_stop(void);                                                    /* 0x401490 */
void    cd_mark_finish(void);                                             /* 0x401510 */
void    cd_fade_out(void);                                                /* 0x401520 */
void    pal_copy_all(PALETTEENTRY *dst, const PALETTEENTRY *src);         /* 0x4039E0 */
void    pal_set_text_colors(void);                                        /* 0x403430 */
void    pal_set_entry(PALETTEENTRY *pe, BYTE r, BYTE g, BYTE b);          /* 0x40E770 */
void    pal_dim(void);                                                    /* 0x40ED00 */
void    pal_undim(void);                                                  /* 0x40EFA0 */
void    pal_fade_any_to_black(int units);                                 /* 0x40E6D0 */
void    pal_fade_from_white(short units);                                 /* 0x40F830 */
void    pal_fade_to_white(short units);                                   /* 0x40F9B0 */
void    pal_restore(void);                                                /* 0x40FB30 */
void    staff_fade_from_white(short units);                               /* 0x41EE80 */
void    staff_fade_to_white(short units);                                 /* 0x41EFF0 */
void    rect_set(RECT *r, int l, int t, int ri, int b);                   /* 0x403A70 */
void    buf_fill_rect(HGLOBAL h, int x0, int y0, int x1, int y1, WORD c); /* 0x403B60 */
void    buf_clear_show(HGLOBAL h);                                        /* 0x403C40 */
void    fill_buffer(HGLOBAL h);                                           /* 0x403CB0 */
void    buf_copy(HGLOBAL dst, HGLOBAL src);                               /* 0x403D00 */
void    buf_copy_rect(HGLOBAL dst, HGLOBAL src, const RECT *r);           /* 0x403D70 */
void    blit_back_to_front(RECT *dirty);                                  /* 0x404190 */
void    image_shrink(BYTE *dst_top, const BYTE *src_top, int w, int h);   /* 0x41EE10 */
void    bg_load(BYTE id);                                                 /* 0x405930 */
void    cg_load_v(BYTE id);                                               /* 0x410090 */
void    trans_out(short fx);                                              /* 0x408EE0 */
void    trans_in(short fx);                                               /* 0x41A180 */
HGLOBAL pak_load(const char *name, DWORD *len, int pak);                  /* 0x40C6B0 */
int     lf2_draw(HGLOBAL dst, HGLOBAL lf2, int x, int y, int pal_base);   /* 0x40BCC0 */
void    weather_set(BYTE mode);                                           /* 0x415F70 */
void    weather_stop(void);                                               /* 0x416570 */
void    weather_redraw(void);                                             /* 0x4165D0 */
void    text_clear(void);                                                 /* 0x416690 */
void    show_back(void);                                                  /* 0x418BB0 */
const BYTE *msg_run(WORD x, WORD y, const BYTE *msg, WORD col, WORD sh, int a, int b); /* 0x4121A0 */
WORD    menu_run(const BYTE **items, WORD count, const BYTE *enabled,
                 WORD init_cur, WORD allow_cancel, WORD in_choice, WORD auto_move); /* 0x4157D0 */

/* 0x406B60: draw track number "NO.xx", title, and composer at row y (150 = playing, 250 = selected). */
void music_room_draw_track(WORD idx, WORD y)
{
    g_str_music_no[9]  = (BYTE)(g_fullwidth_zero_lo + (idx / 10));
    g_str_music_no[11] = (BYTE)(g_fullwidth_zero_lo + (idx % 10));

    rect_set(&g_dirty_rect, 240, y, 602, y + 55);
    buf_copy_rect(g_front_buffer, g_back_buffer, &g_dirty_rect);
    msg_run(240, y, g_str_music_no, PAL_TEXT_WHITE, PAL_TEXT_BLACK, 0, 0);
    msg_run(384, y, g_music_titles[idx], PAL_TEXT_WHITE, PAL_TEXT_BLACK, 0, 0);
    msg_run(240, (WORD)(y + 30), g_music_composers[g_music_composer_idx[idx]],
            PAL_TEXT_WHITE, PAL_TEXT_BLACK, 0, 0);
    blit_back_to_front(&g_dirty_rect);
}

/* 0x406C70: hidden title menu item 5 (blank glyph at 416, 252) — 34-track Music Room. */
int music_room(void)
{
    WORD sel_idx = 0;
    WORD draw_idx = 0, draw_y = 250;

    bg_load(11);
    cd_stop();
    cd_play(0, 0);
    weather_set(4);
    trans_in(0);
    wait_ticks(30);
    pal_dim();

    msg_run(260, 80, g_str_music_title, PAL_TEXT_WHITE, PAL_TEXT_BLACK, 0, 0);
    blit_back_to_front(&g_dirty_rect);
    msg_run(96, 150, g_str_music_playing, PAL_TEXT_WHITE, PAL_TEXT_BLACK, 0, 0);
    msg_run(96, 180, g_str_music_composer, PAL_TEXT_WHITE, PAL_TEXT_BLACK, 0, 0);
    blit_back_to_front(&g_dirty_rect);
    music_room_draw_track(0, 150);

    msg_run(96, 250, g_str_music_select, PAL_TEXT_WHITE, PAL_TEXT_BLACK, 0, 0);
    msg_run(96, 280, g_str_music_composer, PAL_TEXT_WHITE, PAL_TEXT_BLACK, 0, 0);
    blit_back_to_front(&g_dirty_rect);

    for (;;) {
        music_room_draw_track(draw_idx, draw_y);
        for (;;) {
            WORD act = menu_run(g_music_controls, 4, g_music_menu_en, 0xFFFF, 1, 0, 0);
            if (act == 0xFFFF) {
                trans_out(0);
                cd_stop();
                weather_stop();
                return 1;
            }
            if (act == 0) {
                sel_idx = (sel_idx == 0) ? 33 : (WORD)(sel_idx - 1);
                draw_idx = sel_idx; draw_y = 250;
                break;
            } else if (act == 1) {
                music_room_draw_track(sel_idx, 150);
                cd_stop();
                cd_play(g_music_room_list[sel_idx], 0);
            } else if (act == 2) {
                cd_fade_out();
            } else if (act == 3) {
                sel_idx = (WORD)((sel_idx + 1) % 34);
                draw_idx = sel_idx; draw_y = 250;
                break;
            }
        }
    }
}

/* 0x41E470: wait until g_staff_clock + ms; returns 1 early on left/right click. */
int staff_wait_click(DWORD ms)
{
    input_clear();
    for (;;) {
        pump_messages();
        if (g_input_flags & (INP_CANCEL | INP_OK)) {
            input_clear();
            return 1;
        }
        if (GetTickCount() >= g_staff_clock + ms)
            return 0;
    }
}

/* 0x41E4C0: wait until g_staff_clock + ms (unskippable); always returns 0. */
int staff_wait_until(DWORD ms)
{
    input_clear();
    while (GetTickCount() < g_staff_clock + ms)
        pump_messages();
    return 0;
}

/* 0x41F770: emit the next Brand-new Heart lyric line at (0, 420) when clock reaches
 * g_staff_lyric_times[g_staff_lyric_idx]. Clears strip with index 232 (white) except
 * on the final leaf.lf2 lyric (index 13, cleared with index 0). */
const BYTE *staff_draw_lyric(const BYTE *p, DWORD deadline)
{
    WORD fill_col;
    const BYTE *next;

    if (g_staff_lyric_idx >= 14 || *p == 0xAF || deadline < g_staff_lyric_times[g_staff_lyric_idx])
        return p;
    if (staff_wait_until(g_staff_lyric_times[g_staff_lyric_idx]))
        return NULL;
    if (g_staff_lyric_idx == 12)
        g_staff_last_lyric = p;

    fill_col = (g_staff_lyric_idx == 13) ? 0 : 232;
    buf_fill_rect(g_front_buffer, 0, 420, 639, 450, fill_col);
    next = msg_run(0, 420, p, 234, 233, 0, 0);
    blit_back_to_front(&g_dirty_rect);
    g_staff_lyric_idx++;
    return next;
}

/* Helper: shrink the initial CG from 100% down to 70% (448x336) over 2000 ms onto white. */
static void staff_shrink_intro(BYTE saved_weather)
{
    BYTE *src_top = (BYTE *)mem_lock(g_back_buffer) + LVNS3_DIB_PIXELS + 640 * 479;
    BYTE *dst_top = (BYTE *)mem_lock(g_front_buffer) + LVNS3_DIB_PIXELS + 640 * 479;
    DWORD t0 = GetTickCount();
    int prev_scale = 1000, running = 1;

    while (running) {
        int scale = 1000 - (int)((GetTickCount() - t0) * 300 / 2000);
        if (scale <= 700) {
            scale = 700;
            running = 0;
        }
        if (prev_scale != scale) {
            prev_scale = scale;
            buf_fill_rect(g_front_buffer, 0, 0, 639, 479, 232);
            image_shrink(dst_top, src_top, scale * 640 / 1000, scale * 480 / 1000);
            if (saved_weather) {
                g_weather_draw_only = 1;
                g_weather = saved_weather;
                weather_redraw();
                blit_back_to_front(NULL);
                g_weather = saved_weather;
                g_weather_erase = 1;
                weather_redraw();
            } else {
                blit_back_to_front(NULL);
            }
        }
        pump_messages();
    }
    mem_unlock(g_front_buffer);
    mem_unlock(g_back_buffer);
}

/* 0x41E4F0: bytecode 95 00 — normal ending credits roll (skippable by click).
 * Shrinks current CG (or V93) to 448x336 over white, displays 14 credit pages fading
 * white -> pink (255,10,127) with shadow (255,194,229) over 13 backgrounds, then leaf.lf2. */
void staff_roll_credits(void)
{
    WORD saved_mode = g_game_mode;
    BYTE saved_weather;
    int aborted = 0;
    int page = 0;
    const BYTE *p = g_staff_credits;

    g_game_mode = 6;
    g_skip = 0;
    g_can_skip = 0;
    if (g_disp_state == DISP_DIM)
        pal_undim();
    wait_ticks(120);
    cd_mark_finish();
    cd_fade_out();
    wait_ticks(60);
    cd_play(31, 0);
    g_staff_clock = GetTickCount();

    if (!g_cg_v) {
        cg_load_v(147); /* V93 */
        trans_in(0);
    }

    saved_weather = g_weather;
    g_in_transition = 1;
    if (saved_weather) {
        g_weather_erase = 1;
        weather_redraw();
    }
    pal_set_entry(&g_pal_cur[232], 255, 255, 255);
    pal_set_entry(&g_pal_cur[234], 255, 255, 255);
    pal_set_entry(&g_pal_cur[233], 255, 255, 255);
    pal_restore();

    aborted = staff_wait_until(g_staff_shrink_time);
    if (!aborted)
        staff_shrink_intro(saved_weather);
    if (saved_weather) {
        g_weather_draw_only = 1;
        g_weather = saved_weather;
        weather_redraw();
    }
    g_in_transition = 0;

    while (!aborted && page < 14) {
        DWORD t0;
        BYTE w_fade = 0;
        int prev_step = -1, fading = 1;

        pal_set_entry(&g_pal_cur[234], 255, 255, 255);
        pal_set_entry(&g_pal_cur[233], 255, 255, 255);
        while (*p != 0xAF) {
            p = msg_run(0, 0, p, 234, 233, 0, 0);
            blit_back_to_front(&g_dirty_rect);
        }
        p++;

        aborted = staff_wait_click(g_staff_page_times[page][0]);
        if (aborted)
            break;

        if (g_bpp > 8) {
            g_in_transition = 1;
            w_fade = g_weather;
            if (w_fade) {
                g_weather_erase = 1;
                weather_redraw();
            }
        }
        t0 = GetTickCount();
        while (fading) {
            int el = (int)(GetTickCount() - t0);
            int step;
            if (el > 800) { el = 800; fading = 0; }
            step = el * g_pal_steps / 800;
            if (prev_step != step || !fading) {
                BYTE fg_g = (BYTE)(255 - step * 245 / g_pal_steps);
                BYTE fg_b = (BYTE)(255 - step * 128 / g_pal_steps);
                BYTE sh_g = (BYTE)(255 - step * 61  / g_pal_steps);
                BYTE sh_b = (BYTE)(255 - step * 26  / g_pal_steps);
                if (w_fade) {
                    g_weather_draw_only = 1;
                    g_weather = w_fade;
                    weather_redraw();
                }
                pal_set_entry(&g_pal_cur[234],  255, fg_g, fg_b);
                pal_set_entry(&g_pal_disp[234], 255, fg_g, fg_b);
                pal_set_entry(&g_pal_cur[233],  255, sh_g, sh_b);
                pal_set_entry(&g_pal_disp[233], 255, sh_g, sh_b);
                AnimatePalette(g_hpal, 0, PAL_COUNT, g_pal_disp);
                if (g_bpp > 8)
                    blit_back_to_front(NULL);
                if (w_fade) {
                    g_weather_erase = 1;
                    g_weather = w_fade;
                    weather_redraw();
                }
            }
            prev_step = step;
            pump_messages();
        }
        if (w_fade) {
            g_weather_draw_only = 1;
            g_weather = w_fade;
            weather_redraw();
        }
        g_in_transition = 0;

        if (page == 13) {
            aborted = staff_wait_click(g_staff_page_times[page][1]);
            break;
        }
        aborted = staff_wait_click(g_staff_page_times[page][1]);
        if (aborted)
            break;

        pal_fade_to_white(1);
        bg_load(g_staff_bgs[page]);
        {
            BYTE *src = (BYTE *)mem_lock(g_bg_buf);
            BYTE *dst = (BYTE *)mem_lock(g_back_buffer) + LVNS3_DIB_PIXELS;
            buf_fill_rect(g_back_buffer, 0, 0, 639, 479, 232);
            image_shrink(dst + 640 * 479, src + 640 * 479, 448, 336);
            mem_unlock(g_back_buffer);
            mem_unlock(g_bg_buf);
        }
        text_clear();

        aborted = staff_wait_click(g_staff_page_times[page][2]);
        if (aborted)
            break;
        pal_set_entry(&g_pal_cur[234], 255, 255, 255);
        pal_set_entry(&g_pal_cur[233], 255, 255, 255);
        pal_fade_from_white(2);
        page++;
    }

    if (!aborted) {
        HGLOBAL leaf;
        DWORD len;

        pal_fade_to_white(2);
        pal_set_entry(&g_pal_cur[0], 255, 255, 255);
        buf_fill_rect(g_back_buffer, 0, 0, 639, 479, 0);
        buf_fill_rect(g_front_buffer, 0, 0, 639, 479, 0);
        leaf = pak_load("leaf.lf2", &len, 0);
        lf2_draw(g_back_buffer, leaf, 0, 0, PAL_CHR_BANK0);
        handle_free(&leaf);
        show_back();
        blit_back_to_front(NULL);
        aborted = staff_wait_click(g_staff_leaf_time);
        weather_set(4);
        if (!aborted) {
            pal_fade_from_white(2);
            wait_confirm();
        }
    }

    pal_fade_any_to_black(1);
    weather_stop();
    buf_clear_show(g_front_buffer);
    fill_buffer(g_back_buffer);
    pal_set_text_colors();
    pal_copy_all(g_pal_cur, g_pal_default);
    pal_restore();
    cd_mark_finish();
    cd_fade_out();
    g_game_mode = saved_mode;
}

/* 0x41F160: bytecode 95 nn (nn != 0) — unskippable Brand-new Heart lyrics roll.
 * Shrinks current CG (or V98) to 448x336, keeps pink lyrics at y=420 across the
 * 13 background transitions via staff_fade_to_white / staff_fade_from_white, then leaf.lf2. */
void staff_roll_lyrics(void)
{
    WORD saved_mode = g_game_mode;
    BYTE saved_weather;
    RECT lyric_rc = { 0, 420, 640, 450 };
    const BYTE *p = g_staff_lyrics;
    int aborted = 0;
    int page = 0;

    g_game_mode = 6;
    g_skip = 0;
    g_can_skip = 0;
    if (g_disp_state == DISP_DIM)
        pal_undim();
    wait_ticks(120);
    cd_mark_finish();
    cd_fade_out();
    wait_ticks(60);
    cd_play(31, 0);
    g_staff_clock = GetTickCount();

    if (!g_cg_v) {
        cg_load_v(152); /* V98 */
        trans_in(0);
    }

    saved_weather = g_weather;
    g_in_transition = 1;
    if (saved_weather) {
        g_weather_erase = 1;
        weather_redraw();
    }
    pal_set_entry(&g_pal_cur[232], 255, 255, 255);
    pal_set_entry(&g_pal_cur[234], 255, 10, 127);
    pal_set_entry(&g_pal_cur[233], 255, 194, 229);
    pal_restore();

    aborted = staff_wait_until(g_staff_shrink_time);
    if (!aborted)
        staff_shrink_intro(saved_weather);
    if (saved_weather) {
        g_weather_draw_only = 1;
        g_weather = saved_weather;
        weather_redraw();
    }
    g_in_transition = 0;

    g_staff_lyric_idx = 0;
    while (!aborted && page < 14) {
        p = staff_draw_lyric(p, g_staff_page_times[page][1]);
        if (!p) { aborted = 1; break; }
        if (page == 13) {
            aborted = staff_wait_until(g_staff_page_times[page][1]);
            break;
        }
        aborted = staff_wait_until(g_staff_page_times[page][1]);
        if (aborted)
            break;

        staff_fade_to_white(1);
        bg_load(g_staff_bgs[page]);
        {
            BYTE *src = (BYTE *)mem_lock(g_bg_buf);
            BYTE *dst = (BYTE *)mem_lock(g_back_buffer) + LVNS3_DIB_PIXELS;
            buf_fill_rect(g_back_buffer, 0, 0, 639, 479, 232);
            image_shrink(dst + 640 * 479, src + 640 * 479, 448, 336);
            mem_unlock(g_back_buffer);
            mem_unlock(g_bg_buf);
        }
        buf_copy_rect(g_back_buffer, g_front_buffer, &lyric_rc);
        weather_set(4);
        text_clear();

        p = staff_draw_lyric(p, g_staff_page_times[page][2]);
        if (!p) { aborted = 1; break; }
        aborted = staff_wait_until(g_staff_page_times[page][2]);
        if (aborted)
            break;
        staff_fade_from_white(2);
        page++;
    }

    if (!aborted) {
        HGLOBAL leaf;
        DWORD len;
        BYTE w_cur;

        staff_fade_to_white(2);
        pal_set_entry(&g_pal_cur[0], 255, 255, 255);
        buf_fill_rect(g_back_buffer, 0, 0, 639, 479, 0);
        leaf = pak_load("leaf.lf2", &len, 0);
        lf2_draw(g_back_buffer, leaf, 0, 0, PAL_CHR_BANK0);
        handle_free(&leaf);

        g_in_transition = 1;
        w_cur = g_weather;
        buf_copy(g_front_buffer, g_back_buffer);
        msg_run(0, 420, g_staff_last_lyric, 234, 233, 0, 0);
        buf_copy_rect(g_back_buffer, g_front_buffer, &lyric_rc);
        if (w_cur) {
            g_weather_draw_only = 1;
            g_weather = w_cur;
            weather_redraw();
        }
        blit_back_to_front(NULL);
        g_in_transition = 0;

        aborted = staff_wait_until(g_staff_leaf_time);
        if (!aborted) {
            staff_fade_from_white(2);
            if (!staff_draw_lyric(p, 9999999))
                aborted = 1;
            if (!aborted)
                wait_confirm();
        }
    }

    pal_fade_any_to_black(1);
    weather_stop();
    buf_clear_show(g_front_buffer);
    fill_buffer(g_back_buffer);
    pal_set_text_colors();
    pal_copy_all(g_pal_cur, g_pal_default);
    pal_restore();
    cd_mark_finish();
    cd_fade_out();
    g_game_mode = saved_mode;
}
