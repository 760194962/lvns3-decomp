/* chr_blinds_col @ 0x419F30 -- bytecode 44 03 n: 320x480 character column 16-band horizontal blinds wipe (x from g_col_x_blinds) */
typedef struct ustruct_3 {
    int field_0;
    unsigned int field_4;
    int field_8;
    unsigned int field_c;
} ustruct_3;

extern unsigned short g_col_x_blinds[];
extern int g_front_buffer;
extern char g_weather;
extern unsigned short g_force_fade;
extern unsigned short g_in_transition;
extern int g_back_buffer;
extern unsigned short g_weather_erase;
extern unsigned short g_can_skip;
extern unsigned short g_skip;
extern unsigned short g_auto_skip;
extern unsigned short g_weather_draw_only;
extern unsigned int g_dirty_rect;

void chr_blinds_col(char a0)
{
    unsigned int v21;  // d
    unsigned int v28;  // edx
    unsigned int v29;  // 4112
    unsigned int v30;  // id
    unsigned int v31;  // ac
    unsigned int v32;  // ecx
    unsigned int *iter;  // esi
    unsigned int *iter1;  // edi
    unsigned int k;  // ecx
    unsigned int v36;  // ecx
    unsigned int v22;  // esi
    unsigned int v37;  // edx
    unsigned int v23;  // edi
    unsigned int v24;  // ebx
    unsigned int v25;  // ecx
    unsigned int v26;  // eax
    unsigned int v27;  // ecx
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
    unsigned int j;  // [bp-0x24]
    unsigned int v12;  // [bp-0x24]
    unsigned int v13;  // [bp-0x20]
    unsigned int v14;  // [bp-0x1c]
    unsigned int *node;  // [bp-0x18]
    unsigned int *v16;  // [bp-0x14]
    int i;  // [bp-0x10]
    int iter2;  // [bp-0xc]
    unsigned int v19;  // [bp-0x8]
    char v20;  // [bp-0x4]

    v21 = 1;
    if (g_skip != 1 && g_force_fade != 1 && (g_auto_skip != 1 || g_can_skip != 1))
    {
        g_in_transition = 1;
        v19 = g_weather;
        if (g_weather)
        {
            g_weather_erase = 1;
            weather_redraw();
        }
        v9 = mem_lock(g_front_buffer) + 1064;
        v10 = mem_lock(g_back_buffer) + 1064;
        i = 0;
        v13 = &g_col_x_blinds[(char)(a0 % 3)];
        do
        {
            v14 = tick();
            iter2 = i;
            v24 = v10;
            v25 = ((unsigned short)(*(short *)v13) >> 2) + ((int)((479 - i) * 640 + ((int)((479 - i) * 640) >> 31 & 3)) >> 2);
            node = v9 + v25 * 4;
            v16 = v24 + v25 * 4;
            v26 = (unsigned int)rect_set(&g_dirty_rect, 640, 480, 0, 0);
            j = 16;
            do
            {
                v12 = j;
                if (iter2 >= 0 && iter2 < 480)
                {
                    v29 = _ccall(6, iter2, 480, 0);
                    v8 = v29 | 0x202 | v21 & 0x400 | v30 * 0x200000 & 0x200000 | v31 * 0x40000 & 0x40000;
                    v7 = v26;
                    v6 = v27;
                    v5 = v28;
                    v4 = v24;
                    v3 = &v8;
                    v2 = &v20;
                    v1 = v22;
                    v0 = v23;
                    v32 = 80;
                    iter = v16;
                    iter1 = node;
                    while (k)
                    {
                        k = v32;
                        if (!k)
                            break;
                        v36 = k - 1;
                        *iter1 = *iter;
                        iter1 += 1;
                        iter += 1;
                        v32 = v36;
                        break;
                    }
                    v22 = v1;
                    v23 = v0;
                    v21 = (v8 >> 10 & 1 ? 0xffffffff : 1);
                    node += 2720;
                    v37 = *(short *)v13;
                    v16 += 2720;
                    v26 = (unsigned int)rect_expand(&g_dirty_rect, v37, iter2, v37 + 320, iter2 + 1);
                    v27 = v36;
                }
                else
                {
                    v26 = 10880;
                    node += 2720;
                    v16 += 2720;
                }
                iter2 -= 0x11;
                j = v12 - 1;
            } while (j);
            if (v19)
            {
                v22 = 1;
                g_weather_draw_only = 1;
                g_weather = v19;
                weather_redraw();
                blit_back_to_front(NULL);
                wait_since(v14, 2);
                g_weather_erase = 1;
                g_weather = v19;
                weather_redraw();
            }
            else
            {
                blit_back_to_front(&g_dirty_rect);
                wait_since(v14, 2);
            }
            i += 16;
        } while (i < 736);
        mem_unlock(g_front_buffer);
        mem_unlock(g_back_buffer);
        if (v19)
        {
            g_weather_draw_only = 1;
            g_weather = v19;
            weather_redraw();
        }
        g_in_transition = 0;
        return;
    }
    show_back_col(a0);
    return;
}
