/* trans_in_18 @ 0x41BFC0 -- in 18: random lines */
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

void trans_in_18(void)
{
    unsigned int v20;  // d
    unsigned int *iter;  // edi
    unsigned int v28;  // eax
    unsigned int v29;  // 4147
    unsigned int v30;  // id
    unsigned int v31;  // ac
    unsigned int *node;  // edi
    unsigned int *l;  // esi
    unsigned int v34;  // ecx
    unsigned int v22;  // ecx
    unsigned int v23;  // ebx
    unsigned int v24;  // esi
    unsigned short v25;  // ax
    int v26;  // eax
    int v27;  // eax
    unsigned int *v0;  // [bp-0x230]
    unsigned int v1;  // [bp-0x22c]
    char *v2;  // [bp-0x228]
    char *v3;  // [bp-0x224]
    unsigned int v4;  // [bp-0x220]
    int v5;  // [bp-0x21c]
    unsigned int v6;  // [bp-0x218]
    unsigned int v7;  // [bp-0x214]
    unsigned int v8;  // [bp-0x210]
    char v9;  // [bp-0x200]
    unsigned int v10;  // [bp-0x20]
    unsigned int v11;  // [bp-0x1c]
    unsigned int j;  // [bp-0x18]
    unsigned int v13;  // [bp-0x18]
    unsigned int v14;  // [bp-0x14]
    unsigned int v15;  // [bp-0x10]
    int k;  // [bp-0xc]
    unsigned int v17;  // [bp-0x8]
    char v18;  // [bp-0x4]

    v20 = 1;
    g_in_transition = 1;
    v17 = g_weather;
    if (g_weather)
    {
        g_weather_erase = 1;
        weather_redraw();
    }
    pal_restore();
    v10 = mem_lock(g_front_buffer) + 1064;
    iter = &v9;
    v22 = 120;
    for (v11 = mem_lock(g_back_buffer) + 1064; v22; iter += 1)
    {
        v22 -= 1;
        *iter = 0;
    }
    j = 30;
    do
    {
        v13 = j;
        k = 0;
        v15 = tick();
        do
        {
            v25 = random_byte(2);
            v26 = (int)(v25 * 30 + ((int)(v25 * 30) >> 31 & 0xff)) >> 8;
            while (1)
            {
                v27 = k + v26;
                if (!(&v9)[v27])
                    break;
                v24 = 30;
                v26 = (v26 + 1) % 30;
            }
            (&v9)[v27] = 1;
            if (v27 >= 0 && v27 < 480)
            {
                v28 = v27 * 5;
                v14 = v28 * 128;
                v29 = _ccall(24, v28 * 128, v28 * 64, 0);
                v8 = v29 | 0x202 | v20 & 0x400 | v30 * 0x200000 & 0x200000 | v31 * 0x40000 & 0x40000;
                v7 = v14;
                v6 = 0;
                v5 = v26;
                v4 = v23;
                v3 = &v8;
                v2 = &v18;
                v1 = v24;
                v0 = iter;
                node = v10 + v14;
                l = v11 + v14;
                for (v34 = 160; v34; l += 1)
                {
                    v34 -= 1;
                    *node = *l;
                    node += 1;
                }
                v23 = v4;
                v24 = v1;
                iter = v0;
                v20 = (v8 >> 10 & 1 ? 0xffffffff : 1);
            }
            k += 30;
        } while (k < 480);
        if (v17)
        {
            *(char *)&v23 = v17;
            v24 = 1;
            g_weather_draw_only = 1;
            g_weather = v17;
            weather_redraw();
            blit_back_to_front(NULL);
            g_weather_erase = 1;
            g_weather = v23;
            weather_redraw();
        }
        else
        {
            blit_back_to_front(NULL);
        }
        wait_since(v15, 4);
        j = v13 - 1;
    } while (j);
    mem_unlock(g_back_buffer);
    mem_unlock(g_front_buffer);
    if (v17)
    {
        g_weather_draw_only = 1;
        g_weather = v17;
        weather_redraw();
    }
    g_in_transition = 0;
    return;
}
