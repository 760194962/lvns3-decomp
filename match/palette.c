#include "match.h"

// SYMBOL 0x434890 g_pal_cur
// SYMBOL 0x428948 g_text_colors

extern WORD g_can_skip;
extern PALETTEENTRY g_text_colors[];
extern PALETTEENTRY g_pal_cur[];
extern PALETTEENTRY g_pal_disp[];
extern PALETTEENTRY g_pal_saved[];
extern WORD g_pal_steps;
extern BYTE g_weather;
extern WORD g_bpp;
extern HPALETTE g_hpal;
extern WORD g_in_transition;
extern BYTE g_disp_state;
extern WORD g_auto_skip;
extern WORD g_weather_erase;
extern WORD g_weather_draw_only;

void blit_back_to_front(RECT *r);
void pal_copy_all(PALETTEENTRY *dst, PALETTEENTRY *src);
void weather_redraw(void);
void pal_fade_to_black(short units);
void pal_fade_from_black(short units);
void pal_fade_dim_to_black(int units);
void pal_scale(short mul, short add);
void pal_scale_all(short mul, short add);
void pal_restore(void);
void pal_set_black(void);
void pal_set_entry(PALETTEENTRY *p, BYTE r, BYTE g, BYTE b);


// FUNCTION 0x403430
void pal_set_text_colors(void)
{
    pal_set_entry(&g_text_colors[0], 0, 0, 0);
    pal_set_entry(&g_text_colors[1], 255, 255, 255);
    pal_set_entry(&g_text_colors[2], 127, 127, 127);
    pal_set_entry(&g_text_colors[2], 159, 159, 159);
    pal_set_entry(&g_text_colors[3], 63, 63, 63);
    pal_set_entry(&g_text_colors[4], 255, 0, 0);
    pal_set_entry(&g_text_colors[5], 0, 127, 255);
    pal_set_entry(&g_text_colors[6], 0, 255, 0);
    pal_set_entry(&g_text_colors[7], 255, 255, 0);
}


// FUNCTION 0x40E6D0
void pal_fade_any_to_black(int units)
{
    PALETTEENTRY save[236];
    int          i;

    if (g_disp_state == 1) {
        pal_fade_to_black(units);
    } else if (g_disp_state == 2) {
        pal_copy_all(save, g_pal_cur);
        for (i = 0; i < 236; i++) {
            g_pal_cur[i].peRed = 255;
            g_pal_cur[i].peGreen = 255;
            g_pal_cur[i].peBlue = 255;
        }
        pal_fade_to_black(units);
        pal_copy_all(g_pal_cur, save);
    } else if (g_disp_state == 3) {
        pal_fade_dim_to_black(units);
    } else {
        pal_set_black();
    }
}


// FUNCTION 0x40E770
void pal_set_entry(PALETTEENTRY *p, BYTE r, BYTE g, BYTE b)
{
    p->peRed = r;
    p->peGreen = g;
    p->peBlue = b;
    p->peFlags = PC_RESERVED;
}
CTX(11, 9, pal_crossfade)

// FUNCTION 0x40E790
void pal_crossfade(PALETTEENTRY *from, PALETTEENTRY *to, int units)
{
    int v;
    int run;
    int prev;
    int t;
    int total;
    DWORD t0;
    BYTE c;
    int i;
    int w;
    int r;
    BYTE d;

    if (g_skip != 1 && units != 0 && (g_auto_skip != 1 || g_can_skip != 1)) {
        if (g_bpp > 8) {
            g_in_transition = 1;
            w = g_weather;
            if (w) {
                g_weather_erase = 1;
                weather_redraw();
            }
        } else {
            w = 0;
        }
        total = units * 800;
        prev = 0;
        run = 1;
        t0 = GetTickCount();
        do {
            t = GetTickCount() - t0;
            if (g_skip)
                t = total;
            if (t >= total) {
                run = 0;
                t = total;
            }
            v = t * g_pal_steps / total;
            if (prev != v || !run) {
                if (w) {
                    g_weather_draw_only = 1;
                    g_weather = w;
                    weather_redraw();
                    r = g_pal_steps - v;
                    for (i = 0; i < 228; i++) {
                        d = (to[i].peRed * v + from[i].peRed * (g_pal_steps - v)) / g_pal_steps;
                        if (g_disp_state == 3)
                            d = d * 10 / 15;
                        g_pal_disp[i].peRed = d;
                        d = (to[i].peGreen * v + from[i].peGreen * r) / g_pal_steps;
                        if (g_disp_state == 3)
                            d = d * 10 / 15;
                        g_pal_disp[i].peGreen = d;
                        d = (to[i].peBlue * v + from[i].peBlue * r) / g_pal_steps;
                        if (g_disp_state == 3)
                            d = d * 10 / 15;
                        g_pal_disp[i].peBlue = d;
                    }
                    AnimatePalette(g_hpal, 0, 236, g_pal_disp);
                    if (g_bpp > 8)
                        blit_back_to_front(0);
                    g_weather_erase = 1;
                    g_weather = w;
                    weather_redraw();
                } else {
                    r = g_pal_steps - v;
                    for (i = 0; i < 228; i++) {
                        c = (to[i].peRed * v + from[i].peRed * r) / g_pal_steps;
                        if (g_disp_state == 3)
                            c = c * 10 / 15;
                        g_pal_disp[i].peRed = c;
                        c = (to[i].peGreen * v + from[i].peGreen * (g_pal_steps - v)) / g_pal_steps;
                        if (g_disp_state == 3)
                            c = c * 10 / 15;
                        g_pal_disp[i].peGreen = c;
                        c = (to[i].peBlue * v + from[i].peBlue * r) / g_pal_steps;
                        if (g_disp_state == 3)
                            c = c * 10 / 15;
                        g_pal_disp[i].peBlue = c;
                    }
                    AnimatePalette(g_hpal, 0, 236, g_pal_disp);
                    if (g_bpp > 8)
                        blit_back_to_front(0);
                }
            }
            prev = v;
            pump_messages();
        } while (run);
        if (w) {
            g_weather_draw_only = 1;
            g_weather = w;
            weather_redraw();
        }
        g_in_transition = 0;
    } else {
        pal_copy_all(g_pal_cur, to);
        pal_restore();
    }
}


// FUNCTION 0x40EB40
void pal_fade_black_to_dim(int units)
{
    PALETTEENTRY save[236];
    short        i;

    if (g_disp_state != 0)
        return;
    pal_copy_all(save, g_pal_cur);
    for (i = 0; i < 228; i++) {
        g_pal_cur[i].peRed = g_pal_cur[i].peRed * 10 / 15;
        g_pal_cur[i].peGreen = g_pal_cur[i].peGreen * 10 / 15;
        g_pal_cur[i].peBlue = g_pal_cur[i].peBlue * 10 / 15;
    }
    if (g_skip != 1 && (g_auto_skip != 1 || g_can_skip != 1))
        pal_fade_from_black(units);
    else
        pal_restore();
    pal_copy_all(g_pal_cur, save);
    g_disp_state = 3;
}


// FUNCTION 0x40EC20
void pal_fade_dim_to_black(int units)
{
    PALETTEENTRY save[236];
    short        i;

    if (g_disp_state == 0)
        return;
    pal_copy_all(save, g_pal_cur);
    for (i = 0; i < 228; i++) {
        g_pal_cur[i].peRed = g_pal_cur[i].peRed * 10 / 15;
        g_pal_cur[i].peGreen = g_pal_cur[i].peGreen * 10 / 15;
        g_pal_cur[i].peBlue = g_pal_cur[i].peBlue * 10 / 15;
    }
    if (g_skip != 1 && (g_auto_skip != 1 || g_can_skip != 1))
        pal_fade_to_black(units);
    else
        pal_set_black();
    pal_copy_all(g_pal_cur, save);
    g_disp_state = 0;
}

CTX(8, 7, pal_dim)

// FUNCTION 0x40ED00
void pal_dim(void)
{
    DWORD t0;
    int v;
    int i;
    int prev;
    int t;
    int run;
    int w;

    if (g_disp_state != 1 && g_disp_state != 2)
        return;
    for (i = 228; i < 236; i++) {
        g_pal_disp[i].peRed = g_pal_cur[i].peRed;
        g_pal_disp[i].peGreen = g_pal_cur[i].peGreen;
        g_pal_disp[i].peBlue = g_pal_cur[i].peBlue;
    }
    if (g_skip != 1 && (g_auto_skip != 1 || g_can_skip != 1)) {
        if (g_bpp > 8) {
            g_in_transition = 1;
            w = g_weather;
            if (w) {
                g_weather_erase = 1;
                weather_redraw();
            }
        } else {
            w = 0;
        }
        run = 1;
        prev = g_pal_steps;
        t0 = GetTickCount();
        do {
            t = GetTickCount() - t0;
            if (g_skip)
                t = 300;
            if (t >= 300) {
                t = 300;
                run = 0;
            }
            v = (900 - t) * g_pal_steps / 300 / 3;
            if (v != prev || !run) {
                if (w) {
                    g_weather = w;
                    g_weather_draw_only = 1;
                    weather_redraw();
                    for (i = 0; i < 228; i++) {
                        g_pal_disp[i].peRed = g_pal_cur[i].peRed * v / g_pal_steps;
                        g_pal_disp[i].peGreen = g_pal_cur[i].peGreen * v / g_pal_steps;
                        g_pal_disp[i].peBlue = g_pal_cur[i].peBlue * v / g_pal_steps;
                    }
                    AnimatePalette(g_hpal, 0, 236, g_pal_disp);
                    if (g_bpp > 8)
                        blit_back_to_front(0);
                    g_weather_erase = 1;
                    g_weather = w;
                    weather_redraw();
                } else {
                    for (i = 0; i < 228; i++) {
                        g_pal_disp[i].peRed = g_pal_cur[i].peRed * v / g_pal_steps;
                        g_pal_disp[i].peGreen = g_pal_cur[i].peGreen * v / g_pal_steps;
                        g_pal_disp[i].peBlue = g_pal_cur[i].peBlue * v / g_pal_steps;
                    }
                    AnimatePalette(g_hpal, 0, 236, g_pal_disp);
                    if (g_bpp > 8)
                        blit_back_to_front(0);
                }
            }
            prev = v;
            pump_messages();
        } while (run);
        if (w) {
            g_weather_draw_only = 1;
            g_weather = w;
            weather_redraw();
        }
        g_in_transition = 0;
    } else {
        pal_scale(g_pal_steps * 10 / 15, 0);
    }
    g_disp_state = 3;
}

CTX(1, 7, pal_undim)

// FUNCTION 0x40EFA0
void pal_undim(void)
{
    int w;
    int t;
    int run;
    int i;
    DWORD t0;
    int v;
    int prev;

    if (g_disp_state != 3)
        return;
    for (i = 228; i < 236; i++) {
        g_pal_disp[i].peRed = g_pal_cur[i].peRed;
        g_pal_disp[i].peGreen = g_pal_cur[i].peGreen;
        g_pal_disp[i].peBlue = g_pal_cur[i].peBlue;
    }
    if (g_skip != 1 && (g_auto_skip != 1 || g_can_skip != 1)) {
        if (g_bpp > 8) {
            g_in_transition = 1;
            w = g_weather;
            if (w) {
                g_weather_erase = 1;
                weather_redraw();
            }
        } else {
            w = 0;
        }
        run = 1;
        prev = g_pal_steps * 10 / 15;
        t0 = GetTickCount();
        do {
            t = GetTickCount() - t0;
            if (g_skip)
                t = 300;
            if (t >= 300) {
                t = 300;
                run = 0;
            }
            v = (t + 600) * g_pal_steps / 300 / 3;
            if (prev != v || !run) {
                if (w) {
                    g_weather = w;
                    g_weather_draw_only = 1;
                    weather_redraw();
                    for (i = 0; i < 228; i++) {
                        g_pal_disp[i].peRed = g_pal_cur[i].peRed * v / g_pal_steps;
                        g_pal_disp[i].peGreen = g_pal_cur[i].peGreen * v / g_pal_steps;
                        g_pal_disp[i].peBlue = g_pal_cur[i].peBlue * v / g_pal_steps;
                    }
                    AnimatePalette(g_hpal, 0, 236, g_pal_disp);
                    if (g_bpp > 8)
                        blit_back_to_front(0);
                    g_weather_erase = 1;
                    g_weather = w;
                    weather_redraw();
                } else {
                    for (i = 0; i < 228; i++) {
                        g_pal_disp[i].peRed = g_pal_cur[i].peRed * v / g_pal_steps;
                        g_pal_disp[i].peGreen = g_pal_cur[i].peGreen * v / g_pal_steps;
                        g_pal_disp[i].peBlue = g_pal_cur[i].peBlue * v / g_pal_steps;
                    }
                    AnimatePalette(g_hpal, 0, 236, g_pal_disp);
                    if (g_bpp > 8)
                        blit_back_to_front(0);
                }
            }
            prev = v;
            pump_messages();
        } while (run);
        if (w) {
            g_weather_draw_only = 1;
            g_weather = w;
            weather_redraw();
        }
        g_in_transition = 0;
    } else {
        pal_restore();
    }
    g_disp_state = 1;
}

CTX(10, 6, pal_scale)

// FUNCTION 0x40F230
void pal_scale(short mul, short add)
{
    short i;
    int   v;

    for (i = 0; i < 228; i++) {
        v = g_pal_cur[i].peRed * mul / g_pal_steps;
        if (add)
            v += (255 - v) * add / g_pal_steps;
        g_pal_disp[i].peRed = v;
        v = g_pal_cur[i].peGreen * mul / g_pal_steps;
        if (add)
            v += (255 - v) * add / g_pal_steps;
        g_pal_disp[i].peGreen = v;
        v = g_pal_cur[i].peBlue * mul / g_pal_steps;
        if (add)
            v += (255 - v) * add / g_pal_steps;
        g_pal_disp[i].peBlue = v;
    }
    for (i = 228; i < 236; i++) {
        g_pal_disp[i].peRed = g_pal_cur[i].peRed;
        g_pal_disp[i].peGreen = g_pal_cur[i].peGreen;
        g_pal_disp[i].peBlue = g_pal_cur[i].peBlue;
    }
    AnimatePalette(g_hpal, 0, 236, g_pal_disp);
    if (g_bpp > 8)
        blit_back_to_front(0);
}


CTX(3, 4, pal_scale_all)

// FUNCTION 0x40F360
void pal_scale_all(short mul, short add)
{
    short i;
    int   v;

    for (i = 0; i < 236; i++) {
        v = g_pal_cur[i].peRed * mul / g_pal_steps;
        if (add)
            v += (255 - v) * add / g_pal_steps;
        g_pal_disp[i].peRed = v;
        v = g_pal_cur[i].peGreen * mul / g_pal_steps;
        if (add)
            v += (255 - v) * add / g_pal_steps;
        g_pal_disp[i].peGreen = v;
        v = g_pal_cur[i].peBlue * mul / g_pal_steps;
        if (add)
            v += (255 - v) * add / g_pal_steps;
        g_pal_disp[i].peBlue = v;
    }
    AnimatePalette(g_hpal, 0, 236, g_pal_disp);
    if (g_bpp > 8)
        blit_back_to_front(0);
}


// FUNCTION 0x40F460
void pal_whiten(short mul, short add)
{
    short i;
    int   v;

    for (i = 0; i < 236; i++) {
        v = g_pal_cur[i].peRed * mul / g_pal_steps;
        if (add)
            v += (255 - v) * add / g_pal_steps;
        g_pal_disp[i].peRed = v;
        v = g_pal_cur[i].peGreen * mul / g_pal_steps;
        if (add)
            v += (255 - v) * add / g_pal_steps;
        g_pal_disp[i].peGreen = v;
        v = g_pal_cur[i].peBlue * mul / g_pal_steps;
        if (add)
            v += (255 - v) * add / g_pal_steps;
        g_pal_disp[i].peBlue = v;
    }
    AnimatePalette(g_hpal, 0, 236, g_pal_disp);
}

CTX(0, 2, pal_fade_from_black)

// FUNCTION 0x40F550
void pal_fade_from_black(short units)
{
    int   w, run, prev, v, t, total;
    DWORD t0;

    if (g_disp_state == 1)
        return;
    if (g_skip != 1 && units != 0 && (g_auto_skip != 1 || g_can_skip != 1)) {
        if (g_bpp > 8) {
            g_in_transition = 1;
            w = g_weather;
            if (w) {
                g_weather_erase = 1;
                weather_redraw();
            }
        } else {
            w = 0;
        }
        prev = 0;
        total = units * 800;
        run = 1;
        t0 = GetTickCount();
        do {
            t = GetTickCount() - t0;
            if (g_skip)
                t = total;
            if (t >= total) {
                t = total;
                run = 0;
            }
            v = t * g_pal_steps / total;
            if (prev != v || !run) {
                if (w) {
                    g_weather_draw_only = 1;
                    g_weather = w;
                    weather_redraw();
                    pal_scale_all(v, 0);
                    g_weather = w;
                    g_weather_erase = 1;
                    weather_redraw();
                } else {
                    pal_scale_all(v, 0);
                }
            }
            prev = v;
            pump_messages();
        } while (run);
        if (w) {
            g_weather_draw_only = 1;
            g_weather = w;
            weather_redraw();
        }
        g_in_transition = 0;
    } else {
        pal_restore();
    }
    g_disp_state = 1;
}


// FUNCTION 0x40F6C0
void pal_fade_to_black(short units)
{
    int   w, run, prev, v, t, total;
    DWORD t0;

    if (g_disp_state == 0)
        return;
    if (g_skip != 1 && units != 0 && (g_auto_skip != 1 || g_can_skip != 1)) {
        if (g_bpp > 8) {
            g_in_transition = 1;
            w = g_weather;
            if (w) {
                g_weather_erase = 1;
                weather_redraw();
            }
        } else {
            w = 0;
        }
        total = units * 800;
        run = 1;
        prev = g_pal_steps;
        t0 = GetTickCount();
        do {
            t = GetTickCount() - t0;
            if (g_skip)
                t = total;
            if (t >= total) {
                t = total;
                run = 0;
            }
            v = (total - t) * g_pal_steps / total;
            if (prev != v || !run) {
                if (w) {
                    g_weather_draw_only = 1;
                    g_weather = w;
                    weather_redraw();
                    pal_scale_all(v, 0);
                    g_weather = w;
                    g_weather_erase = 1;
                    weather_redraw();
                } else {
                    pal_scale_all(v, 0);
                }
            }
            prev = v;
            pump_messages();
        } while (run);
        if (w) {
            g_weather_draw_only = 1;
            g_weather = w;
            weather_redraw();
        }
        g_in_transition = 0;
    } else {
        pal_set_black();
    }
    g_disp_state = 0;
}

CTX(9, 7, pal_fade_from_white)

// FUNCTION 0x40F830
void pal_fade_from_white(short units)
{
    int t;
    int v;
    int run;
    int w;
    int prev;
    DWORD t0;
    int total;

    if (g_disp_state == 1)
        return;
    if (g_skip != 1 && units != 0 && (g_auto_skip != 1 || g_can_skip != 1)) {
        if (g_bpp > 8) {
            g_in_transition = 1;
            w = g_weather;
            if (w) {
                g_weather_erase = 1;
                weather_redraw();
            }
        } else {
            w = 0;
        }
        total = units * 800;
        run = 1;
        prev = g_pal_steps;
        t0 = GetTickCount();
        do {
            t = GetTickCount() - t0;
            if (g_skip)
                t = total;
            if (t >= total) {
                t = total;
                run = 0;
            }
            v = (total - t) * g_pal_steps / total;
            if (prev != v || !run) {
                if (w) {
                    g_weather_draw_only = 1;
                    g_weather = w;
                    weather_redraw();
                    pal_scale_all(g_pal_steps, v);
                    g_weather = w;
                    g_weather_erase = 1;
                    weather_redraw();
                } else {
                    pal_scale_all(g_pal_steps, v);
                }
            }
            prev = v;
            pump_messages();
        } while (run);
        if (w) {
            g_weather_draw_only = 1;
            g_weather = w;
            weather_redraw();
        }
        g_in_transition = 0;
    } else {
        pal_restore();
    }
    g_disp_state = 1;
}

CTX(0, 3, pal_fade_to_white)

// FUNCTION 0x40F9B0
void pal_fade_to_white(short units)
{
    int   w, run, prev, v, t, total;
    DWORD t0;

    if (g_disp_state == 2)
        return;
    if (g_skip != 1 && units != 0 && (g_auto_skip != 1 || g_can_skip != 1)) {
        if (g_bpp > 8) {
            g_in_transition = 1;
            w = g_weather;
            if (w) {
                g_weather_erase = 1;
                weather_redraw();
            }
        } else {
            w = 0;
        }
        prev = 0;
        total = units * 800;
        run = 1;
        t0 = GetTickCount();
        do {
            t = GetTickCount() - t0;
            if (g_skip)
                t = total;
            if (t >= total) {
                t = total;
                run = 0;
            }
            v = t * g_pal_steps / total;
            if (prev != v || !run) {
                if (w) {
                    g_weather_draw_only = 1;
                    g_weather = w;
                    weather_redraw();
                    pal_scale_all(g_pal_steps, v);
                    g_weather = w;
                    g_weather_erase = 1;
                    weather_redraw();
                } else {
                    pal_scale_all(g_pal_steps, v);
                }
            }
            prev = v;
            pump_messages();
        } while (run);
        if (w) {
            g_weather_draw_only = 1;
            g_weather = w;
            weather_redraw();
        }
        g_in_transition = 0;
    } else {
        pal_scale_all(0, g_pal_steps);
    }
    g_disp_state = 2;
}


// FUNCTION 0x40FB30
void pal_restore(void)
{
    pal_copy_all(g_pal_disp, g_pal_cur);
    AnimatePalette(g_hpal, 0, 236, g_pal_disp);
    if (g_bpp > 8)
        blit_back_to_front(0);
    g_disp_state = 1;
}


// FUNCTION 0x40FB80
void pal_set_black(void)
{
    short i;

    for (i = 0; i < 236; i++)
        g_pal_disp[i].peRed = g_pal_disp[i].peGreen = g_pal_disp[i].peBlue = 0;
    AnimatePalette(g_hpal, 0, 236, g_pal_disp);
    if (g_bpp > 8)
        blit_back_to_front(0);
    g_disp_state = 0;
}


// FUNCTION 0x40FBE0
void pal_save(void)
{
    pal_copy_all(g_pal_saved, g_pal_cur);
}


// FUNCTION 0x40FC00
void pal_load_saved(void)
{
    pal_copy_all(g_pal_cur, g_pal_saved);
}
