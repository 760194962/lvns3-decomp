/* Leaf logo, opening movie, start menu */
#include "match.h"

typedef struct {
    BYTE magic[8];
    WORD x, y, w, h;
} NameHdr;

extern DWORD g_op_t2_start;
extern DWORD g_op_t5_reveal;
extern BYTE g_start_enable[];
extern int g_op_credit_step;
extern BYTE * g_start_items[];
extern PALETTEENTRY g_pal_cur[];
extern DWORD g_op_clock;
extern WORD g_script_stop;
extern WORD g_game_mode;
extern NameHdr g_op_name_hdr;
extern HGLOBAL g_event_data;
extern WORD g_force_fade;
extern BYTE g_disp_state;
extern BYTE g_save_slot;
extern BYTE g_prev_empty;
extern DWORD g_op_t1[8];
extern DWORD g_op_t2_end;
extern int g_op_heroines[8 * 7];
extern WORD g_weather_draw_only;
extern WORD g_logo_deltas[5][3];
extern DWORD g_op_credit_mask[16][4];
extern WORD g_weather_erase;
extern int g_op_flare_whitened;
extern DWORD g_op_t2_title;
extern HGLOBAL g_op_flares[3];
extern DWORD g_op_t3[8][5];
extern WORD g_bpp;
extern int g_op_flare_wh[3][2];
extern HWND g_hwnd;
extern DWORD g_op_t4[7][2];
extern int g_op_event_cgs[8];
extern int g_op_flare_src[3][2];
extern HGLOBAL g_op_name_buf;
extern int g_op_flare_vel[3][2];
extern WORD g_in_transition;
extern WORD g_can_skip;
extern WORD g_pal_steps;
#include "state.h"

// SYMBOL 0x434C40 g_state
// SYMBOL 0x43948F g_prev_empty
// SYMBOL 0x429150 g_start_items
// SYMBOL 0x425B78 g_start_enable
// SYMBOL 0x425B80 g_logo_deltas
// SYMBOL 0x425C00 g_op_t1
// SYMBOL 0x425C20 g_op_t2_start
// SYMBOL 0x425C2C g_op_t2_end
// SYMBOL 0x425C30 g_op_t3
// SYMBOL 0x425CD0 g_op_t4
// SYMBOL 0x425D08 g_op_t5_reveal
// SYMBOL 0x425D10 g_op_heroines
// SYMBOL 0x425DF0 g_op_event_cgs
// SYMBOL 0x425E28 g_op_flare_src
// SYMBOL 0x43DCA4 g_op_clock
// SYMBOL 0x425C28 g_op_t2_title
// SYMBOL 0x43DCA0 g_op_name_buf
// SYMBOL 0x43DC9C g_op_credit_step
// SYMBOL 0x43DC70 g_op_name_hdr
// SYMBOL 0x425E60 g_op_credit_mask
// SYMBOL 0x425E10 g_op_flare_wh
// SYMBOL 0x425E40 g_op_flare_vel
// SYMBOL 0x425E58 g_op_flare_whitened
// SYMBOL 0x43DC90 g_op_flares

#define MSG_X (*(WORD *)&g_state.vars[212])
#define MSG_Y (*(WORD *)&g_state.vars[214])
#define DIB_PIXELS 0x428

int     str_format(char *buf, char *fmt, ...);
int     lf2_draw(HGLOBAL buf, HGLOBAL img, short x, short y, int base);
void    lf2_read_header(HGLOBAL img, void *out);
void    buf_grab_rect(HGLOBAL dst, HGLOBAL src, WORD x, WORD y, WORD w, WORD h);
void    bg_erase(BYTE slot);
void    bg_free(void);
void    trans_in_dither(void);
void    chr_load(int slot, WORD id);
void    chr_fade_a(int n);
void    cg_load_v(WORD id);
WORD    random_byte(WORD mode);
void    pal_save(void);
void    pal_load_saved(void);
void    wait_click(void);
HGLOBAL mem_alloc(DWORD size, char *tag);
HGLOBAL pak_load(char *name, DWORD *size, int which);
DWORD   tick(void);
void    wait_ticks(short n);
void    wait_since(DWORD t0, short n);
void    input_clear(void);
void    handle_free(HGLOBAL *h);
void    lfg_decode_handle(HGLOBAL buf, HGLOBAL img, short x, short y);
void    blit_back_to_front(RECT *r);
void    buf_fill_rect(HGLOBAL h, short x0, short y0, short x1, short y1, WORD c);
void    buf_copy(HGLOBAL dst, HGLOBAL src);
void    buf_clear_show(HGLOBAL h);
void    fill_buffer(HGLOBAL h);
void    pal_copy_all(PALETTEENTRY *dst, PALETTEENTRY *src);
void    pal_set_black(void);
void    pal_restore(void);
void    pal_dim(void);
void    pal_whiten(short a, short b);
void    pal_fade_to_white(short units);
void    pal_fade_from_white(short units);
void    pal_fade_to_black(short units);
void    pal_fade_from_black(short units);
void    pal_fade_dim_to_black(int units);
void    cd_play(BYTE track, int loop);
void    cd_fade_out(void);
void    weather_set(BYTE mode);
void    weather_redraw(void);
void    weather_stop(void);
void    opening_flares(int row);
void    opening_credit(int row);
void    title_logo(void);
void    trans_in(short n);
void    trans_out(short n);
void    trans_in_fade(void);
void    trans_out_fade(void);
void    show_back(void);
void    bg_load(BYTE id);
void    name_entry(void);
void    game_load(int which);
void    script_load(WORD n, int keep);
void    script_run(void);
short   save_slot_menu(int saving);
short   save_read_slot(WORD slot);
void    save_inherit_flags(void);
void    sys_load_merge(void);
short   menu_run(BYTE **items, WORD n, BYTE *en, int def, int a, int b, int c);

CTX(11, 4, game_start_menu)

CTX(5, 4, game_start_menu)


// FUNCTION 0x406490
short game_start_menu(void)
{
    short mode;
    short first;
    short n;
    HMENU menu;
    short r;
    WORD *ev;
    short run;
    int skip;

    if (g_game_mode == 1) {
        run = 1;
        first = 0;
        mode = 0;
        do {
            show_back();
            MSG_X = 260;
            MSG_Y = 120;
            if (save_slot_menu(0) == -1)
                return 1;
            show_back();
            r = save_read_slot(g_save_slot);
            sys_load_merge();
            if (r == 1) {
                if (g_prev_empty == 1) {
                    save_inherit_flags();
                    run = 0;
                    first = 1;
                } else {
                    MSG_X = 236;
                    MSG_Y = 280;
                    n = g_state.vars[80] == 0xFF && (g_state.vars[81] & 3) == 3 ? 3 : 2;
                    r = menu_run(g_start_items, n, g_start_enable, 0, 1, 0, 1);
                    if (r != -1) {
                        if (r == 0 && g_prev_empty == 0) {
                            mode = 1;
                            run = 0;
                        } else {
                            run = 0;
                            save_inherit_flags();
                            if (r == 2)
                                mode = 2;
                        }
                    }
                }
            } else {
                run = 0;
                first = 1;
            }
        } while (run);
        trans_out(0);
        weather_stop();
        pal_restore();
        if (mode == 0) {
            g_state.vars[143] = 0;
            g_state.hist_count = 0;
            g_state.script_num = 0xFFFF;
            script_load(0, 1);
            ev = (WORD *)mem_lock(g_event_data);
            g_state.script_pos = ev[2];
            mem_unlock(g_event_data);
            pal_fade_from_black(1);
            if (first) {
                cd_play(2, 1);
                skip = g_can_skip;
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
                g_can_skip = skip;
                cd_fade_out();
            }
        } else if (mode == 1) {
            game_load(0);
        } else {
            g_state.vars[143] = 0;
            g_state.hist_count = 0;
            g_state.script_num = 0xFFFF;
            script_load(0x72, 1);
            ev = (WORD *)mem_lock(g_event_data);
            g_state.script_pos = ev[2];
            mem_unlock(g_event_data);
            pal_fade_from_black(1);
        }
    }
    while (g_script_stop != 1) {
        g_game_mode = 4;
        g_script_stop = 0;
        script_run();
    }
    weather_stop();
    menu = GetMenu(g_hwnd);
    EnableMenuItem(menu, 40030, MF_GRAYED | MF_DISABLED);
    DrawMenuBar(g_hwnd);
    g_skip = 0;
    g_can_skip = 0;
    if (g_disp_state == 1)
        pal_fade_to_black(1);
    else
        pal_fade_dim_to_black(1);
    return 0;
}

CTX(5, 6, leaf_logo_cycle)

CTX(0, 7, leaf_logo_cycle)

CTX(4, 5, leaf_logo_cycle)

CTX(5, 5, leaf_logo_cycle)

CTX(3, 7, leaf_logo_cycle)


// FUNCTION 0x4067B0
void leaf_logo_cycle(PALETTEENTRY *p, short step)
{
    int n;

    if (step < 0) {
        p->peRed = p->peGreen = p->peBlue = 255;
        return;
    }
    n = (short)(step / 5);
    if (n < 5) {
        p->peRed += g_logo_deltas[n][0];
        p->peGreen += g_logo_deltas[n][1];
        p->peBlue += g_logo_deltas[n][2];
    }
}

CTX(10, 3, leaf_logo)

CTX(7, 1, leaf_logo)

CTX(2, 1, leaf_logo)

CTX(6, 0, leaf_logo)

CTX(6, 1, leaf_logo)


// FUNCTION 0x406810
void leaf_logo(void)
{
    HGLOBAL lfg;
    PALETTEENTRY save[236];
    short d;
    short n;
    DWORD size;
    short m;
    short j;
    short i;
    DWORD t0;

    pal_set_black();
    lfg = pak_load("LEAF.LFG", &size, 0);
    buf_fill_rect(g_front_buffer, 0, 0, 639, 479, 15);
    lfg_decode_handle(g_front_buffer, lfg, 0, 40);
    handle_free(&lfg);
    blit_back_to_front(NULL);
    pal_copy_all(save, g_pal_cur);
    for (i = 0; i < 16; i++)
        g_pal_cur[i].peRed = g_pal_cur[i].peGreen = g_pal_cur[i].peBlue = 0;
    cd_play(0, 0);
    pal_fade_to_white(2);
    wait_ticks(10);
    pal_copy_all(g_pal_cur, save);
    for (i = 5; i < 16; i++)
        g_pal_cur[i].peRed = g_pal_cur[i].peGreen = g_pal_cur[i].peBlue = 255;
    pal_fade_from_white(2);
    for (n = 0; n < 80; n++) {
        t0 = tick();
        if (n == 50)
            g_pal_cur[14].peRed = g_pal_cur[14].peGreen = g_pal_cur[14].peBlue = 208;
        for (j = 5; j < 14; j++) {
            d = n + j - 20;
            if (d & 1)
                leaf_logo_cycle(&g_pal_cur[j], (short)(d / 2));
        }
        pal_restore();
        wait_since(t0, 5);
    }
    for (m = 0; m < 150; m += 6) {
        t0 = tick();
        for (j = 0; j < 6; j++) {
            d = m - j * 5;
            if (d >= 0) {
                buf_fill_rect(g_front_buffer, 0, d, 639, d, 0);
                buf_fill_rect(g_front_buffer, 0, (short)(479 - d), 639, (short)(479 - d), 0);
            }
        }
        wait_since(t0, 1);
        blit_back_to_front(NULL);
    }
    wait_ticks(90);
    pal_fade_to_black(2);
    buf_clear_show(g_front_buffer);
}

CTX(5, 6, opening_wait_until)


// FUNCTION 0x407380
int opening_wait_until(DWORD ms)
{
    int   r = 0;
    DWORD t;

    do {
        pump_messages();
        if (g_input_flags & 0x30) {
            r = 1;
            input_clear();
            break;
        }
        t = GetTickCount();
    } while (g_op_clock + ms > t);
    return r;
}


// FUNCTION 0x4073D0
int opening(void)
{
    int ret;
    int i;
    int j;
    HGLOBAL img[4];
    int r;
    DWORD size;
    char name[80];
    int t;

    memset(g_op_flares, 0, sizeof(g_op_flares));
    g_op_name_buf = NULL;
    ret = 0;
    input_clear();
    for (i = 0; i < 4; i++) {
        str_format(name, "OP%02d.LF2", i);
        img[i] = pak_load(name, &size, 0);
        bg_load(49);
    }
    lf2_draw(g_back_buffer, img[0], 120, 90, 124);
    weather_set(4);
    cd_play(1, 0);
    g_op_clock = GetTickCount();
    r = opening_wait_until(g_op_t1[0]);
    if (!r) {
        trans_in(0);
        bg_erase(0);
        r = opening_wait_until(g_op_t1[1]);
    }
    if (!r) {
        trans_in_dither();
        lf2_draw(g_back_buffer, img[1], 120, 90, 124);
        pal_restore();
        r = opening_wait_until(g_op_t1[2]);
    }
    if (!r) {
        trans_in_dither();
        bg_erase(0);
        r = opening_wait_until(g_op_t1[3]);
    }
    if (!r) {
        trans_in_dither();
        lf2_draw(g_back_buffer, img[2], 120, 90, 124);
        pal_restore();
        r = opening_wait_until(g_op_t1[4]);
    }
    if (!r) {
        trans_in_dither();
        bg_erase(0);
        r = opening_wait_until(g_op_t1[5]);
    }
    if (!r) {
        trans_in_dither();
        lf2_draw(g_back_buffer, img[3], 120, 90, 124);
        pal_restore();
        r = opening_wait_until(g_op_t1[6]);
    }
    if (!r) {
        trans_in_dither();
        r = opening_wait_until(g_op_t1[7]);
    }
    trans_out(0);
    weather_stop();
    for (i = 0; i < 4; i++)
        handle_free(&img[i]);
    bg_free();
    if (!r) {
        str_format(name, "LIGHT.LFG");
        img[0] = pak_load(name, &size, 0);
        lfg_decode_handle(g_back_buffer, img[0], 0, 0);
        handle_free(&img[0]);
        for (i = 0; i < 3; i++) {
            int x, y, w, h;

            x = g_op_flare_src[i][0];
            y = g_op_flare_src[i][1];
            w = g_op_flare_wh[i][0];
            h = g_op_flare_wh[i][1];
            size = w * h;
            g_op_flares[i] = mem_alloc(size, name);
            buf_grab_rect(g_op_flares[i], g_back_buffer, x, y, w, h);
        }
        handle_free(&img[0]);
        str_format(name, "OP_NAME.LF2");
        img[0] = pak_load(name, &size, 0);
        lf2_read_header(img[0], &g_op_name_hdr);
        if (g_op_name_hdr.w & 3) {
            g_op_name_hdr.w = (g_op_name_hdr.w + 3) & ~3;
            if (g_op_name_hdr.x + g_op_name_hdr.w > 640)
                g_op_name_hdr.w = 640 - g_op_name_hdr.x;
        }
        buf_fill_rect(g_back_buffer, 0, 0, 639, 479, 230);
        lf2_draw(g_back_buffer, img[0], 0, 0, 0);
        handle_free(&img[0]);
        g_op_name_buf = mem_alloc(g_op_name_hdr.w * g_op_name_hdr.h, name);
        buf_grab_rect(g_op_name_buf, g_back_buffer, g_op_name_hdr.x, g_op_name_hdr.y, g_op_name_hdr.w, g_op_name_hdr.h);
        g_op_credit_step = -1;
        if (!r) {
            bg_load(19);
            r = opening_wait_until(g_op_t2_start);
        }
    }
    if (!r) {
        pal_save();
        for (i = 0; i < 228; i++) {
            g_pal_cur[i].peRed = 255;
            g_pal_cur[i].peGreen = 255;
            g_pal_cur[i].peBlue = 255;
        }
        pal_fade_to_white(1);
        pal_load_saved();
        buf_copy(g_front_buffer, g_back_buffer);
        bg_load(17);
        if (opening_sky_scroll(24) == 1) {
            r = 1;
            pal_dim();
        }
        ret = 1;
    }
    for (i = 0; i < 3; i++)
        handle_free(&g_op_flares[i]);
    handle_free(&g_op_name_buf);
    if (!r) {
        r = opening_wait_until(g_op_t2_end);
        if (r)
            pal_dim();
        if (!r) {
            ret = 0;
            trans_out(0);
            weather_stop();
        }
    }
    if (!r) {
        for (i = 0; i < 8; i++) {
            j = i * 7;
            bg_load(g_op_heroines[j]);
            r = opening_wait_until(g_op_t3[i][0]);
            if (r)
                break;
            trans_in(10);
            chr_load(g_op_heroines[j + 1], g_op_heroines[j + 2]);
            r = opening_wait_until(g_op_t3[i][1]);
            if (r)
                break;
            chr_fade_a(3);
            bg_erase(0);
            chr_load(g_op_heroines[j + 3], g_op_heroines[j + 4]);
            r = opening_wait_until(g_op_t3[i][2]);
            if (r)
                break;
            chr_fade_a(3);
            bg_erase(0);
            chr_load(g_op_heroines[j + 5], g_op_heroines[j + 6]);
            r = opening_wait_until(g_op_t3[i][3]);
            if (r)
                break;
            chr_fade_a(3);
            r = opening_wait_until(g_op_t3[i][4]);
            if (r)
                break;
            trans_out(10);
        }
        if (r)
            trans_out(0);
    }
    if (!r) {
        int cg[7];

        random_byte(1);
        memcpy(cg, g_op_event_cgs, sizeof(cg));
        for (i = 0; i < 7; i++) {
            j = random_byte(2) * 7 / 256;
            t = cg[i];
            cg[i] = cg[j];
            cg[j] = t;
        }
        cg[6] = g_op_event_cgs[7];
        for (i = 0; i < 7; i++) {
            cg_load_v((BYTE)cg[i]);
            r = opening_wait_until(g_op_t4[i][0]);
            if (r)
                break;
            trans_in(10);
            r = opening_wait_until(g_op_t4[i][1]);
            if (r)
                break;
            if (i == 6)
                break;
            trans_out(10);
        }
        if (r)
            trans_out(0);
    }
    if (!r) {
        pal_fade_to_white(1);
        bg_load(17);
        title_logo();
        buf_copy(g_front_buffer, g_back_buffer);
        blit_back_to_front(NULL);
        weather_set(4);
        opening_wait_until(g_op_t5_reveal);
        pal_fade_from_white(3);
        wait_click();
        pal_dim();
        ret = 1;
    } else {
        cd_fade_out();
    }
    return ret;
}


// FUNCTION 0x407BE0
int opening_sky_scroll(int seconds)
{
    int     weather;
    DWORD   row, bytes;
    int     clicked;
    HGLOBAL tmp;
    DWORD   total;
    BYTE   *sky, *front;
    DWORD   top;
    BYTE   *back;
    DWORD   t0, t;
    BYTE   *pix;
    BYTE   *p;
    WORD   *index;
    int     i;
    BITMAPINFOHEADER bih;

    clicked = 0;
    if (g_force_fade == 1) {
        opening_flares(0);
        trans_out_fade();
        title_logo();
        pal_restore();
        weather_set(4);
        trans_in_fade();
        return 1;
    }
    bih.biSize = sizeof(BITMAPINFOHEADER);
    bih.biWidth = 640;
    bih.biHeight = 480;
    bih.biSizeImage = 640 * 480;
    bih.biPlanes = 1;
    bih.biBitCount = 8;
    bih.biCompression = 0;
    bih.biXPelsPerMeter = 0;
    bih.biYPelsPerMeter = 0;
    bih.biClrUsed = 0;
    bih.biClrImportant = 0;
    tmp = mem_alloc(310824, "op_disp22 buf");
    p = (BYTE *)mem_lock(tmp);
    index = (WORD *)(p + sizeof(BITMAPINFOHEADER));
    pix = p + DIB_PIXELS;
    *(BITMAPINFOHEADER *)p = bih;
    for (i = 0; i < 236; i++)
        index[i] = i;
    for (; i < 256; i++)
        index[i] = 0;
    buf_copy(tmp, g_front_buffer);
    front = (BYTE *)mem_lock(g_front_buffer) + DIB_PIXELS;
    sky = pix;
    back = (BYTE *)mem_lock(g_back_buffer) + DIB_PIXELS;
    opening_flares(0);
    g_in_transition = 1;
    weather_set(5);
    weather = g_state.weather;
    if (weather) {
        g_weather_erase = 1;
        weather_redraw();
    }
    total = seconds * 1000;
    t0 = GetTickCount();
    do {
        t = GetTickCount() - t0;
        if (t >= total) {
            buf_copy(g_front_buffer, g_back_buffer);
            break;
        }
        row = t * 480 / total;
        if (row) {
            bytes = row * 640;
            top = 640 * 480 - bytes;
            bytes >>= 2;
            __asm {
                pushfd
                pushad
                cld
                mov     esi, back
                add     esi, top
                mov     edi, front
                mov     ecx, bytes
                rep movsd
                mov     esi, sky
                mov     ecx, 640 * 480 / 4
                mov     eax, bytes
                sub     ecx, eax
                rep movsd
                popad
                popfd
            }
            if (weather && row > 240 && g_bpp <= 8) {
                g_weather_draw_only = 1;
                g_state.weather = weather;
                weather_redraw();
            }
            opening_flares(row);
            opening_credit(row);
            blit_back_to_front(NULL);
        }
        pump_messages();
        if (g_input_flags & 0x30) {
            if (weather) {
                g_weather_erase = 1;
                g_state.weather = weather;
                weather_redraw();
            }
            input_clear();
            clicked = 1;
            break;
        }
    } while (1);
    mem_unlock(g_back_buffer);
    mem_unlock(g_front_buffer);
    handle_free(&tmp);
    DrawMenuBar(g_hwnd);
    if (weather) {
        g_weather_draw_only = 1;
        g_state.weather = weather;
        weather_redraw();
        blit_back_to_front(NULL);
    }
    g_in_transition = 0;
    title_logo();
    pal_restore();
    if (!clicked)
        opening_wait_until(g_op_t2_title);
    trans_in(12);
    return clicked;
}


// FUNCTION 0x407F00
void opening_flares(int row)
{
    int white;
    int t;
    int w;
    int fade;
    int x0;
    int y0;
    int h;
    BYTE *front;
    int i;
    BYTE *dst;
    BYTE *spr;

    if (row > 70) {
        if (g_op_flare_whitened) {
            pal_whiten(g_pal_steps, 0);
            g_op_flare_whitened = 0;
        }
        return;
    }
    front = (BYTE *)mem_lock(g_front_buffer) + DIB_PIXELS;
    front += 479 * 640;
    t = min(row, 70);
    fade = t * 15 / 70;
    if (t != 0 && t < 60) {
        white = (60 - t) * g_pal_steps / 60;
        pal_whiten(g_pal_steps, white);
        if (white)
            g_op_flare_whitened = 1;
    }
    for (i = 0; i < 3; i++) {
        spr = (BYTE *)mem_lock(g_op_flares[i]);
        w = g_op_flare_wh[i][0];
        h = g_op_flare_wh[i][1];
        x0 = g_op_flare_vel[i][0] * t / 70 - w / 2 + 531;
        y0 = g_op_flare_vel[i][1] * t / 70 - h / 2 - row + 37;
        dst = front - y0 * 640 + x0;
        __asm {
            pushfd
            pushad
            cld
            mov     eax, fade
            mov     ah, al
            mov     edi, dst
            mov     esi, spr
            mov     ecx, h
            mov     ebx, y0
        line:
            cmp     ebx, 480
            jae     next
            push    esi
            push    edi
            push    ecx
            push    ebx
            mov     ecx, w
            mov     ebx, x0
        pixel:
            lodsb
            sub     al, ah
            jz      skip
            cmp     al, 16
            jae     skip
            cmp     ebx, 640
            jae     skip
            mov     dl, [edi]
            cmp     dl, 45
            jae     white1
            sub     dl, al
            jz      white1
            cmp     dl, 45
            jb      put
        white1:
            mov     dl, 1
        put:
            mov     [edi], dl
        skip:
            inc     edi
            inc     ebx
            loop    pixel
            pop     ebx
            pop     ecx
            pop     edi
            pop     esi
        next:
            add     esi, w
            sub     edi, 640
            inc     ebx
            loop    line
            popad
            popfd
        }
        mem_unlock(g_op_flares[i]);
    }
    mem_unlock(g_front_buffer);
}


// FUNCTION 0x4080F0
void opening_credit(int row)
{
    int    h, w;
    BYTE  *buf;
    BYTE  *dst;
    DWORD *mask;
    int    step;

    if (row < 0 || row > 300)
        return;
    w = g_op_name_hdr.w;
    h = g_op_name_hdr.h;
    buf = (BYTE *)mem_lock(g_op_name_buf);
    dst = (BYTE *)mem_lock(g_front_buffer) + DIB_PIXELS + (479 - g_op_name_hdr.y) * 640 + g_op_name_hdr.x;
    if (row > 270) {
        step = (row - 270) * 256 / 480;
        if (step > 15)
            step = 15;
        if (step > g_op_credit_step) {
            g_op_credit_step = step;
            mask = g_op_credit_mask[step];
            __asm {
                pushfd
                pushad
                cld
                mov     edi, buf
                mov     ebx, h
                mov     edx, w
            again:
                mov     esi, mask
                lodsd
                mov     ecx, edx
                shr     ecx, 2
                or      ecx, ecx
                jz      l1
            f1:
                or      [edi], eax
                add     edi, 4
                loop    f1
            l1:
                dec     ebx
                jz      done
                lodsd
                mov     ecx, edx
                shr     ecx, 2
                or      ecx, ecx
                jz      l2
            f2:
                or      [edi], eax
                add     edi, 4
                loop    f2
            l2:
                dec     ebx
                jz      done
                lodsd
                mov     ecx, edx
                shr     ecx, 2
                or      ecx, ecx
                jz      l3
            f3:
                or      [edi], eax
                add     edi, 4
                loop    f3
            l3:
                dec     ebx
                jz      done
                lodsd
                mov     ecx, edx
                shr     ecx, 2
                or      ecx, ecx
                jz      l4
            f4:
                or      [edi], eax
                add     edi, 4
                loop    f4
            l4:
                dec     ebx
                jz      done
                jmp     again
            done:
                popad
                popfd
            }
        }
    }
    __asm {
        pushfd
        pushad
        cld
        mov     edi, dst
        mov     esi, buf
        mov     edx, w
        mov     ebx, h
    line:
        mov     ecx, edx
    pixel:
        lodsb
        cmp     al, 2
        jae     skip
        stosb
        loop    pixel
        jmp     next
    skip:
        inc     edi
        loop    pixel
    next:
        sub     edi, edx
        sub     edi, 640
        dec     ebx
        jnz     line
        popad
        popfd
    }
    mem_unlock(g_front_buffer);
    mem_unlock(g_op_name_buf);
}
