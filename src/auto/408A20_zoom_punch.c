/* zoom_punch @ 0x408A20 -- bytecode 9A / msg F8: sine-eased StretchDIBits zoom punch (modes 0-5, SE 24/40) */
typedef struct RGBQUAD {
    Byte rgbBlue;
    Byte rgbGreen;
    Byte rgbRed;
    Byte rgbReserved;
} RGBQUAD;

typedef struct BITMAPINFOHEADER {
    unsigned int biSize;
    int biWidth;
    int biHeight;
    unsigned short biPlanes;
    unsigned short biBitCount;
    unsigned int biCompression;
    unsigned int biSizeImage;
    int biXPelsPerMeter;
    int biYPelsPerMeter;
    unsigned int biClrUsed;
    unsigned int biClrImportant;
} BITMAPINFOHEADER;

typedef struct BITMAPINFO {
    BITMAPINFOHEADER bmiHeader;
    struct RGBQUAD *bmiColors;
} BITMAPINFO;

extern HWND g_hwnd;
extern unsigned short g_fb_width;
extern unsigned short g_fb_height;
extern void* g_front_pixels;
extern int g_front_buffer;
extern char g_weather;
extern char g_se_current;
extern char g_se_state;
extern unsigned short g_client_w;
extern unsigned short g_client_h;
extern unsigned short g_in_transition;
extern short g_43b640;
extern short g_43b642;
extern unsigned short g_weather_erase;
extern unsigned short g_window_mode;
extern HPALETTE g_hpal;
extern unsigned short g_skip;
extern short g_43be90;
extern BITMAPINFO *g_43c62c;
extern unsigned short g_weather_draw_only;

void zoom_punch(unsigned int a0)
{
    unsigned int v12;  // 4126
    int v13;  // eax
    int v22;  // eax
    int v23;  // eax
    int v24;  // eax
    int v25;  // eax
    int v26;  // eax
    int v27;  // eax
    int v28;  // eax
    unsigned int v29;  // 4109
    unsigned int v14;  // 4126
    unsigned int v16;  // 4121
    int v17;  // edi
    unsigned int v18;  // esi
    unsigned int v19;  // ebx
    int v20;  // ebp
    unsigned int v21;  // ecx
    unsigned int v0;  // [bp-0x60]
    int v1;  // [bp-0x5c]
    unsigned int v2;  // [bp-0x58]
    unsigned int v3;  // [bp-0x54]
    unsigned int v4;  // [bp-0x34]
    uint40_t v5;  // [bp-0x1d]
    unsigned int v6;  // [bp-0x18]
    HDC v7;  // [bp-0x14]
    unsigned int count;  // [bp-0x10]
    int v9;  // [bp-0xc]
    unsigned int i;  // [bp-0x8]
    unsigned int v11;  // [bp-0x4]

    if (!a0)
    {
        v12 = _ccall(5, g_skip - 1, 1, 0);
        v13 = (-(v12 & 1) & 0xfffffbc8) + 1200;
    }
    else
    {
        v14 = _ccall(5, g_skip - 1, 1, 0);
        v13 = (-(v14 & 1) & 0xfffff8f8) + 2000;
    }
    v9 = v13;
    g_in_transition = 1;
    v6 = g_weather;
    if (g_weather)
    {
        g_weather_erase = 1;
        weather_redraw();
    }
    v7 = (g_window_mode == 40000 ? GetWindowDC(g_hwnd) : GetDC(g_hwnd));
    SelectPalette(v7, g_hpal, 0);
    RealizePalette(v7);
    g_43c62c = mem_lock(g_front_buffer);
    *(char *)&v5 = 0xff;
    v16 = g_se_state;
    g_front_pixels = &g_43c62c[24].bmiHeader.biHeight;
    if (!(char)v16)
    {
        *(char *)&v5 = g_se_current;
        v4 = (!a0 ? 24 : 40);
        se_load((!a0 ? 24 : 40));
        se_play(1, 0);
    }
    i = 1;
    count = GetTickCount();
    v17 = count;
    v18 = count;
    v19 = count;
    do
    {
        v20 = GetTickCount() - count;
        v11 = tick();
        if (v9 < v20)
        {
            v21 = 0;
            i = 0;
        }
        else
        {
            v21 = (short)sin_deg(v20 * 180 / v9);
        }
        switch (a0)
        {
        case 0:
            *(unsigned int *)((char *)&v5 + 1) = (int)(v21 * 160 + ((int)(v21 * 160) >> 31 & 0x7fff)) >> 15;
            v17 = (int)(v21 * 120 + ((int)(v21 * 120) >> 31 & 0x7fff)) >> 15;
            v18 = g_fb_width - *(unsigned int *)((void*)&v5 + 1) * 2;
            v19 = g_fb_height - v17 * 2;
            break;
        case 1:
            *(unsigned int *)((char *)&v5 + 1) = 0;
            v22 = (int)(v21 * 240 + ((int)(v21 * 240) >> 31 & 0x7fff)) >> 15;
            v19 = g_fb_height - v22;
            v17 = v22;
            v18 = g_fb_width + ((int)(-(v21 * 320) + ((int)(-(v21 * 320)) >> 31 & 0x7fff)) >> 15);
            break;
        case 2:
            *(unsigned int *)((char *)&v5 + 1) = (int)(v21 * 320 + ((int)(v21 * 320) >> 31 & 0x7fff)) >> 15;
            v18 = g_fb_width - *(unsigned int *)((void*)&v5 + 1);
            v23 = (int)(v21 * 240 + ((int)(v21 * 240) >> 31 & 0x7fff)) >> 15;
            v19 = g_fb_height - v23;
            v17 = v23;
            break;
        case 3:
            v24 = (int)(v21 * 320 + ((int)(v21 * 320) >> 31 & 0x7fff)) >> 15;
            v18 = g_fb_width - v24;
            v25 = (int)(v21 * 240 + ((int)(v21 * 240) >> 31 & 0x7fff)) >> 15;
            v19 = g_fb_height - v25;
            v17 = v25;
            *(int *)((char *)&v5 + 1) = v24 / 2;
            break;
        case 4:
            v26 = (int)(v21 * 320 + ((int)(v21 * 320) >> 31 & 0x7fff)) >> 15;
            v18 = g_fb_width - v26;
            v19 = g_fb_height + ((int)(-(v21 * 240) + ((int)(-(v21 * 240)) >> 31 & 0x7fff)) >> 15);
            v17 = 0;
            *(int *)((char *)&v5 + 1) = v26 / 2;
            break;
        case 5:
            v27 = (int)(v21 * 320 + ((int)(v21 * 320) >> 31 & 0x7fff)) >> 15;
            v18 = g_fb_width - v27;
            v28 = (int)(v21 * 240 + ((int)(v21 * 240) >> 31 & 0x7fff)) >> 15;
            v19 = g_fb_height - v28;
            *(int *)((char *)&v5 + 1) = v27 / 2;
            v17 = v28 / 2;
            break;
        }
        if (v6)
        {
            g_weather_draw_only = 1;
            g_weather = v6;
            weather_redraw();
        }
        if (g_window_mode == 40000)
        {
            v3 = g_client_h;
            v2 = g_client_w;
            v1 = g_43b640 + g_43be90;
            v0 = g_43b642;
        }
        else
        {
            v3 = g_client_h;
            v2 = g_client_w;
            v1 = 0;
            v0 = 0;
        }
        StretchDIBits(v7, v0, v1, v2, v3, *(unsigned int *)((void*)&v5 + 1), v17, v18, v19, g_front_pixels, g_43c62c, DIB_PAL_COLORS, SRCCOPY);
        wait_since(v11, 2);
        if (v6)
        {
            g_weather_erase = 1;
            g_weather = v6;
            weather_redraw();
        }
    } while (i);
    mem_unlock(g_front_buffer);
    ReleaseDC(g_hwnd, v7);
    DrawMenuBar(g_hwnd);
    if (v6)
    {
        g_weather_draw_only = 1;
        g_weather = v6;
        weather_redraw();
    }
    v29 = g_se_current;
    g_in_transition = 0;
    if ((char)v29 != 0xff)
    {
        se_wait_end();
        se_unload();
    }
    if (*(char *)&v5 != 0xff)
        se_load(*(char *)&v5);
    return;
}
