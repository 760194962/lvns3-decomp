/* blit_back_to_front @ 0x404190 -- output the whole back buffer */
typedef struct RECT {
    int left;
    int top;
    int right;
    int bottom;
} RECT;

typedef struct st_404190_0 {
    int field_0;
    unsigned int field_4;
    int field_8;
    unsigned int field_c;
} st_404190_0;

extern HWND g_hwnd;
extern unsigned short g_fb_width;
extern unsigned short g_fb_height;
extern struct_g_432510 g_432510;
extern unsigned int g_432514;
extern unsigned int g_432518;
extern unsigned int g_43251c;
extern short g_menu_height;
extern unsigned short g_client_w;
extern unsigned short g_client_h;
extern unsigned short g_window_mode;

void blit_back_to_front(st_404190_0 *a0)
{
    unsigned int v0;  // 4168
    unsigned int v1;  // eax

    if (!a0)
    {
        InvalidateRect(g_hwnd, NULL, 0);
    }
    else if (a0->field_8 < a0->field_0)
    {
        return;
    }
    else if ((int)a0->field_4 <= (int)a0->field_c)
    {
        g_432510.left = (int)(a0->field_0 * g_client_w) / g_fb_width;
        v0 = g_window_mode;
        g_432518 = (int)(a0->field_8 * g_client_w) / g_fb_width + 1;
        if ((unsigned short)v0 == 40000)
        {
            g_432514 = (int)(g_client_h * (a0->field_4 - g_menu_height)) / g_fb_height;
            v1 = (int)(g_client_h * (a0->field_c - g_menu_height)) / g_fb_height;
        }
        else
        {
            g_432514 = (int)(a0->field_4 * g_client_h) / g_fb_height;
            v1 = (int)(a0->field_c * g_client_h) / g_fb_height;
        }
        g_43251c = v1 + 1;
        InvalidateRect(g_hwnd, &g_432510.left, 0);
        a0->field_4 = 480;
        a0->field_8 = 0;
        a0->field_c = 0;
        a0->field_0 = 640;
    }
    else
    {
        return;
    }
    UpdateWindow(g_hwnd);
    return;
}
