/* Staff roll with the credits */
#include "match.h"

typedef struct {
    WORD x, y;
} XY16;

extern WORD g_in_transition;
extern DWORD g_staff_page_times[14][3]; /* per page: text shown, fade done, next picture */
extern PALETTEENTRY g_pal_cur[];
extern WORD g_game_mode;
extern BYTE g_staff_credits[];
extern WORD g_bpp;
extern DWORD g_staff_leaf_time;
extern WORD g_pal_steps;
extern HGLOBAL g_bg_buf;
extern DWORD g_staff_clock;
extern WORD g_weather_erase;
extern BYTE g_staff_bgs[];
extern DWORD g_staff_shrink_time;
extern PALETTEENTRY g_pal_default[];
extern WORD g_weather_draw_only;
extern HPALETTE g_hpal;
extern PALETTEENTRY g_pal_disp[];
extern WORD g_can_skip;
extern BYTE g_disp_state;
#include "state.h"

// SYMBOL 0x434C40 g_state
// SYMBOL 0x42AAE0 g_staff_shrink_time
// SYMBOL 0x42AAE4 g_staff_page_times
// SYMBOL 0x42AB88 g_staff_leaf_time
// SYMBOL 0x42AA98 g_staff_bgs
// SYMBOL 0x42A528 g_staff_credits

#define DIB_PIXELS 0x428

void    wait_ticks(short n);
BYTE   *staff_draw_lyric(BYTE *p, DWORD t);
void    show_back(void);
void    pal_fade_to_white(short units);
void    pal_fade_from_white(short units);
void    wait_confirm(void);
void    cd_mark_finish(void);
void    cd_fade_out(void);
void    cd_play(BYTE track, int loop);
void    cg_load_v(WORD id);
void    bg_load(BYTE id);
void    trans_in(short n);
void    pal_undim(void);
void    pal_set_entry(PALETTEENTRY *p, BYTE r, BYTE g, BYTE b);
void    pal_set_text_colors(void);
void    pal_copy_all(PALETTEENTRY *dst, PALETTEENTRY *src);
void    pal_fade_any_to_black(int units);
void    image_shrink(BYTE *dst, BYTE *src, DWORD width, DWORD height);
void    weather_set(BYTE mode);
void    weather_stop(void);
void    text_clear(void);
void    buf_copy(HGLOBAL dst, HGLOBAL src);
void    buf_clear_show(HGLOBAL h);
void    fill_buffer(HGLOBAL h);
void    handle_free(HGLOBAL *h);
void    input_clear(void);
BYTE   *msg_run(short x, short y, BYTE *msg, WORD fg, WORD shadow, int a, int b);
void    buf_fill_rect(HGLOBAL h, short x0, short y0, short x1, short y1, WORD c);
void    buf_copy_rect(HGLOBAL dst, HGLOBAL src, RECT *r);
void    blit_back_to_front(RECT *r);
void    rect_set(RECT *r, int left, int top, int right, int bottom);
void    weather_redraw(void);
void    pal_restore(void);
void    pal_scale(short mul, short add);
int     lf2_draw(HGLOBAL buf, HGLOBAL img, short x, short y, int base);
int     str_format(char *buf, char *fmt, ...);
HGLOBAL pak_load(char *name, DWORD *size, int which);
HGLOBAL lzss_decode_alloc(BYTE *src, char *tag);
void    mem_unwire(HGLOBAL h);
int     mem_free(HGLOBAL h);

CTX(6, 1, staff_roll_credits)

// FUNCTION 0x41E4F0
void staff_roll_credits(void)
{
    BYTE *dst;
    int scale;
    int v;
    int last;
    int green;
    BYTE *back;
    WORD mode;
    BYTE *p;
    int red;
    HGLOBAL h;
    DWORD size;
    int weather;
    int w;
    int r;
    int blue;
    int go;
    int n;
    int t;
    BYTE *front;
    DWORD t0;
    BYTE *src; /* unused, but the original build needs it here */
    int run;

    mode = g_game_mode;
    g_game_mode = 6;
    g_skip = 0;
    g_can_skip = 0;
    if (g_disp_state == 3)
        pal_undim();
    wait_ticks(120);
    cd_mark_finish();
    cd_fade_out();
    wait_ticks(60);
    cd_play(31, 0);
    g_staff_clock = GetTickCount();
    if (g_state.cg_v == 0) {
        cg_load_v(147);
        trans_in(0);
    }
    back = (BYTE *)mem_lock(g_back_buffer) + DIB_PIXELS;
    front = (BYTE *)mem_lock(g_front_buffer) + DIB_PIXELS;
    front += 479 * 640;
    back += 479 * 640;
    g_in_transition = 1;
    weather = g_state.weather;
    if (weather) {
        g_weather_erase = 1;
        weather_redraw();
    }
    pal_set_entry(&g_pal_cur[232], 255, 255, 255);
    pal_set_entry(&g_pal_cur[234], 255, 255, 255);
    pal_set_entry(&g_pal_cur[233], 255, 255, 255);
    pal_restore();
    r = staff_wait_until(g_staff_shrink_time);
    if (!r) {
        run = 1;
        t0 = GetTickCount();
        last = 1000;
        do {
            scale = 1000 - (GetTickCount() - t0) * 300 / 2000;
            if (scale <= 700) {
                run = 0;
                scale = 700;
            }
            if (last != scale) {
                last = scale;
                buf_fill_rect(g_front_buffer, 0, 0, 639, 479, 232);
                image_shrink(front, back, scale * 640 / 1000, scale * 480 / 1000);
                if (weather) {
                    g_weather_draw_only = 1;
                    g_state.weather = weather;
                    weather_redraw();
                    blit_back_to_front(NULL);
                    g_weather_erase = 1;
                    g_state.weather = weather;
                    weather_redraw();
                } else {
                    blit_back_to_front(NULL);
                }
            }
            pump_messages();
        } while (run);
        mem_unlock(g_front_buffer);
        mem_unlock(g_back_buffer);
    }
    if (weather) {
        g_weather_draw_only = 1;
        g_state.weather = weather;
        weather_redraw();
    }
    g_in_transition = 0;
    if (!r) {
        p = g_staff_credits;
        for (n = 0; n < 14 && !r; n++) {
            pal_set_entry(&g_pal_cur[234], 255, 255, 255);
            pal_set_entry(&g_pal_cur[233], 255, 255, 255);
            while (*p != 0xAF) {
                p = msg_run(0, 0, p, 234, 233, 0, 0);
                blit_back_to_front(&g_dirty_rect);
            }
            p++;
            r = staff_wait_click(g_staff_page_times[n][0]);
            if (r)
                break;
            if (g_bpp > 8) {
                g_in_transition = 1;
                w = g_state.weather;
                if (w) {
                    g_weather_erase = 1;
                    weather_redraw();
                }
            } else {
                w = 0;
            }
            go = 1;
            t0 = GetTickCount();
            do {
                t = GetTickCount() - t0;
                if (t > 800) {
                    go = 0;
                    t = 800;
                }
                t = g_pal_steps * t;
                v = t / 800;
                if (last != v || !go) {
                    if (w) {
                        g_weather_draw_only = 1;
                        g_state.weather = w;
                        weather_redraw();
                        red = 255 + (255 - 255) * v / g_pal_steps;
                        green = 255 + (10 - 255) * v / g_pal_steps;
                        blue = 255 + (127 - 255) * v / g_pal_steps;
                        pal_set_entry(&g_pal_cur[234], red, green, blue);
                        pal_set_entry(&g_pal_disp[234], red, green, blue);
                        red = 255 + (255 - 255) * v / g_pal_steps;
                        green = 255 + (194 - 255) * v / g_pal_steps;
                        blue = 255 + (229 - 255) * v / g_pal_steps;
                        pal_set_entry(&g_pal_cur[233], red, green, blue);
                        pal_set_entry(&g_pal_disp[233], red, green, blue);
                        AnimatePalette(g_hpal, 0, 236, g_pal_disp);
                        if (g_bpp > 8)
                            blit_back_to_front(NULL);
                        g_weather_erase = 1;
                        g_state.weather = w;
                        weather_redraw();
                    } else {
                        red = 255 + (255 - 255) * v / g_pal_steps;
                        green = 255 + (10 - 255) * v / g_pal_steps;
                        blue = 255 + (127 - 255) * v / g_pal_steps;
                        pal_set_entry(&g_pal_cur[234], red, green, blue);
                        pal_set_entry(&g_pal_disp[234], red, green, blue);
                        red = 255 + (255 - 255) * v / g_pal_steps;
                        green = 255 + (194 - 255) * v / g_pal_steps;
                        blue = 255 + (229 - 255) * v / g_pal_steps;
                        pal_set_entry(&g_pal_cur[233], red, green, blue);
                        pal_set_entry(&g_pal_disp[233], red, green, blue);
                        AnimatePalette(g_hpal, 0, 236, g_pal_disp);
                        if (g_bpp > 8)
                            blit_back_to_front(NULL);
                    }
                }
                last = v;
                pump_messages();
            } while (go);
            if (w) {
                g_weather_draw_only = 1;
                g_state.weather = w;
                weather_redraw();
            }
            g_in_transition = 0;
            if (n == 13)
                break;
            r = staff_wait_click(g_staff_page_times[n][1]);
            if (r)
                break;
            pal_fade_to_white(1);
            bg_load(g_staff_bgs[n]);
            back = (BYTE *)mem_lock(g_bg_buf);
            dst = (BYTE *)mem_lock(g_back_buffer) + DIB_PIXELS;
            buf_fill_rect(g_back_buffer, 0, 0, 639, 479, 232);
            image_shrink(dst + 479 * 640, back + 479 * 640, 448, 336);
            mem_unlock(g_back_buffer);
            mem_unlock(g_bg_buf);
            text_clear();
            r = staff_wait_click(g_staff_page_times[n][2]);
            if (r)
                break;
            pal_set_entry(&g_pal_cur[234], 255, 255, 255);
            pal_set_entry(&g_pal_cur[233], 255, 255, 255);
            pal_fade_from_white(2);
        }
        if (!r)
            r = staff_wait_click(g_staff_page_times[n][1]);
    }
    if (!r) {
        pal_fade_to_white(2);
        pal_set_entry(&g_pal_cur[0], 255, 255, 255);
        buf_fill_rect(g_back_buffer, 0, 0, 639, 479, 0);
        buf_fill_rect(g_front_buffer, 0, 0, 639, 479, 0);
        h = pak_load("leaf.lf2", &size, 0);
        lf2_draw(g_back_buffer, h, 0, 0, 124);
        handle_free(&h);
        show_back();
        blit_back_to_front(NULL);
        r = staff_wait_click(g_staff_leaf_time);
        weather_set(4);
    }
    if (!r) {
        pal_fade_from_white(2);
        wait_confirm();
        pal_fade_any_to_black(1);
    }
    if (r)
        pal_fade_any_to_black(1);
    weather_stop();
    buf_clear_show(g_front_buffer);
    fill_buffer(g_back_buffer);
    pal_set_text_colors();
    pal_copy_all(g_pal_cur, g_pal_default);
    pal_restore();
    cd_mark_finish();
    cd_fade_out();
    g_game_mode = mode;
}
