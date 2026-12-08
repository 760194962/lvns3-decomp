/* trans_in_dither @ 0x4191A0 -- in 5/12: 4x4 dither */
typedef struct ustruct_3 {
    int field_0;
    unsigned int field_4;
    int field_8;
    unsigned int field_c;
} ustruct_3;

extern unsigned short g_dither4x4[];
extern int g_front_buffer;
extern char g_weather;
extern unsigned short g_force_fade;
extern unsigned short g_bpp;
extern unsigned short g_in_transition;
extern int g_back_buffer;
extern unsigned short g_weather_erase;
extern unsigned short g_can_skip;
extern unsigned short g_skip;
extern unsigned short g_auto_skip;
extern unsigned short g_weather_draw_only;

void trans_in_dither(void)
{
    unsigned int v19;  // d
    unsigned int v20;  // 4150
    unsigned int v25;  // ac
    unsigned int v27;  // ecx
    unsigned int v28;  // cc_op
    unsigned int v29;  // cc_dep1
    unsigned int v30;  // cc_dep2
    unsigned int v31;  // cc_ndep
    unsigned int v32;  // 4151
    unsigned int v33;  // edx
    char *iter;  // edi
    char *node;  // esi
    unsigned int i;  // ebx
    unsigned int v37;  // ebx
    unsigned int j;  // ecx
    unsigned int v39;  // ecx
    unsigned int v41;  // 4097
    unsigned int v21;  // ebx
    unsigned int v22;  // esi
    unsigned int v23;  // edi
    unsigned int v24;  // id
    unsigned int v0;  // [bp-0x54]
    unsigned int v1;  // [bp-0x50]
    unsigned int v2;  // [bp-0x4c]
    char *v3;  // [bp-0x48]
    unsigned int v4;  // [bp-0x44]
    unsigned int v5;  // [bp-0x40]
    unsigned int v6;  // [bp-0x3c]
    char *v7;  // [bp-0x38]
    unsigned int v8;  // [bp-0x34]
    unsigned int v9;  // [bp-0x24]
    unsigned int v10;  // [bp-0x20]
    char *v11;  // [bp-0x1c]
    char *v12;  // [bp-0x18]
    unsigned int v13;  // [bp-0x14]
    unsigned int v14;  // [bp-0x10]
    int v15;  // [bp-0xc]
    uint48_t v16;  // [bp-0x6]
    char v17;  // [bp+0x0]

    v19 = 1;
    *(char **)((char *)&v16 + 2) = &v17;
    if (g_skip != 1 && g_force_fade != 1 && (g_auto_skip != 1 || g_can_skip != 1))
    {
        v20 = _ccall(5, 8, g_bpp, 0);
        v14 = g_weather;
        *(unsigned short *)&v16 = (unsigned short)(-(v20 & 1) & 0xffff & 4) + 4;
        g_in_transition = 1;
        if (g_weather)
        {
            g_weather_erase = 1;
            weather_redraw();
        }
        v9 = mem_lock(g_front_buffer) + 1064;
        v10 = mem_lock(g_back_buffer) + 1064;
        GetTickCount();
        v15 = 0;
        do
        {
            v13 = tick();
            v27 = g_dither4x4[v15];
            v11 = v27 + v9;
            v12 = v27 + v10;
            v32 = _ccall(v28, v29, v30, v31);
            v8 = v32 | 0x202 | v19 & 0x400 | v24 * 0x200000 & 0x200000 | v25 * 0x40000 & 0x40000;
            v7 = v12;
            v6 = v27;
            v5 = v33;
            v4 = v21;
            v3 = &v8;
            v2 = (char *)&v16 + 2;
            v1 = v22;
            v0 = v23;
            iter = v11;
            node = v12;
            i = 120;
            do
            {
                v37 = i;
                j = 160;
                do
                {
                    v39 = j;
                    *iter = *node;
                    iter += 4;
                    node += 4;
                    j = v39 - 1;
                } while (j);
                iter += 1920;
                node += 1920;
                i = v37 - 1;
            } while (i);
            v21 = v4;
            v22 = v1;
            v23 = v0;
            v41 = v8;
            v19 = (v41 >> 10 & 1 ? 0xffffffff : 1);
            v24 = v41 >> 21 & 1;
            v25 = v41 >> 18 & 1;
            if (v14)
            {
                g_weather_draw_only = 1;
                *(char *)&v21 = v14;
                g_weather = v14;
                weather_redraw();
                if (g_bpp <= 8 || (char)v15 & 1)
                    blit_back_to_front(NULL);
                g_weather_erase = 1;
                g_weather = v21;
                weather_redraw();
                if (g_bpp > 8 && !((char)v15 & 1))
                    continue;
            }
            else
            {
                if (g_bpp > 8 && !((char)v15 & 1))
                    continue;
                blit_back_to_front(NULL);
            }
            wait_since(v13, *(unsigned short *)&v16);
        } while ((v15 += 1, v15 < 16));
        mem_unlock(g_front_buffer);
        mem_unlock(g_back_buffer);
        if (v14)
        {
            g_weather_draw_only = 1;
            g_weather = v14;
            weather_redraw();
        }
        g_in_transition = 0;
        return;
    }
    show_back();
    return;
}
