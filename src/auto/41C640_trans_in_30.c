/* trans_in_30 @ 0x41C640 -- in 30 */
typedef struct PALETTEENTRY {
    Byte peRed;
    Byte peGreen;
    Byte peBlue;
    Byte peFlags;
} PALETTEENTRY;

extern unsigned int g_hwnd;
extern unsigned short g_fb_width;
extern unsigned short g_fb_height;
extern unsigned int g_front_pixels;
extern int g_front_buffer;
extern char g_43488d;
extern char g_43488e;
extern char g_pal_cur;
extern char g_434891;
extern char g_weather;
extern unsigned short g_bpp;
extern unsigned short g_client_w;
extern unsigned short g_client_h;
extern unsigned short g_in_transition;
extern unsigned int g_back_buffer;
extern short g_43b640;
extern short g_43b642;
extern unsigned short g_weather_erase;
extern unsigned short g_window_mode;
extern HPALETTE g_hpal;
extern short g_43be90;
extern unsigned short g_pal_steps;
extern unsigned int g_43c62c;
extern char g_43c64c;
extern char g_43c64d;
extern char g_43c64e;
extern struct_g_43c650 g_pal_disp;
extern unsigned short g_weather_draw_only;
extern unsigned int g_4403f0;
extern unsigned int g_440488;

void trans_in_30(void)
{
    unsigned int v15;  // ebx
    int v16;  // edi
    unsigned int v25;  // eax
    unsigned int v26;  // ecx
    unsigned int v17;  // esi
    int v18;  // esi
    int v19;  // edi
    int j;  // ecx
    int index;  // ecx
    int iter;  // eax
    char v23;  // 4113
    char v24;  // 4119
    unsigned int v0;  // [bp-0x54]
    int v1;  // [bp-0x50]
    unsigned int v2;  // [bp-0x4c]
    unsigned int v3;  // [bp-0x48]
    int v4;  // [bp-0x44]
    int v5;  // [bp-0x40]
    int v6;  // [bp-0x3c]
    int v7;  // [bp-0x38]
    unsigned int v8;  // [bp-0x28]
    HDC v9;  // [bp-0x14]
    int v10;  // [bp-0x10]
    unsigned int i;  // [bp-0xc]
    unsigned int count;  // [bp-0x8]
    unsigned int v13;  // [bp-0x4]

    pal_set_black();
    buf_copy(g_front_buffer, g_back_buffer);
    g_in_transition = 1;
    v15 = g_weather;
    if (v15)
    {
        g_weather_erase = 1;
        weather_redraw();
    }
    v8 = g_hwnd;
    v9 = (g_window_mode == 40000 ? g_440488 : g_4403f0)();
    SelectPalette(v9, g_hpal, 0);
    RealizePalette(v9);
    g_43c62c = mem_lock(g_front_buffer);
    i = 1;
    g_front_pixels = g_43c62c + 1064;
    count = GetTickCount();
    do
    {
        v16 = GetTickCount() - count;
        v13 = tick();
        if (v16 > 1200)
        {
            i = 0;
            v16 = 1200;
        }
        v17 = 1200 - v16;
        v10 = v17 * 320 / 1200;
        v18 = v17 * 240 / 1200;
        v19 = g_pal_steps * v16 / 1200;
        if (g_bpp <= 8)
        {
            pal_scale_all(v19, 0);
        }
        else
        {
            j = 0;
            do
            {
                index = j + 4;
                (&g_43c64c)[index] = (int)(v19 * (&g_pal_cur)[j]) / g_pal_steps;
                (&g_43c64d)[index] = (int)(v19 * (&g_43488d)[index]) / g_pal_steps;
                (&g_43c64e)[index] = (int)(v19 * (&g_43488e)[index]) / g_pal_steps;
                j = index;
            } while (j < 912);
            iter = 912;
            do
            {
                v23 = (&g_434891)[iter];
                (&g_pal_disp.peRed)[iter] = (&g_pal_cur)[iter];
                iter += 4;
                v24 = (&g_43488e)[iter];
                (&g_43c64d)[iter] = v23;
                (&g_43c64e)[iter] = v24;
            } while (iter < 944);
            AnimatePalette(g_hpal, 0, 236, &g_pal_disp.peRed);
            SetPaletteEntries(g_hpal, 0, 236, &g_pal_disp.peRed);
        }
        v25 = g_43c62c;
        v26 = g_front_pixels;
        if (v15)
        {
            g_weather_draw_only = 1;
            g_weather = v15;
            weather_redraw();
            v25 = g_43c62c;
            v26 = g_front_pixels;
        }
        if (g_window_mode == 40000)
        {
            v7 = g_fb_height - v18 * 2;
            v6 = g_fb_width - v10 * 2;
            v5 = v18;
            v4 = v10;
            v3 = g_client_h;
            v2 = g_client_w;
            v1 = g_43b640 + g_43be90;
            v0 = g_43b642;
        }
        else
        {
            v7 = g_fb_height - v18 * 2;
            v6 = g_fb_width - v10 * 2;
            v5 = v18;
            v4 = v10;
            v3 = g_client_h;
            v2 = g_client_w;
            v1 = 0;
            v0 = 0;
        }
        StretchDIBits(v9, v0, v1, v2, v3, v4, v5, v6, v7, v26, v25, DIB_PAL_COLORS, SRCCOPY);
        wait_since(v13, 2);
        if (v15)
        {
            g_weather_erase = 1;
            g_weather = v15;
            weather_redraw();
        }
    } while (i);
    mem_unlock(g_front_buffer);
    ReleaseDC(g_hwnd, v9);
    DrawMenuBar(g_hwnd);
    if (v15)
    {
        g_weather_draw_only = 1;
        g_weather = v15;
        weather_redraw();
    }
    g_in_transition = 0;
    pal_restore();
    return;
}
