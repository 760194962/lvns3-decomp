/* Leaf logo, 4-part opening movie, title screen, game start & bookmark clear
 * (0x406490-0x406A40, 0x407380-0x4080F0, 0x40DD40-0x40DD80).
 *
 * Hand-cleaned from src/auto/. Behaviour notes: docs/opening.md.
 */
#include "lvns3.h"
#ifdef PORT_EXTRAS
void lvns3_port_debug_dispatch(void);
static int op_skip_check(void)
{
    if (g_input_flags & (INP_OK | INP_CANCEL | INP_SPACE)) {
        input_clear();
        return 1;
    }
    return 0;
}
#endif

/* Leaf logo colour-cycle deltas (0x425B80, 5 phases x 3 signed 16-bit deltas) */
extern const short g_logo_deltas[5][3];    /* 0x425B80 */

/* Opening timing & layout tables */
extern const DWORD g_op_t1[8];             /* 0x425C00..0x425C1C part 1 sketch timestamps */
extern const DWORD g_op_t2_start;          /* 0x425C20 part 2 white flash */
extern const DWORD g_op_t2_title;          /* 0x425C28 part 2 title dissolve */
extern const DWORD g_op_t2_end;            /* 0x425C2C part 2 fade out */
extern const DWORD g_op_t3[8][5];          /* 0x425C30..0x425CCC part 3 heroine timestamps */
extern const DWORD g_op_t4[7][2];          /* 0x425CD0..0x425D04 part 4 event CG timestamps */
extern const DWORD g_op_t5_reveal;         /* 0x425D08 part 5 fade from white */
extern const int   g_op_heroines[8][7];    /* 0x425D10 {bg, s1, c1, s2, c2, s3, c3} */
extern const int   g_op_event_cgs[8];      /* 0x425DF0 {32, 49, 65, 80, 96, 112, 128, 18}; [7] = last one shown */
extern const int   g_op_flare_wh[3][2];    /* 0x425E10 flare {w, h} */
extern const int   g_op_flare_src[3][2];   /* 0x425E28 flare source {x, y} in LIGHT.LFG */
extern const int   g_op_flare_vel[3][2];   /* 0x425E40 flare travel {dx, dy} */
extern DWORD       g_op_flare_whitened;    /* 0x425E58 */
extern const DWORD g_op_credit_mask[16][4];/* 0x425E60 4x4 dither masks for OP_NAME fadeout */

/* Opening working globals */
extern Lf2Header   g_op_name_hdr;          /* 0x43DC70 (x=+8, y=+10, w=+12, h=+14) */
extern HGLOBAL     g_op_flares[3];         /* 0x43DC90..0x43DC98 */
extern int         g_op_credit_step;       /* 0x43DC9C (-1..15) */
extern HGLOBAL     g_op_name_buf;          /* 0x43DCA0 */
extern DWORD       g_op_clock;             /* 0x43DCA4 GetTickCount base */

/* Title / start menu tables */
extern const BYTE  g_start_menu_en[3];     /* 0x425B78 */
extern const BYTE  g_title_menu_en[6];     /* 0x427710 */
extern char        g_cd_check_file[12];    /* 0x427718 obfuscated "LVNS3.EX" */
extern const char  g_str_no_cd_msg[];      /* 0x427724 */
extern const char  g_str_no_cd_title[];    /* 0x427764 */
extern const BYTE *g_title_items[6];       /* 0x429070 */
extern const BYTE *g_start_items[3];       /* 0x429150 続きから / 初めから / おまけ */
extern const BYTE  g_str_clear_q[];        /* 0x429478 */
extern const BYTE  g_str_clear_done[];     /* 0x4294A0 */

extern DWORD       g_cd_drive_idx;         /* 0x43238C 0..25 ('A'..'Z') */
extern WORD        g_weather_erase;        /* 0x43B652 */
extern WORD        g_weather_draw_only;    /* 0x43CA08 */
extern WORD        g_43c258;               /* 0x43C258 */

/* Cross-module prototypes */
void    cd_play(BYTE n, int loop);                                        /* 0x401230 */
void    cd_stop(void);                                                    /* 0x401490 */
void    cd_mark_finish(void);                                             /* 0x401510 */
void    cd_fade_out(void);                                                /* 0x401520 */
void    se_stop(void);                                                    /* 0x401930 */
void    se_unload(void);                                                  /* 0x401A90 */
void    script_load(WORD id, int reset_pos);                              /* 0x402C70 */
void    script_unload(WORD keep_id);                                      /* 0x402E50 */
void    game_exit(const char *msg);                                       /* 0x403530 */
void    pal_copy_all(PALETTEENTRY *dst, const PALETTEENTRY *src);         /* 0x4039E0 */
void    buf_fill_rect(HGLOBAL h, int x0, int y0, int x1, int y1, WORD c); /* 0x403B60 */
void    buf_clear_show(HGLOBAL h);                                        /* 0x403C40 */
void    fill_buffer(HGLOBAL h);                                           /* 0x403CB0 */
void    buf_copy(HGLOBAL dst, HGLOBAL src);                               /* 0x403D00 */
void    buf_grab_rect(HGLOBAL dst, HGLOBAL src, short x, short y, WORD w, WORD h); /* 0x403E30 */
void    blit_back_to_front(RECT *dirty);                                  /* 0x404190 */
WORD    save_read_slot(short slot);                                       /* 0x405060 */
void    save_write_slot(short slot);                                      /* 0x405220 */
void    save_inherit_flags(void);                                         /* 0x4053F0 */
void    sys_load_merge(void);                                             /* 0x405430 */
void    bg_load(BYTE id);                                                 /* 0x405930 */
void    bg_erase(BYTE mode);                                              /* 0x405C40 */
void    bg_free(void);                                                    /* 0x405DB0 */
int     music_room(void);                                                 /* 0x406C70 */
BYTE    check_ninomae(void);                                              /* 0x406E50 */
void    trans_out(short fx);                                              /* 0x408EE0 */
void    trans_out_fade(void);                                             /* 0x409110 */
void    lf2_read_header(HGLOBAL lf2, Lf2Header *out);                     /* 0x40BC90 */
int     lf2_draw(HGLOBAL dst, HGLOBAL lf2, short x, short y, int pal_base); /* 0x40BCC0 */
int     lf2_decode(BYTE *dst, PALETTEENTRY *pal, const BYTE *src,
                   int fb_w, int fb_h, int x, int y, int key, int pal_base, int use_key); /* 0x40BDA0 */
HGLOBAL pak_load(const char *name, DWORD *len, int pak);                  /* 0x40C6B0 */
void    script_run(void);                                                 /* 0x40CA90 */
void    pal_fade_dim_to_black(int units);                                 /* 0x40EC20 */
void    pal_dim(void);                                                    /* 0x40ED00 */
void    pal_whiten(WORD max_step, int amount);                            /* 0x40F460 */
void    pal_fade_from_black(short units);                                 /* 0x40F550 */
void    pal_fade_to_black(short units);                                   /* 0x40F6C0 */
void    pal_fade_from_white(short units);                                 /* 0x40F830 */
void    pal_fade_to_white(short units);                                   /* 0x40F9B0 */
void    pal_restore(void);                                                /* 0x40FB30 */
void    pal_set_black(void);                                              /* 0x40FB80 */
void    pal_save(void);                                                   /* 0x40FBE0 */
void    pal_load_saved(void);                                             /* 0x40FC00 */
void    gs_save_bookmark(void);                                           /* 0x40FCB0 */
void    game_load(int from_prev);                                         /* 0x40FD10 */
void    cg_load_v(BYTE id);                                               /* 0x410090 */
int     confirm_dialog(const BYTE *question);                             /* 0x410240 */
int     album_menu(void);                                                 /* 0x410A90 */
const BYTE *msg_run(WORD x, WORD y, const BYTE *msg, WORD col, WORD sh, int a, int b); /* 0x4121A0 */
void    font_next(void);                                                  /* 0x4148F0 */
void    font_scan(void);                                                  /* 0x414920 */
WORD    save_slot_menu(int for_save);                                     /* 0x414C30 */
WORD    menu_run(const BYTE **items, WORD count, const BYTE *enabled,
                 WORD init_cur, WORD allow_cancel, WORD in_choice, WORD auto_move); /* 0x4157D0 */
void    weather_set(BYTE mode);                                           /* 0x415F70 */
void    weather_stop(void);                                               /* 0x416570 */
void    weather_redraw(void);                                             /* 0x4165D0 */
void    show_back(void);                                                  /* 0x418BB0 */
void    trans_in_dither(void);                                            /* 0x4191A0 */
void    chr_fade_a(int delay);                                            /* 0x4193A0 */
void    trans_in(short fx);                                               /* 0x41A180 */
void    trans_in_fade(void);                                              /* 0x41A370 */
int     lfg_decode_handle(HGLOBAL dst, HGLOBAL lfg, int x, int y);        /* 0x41D690 */
void    str_format(char *dst, const char *fmt, ...);                      /* 0x41DD20 */
void    name_entry(void);                                                 /* 0x41F840 */
void    name_load_default(WORD *dst, int idx);                            /* 0x41FC10 */
void    chr_load(int slot, WORD id);                                      /* 0x421560 */

/* 0x4067B0: one palette colour-cycle step on a Leaf logo RGB entry. */
void leaf_logo_cycle(PALETTEENTRY *pe, short step)
{
    int phase;

    if (step < 0) {
        pe->peRed = pe->peGreen = pe->peBlue = 255;
        return;
    }
    phase = step / 5;
    if (phase >= 5)
        return;
    pe->peRed   = (BYTE)(pe->peRed   + g_logo_deltas[phase][0]);
    pe->peGreen = (BYTE)(pe->peGreen + g_logo_deltas[phase][1]);
    pe->peBlue  = (BYTE)(pe->peBlue  + g_logo_deltas[phase][2]);
}

/* 0x406810: Leaf logo intro (LEAF.LFG + CD track 2 jingle):
 * fade to white, reveal, 80-frame letter colour cycle (50 ms/frame),
 * horizontal closing blinds, hold 900 ms, fade to black. */
void leaf_logo(void)
{
    PALETTEENTRY saved_pal[PAL_COUNT];
    HGLOBAL lfg;
    DWORD len;
    int i, frame, k;
#ifdef PORT_EXTRAS
    int skipped = 0;
    input_clear();
    g_port_fade_skip = 1;
#endif

    pal_set_black();
    lfg = pak_load("LEAF.LFG", &len, 0);
    buf_fill_rect(g_front_buffer, 0, 0, 639, 479, 15);
    lfg_decode_handle(g_front_buffer, lfg, 0, 40);
    handle_free(&lfg);
    blit_back_to_front(NULL);

    pal_copy_all(saved_pal, g_pal_cur);
    for (i = 0; i < 16; i++)
        g_pal_cur[i].peRed = g_pal_cur[i].peGreen = g_pal_cur[i].peBlue = 0;

    cd_play(0, 0);
    pal_fade_to_white(2);
#ifdef PORT_EXTRAS
    if (op_skip_check()) { skipped = 1; goto logo_done; }
#endif
    wait_ticks(10);
#ifdef PORT_EXTRAS
    if (op_skip_check()) { skipped = 1; goto logo_done; }
#endif

    pal_copy_all(g_pal_cur, saved_pal);
    for (i = 5; i < 16; i++)
        g_pal_cur[i].peRed = g_pal_cur[i].peGreen = g_pal_cur[i].peBlue = 255;
    pal_fade_from_white(2);
#ifdef PORT_EXTRAS
    if (op_skip_check()) { skipped = 1; goto logo_done; }
#endif

    for (frame = 0; frame < 80; frame++) {
        DWORD t0 = tick();
        if (frame == 50)
            g_pal_cur[14].peRed = g_pal_cur[14].peGreen = g_pal_cur[14].peBlue = 208;
        for (i = 5; i < 14; i++) {
            short d = (short)(frame + i - 20);
            if (d & 1)
                leaf_logo_cycle(&g_pal_cur[i], (short)(d / 2));
        }
        pal_restore();
        wait_since(t0, 5);
#ifdef PORT_EXTRAS
        if (op_skip_check()) { skipped = 1; goto logo_done; }
#endif
    }

    for (k = 0; k < 150; k += 6) {
        DWORD t0 = tick();
        int row = k, cnt;
        for (cnt = 0; cnt < 6; cnt++, row -= 5) {
            if (row >= 0) {
                buf_fill_rect(g_front_buffer, 0, row, 639, row, 0);
                buf_fill_rect(g_front_buffer, 0, 479 - row, 639, 479 - row, 0);
            }
        }
        wait_since(t0, 1);
        blit_back_to_front(NULL);
#ifdef PORT_EXTRAS
        if (op_skip_check()) { skipped = 1; goto logo_done; }
#endif
    }

#ifdef PORT_EXTRAS
    for (k = 0; k < 90; k++) {
        wait_ticks(1);
        if (op_skip_check()) { skipped = 1; goto logo_done; }
    }
    pal_fade_to_black(2);
    if (op_skip_check()) skipped = 1;
logo_done:
    g_port_fade_skip = 0;
    if (skipped) {
        cd_stop();
        pal_set_black();
        buf_clear_show(g_front_buffer);
        input_clear();
        return;
    }
#else
    wait_ticks(90);
    pal_fade_to_black(2);
#endif
    buf_clear_show(g_front_buffer);
}

/* 0x406A40: しおりの初期化 (title menu item 1) — confirm and reset slots 0..4 and 99. */
void bookmark_clear(void)
{
    int k;

    g_save_slot = 0;
    show_back();
    if (confirm_dialog(g_str_clear_q)) {
        gs_save_bookmark();
        memset(g_gs_save + 0x120, 0, 210);
        memset(g_gs_save + 0x1FE, 0, 512);
        g_gs_save[0x1AF] = 1;
        g_gs_save[0x1BA] = 1;
        for (k = 0; k < 5; k++)
            name_load_default((WORD *)(g_gs_save + 0xB4 + k * 12), k);
        for (k = 0; k < 5; k++)
            save_write_slot((short)k);
        save_write_slot(99);

        show_back();
        g_msg_x = 216;
        g_msg_y = 300;
        msg_run(216, 300, g_str_clear_done, PAL_TEXT_WHITE, PAL_TEXT_BLACK, 0, 0);
        blit_back_to_front(&g_dirty_rect);
        wait_confirm();
    }
    g_msg_x = 16;
    g_msg_y = 10;
    show_back();
}

/* 0x407380: wait until g_op_clock + ms; returns 1 immediately if clicked. */
int opening_wait_until(DWORD ms)
{
    for (;;) {
        pump_messages();
#ifdef PORT_EXTRAS
        if (g_input_flags & (INP_CANCEL | INP_OK | INP_SPACE)) {
#else
        if (g_input_flags & (INP_CANCEL | INP_OK)) {
#endif
            input_clear();
            return 1;
        }
        if (GetTickCount() >= g_op_clock + ms)
            return 0;
    }
}

/* 0x407B60: draw TITLE.LF2 onto g_back_buffer with colour key 0 and palette base 124. */
void title_logo(void)
{
    DWORD len;
    HGLOBAL lf2 = pak_load("TITLE.LF2", &len, 0);
    const BYTE *src = (const BYTE *)mem_lock(lf2);
    BYTE *dst = (BYTE *)mem_lock(g_back_buffer) + LVNS3_DIB_PIXELS;

    lf2_decode(dst, g_pal_cur, src, LVNS3_WIDTH, LVNS3_HEIGHT, 0, 0, 0, PAL_CHR_BANK0, 1);
    mem_unlock(g_back_buffer);
    handle_free(&lf2);
}

/* 0x407F00: composite the three LIGHT.LFG lens flares onto the rising sky using
 * palette-index subtraction (sky entries 1..44), and fade from white over rows 0..60. */
void opening_flares(int row)
{
    BYTE *front_top;
    int clamped, sub, i;

    if (row > 70) {
        if (g_op_flare_whitened) {
            pal_whiten(g_pal_steps, 0);
            g_op_flare_whitened = 0;
        }
        return;
    }

    front_top = (BYTE *)mem_lock(g_front_buffer) + LVNS3_DIB_PIXELS + 640 * 479;
    clamped = (row >= 70) ? 70 : row;
    sub = clamped * 15 / 70;

    if (clamped > 0 && clamped < 60) {
        int white = g_pal_steps * (60 - clamped) / 60;
        pal_whiten(g_pal_steps, white);
        if (white)
            g_op_flare_whitened = 1;
    }

    for (i = 0; i < 3; i++) {
        const BYTE *spr = (const BYTE *)mem_lock(g_op_flares[i]);
        int w = g_op_flare_wh[i][0], h = g_op_flare_wh[i][1];
        int x0 = (clamped * g_op_flare_vel[i][0] / 70) - w / 2 + 531;
        int y0 = (clamped * g_op_flare_vel[i][1] / 70) - h / 2 - row + 37;
        int y, x;

        for (y = 0; y < h; y++) {
            int sy = y0 + y;
            if ((DWORD)sy < LVNS3_HEIGHT) {
                BYTE *dst = front_top - sy * LVNS3_WIDTH + x0;
                for (x = 0; x < w; x++) {
                    BYTE v = (BYTE)(spr[y * w + x] - sub);
                    if (spr[y * w + x] != (BYTE)sub && v < 16 && (DWORD)(x0 + x) < LVNS3_WIDTH) {
                        BYTE cur = dst[x];
                        if (cur >= 45 || cur <= v || (BYTE)(cur - v) >= 45)
                            dst[x] = 1;
                        else
                            dst[x] = (BYTE)(cur - v);
                    }
                }
            }
        }
        mem_unlock(g_op_flares[i]);
    }
    mem_unlock(g_front_buffer);
}

/* 0x4080F0: draw OP_NAME.LF2 song credit over the rising sky (pixels < 2),
 * progressively dithering it out with 4x4 masks (0x425E60) between rows 270 and 300. */
void opening_credit(int row)
{
    int w, h, x, y;
    BYTE *buf, *dst_row;

    if (row < 0 || row > 300)
        return;

    w = g_op_name_hdr.w;
    h = g_op_name_hdr.h;
    buf = (BYTE *)mem_lock(g_op_name_buf);
    dst_row = (BYTE *)mem_lock(g_front_buffer) + LVNS3_DIB_PIXELS +
              (LVNS3_HEIGHT - 1 - g_op_name_hdr.y) * LVNS3_WIDTH + g_op_name_hdr.x;

    if (row > 270) {
        int step = (row - 270) * 256 / 480;
        if (step > 15) step = 15;
        if (step > g_op_credit_step) {
            const DWORD *mask = g_op_credit_mask[step];
            DWORD *p = (DWORD *)buf;
            g_op_credit_step = step;
            for (y = 0; y < h; y++) {
                DWORD m = mask[y & 3];
                for (x = 0; x < (w >> 2); x++)
                    *p++ |= m;
            }
        }
    }

    for (y = 0; y < h; y++, dst_row -= LVNS3_WIDTH) {
        const BYTE *src = buf + y * w;
        for (x = 0; x < w; x++) {
            if (src[x] < 2)
                dst_row[x] = src[x];
        }
    }

    mem_unlock(g_front_buffer);
    mem_unlock(g_op_name_buf);
}

/* 0x407BE0: 24-second sky scroll — sky (S19) scrolls off the top while school (S11)
 * rises from below, with lens flares, song credit, petals, and TITLE.LF2 dissolve.
 * Returns 1 if interrupted by a click. */
int opening_sky_scroll(int seconds)
{
    HGLOBAL sky_dib;
    BYTE *sky_pix, *front_pix, *back_pix;
    DWORD dur_ms, t0;
    BYTE saved_weather;
    int clicked = 0;

    if (g_force_fade == 1) {
        opening_flares(0);
        trans_out_fade();
        title_logo();
        pal_restore();
        weather_set(4);
        trans_in_fade();
        return 1;
    }

    sky_dib = mem_alloc(310824, "op_disp22 buf");
    {
        BITMAPINFOHEADER bih;
        BYTE *hdr = (BYTE *)mem_lock(sky_dib);
        WORD *pal_idx = (WORD *)(hdr + 40);
        int i;

        memset(&bih, 0, sizeof bih);
        bih.biSize = sizeof bih;
        bih.biWidth = LVNS3_WIDTH;
        bih.biHeight = LVNS3_HEIGHT;
        bih.biPlanes = 1;
        bih.biBitCount = 8;
        bih.biSizeImage = LVNS3_WIDTH * LVNS3_HEIGHT;
        memcpy(hdr, &bih, sizeof bih);
        for (i = 0; i < PAL_COUNT; i++) pal_idx[i] = (WORD)i;
        for (; i < 256; i++) pal_idx[i] = 0;
        sky_pix = hdr + LVNS3_DIB_PIXELS;
    }

    buf_copy(sky_dib, g_front_buffer);
    front_pix = (BYTE *)mem_lock(g_front_buffer) + LVNS3_DIB_PIXELS;
    back_pix  = (BYTE *)mem_lock(g_back_buffer) + LVNS3_DIB_PIXELS;

    opening_flares(0);
    g_in_transition = 1;
    weather_set(5);
    saved_weather = g_weather;
    if (saved_weather) {
        g_weather_erase = 1;
        weather_redraw();
    }

    dur_ms = (DWORD)seconds * 1000;
    t0 = GetTickCount();
    for (;;) {
        DWORD el = GetTickCount() - t0;
        int row;

        if (el >= dur_ms) {
            buf_copy(g_front_buffer, g_back_buffer);
            break;
        }
        row = (int)(el * LVNS3_HEIGHT / dur_ms);
        if (row > 0) {
            DWORD bot_bytes = (DWORD)row * LVNS3_WIDTH;
            DWORD top_bytes = LVNS3_WIDTH * LVNS3_HEIGHT - bot_bytes;
            /* bottom-up DIB: lower rows come from top of back (school), upper from sky */
            memcpy(front_pix, back_pix + top_bytes, bot_bytes);
            memcpy(front_pix + bot_bytes, sky_pix, top_bytes);

            if (saved_weather && row > 240 && g_bpp <= 8) {
                g_weather_draw_only = 1;
                g_weather = saved_weather;
                weather_redraw();
            }
            opening_flares(row);
            opening_credit(row);
            blit_back_to_front(NULL);
        }
        pump_messages();
#ifdef PORT_EXTRAS
        if (g_input_flags & (INP_CANCEL | INP_OK | INP_SPACE)) {
#else
        if (g_input_flags & (INP_CANCEL | INP_OK)) {
#endif
            if (saved_weather) {
                g_weather_erase = 1;
                g_weather = saved_weather;
                weather_redraw();
            }
            input_clear();
            clicked = 1;
            break;
        }
    }

    mem_unlock(g_back_buffer);
    mem_unlock(g_front_buffer);
    handle_free(&sky_dib);
    DrawMenuBar(g_hwnd);
    if (saved_weather) {
        g_weather_draw_only = 1;
        g_weather = saved_weather;
        weather_redraw();
        blit_back_to_front(NULL);
    }
    g_in_transition = 0;

    title_logo();
    pal_restore();
    if (!clicked)
        opening_wait_until(g_op_t2_title);
    trans_in(12);
    if (FADE_CUT())     /* the title stays, so it has to be whole */
        show_back();
    return clicked;
}

/* 0x4073D0: four-part opening timed to CD track 3 (music 1).
 * Returns 1 if the title screen is already visible & dimmed on exit, 0 if aborted early. */
int opening(void)
{
    HGLOBAL op_img[4];
    char name[32];
    DWORD len;
    int i, aborted = 0, title_shown = 0;

    g_op_flares[0] = g_op_flares[1] = g_op_flares[2] = NULL;
    g_op_name_buf = NULL;
    input_clear();
#ifdef PORT_EXTRAS
    g_port_fade_skip = 1;       /* game_main turns it off */
#endif

    for (i = 0; i < 4; i++) {
        str_format(name, "OP%02d.LF2", i);
        op_img[i] = pak_load(name, &len, 0);
        bg_load(49);
    }

    /* Part 1: OP00..OP03 sketches dissolved over background 49 + petals */
    lf2_draw(g_back_buffer, op_img[0], 120, 90, PAL_CHR_BANK0);
    weather_set(4);
    cd_play(1, 0);
    g_op_clock = GetTickCount();

    aborted = opening_wait_until(g_op_t1[0]);
    if (!aborted) {
        trans_in(0);
#ifdef PORT_EXTRAS
        if (op_skip_check()) aborted = 1;
#endif
    }
    if (!aborted) {
        bg_erase(0);
        aborted = opening_wait_until(g_op_t1[1]);
    }
    for (i = 1; i < 4 && !aborted; i++) {
        trans_in_dither();
#ifdef PORT_EXTRAS
        if (op_skip_check()) { aborted = 1; break; }
#endif
        lf2_draw(g_back_buffer, op_img[i], 120, 90, PAL_CHR_BANK0);
        pal_restore();
        aborted = opening_wait_until(g_op_t1[i * 2]);
        if (aborted) break;
        trans_in_dither();
#ifdef PORT_EXTRAS
        if (op_skip_check()) { aborted = 1; break; }
#endif
        if (i < 3) {
            bg_erase(0);
            aborted = opening_wait_until(g_op_t1[i * 2 + 1]);
        } else {
            aborted = opening_wait_until(g_op_t1[7]);
        }
    }

    trans_out(0);
    weather_stop();
    for (i = 0; i < 4; i++)
        handle_free(&op_img[i]);
    bg_free();

    /* Part 2: LIGHT.LFG flares, OP_NAME.LF2 credit, white flash, 24s sky scroll */
    if (!aborted) {
        HGLOBAL h;
        h = pak_load("LIGHT.LFG", &len, 0);
        lfg_decode_handle(g_back_buffer, h, 0, 0);
        handle_free(&h);
        for (i = 0; i < 3; i++) {
            int w = g_op_flare_wh[i][0], ht = g_op_flare_wh[i][1];
            g_op_flares[i] = mem_alloc((DWORD)(w * ht), "LIGHT.LFG");
            buf_grab_rect(g_op_flares[i], g_back_buffer,
                          (WORD)g_op_flare_src[i][0], (WORD)g_op_flare_src[i][1],
                          (WORD)w, (WORD)ht);
        }

        h = pak_load("OP_NAME.LF2", &len, 0);
        lf2_read_header(h, &g_op_name_hdr);
        if (g_op_name_hdr.w & 3) {
            g_op_name_hdr.w = (WORD)((g_op_name_hdr.w + 3) & ~3);
            if (g_op_name_hdr.x + g_op_name_hdr.w > LVNS3_WIDTH)
                g_op_name_hdr.w = (WORD)(LVNS3_WIDTH - g_op_name_hdr.x);
        }
        buf_fill_rect(g_back_buffer, 0, 0, 639, 479, 230);
        lf2_draw(g_back_buffer, h, 0, 0, 0);
        handle_free(&h);
        g_op_name_buf = mem_alloc((DWORD)(g_op_name_hdr.w * g_op_name_hdr.h), "OP_NAME.LF2");
        buf_grab_rect(g_op_name_buf, g_back_buffer,
                      g_op_name_hdr.x, g_op_name_hdr.y, g_op_name_hdr.w, g_op_name_hdr.h);
        g_op_credit_step = -1;

        bg_load(19);
        aborted = opening_wait_until(g_op_t2_start);
    }
    if (!aborted) {
        pal_save();
        for (i = 0; i < 228; i++)
            g_pal_cur[i].peRed = g_pal_cur[i].peGreen = g_pal_cur[i].peBlue = 255;
        pal_fade_to_white(1);
        pal_load_saved();
        buf_copy(g_front_buffer, g_back_buffer);
        bg_load(0x11);
        if (opening_sky_scroll(24) == 1) {
            aborted = 1;
            pal_dim();
        }
        title_shown = 1;
    }
    for (i = 0; i < 3; i++)
        handle_free(&g_op_flares[i]);
    handle_free(&g_op_name_buf);

    if (!aborted) {
        aborted = opening_wait_until(g_op_t2_end);
        if (aborted) {
            pal_dim();
            cd_fade_out();
            return title_shown;
        }
        title_shown = 0;
        trans_out(0);
        weather_stop();
    }
    if (aborted) {
        cd_fade_out();
        return title_shown;
    }

    /* Part 3: eight heroine backgrounds, three poses each */
    for (i = 0; i < 8; i++) {
        bg_load((BYTE)g_op_heroines[i][0]);
        if ((aborted = opening_wait_until(g_op_t3[i][0])) != 0) break;
        trans_in(10);
#ifdef PORT_EXTRAS
        if (op_skip_check()) { aborted = 1; break; }
#endif
        chr_load(g_op_heroines[i][1], (WORD)g_op_heroines[i][2]);
        if ((aborted = opening_wait_until(g_op_t3[i][1])) != 0) break;
        chr_fade_a(3);
#ifdef PORT_EXTRAS
        if (op_skip_check()) { aborted = 1; break; }
#endif
        bg_erase(0);
        chr_load(g_op_heroines[i][3], (WORD)g_op_heroines[i][4]);
        if ((aborted = opening_wait_until(g_op_t3[i][2])) != 0) break;
        chr_fade_a(3);
#ifdef PORT_EXTRAS
        if (op_skip_check()) { aborted = 1; break; }
#endif
        bg_erase(0);
        chr_load(g_op_heroines[i][5], (WORD)g_op_heroines[i][6]);
        if ((aborted = opening_wait_until(g_op_t3[i][3])) != 0) break;
        chr_fade_a(3);
#ifdef PORT_EXTRAS
        if (op_skip_check()) { aborted = 1; break; }
#endif
        if ((aborted = opening_wait_until(g_op_t3[i][4])) != 0) break;
        trans_out(10);
#ifdef PORT_EXTRAS
        if (op_skip_check()) { aborted = 1; break; }
#endif
    }
    if (aborted) {
        trans_out(0);
        cd_fade_out();
        return title_shown;
    }

    /* Part 4: seven event V-CGs shuffled with random_byte */
    {
        int cg[7];
        memcpy(cg, g_op_event_cgs, sizeof cg);
        random_byte(1);
        for (i = 0; i < 7; i++) {
            int j = (random_byte(2) * 7) >> 8;
            int tmp = cg[i]; cg[i] = cg[j]; cg[j] = tmp;
        }
        cg[6] = g_op_event_cgs[7]; /* the last one is always the same */
        for (i = 0; i < 7; i++) {
            cg_load_v((BYTE)cg[i]);
            if ((aborted = opening_wait_until(g_op_t4[i][0])) != 0) break;
            trans_in(10);
#ifdef PORT_EXTRAS
            if (op_skip_check()) { aborted = 1; break; }
#endif
            if ((aborted = opening_wait_until(g_op_t4[i][1])) != 0) break;
            if (i < 6) {
                trans_out(10);
#ifdef PORT_EXTRAS
                if (op_skip_check()) { aborted = 1; break; }
#endif
            }
        }
    }
    if (aborted) {
        trans_out(0);
        cd_fade_out();
        return title_shown;
    }

    /* Part 5: white flash into title logo + petals, wait for click, dim */
    pal_fade_to_white(1);
    bg_load(0x11);
    title_logo();
    buf_copy(g_front_buffer, g_back_buffer);
    blit_back_to_front(NULL);
    weather_set(4);
    opening_wait_until(g_op_t5_reveal);
    pal_fade_from_white(3);
    wait_click();
    pal_dim();
    return 1;
}

/* 0x40DD40: title menu (6 items at (240, 280), item 5 is the hidden music room). */
int title_menu(int init_cur)
{
    g_msg_x = 240;
    g_msg_y = 280;
    return menu_run(g_title_items, 6, g_title_menu_en, (WORD)init_cur, 1, 0, 1);
}

/* 0x406490: game start flow from title menu item 0.
 * Selects a bookmark slot, offers 続きから/初めから[/おまけ], optionally runs name_entry,
 * then runs script_run() until g_script_stop == 1. Returns 1 if cancelled before start. */
WORD game_start_menu(void)
{
    if (g_game_mode == 1) {
        int pick_done = 0, do_names = 0, mode = 0; /* 0 new, 1 load, 2 omake */

        while (!pick_done) {
            WORD ok;
            show_back();
            g_msg_x = 260;
            g_msg_y = 120;
            if (save_slot_menu(0) == 0xFFFF)
                return 1;
            show_back();
            ok = save_read_slot(g_save_slot);
            sys_load_merge();
            if (ok == 1 && !g_gs_prev_empty) {
                WORD n_items = (g_vars[0x50] == 0xFF && (g_vars[0x51] & 3) == 3) ? 3 : 2;
                WORD sel;
                g_msg_x = 236;
                g_msg_y = 280;
                sel = menu_run(g_start_items, n_items, g_start_menu_en, 0, 1, 0, 1);
                if (sel == 0xFFFF)
                    continue;
                if (sel == 0) {
                    mode = 1;
                    pick_done = 1;
                } else {
                    /* Restart from a used bookmark: the names it holds are
                     * kept, so no name entry. */
                    save_inherit_flags();
                    if (sel == 2)
                        mode = 2;
                    pick_done = 1;
                }
            } else {
                if (ok == 1) {
                    save_inherit_flags();
                } else {
                    int k;
                    for (k = 0; k < 5; k++) {
                        name_load_default(g_hero_names[k], k);
                        memcpy(g_gs_prev + 0xB4 + k * 12, g_hero_names[k], 12);
                        memcpy(g_gs_save + 0xB4 + k * 12, g_hero_names[k], 12);
                    }
                }
                do_names = 1;
                pick_done = 1;
            }
        }

        trans_out(0);
        weather_stop();
        pal_restore();
        if (mode == 0) {
            const WORD *ev;
            g_vars[0x8F] = 0;
            g_hist_count = 0;
            g_script_num = 0xFFFF;
            script_load(0, 1);
            ev = (const WORD *)mem_lock(g_event_data);
            g_script_pos = ev[2];
            mem_unlock(g_event_data);
            pal_fade_from_black(1);
            if (do_names) {
                WORD saved_skip = g_can_skip;
                cd_play(2, 1);
                g_can_skip = 0;
                bg_load(11);
                weather_set(4);
                trans_in(0);
                wait_ticks(30);
                pal_dim();
                name_entry();
                trans_out(0);
                weather_stop();
                fill_buffer(g_back_buffer);
                buf_clear_show(g_front_buffer);
                pal_restore();
                g_can_skip = saved_skip;
                cd_fade_out();
            }
        } else if (mode == 1) {
            game_load(0);
        } else {
            const WORD *ev;
            g_hist_count = 0;
            g_script_num = 0xFFFF;
            g_vars[0x8F] = 0;
            script_load(0x0072, 1); /* Omake scenario 114 */
            ev = (const WORD *)mem_lock(g_event_data);
            g_script_pos = ev[2];
            mem_unlock(g_event_data);
            pal_fade_from_black(1);
        }
    }

    while (g_script_stop != 1) {
        g_game_mode = 4;
        g_script_stop = 0;
#ifdef PORT_EXTRAS
        lvns3_port_debug_dispatch();
#endif
        script_run();
    }

    weather_stop();
    EnableMenuItem(GetMenu(g_hwnd), 40030, MF_BYCOMMAND | MF_GRAYED | MF_DISABLED);
    DrawMenuBar(g_hwnd);
    g_skip = 0;
    g_can_skip = 0;
    if (g_disp_state == DISP_NORMAL)
        pal_fade_to_black(1);
    else
        pal_fade_dim_to_black(1);
    return 0;
}

/* 0x40DD80: top-level game loop — CD presence check, Leaf logo, opening, and title menu. */
void game_main(void)
{
    int cd_found = 0;
    int title_ready = 0;
    int cur = 0;

    g_game_mode = 3;
    g_skip = 0;
    font_scan();
    g_43c258 = 4;
    g_script_num = 0xFF;
    fill_buffer(g_front_buffer);
    fill_buffer(g_back_buffer);
    pal_set_black();

    /* De-obfuscate "LVNS3.EX" in-place for CD-ROM verification */
    g_cd_check_file[0] = (char)(g_cd_check_file[0] + 125);
    g_cd_check_file[1] = (char)(g_cd_check_file[1] - 29);
    g_cd_check_file[2] = (char)(g_cd_check_file[2] - 63);
    g_cd_check_file[3] = (char)(g_cd_check_file[3] - 66);
    g_cd_check_file[4] = (char)(g_cd_check_file[4] - 89);
    g_cd_check_file[5] = (char)(g_cd_check_file[5] - 94);
    g_cd_check_file[6] = (char)(g_cd_check_file[6] - 9);
    g_cd_check_file[7] = (char)(g_cd_check_file[7] + 9);

    while (!cd_found) {
        int drv;
        char path[80];
        OFSTRUCT ofs;

        for (drv = 0; drv < 26; drv++) {
            str_format(path, "%c:\\", 'A' + drv);
            if (GetDriveTypeA(path) == DRIVE_CDROM) {
                HFILE hf;
                str_format(path, "%c:\\%s", 'A' + drv, g_cd_check_file);
                hf = OpenFile(path, &ofs, OF_READ);
                if (hf != HFILE_ERROR) {
                    cd_found = 1;
                    g_cd_drive_idx = (DWORD)drv;
                }
                _lclose(hf);
            }
            if (cd_found)
                break;
        }
        if (!cd_found) {
            int res;
            ShowCursor(TRUE);
            res = MessageBoxA(g_hwnd, g_str_no_cd_msg, g_str_no_cd_title,
                              MB_OKCANCEL | MB_ICONHAND);
            ShowCursor(FALSE);
            if (res == IDCANCEL)
                game_exit(NULL);
        }
    }

    leaf_logo();
    title_ready = opening();
#ifdef PORT_EXTRAS
    g_port_fade_skip = 0;
#endif
    g_game_mode = 0;
    g_skip = 0;

    for (;;) {
        g_43c258 = 4;
        if (!title_ready) {
            title_ready = 1;
            pal_set_black();
            fill_buffer(g_back_buffer);
            bg_load(0x11);
            title_logo();
            buf_copy(g_front_buffer, g_back_buffer);
            blit_back_to_front(NULL);
            weather_set(4);
            trans_in(0);
            wait_click();
            pal_dim();
        }

        cur = title_menu(cur);
        g_ninomae = check_ninomae();

        if ((WORD)cur == 4) {
            trans_out(5);
            weather_stop();
            cd_stop();
            buf_clear_show(g_front_buffer);
            game_exit(NULL);
        }

        switch ((short)cur) {
        case -1: /* Right-click on title: replay opening */
            g_game_mode = 3;
            trans_out(0);
            weather_stop();
            cd_stop();
            se_stop();
            title_ready = opening();
#ifdef PORT_EXTRAS
            g_port_fade_skip = 0;
#endif
            if (!title_ready) {
                title_ready = 1;
                pal_set_black();
                fill_buffer(g_back_buffer);
                bg_load(0x11);
                title_logo();
                buf_copy(g_front_buffer, g_back_buffer);
                blit_back_to_front(NULL);
                weather_set(4);
                trans_in(0);
                pal_dim();
            }
            g_game_mode = 0;
            break;
        case 0: /* ゲームを始める */
            cd_stop();
            g_game_mode = 1;
            g_skip = 0;
            g_script_stop = 0;
            title_ready = game_start_menu();
            g_game_mode = 0;
            g_skip = 0;
            g_can_skip = 0;
            script_unload(0xFF);
            if (!title_ready) {
                bg_free();
                se_stop();
                se_unload();
                cd_mark_finish();
                cd_fade_out();
                buf_clear_show(g_front_buffer);
                fill_buffer(g_back_buffer);
            } else {
                show_back();
            }
            break;
        case 1: /* しおりの初期化 */
            bookmark_clear();
            break;
        case 2: /* 思い出のアルバム */
            title_ready = 0;
            trans_out(5);
            weather_stop();
            cd_stop();
            g_game_mode = 9;
            album_menu();
            g_game_mode = 0;
            break;
        case 3: /* フォント変更 */
            font_next();
            show_back();
            break;
        case 5: /* Hidden music room */
            title_ready = 0;
            trans_out(5);
            weather_stop();
            music_room();
            break;
        }
    }
}
