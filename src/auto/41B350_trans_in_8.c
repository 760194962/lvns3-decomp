/* trans_in_8 @ 0x41B350 -- in 8: wipe from the left */
typedef struct ustruct_3 {
    int field_0;
    unsigned int field_4;
    int field_8;
    unsigned int field_c;
} ustruct_3;

extern unsigned short g_dither4x4[];
extern int g_front_buffer;
extern char g_weather;
extern unsigned short g_in_transition;
extern int g_back_buffer;
extern unsigned short g_weather_erase;
extern unsigned short g_weather_draw_only;
extern unsigned int g_dirty_rect;

void trans_in_8(void)
{
    unsigned int v22;  // d
    unsigned int v29;  // 4149
    unsigned int v30;  // id
    unsigned int v31;  // ac
    char *v32;  // edi
    char *v33;  // esi
    unsigned int j;  // ecx
    unsigned int v35;  // ecx
    char *v36;  // edi
    char *v37;  // esi
    char *v38;  // edi
    unsigned int v23;  // ebx
    char *v39;  // esi
    char *v40;  // edi
    char *v41;  // esi
    unsigned int v24;  // esi
    unsigned int v25;  // edi
    unsigned int v26;  // eax
    unsigned int v27;  // edx
    unsigned int v28;  // ecx
    unsigned int v0;  // [bp-0x5c]
    unsigned int v1;  // [bp-0x58]
    char *v2;  // [bp-0x54]
    char *v3;  // [bp-0x50]
    unsigned int v4;  // [bp-0x4c]
    unsigned int v5;  // [bp-0x48]
    unsigned int v6;  // [bp-0x44]
    unsigned int v7;  // [bp-0x40]
    unsigned int v8;  // [bp-0x3c]
    unsigned int v9;  // [bp-0x2c]
    unsigned int v10;  // [bp-0x28]
    unsigned short v11;  // [bp-0x24]
    unsigned short v12;  // [bp-0x24]
    unsigned int v13;  // [bp-0x20]
    unsigned int v14;  // [bp-0x1c]
    unsigned int v15;  // [bp-0x18]
    short v16;  // [bp-0x14]
    short v17;  // [bp-0x10]
    unsigned int v18;  // [bp-0xc]
    short i;  // [bp-0x6]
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
    v16 = 0;
    v11 = 56;
    v10 = mem_lock(g_back_buffer) + 1064;
    do
    {
        v12 = v11;
        v14 = tick();
        rect_set(&g_dirty_rect, 640, 480, 0, 0);
        i = 0;
        v17 = v16;
        do
        {
            if (v17 >= 0 && v17 < 640)
            {
                v26 = v17;
                v15 = v26;
                v27 = i;
                v28 = g_dither4x4[v27];
                v13 = v28 + v26;
                v29 = _ccall(3, v28, v26, 0);
                v8 = v29 | 0x202 | v22 & 0x400 | v30 * 0x200000 & 0x200000 | v31 * 0x40000 & 0x40000;
                v7 = v26;
                v6 = v13;
                v5 = v27;
                v4 = v23;
                v3 = &v8;
                v2 = &v20;
                v1 = v24;
                v0 = v25;
                v32 = v9 + v13;
                v33 = v10 + v13;
                j = 120;
                do
                {
                    v35 = j;
                    *v32 = *v33;
                    v36 = v32 + 4;
                    v37 = v33 + 4;
                    *v36 = *v37;
                    v38 = v36 + 4;
                    v39 = v37 + 4;
                    *v38 = *v39;
                    v40 = v38 + 4;
                    v41 = v39 + 4;
                    *v40 = *v41;
                    v32 = v40 + 2548;
                    v33 = v41 + 2548;
                    j = v35 - 1;
                } while (j);
                v24 = v1;
                v25 = v0;
                v22 = (v8 >> 10 & 1 ? 0xffffffff : 1);
                rect_expand(&g_dirty_rect, v15, 0, v15 + 16, 480);
            }
            v17 -= 16;
            i += 1;
        } while (i < 16);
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
        wait_since(v14, 2);
        v16 += 16;
        v11 = v12 - 1;
    } while ((v12 - 1) * 0x10000);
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
