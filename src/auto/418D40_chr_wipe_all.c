/* chr_wipe_all @ 0x418D40 -- bytecode 44 01 00: full-screen interlaced scanline wipe from top and bottom (fallback: show_back) */
typedef struct ustruct_3 {
    int field_0;
    unsigned int field_4;
    int field_8;
    unsigned int field_c;
} ustruct_3;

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

void chr_wipe_all(void)
{
    unsigned int v19;  // d
    unsigned int v24;  // ac
    unsigned int v26;  // cc_op
    unsigned int v27;  // cc_dep1
    unsigned int v28;  // cc_dep2
    unsigned int v29;  // cc_ndep
    unsigned int v30;  // 4116
    unsigned int v31;  // ecx
    unsigned int v32;  // edx
    unsigned int v33;  // ecx
    unsigned int v20;  // ebx
    unsigned int *iter;  // esi
    unsigned int *iter1;  // edi
    unsigned int v36;  // ecx
    unsigned int *iter2;  // esi
    unsigned int *node;  // edi
    unsigned int v39;  // 4097
    unsigned int v21;  // esi
    unsigned int v22;  // edi
    unsigned int v23;  // id
    unsigned int v0;  // [bp-0x54]
    unsigned int v1;  // [bp-0x50]
    char *v2;  // [bp-0x4c]
    char *v3;  // [bp-0x48]
    unsigned int v4;  // [bp-0x44]
    unsigned int v5;  // [bp-0x40]
    unsigned int v6;  // [bp-0x3c]
    unsigned int v7;  // [bp-0x38]
    unsigned int v8;  // [bp-0x34]
    unsigned int *v9;  // [bp-0x24]
    unsigned int *v10;  // [bp-0x20]
    unsigned int v11;  // [bp-0x1c]
    unsigned int *v12;  // [bp-0x18]
    unsigned int *v13;  // [bp-0x14]
    unsigned int v14;  // [bp-0x10]
    unsigned int i;  // [bp-0xc]
    unsigned int v16;  // [bp-0x8]
    char v17;  // [bp-0x4]

    v19 = 1;
    if (g_skip != 1 && g_force_fade != 1 && (g_auto_skip != 1 || g_can_skip != 1))
    {
        g_in_transition = 1;
        v16 = g_weather;
        if (g_weather)
        {
            g_weather_erase = 1;
            weather_redraw();
        }
        v12 = mem_lock(g_front_buffer) + 1064;
        v13 = mem_lock(g_back_buffer) + 1064;
        v14 = 480;
        i = 1;
        v9 = v12 + 76640;
        v10 = v13 + 76640;
        do
        {
            v11 = tick();
            v30 = _ccall(v26, v27, v28, v29);
            v8 = v30 | 0x202 | v19 & 0x400 | v23 * 0x200000 & 0x200000 | v24 * 0x40000 & 0x40000;
            v7 = v11;
            v6 = v31;
            v5 = v32;
            v4 = v20;
            v3 = &v8;
            v2 = &v17;
            v1 = v21;
            v0 = v22;
            v33 = 160;
            iter = v13;
            for (iter1 = v12; v33; iter += 1)
            {
                v33 -= 1;
                *iter1 = *iter;
                iter1 += 1;
            }
            v36 = 160;
            iter2 = v10;
            for (node = v9; v36; iter2 += 1)
            {
                v36 -= 1;
                *node = *iter2;
                node += 1;
            }
            v21 = v1;
            v22 = v0;
            v39 = v8;
            v19 = (v39 >> 10 & 1 ? 0xffffffff : 1);
            v23 = v39 >> 21 & 1;
            v24 = v39 >> 18 & 1;
            v12 += 320;
            v13 += 320;
            v9 += 0x3ffffec0;
            v10 += 0x3ffffec0;
            if (v16)
            {
                *(char *)&v20 = v16;
                v21 = 1;
                g_weather_draw_only = 1;
                g_weather = v16;
                weather_redraw();
                blit_back_to_front(NULL);
                wait_since(v11, 1);
                g_weather_erase = 1;
                g_weather = v20;
                weather_redraw();
            }
            else
            {
                rect_set(&g_dirty_rect, 0, i - 1, 640, i);
                blit_back_to_front(&g_dirty_rect);
                rect_set(&g_dirty_rect, 0, v14 - 1, 640, v14);
                blit_back_to_front(&g_dirty_rect);
                wait_since(v11, 1);
            }
            v14 -= 2;
            i += 2;
        } while ((int)i < 481);
        mem_unlock(g_front_buffer);
        mem_unlock(g_back_buffer);
        if (v16)
        {
            g_weather_draw_only = 1;
            g_weather = v16;
            weather_redraw();
        }
        g_in_transition = 0;
        return;
    }
    show_back();
    return;
}
