/* pal_crossfade @ 0x40E790 -- crossfade palette from a0 to a1 over a2 x 800 ms (trans_in 32 / colour filter) */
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

extern char g_pal_cur;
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
extern struct_g_43c650 g_pal_disp;
extern struct_g_43c9e0 g_43c9e0;
extern unsigned short g_weather_draw_only;

void pal_crossfade(char *a0, char *a1, unsigned int a2)
{
    unsigned int v6;  // esi
    unsigned int v7;  // eax
    char *v16;  // edi
    char *v17;  // ecx
    char v18;  // al
    char v19;  // al
    char v20;  // al
    unsigned int v8;  // ebp
    PALETTEENTRY *iter;  // esi
    char *v10;  // edi
    char *v11;  // ecx
    char v12;  // al
    char v13;  // al
    char v14;  // al
    PALETTEENTRY *node;  // esi
    int v0;  // [bp-0x18]
    unsigned int v1;  // [bp-0x14]
    unsigned int v2;  // [bp-0x10]
    unsigned int v3;  // [bp-0xc]
    unsigned int i;  // [bp-0x8]
    unsigned int count;  // [bp-0x4]

    if (g_skip != 1 && a2 && (g_auto_skip != 1 || g_can_skip != 1))
    {
        if (g_bpp > 8)
        {
            g_in_transition = 1;
            v2 = g_weather;
            if (g_weather)
            {
                g_weather_erase = 1;
                weather_redraw();
            }
        }
        else
        {
            v2 = 0;
        }
        v6 = 0;
        i = 1;
        v3 = a2 * 800;
        count = GetTickCount();
        do
        {
            v7 = GetTickCount() - count;
            if (g_skip)
                v7 = v3;
            if ((int)v3 <= (int)v7)
            {
                i = 0;
                v7 = v3;
            }
            v8 = (int)(g_pal_steps * v7) / (int)v3;
            if (v6 != v8 || !i)
            {
                if (v2)
                {
                    g_weather_draw_only = 1;
                    iter = &g_pal_disp.peRed;
                    g_weather = v2;
                    weather_redraw();
                    v10 = a0;
                    v11 = a1;
                    v1 = g_pal_steps - v8;
                    do
                    {
                        v12 = (int)(v1 * *v10 + v8 * *v11) / g_pal_steps;
                        if (g_disp_state == 3)
                        {
                            v0 = 15;
                            v12 = (int)(v12 * 10) / v0;
                        }
                        iter->peRed = v12;
                        v13 = (int)(v8 * v11[1] + v1 * v10[1]) / g_pal_steps;
                        if (g_disp_state == 3)
                        {
                            v0 = 15;
                            v13 = (int)(v13 * 10) / v0;
                        }
                        iter->peGreen = v13;
                        v14 = (int)(v8 * v11[2] + v1 * v10[2]) / g_pal_steps;
                        if (g_disp_state == 3)
                        {
                            v0 = 15;
                            v14 = (int)(v14 * 10) / v0;
                        }
                        iter->peBlue = v14;
                        iter += 1;
                        v10 += 4;
                        v11 += 4;
                    } while (iter < &g_43c9e0.peRed);
                    AnimatePalette(g_hpal, 0, 236, &g_pal_disp.peRed);
                    if (g_bpp > 8)
                        blit_back_to_front(NULL);
                    g_weather_erase = 1;
                    g_weather = v2;
                    weather_redraw();
                }
                else
                {
                    node = &g_pal_disp.peRed;
                    v16 = a0;
                    v17 = a1;
                    v1 = g_pal_steps - v8;
                    do
                    {
                        v18 = (int)(v1 * *v16 + v8 * *v17) / g_pal_steps;
                        if (g_disp_state == 3)
                        {
                            v0 = 15;
                            v18 = (int)(v18 * 10) / v0;
                        }
                        node->peRed = v18;
                        v19 = (int)(v8 * v17[1] + v1 * v16[1]) / g_pal_steps;
                        if (g_disp_state == 3)
                        {
                            v0 = 15;
                            v19 = (int)(v19 * 10) / v0;
                        }
                        node->peGreen = v19;
                        v20 = (int)(v8 * v17[2] + v1 * v16[2]) / g_pal_steps;
                        if (g_disp_state == 3)
                        {
                            v0 = 15;
                            v20 = (int)(v20 * 10) / v0;
                        }
                        node->peBlue = v20;
                        node += 1;
                        v16 += 4;
                        v17 += 4;
                    } while (node < &g_43c9e0.peRed);
                    AnimatePalette(g_hpal, 0, 236, &g_pal_disp.peRed);
                    if (g_bpp > 8)
                        blit_back_to_front(NULL);
                }
            }
            v6 = v8;
            pump_messages();
        } while (i);
        if (v2)
        {
            g_weather_draw_only = 1;
            g_weather = v2;
            weather_redraw();
        }
        g_in_transition = 0;
        return;
    }
    pal_copy_all(&g_pal_cur, a1);
    pal_restore();
    return;
}
