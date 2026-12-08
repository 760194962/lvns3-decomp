/* trans_in_7 @ 0x41B190 -- in 7 */
typedef struct ustruct_3 {
    int field_0;
    unsigned int field_4;
    int field_8;
    unsigned int field_c;
} ustruct_3;

extern int g_front_buffer;
extern char g_weather;
extern unsigned short g_in_transition;
extern int g_back_buffer;
extern unsigned short g_weather_erase;
extern unsigned short g_weather_draw_only;
extern unsigned int g_dirty_rect;

void trans_in_7(void)
{
    unsigned int v22;  // d
    unsigned int v28;  // edx
    int v29;  // eax
    unsigned int v30;  // 4120
    unsigned int v31;  // id
    unsigned int v32;  // ac
    char *iter;  // edi
    char *v34;  // esi
    unsigned int v35;  // ecx
    unsigned int i;  // ecx
    unsigned int v23;  // ebx
    unsigned int v24;  // esi
    unsigned int v25;  // edi
    short v26;  // ax
    unsigned int v27;  // ecx
    unsigned int v0;  // [bp-0x58]
    unsigned int v1;  // [bp-0x54]
    char *v2;  // [bp-0x50]
    char *v3;  // [bp-0x4c]
    unsigned int v4;  // [bp-0x48]
    unsigned int v5;  // [bp-0x44]
    unsigned int v6;  // [bp-0x40]
    int v7;  // [bp-0x3c]
    unsigned int v8;  // [bp-0x38]
    unsigned int v9;  // [bp-0x28]
    unsigned int v10;  // [bp-0x24]
    unsigned short v11;  // [bp-0x20]
    unsigned short v12;  // [bp-0x20]
    unsigned short v13;  // [bp-0x1c]
    unsigned short v14;  // [bp-0x1c]
    int v15;  // [bp-0x18]
    unsigned int v16;  // [bp-0x14]
    short v17;  // [bp-0x10]
    unsigned int v18;  // [bp-0xc]
    int v19;  // [bp-0x8]
    char v20;  // [bp-0x4]

    v22 = 1;
    g_in_transition = 1;
    v18 = g_weather;
    if (g_weather)
    {
        g_weather_erase = 1;
        weather_redraw();
    }
    pal_restore();
    v9 = mem_lock(g_front_buffer) + 1064;
    v17 = 0;
    v13 = 56;
    v10 = mem_lock(g_back_buffer) + 1064;
    do
    {
        v14 = v13;
        v16 = tick();
        rect_set(&g_dirty_rect, 640, 480, 0, 0);
        v26 = v17;
        v11 = 16;
        do
        {
            v12 = v11;
            v29 = v26;
            v19 = v29;
            v15 = v29;
            if (v29 >= 0 && v29 < 640)
            {
                v30 = _ccall(6, v29, 640, 0);
                v8 = v30 | 0x202 | v22 & 0x400 | v31 * 0x200000 & 0x200000 | v32 * 0x40000 & 0x40000;
                v7 = v29;
                v6 = v27;
                v5 = v28;
                v4 = v23;
                v3 = &v8;
                v2 = &v20;
                v1 = v24;
                v0 = v25;
                iter = v9 + v15;
                v34 = v10 + v15;
                v35 = 480;
                do
                {
                    i = v35;
                    *iter = *v34;
                    iter += 640;
                    v34 += 640;
                    v27 = i - 1;
                    v35 = v27;
                } while (i != 1);
                v24 = v1;
                v25 = v0;
                v22 = (v8 >> 10 & 1 ? 0xffffffff : 1);
                rect_expand(&g_dirty_rect, v19, 0, v19 + 1, 480);
            }
            v26 = (unsigned short)v19 - 15;
            v11 = v12 - 1;
        } while ((v12 - 1) * 0x10000);
        if (v18)
        {
            *(char *)&v23 = v18;
            v24 = 1;
            g_weather_draw_only = 1;
            g_weather = v18;
            weather_redraw();
            blit_back_to_front(NULL);
            g_weather_erase = 1;
            g_weather = v23;
            weather_redraw();
        }
        else
        {
            blit_back_to_front(&g_dirty_rect);
        }
        wait_since(v16, 2);
        v17 += 16;
        v13 = v14 - 1;
    } while ((v14 - 1) * 0x10000);
    mem_unlock(g_front_buffer);
    mem_unlock(g_back_buffer);
    if (v18)
    {
        g_weather_draw_only = 1;
        g_weather = v18;
        weather_redraw();
    }
    g_in_transition = 0;
    return;
}
