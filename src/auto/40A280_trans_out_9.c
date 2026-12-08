/* trans_out_9 @ 0x40A280 -- out 9: squeeze the back buffer shut, 300 ms */
typedef struct ustruct_3 {
    int field_0;
    unsigned int field_4;
    int field_8;
    unsigned int field_c;
} ustruct_3;

typedef struct st_40a280_0 {
    unsigned short field_0;
    char field_2;
    char padding_3[23];
    unsigned short field_1a;
} st_40a280_0;

typedef struct ustruct_5 {
    unsigned short field_0;
    char field_2;
    char padding_3[3];
    char field_6;
    char padding_7[15];
    unsigned short field_16;
    char padding_18[2];
    unsigned short field_1a;
} ustruct_5;

extern int g_front_buffer;
extern char g_weather;
extern ustruct_5 g_chr_order;
extern ustruct_5 g_script_pos;
extern unsigned short g_in_transition;
extern int g_back_buffer;
extern unsigned short g_weather_erase;
extern unsigned int g_chr_pal_slot;
extern unsigned int g_43be2c;
extern unsigned short g_weather_draw_only;

void trans_out_9(void)
{
    unsigned int v22;  // d
    unsigned int v31;  // ecx
    unsigned int v32;  // eax
    unsigned int v33;  // 4312
    unsigned int v34;  // id
    unsigned int v35;  // ac
    unsigned int *v36;  // edi
    unsigned int *iter;  // edi
    unsigned int *v38;  // edi
    int l;  // ebx
    int v40;  // ebx
    unsigned int v24;  // ebx
    unsigned int *m;  // eax
    unsigned int v42;  // ecx
    st_40a280_0 *node;  // eax
    unsigned int v26;  // eax
    unsigned int v27;  // eax
    int v28;  // eax
    int v29;  // edx
    int v30;  // eax
    unsigned int v0;  // [bp-0x54]
    char *v1;  // [bp-0x50]
    char *v2;  // [bp-0x4c]
    unsigned int v3;  // [bp-0x48]
    int v4;  // [bp-0x44]
    unsigned int v5;  // [bp-0x40]
    unsigned int v6;  // [bp-0x3c]
    unsigned int v7;  // [bp-0x38]
    int v8;  // [bp-0x34]
    int v9;  // [bp-0x30]
    int v10;  // [bp-0x2c]
    unsigned int count;  // [bp-0x28]
    unsigned int *v12;  // [bp-0x24]
    unsigned int v13;  // [bp-0x20]
    unsigned int v14;  // [bp-0x1c]
    unsigned int i;  // [bp-0x18]
    unsigned int v16;  // [bp-0x14]
    int v17;  // [bp-0x10], Other Possible Types: unsigned int
    int v18;  // [bp-0xc]
    unsigned int v19;  // [bp-0x8]
    char v20;  // [bp-0x4]

    v22 = 1;
    g_in_transition = 1;
    v19 = g_weather;
    if (g_weather)
    {
        g_weather_erase = 1;
        weather_redraw(v8, v9, v10);
    }
    pal_restore(v8, v9, v10);
    v12 = mem_lock(g_front_buffer) + 1064;
    i = 1;
    v13 = 16;
    v14 = mem_lock(g_back_buffer) + 1064;
    count = GetTickCount();
    do
    {
        v26 = GetTickCount() - count;
        if (v26 >= 300)
        {
            i = 0;
            v26 = 300;
        }
        v27 = (300 - v26) * 16 / 300;
        if (v13 != v27)
        {
            v13 = v27;
            v18 = (int)(v13 * 480 + ((int)(v13 * 480) >> 31 & 15)) >> 4;
            v28 = 480 - v18;
            v29 = v28 >> 31;
            v30 = v28 - v29 >> 1;
            v31 = v28 - v30;
            v17 = v30;
            v16 = v31;
            v17 = v30 * 160;
            v32 = v31 * 5;
            v16 = v32 * 32;
            v33 = _ccall(24, v32 * 32, v32 * 16, 0);
            v7 = v33 | 0x202 | v22 & 0x400 | v34 * 0x200000 & 0x200000 | v35 * 0x40000 & 0x40000;
            v6 = v16;
            v5 = v31;
            v4 = v29;
            v3 = v24;
            v2 = &v7;
            v1 = &v20;
            v0 = 300;
            v36 = v12;
            if (v17)
            {
                for (iter = v36; v17; iter = v38)
                {
                    v17 -= 1;
                    *v36 = 0xe4e4e4e4;
                    v38 = v36 + 1;
                    v36 = v38;
                }
            }
            l = v18;
            if (v18)
            {
                do
                {
                    v40 = l;
                    m = ((unsigned int)(480 * (v18 - v40)) / (unsigned int)v18) * 640 + v14;
                    for (v42 = 160; v42; m += 1)
                    {
                        v42 -= 1;
                        *iter = *m;
                        iter += 1;
                    }
                    l = v40 - 1;
                } while (l);
            }
            if (v16)
            {
                for (; v16; iter += 1)
                {
                    v16 -= 1;
                    *iter = 0xe4e4e4e4;
                }
            }
            v22 = (v7 >> 10 & 1 ? 0xffffffff : 1);
            if (v19)
            {
                g_weather_draw_only = 1;
                g_weather = v19;
                weather_redraw();
                blit_back_to_front(NULL);
                g_weather_erase = 1;
                g_weather = v19;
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
    if (v19)
    {
        g_weather_draw_only = 1;
        g_weather = v19;
        weather_redraw();
    }
    node = &g_chr_order.field_0;
    g_in_transition = 0;
    do
    {
        node->field_0 = 0xffff;
        node = &node->field_2;
        node->field_1a = 0xffff;
    } while (node < &g_script_pos.field_0);
    g_43be2c = 0xffffffff;
    g_chr_pal_slot = 0xffffffff;
    return;
}
