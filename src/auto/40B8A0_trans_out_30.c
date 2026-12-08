/* trans_out_30 @ 0x40B8A0 -- out 30: zoom in while fading to black, 1200 ms */
typedef struct st_40b8a0_0 {
    unsigned short field_0;
    char field_2;
    char padding_3[23];
    unsigned short field_1a;
} st_40b8a0_0;

typedef struct ustruct_5 {
    unsigned short field_0;
    char field_2;
    char padding_3[3];
    char field_6;
    char padding_7[15];
    unsigned short field_16;
    char padding_18[2];
    unsigned short field_1a;
} ustruct_5;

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
extern unsigned int g_front_buffer;
extern char g_43488d;
extern char g_43488e;
extern char g_pal_cur;
extern char g_434891;
extern char g_weather;
extern ustruct_5 g_chr_order;
extern ustruct_5 g_script_pos;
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
extern unsigned int g_chr_pal_slot;
extern unsigned int g_43be2c;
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

void trans_out_30(void)
{
    unsigned int v19;  // ebx
    int v20;  // edi
    unsigned int v29;  // ecx
    st_40b8a0_0 *node;  // eax
    int v21;  // esi
    int v22;  // edi
    int k;  // ecx
    int index;  // ecx
    int iter;  // eax
    char v26;  // 4113
    char v27;  // 4119
    unsigned int v28;  // eax
    unsigned int v0;  // [bp-0x54]
    int v1;  // [bp-0x50]
    unsigned int v2;  // [bp-0x4c]
    unsigned int v3;  // [bp-0x48]
    int v4;  // [bp-0x44]
    int v5;  // [bp-0x40]
    int v6;  // [bp-0x3c]
    int v7;  // [bp-0x38]
    unsigned int v8;  // [bp-0x28]
    int v9;  // [bp-0x24]
    int v10;  // [bp-0x20]
    int v11;  // [bp-0x1c]
    int v12;  // [bp-0x18]
    HDC v13;  // [bp-0x14]
    int v14;  // [bp-0x10]
    unsigned int i;  // [bp-0xc]
    unsigned int count;  // [bp-0x8]
    unsigned int v17;  // [bp-0x4]

    g_in_transition = 1;
    v19 = g_weather;
    if (v19)
    {
        g_weather_erase = 1;
        weather_redraw(v9, v10, v11, v12);
    }
    v8 = g_hwnd;
    v13 = (g_window_mode == 40000 ? g_440488 : g_4403f0)();
    SelectPalette(v13, g_hpal, 0);
    RealizePalette(v13);
    g_43c62c = mem_lock(g_front_buffer);
    i = 1;
    g_front_pixels = g_43c62c + 1064;
    count = GetTickCount();
    do
    {
        v20 = GetTickCount() - count;
        v17 = tick();
        if (v20 > 1200)
        {
            i = 0;
            v20 = 1200;
        }
        v21 = v20 * 320 / 1200;
        v14 = v20 * 240 / 1200;
        v22 = g_pal_steps * (1200 - v20) / 1200;
        if (g_bpp <= 8)
        {
            pal_scale_all(v22, 0);
        }
        else
        {
            k = 0;
            do
            {
                index = k + 4;
                (&g_43c64c)[index] = (int)(v22 * (&g_pal_cur)[k]) / g_pal_steps;
                (&g_43c64d)[index] = (int)(v22 * (&g_43488d)[index]) / g_pal_steps;
                (&g_43c64e)[index] = (int)(v22 * (&g_43488e)[index]) / g_pal_steps;
                k = index;
            } while (k < 912);
            iter = 912;
            do
            {
                v26 = (&g_434891)[iter];
                (&g_pal_disp.peRed)[iter] = (&g_pal_cur)[iter];
                iter += 4;
                v27 = (&g_43488e)[iter];
                (&g_43c64d)[iter] = v26;
                (&g_43c64e)[iter] = v27;
            } while (iter < 944);
            AnimatePalette(g_hpal, 0, 236, &g_pal_disp.peRed);
            SetPaletteEntries(g_hpal, 0, 236, &g_pal_disp.peRed);
        }
        v28 = g_43c62c;
        v29 = g_front_pixels;
        if (v19)
        {
            g_weather_draw_only = 1;
            g_weather = v19;
            weather_redraw();
            v28 = g_43c62c;
            v29 = g_front_pixels;
        }
        if (g_window_mode == 40000)
        {
            v7 = g_fb_height - v14 * 2;
            v6 = g_fb_width - v21 * 2;
            v5 = v14;
            v4 = v21;
            v3 = g_client_h;
            v2 = g_client_w;
            v1 = g_43b640 + g_43be90;
            v0 = g_43b642;
        }
        else
        {
            v7 = g_fb_height - v14 * 2;
            v6 = g_fb_width - v21 * 2;
            v5 = v14;
            v4 = v21;
            v3 = g_client_h;
            v2 = g_client_w;
            v1 = 0;
            v0 = 0;
        }
        StretchDIBits(v13, v0, v1, v2, v3, v4, v5, v6, v7, v29, v28, DIB_PAL_COLORS, SRCCOPY);
        wait_since(v17, 2);
        if (v19)
        {
            g_weather_erase = 1;
            g_weather = v19;
            weather_redraw();
        }
    } while (i);
    mem_unlock(g_front_buffer);
    ReleaseDC(g_hwnd, v13);
    buf_clear_show(g_front_buffer);
    fill_buffer(g_back_buffer);
    DrawMenuBar(g_hwnd);
    if (v19)
    {
        g_weather_draw_only = 1;
        g_weather = v19;
        weather_redraw();
    }
    node = &g_chr_order.field_0;
    g_in_transition = 0;
    do
    {
        node->field_0 = 0xffff;
        node = &node->field_2;
        node->field_1a = 0xffff;
    } while (node < &g_script_pos.field_0);
    g_43be2c = 0xffffffff;
    g_chr_pal_slot = 0xffffffff;
    return;
}
