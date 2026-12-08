/* chr_wipe_col @ 0x418F50 -- bytecode 44 01 n: 320x480 character column interlaced scanline wipe from top and bottom (x from g_col_x_wipe) */
typedef struct ustruct_3 {
    int field_0;
    unsigned int field_4;
    int field_8;
    unsigned int field_c;
} ustruct_3;

extern unsigned short g_col_x_wipe[];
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
extern char g_dirty_rect;

void chr_wipe_col(char a0)
{
    unsigned int v19;  // d
    unsigned int v20;  // eax
    unsigned int v25;  // id
    unsigned int v26;  // ac
    unsigned int v28;  // cc_op
    unsigned int v29;  // cc_dep1
    unsigned int v30;  // cc_dep2
    unsigned int v31;  // cc_ndep
    unsigned int v32;  // 4116
    unsigned int v33;  // ecx
    unsigned int v21;  // eax
    unsigned int v34;  // edx
    unsigned int v35;  // ecx
    unsigned int *iter;  // esi
    unsigned int *iter1;  // edi
    unsigned int v38;  // ecx
    unsigned int *iter2;  // esi
    unsigned int *node;  // edi
    unsigned int v41;  // 4097
    unsigned int v42;  // ecx
    unsigned int v43;  // ecx
    unsigned int v22;  // ebx
    unsigned int v23;  // esi
    unsigned int v24;  // edi
    unsigned int v0;  // [bp-0x58]
    unsigned int v1;  // [bp-0x54]
    char *v2;  // [bp-0x50]
    char *v3;  // [bp-0x4c]
    unsigned int v4;  // [bp-0x48]
    unsigned int v5;  // [bp-0x44]
    unsigned int v6;  // [bp-0x40]
    unsigned int v7;  // [bp-0x3c]
    unsigned int v8;  // [bp-0x38]
    unsigned int *v9;  // [bp-0x28]
    unsigned int *v10;  // [bp-0x24]
    unsigned int v11;  // [bp-0x20]
    unsigned int *v12;  // [bp-0x1c]
    unsigned int *v13;  // [bp-0x18]
    unsigned int v14;  // [bp-0x14]
    unsigned int v15;  // [bp-0x10]
    unsigned int i;  // [bp-0xc]
    unsigned int v17;  // [bp-0x8]
    char v18;  // [bp-0x4]

    v19 = 1;
    if (g_skip != 1 && g_force_fade != 1 && (g_auto_skip != 1 || g_can_skip != 1))
    {
        g_in_transition = 1;
        v17 = g_weather;
        if (g_weather)
        {
            g_weather_erase = 1;
            weather_redraw();
        }
        v15 = &g_col_x_wipe[(char)(a0 % 3)];
        v20 = mem_lock(g_front_buffer);
        v12 = v20 + *(short *)v15 + 1064;
        v21 = mem_lock(g_back_buffer);
        v13 = v21 + *(short *)v15 + 1064;
        v14 = 480;
        i = 1;
        v9 = v12 + 76640;
        v10 = v13 + 76640;
        do
        {
            v11 = tick();
            v32 = _ccall(v28, v29, v30, v31);
            v8 = v32 | 0x202 | v19 & 0x400 | v25 * 0x200000 & 0x200000 | v26 * 0x40000 & 0x40000;
            v7 = v11;
            v6 = v33;
            v5 = v34;
            v4 = v22;
            v3 = &v8;
            v2 = &v18;
            v1 = v23;
            v0 = v24;
            v35 = 80;
            iter = v13;
            for (iter1 = v12; v35; iter += 1)
            {
                v35 -= 1;
                *iter1 = *iter;
                iter1 += 1;
            }
            v38 = 80;
            iter2 = v10;
            for (node = v9; v38; iter2 += 1)
            {
                v38 -= 1;
                *node = *iter2;
                node += 1;
            }
            v23 = v1;
            v24 = v0;
            v41 = v8;
            v19 = (v41 >> 10 & 1 ? 0xffffffff : 1);
            v25 = v41 >> 21 & 1;
            v26 = v41 >> 18 & 1;
            v12 += 320;
            v13 += 320;
            v9 += 0x3ffffec0;
            v10 += 0x3ffffec0;
            if (v17)
            {
                *(char *)&v22 = v17;
                v23 = 1;
                g_weather_draw_only = 1;
                g_weather = v17;
                weather_redraw();
                blit_back_to_front(NULL);
                wait_since(v11, 1);
                g_weather_erase = 1;
                g_weather = v22;
                weather_redraw();
            }
            else
            {
                v42 = *(short *)v15;
                rect_set(&g_dirty_rect, v42, i - 1, v42 + 320, i);
                blit_back_to_front(&g_dirty_rect);
                v43 = *(short *)v15;
                rect_set(&g_dirty_rect, v43, v14 - 1, v43 + 320, v14);
                blit_back_to_front(&g_dirty_rect);
                wait_since(v11, 1);
            }
            v14 -= 2;
            i += 2;
        } while ((int)i < 481);
        mem_unlock(g_front_buffer);
        mem_unlock(g_back_buffer);
        if (v17)
        {
            g_weather_draw_only = 1;
            g_weather = v17;
            weather_redraw();
        }
        g_in_transition = 0;
        return;
    }
    show_back_col(a0);
    return;
}
