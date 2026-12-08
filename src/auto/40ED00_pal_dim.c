/* pal_dim @ 0x40ED00 -- bytecode 7A: dim to 2/3 over 300 ms */
typedef struct ustruct_3 {
    int field_0;
    unsigned int field_4;
    int field_8;
    unsigned int field_c;
} ustruct_3;

typedef struct PALETTEENTRY {
    Byte peRed;
    Byte peGreen;
    Byte peBlue;
    Byte peFlags;
} PALETTEENTRY;

extern char g_43488d;
extern char g_43488e;
extern char g_pal_cur;
extern char g_434891;
extern char g_434892;
extern char g_weather;
extern char g_disp_state;
extern unsigned short g_bpp;
extern unsigned short g_in_transition;
extern unsigned short g_weather_erase;
extern HPALETTE g_hpal;
extern unsigned short g_can_skip;
extern unsigned short g_skip;
extern unsigned short g_auto_skip;
extern unsigned short g_pal_steps;
extern char g_43c64c;
extern char g_43c64d;
extern char g_43c64e;
extern struct_g_43c650 g_pal_disp;
extern char g_43c651;
extern unsigned short g_weather_draw_only;

void pal_dim(void)
{
    int iter;  // eax
    char v3;  // 4113
    int l;  // ebp
    int index;  // ebp
    char v4;  // 4116
    unsigned int v5;  // ebx
    unsigned int j;  // edi
    unsigned int v7;  // ebp
    int v8;  // eax
    unsigned int v9;  // esi
    int k;  // ebp
    int idx;  // ebp
    unsigned int count;  // [bp-0x4]

    if (g_disp_state != 1 && g_disp_state != 2)
        return;
    iter = 912;
    do
    {
        v3 = (&g_434891)[iter];
        v4 = (&g_434892)[iter];
        (&g_pal_disp.peRed)[iter] = (&g_pal_cur)[iter];
        (&g_43c651)[iter] = v3;
        iter += 4;
        (&g_43c64e)[iter] = v4;
    } while (iter < 944);
    if (g_skip != 1 && (g_auto_skip != 1 || g_can_skip != 1))
    {
        if (g_bpp > 8)
        {
            g_in_transition = 1;
            v5 = g_weather;
            if (g_weather)
            {
                g_weather_erase = 1;
                weather_redraw();
            }
        }
        else
        {
            v5 = 0;
        }
        j = 1;
        v7 = g_pal_steps;
        count = GetTickCount();
        do
        {
            v8 = GetTickCount() - count;
            if (g_skip)
                v8 = 300;
            if (v8 >= 300)
            {
                v8 = 300;
                j = 0;
            }
            v9 = (int)(g_pal_steps * (900 - v8) / 300) / 3;
            if (v7 != v9 || !j)
            {
                if (v5)
                {
                    k = 0;
                    g_weather = v5;
                    g_weather_draw_only = 1;
                    weather_redraw();
                    do
                    {
                        idx = k + 4;
                        (&g_43c64c)[idx] = (int)(v9 * (&g_pal_cur)[k]) / g_pal_steps;
                        (&g_43c64d)[idx] = (int)(v9 * (&g_43488d)[idx]) / g_pal_steps;
                        (&g_43c64e)[idx] = (int)(v9 * (&g_43488e)[idx]) / g_pal_steps;
                        k = idx;
                    } while (k < 912);
                    AnimatePalette(g_hpal, 0, 236, &g_pal_disp.peRed);
                    if (g_bpp > 8)
                        blit_back_to_front(NULL);
                    g_weather_erase = 1;
                    g_weather = v5;
                    weather_redraw();
                }
                else
                {
                    l = 0;
                    do
                    {
                        index = l + 4;
                        (&g_43c64c)[index] = (int)(v9 * (&g_pal_cur)[l]) / g_pal_steps;
                        (&g_43c64d)[index] = (int)(v9 * (&g_43488d)[index]) / g_pal_steps;
                        (&g_43c64e)[index] = (int)(v9 * (&g_43488e)[index]) / g_pal_steps;
                        l = index;
                    } while (l < 912);
                    AnimatePalette(g_hpal, 0, 236, &g_pal_disp.peRed);
                    if (g_bpp > 8)
                        blit_back_to_front(NULL);
                }
            }
            v7 = v9;
            pump_messages();
        } while (j);
        if (v5)
        {
            g_weather_draw_only = 1;
            g_weather = v5;
            weather_redraw();
        }
        g_in_transition = 0;
    }
    else
    {
        pal_scale(g_pal_steps * 10 / 15, 0);
    }
    g_disp_state = 3;
    return;
}
