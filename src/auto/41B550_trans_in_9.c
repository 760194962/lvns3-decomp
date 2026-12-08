/* trans_in_9 @ 0x41B550 -- in 9: open from the middle line, 200 ms */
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

void trans_in_9(void)
{
    unsigned int v19;  // d
    int v27;  // edx
    int v28;  // eax
    unsigned int v29;  // ecx
    unsigned int v30;  // eax
    unsigned int v31;  // 4312
    unsigned int v32;  // id
    unsigned int v33;  // ac
    unsigned int *v34;  // edi
    unsigned int *iter;  // edi
    unsigned int *v36;  // edi
    unsigned int v21;  // ebx
    int k;  // ebx
    int v38;  // ebx
    unsigned int *l;  // eax
    unsigned int v40;  // ecx
    unsigned int v22;  // esi
    unsigned int v24;  // eax
    unsigned int v25;  // eax
    int v26;  // eax
    unsigned int v0;  // [bp-0x54]
    char *v1;  // [bp-0x50]
    char *v2;  // [bp-0x4c]
    unsigned int v3;  // [bp-0x48]
    int v4;  // [bp-0x44]
    unsigned int v5;  // [bp-0x40]
    unsigned int v6;  // [bp-0x3c]
    unsigned int v7;  // [bp-0x38]
    unsigned int count;  // [bp-0x28]
    unsigned int *v9;  // [bp-0x24]
    unsigned int v10;  // [bp-0x20]
    unsigned int v11;  // [bp-0x1c]
    unsigned int i;  // [bp-0x18]
    unsigned int v13;  // [bp-0x14]
    int v14;  // [bp-0x10], Other Possible Types: unsigned int
    int v15;  // [bp-0xc]
    unsigned int v16;  // [bp-0x8]
    char v17;  // [bp-0x4]

    v19 = 1;
    g_in_transition = 1;
    v16 = g_weather;
    if (g_weather)
    {
        g_weather_erase = 1;
        weather_redraw();
    }
    pal_restore();
    v9 = mem_lock(g_front_buffer) + 1064;
    i = 1;
    v10 = 0;
    v11 = mem_lock(g_back_buffer) + 1064;
    count = GetTickCount();
    do
    {
        v24 = GetTickCount() - count;
        if (v24 >= 200)
        {
            i = 0;
            v24 = 200;
        }
        v25 = v24 * 16 / 200;
        if (v10 != v25)
        {
            v10 = v25;
            v15 = (int)(v10 * 480 + ((int)(v10 * 480) >> 31 & 15)) >> 4;
            v26 = 480 - v15;
            v27 = v26 >> 31;
            v28 = v26 - v27 >> 1;
            v29 = v26 - v28;
            v14 = v28;
            v13 = v29;
            v14 = v28 * 160;
            v30 = v29 * 5;
            v13 = v30 * 32;
            v31 = _ccall(24, v30 * 32, v30 * 16, 0);
            v7 = v31 | 0x202 | v19 & 0x400 | v32 * 0x200000 & 0x200000 | v33 * 0x40000 & 0x40000;
            v6 = v13;
            v5 = v29;
            v4 = v27;
            v3 = v21;
            v2 = &v7;
            v1 = &v17;
            v0 = v22;
            v34 = v9;
            if (v14)
            {
                for (iter = v34; v14; iter = v36)
                {
                    v14 -= 1;
                    *v34 = 0xe4e4e4e4;
                    v36 = v34 + 1;
                    v34 = v36;
                }
            }
            k = v15;
            if (v15)
            {
                do
                {
                    v38 = k;
                    l = ((unsigned int)(480 * (v15 - v38)) / (unsigned int)v15) * 640 + v11;
                    for (v40 = 160; v40; l += 1)
                    {
                        v40 -= 1;
                        *iter = *l;
                        iter += 1;
                    }
                    k = v38 - 1;
                } while (k);
            }
            if (v13)
            {
                for (; v13; iter += 1)
                {
                    v13 -= 1;
                    *iter = 0xe4e4e4e4;
                }
            }
            v22 = v0;
            v19 = (v7 >> 10 & 1 ? 0xffffffff : 1);
            if (v16)
            {
                v22 = 1;
                g_weather_draw_only = 1;
                g_weather = v16;
                weather_redraw();
                blit_back_to_front(NULL);
                g_weather_erase = 1;
                g_weather = v16;
                weather_redraw();
            }
            else
            {
                blit_back_to_front(NULL);
            }
        }
    } while (i);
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
