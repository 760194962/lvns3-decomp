/* trans_out_10 @ 0x40A490 -- out 10: columns to black */
typedef struct ustruct_3 {
    int field_0;
    unsigned int field_4;
    int field_8;
    unsigned int field_c;
} ustruct_3;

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
extern ustruct_5 *g_chr_order;
extern unsigned short g_chr_id[];
extern unsigned short g_bpp;
extern unsigned short g_in_transition;
extern unsigned int g_back_buffer;
extern unsigned short g_weather_erase;
extern unsigned int g_chr_pal_slot;
extern unsigned int g_43be2c;
extern unsigned short g_weather_draw_only;

void trans_out_10(void)
{
    unsigned int v18;  // d
    unsigned int v23;  // ac
    unsigned int v25;  // cc_op
    unsigned int v26;  // cc_dep1
    unsigned int v27;  // cc_dep2
    unsigned int v28;  // cc_ndep
    unsigned int v29;  // 4119
    unsigned int v30;  // ecx
    unsigned int v31;  // edx
    char *iter;  // edi
    unsigned int v19;  // ebx
    unsigned int j;  // ecx
    unsigned int v34;  // ecx
    unsigned int v36;  // 4097
    unsigned int idx;  // eax
    unsigned int v20;  // esi
    unsigned int v21;  // edi
    unsigned int v22;  // id
    unsigned int v0;  // [bp-0x44]
    unsigned int v1;  // [bp-0x40]
    char *v2;  // [bp-0x3c]
    char *v3;  // [bp-0x38]
    unsigned int v4;  // [bp-0x34]
    unsigned int v5;  // [bp-0x30]
    unsigned int v6;  // [bp-0x2c]
    unsigned int v7;  // [bp-0x28]
    unsigned int v8;  // [bp-0x24]
    int v9;  // [bp-0x20]
    int v10;  // [bp-0x1c]
    int v11;  // [bp-0x18]
    unsigned int v12;  // [bp-0x14]
    unsigned int v13;  // [bp-0x10]
    unsigned int v14;  // [bp-0xc]
    int node;  // [bp-0x8]
    char v16;  // [bp-0x4]

    v18 = 1;
    g_in_transition = 1;
    v14 = g_weather;
    if (g_weather)
    {
        g_weather_erase = 1;
        weather_redraw(v9, v10, v11);
    }
    pal_restore(v9, v10, v11);
    node = 0;
    v12 = mem_lock(g_front_buffer) + 1064;
    do
    {
        v13 = tick();
        v29 = _ccall(v25, v26, v27, v28);
        v8 = v29 | 0x202 | v18 & 0x400 | v22 * 0x200000 & 0x200000 | v23 * 0x40000 & 0x40000;
        v7 = v13;
        v6 = v30;
        v5 = v31;
        v4 = v19;
        v3 = &v8;
        v2 = &v16;
        v1 = v20;
        v0 = v21;
        iter = v12 + node;
        j = 0x4b00;
        do
        {
            v34 = j;
            *iter = 228;
            iter += 16;
            j = v34 - 1;
        } while (j);
        v19 = v4;
        v20 = v1;
        v21 = v0;
        v36 = v8;
        v18 = (v36 >> 10 & 1 ? 0xffffffff : 1);
        v22 = v36 >> 21 & 1;
        v23 = v36 >> 18 & 1;
        if (v14)
        {
            g_weather_draw_only = 1;
            *(char *)&v19 = v14;
            g_weather = v14;
            weather_redraw();
            if (g_bpp <= 8 || (char)node & 1)
                blit_back_to_front(NULL);
            g_weather_erase = 1;
            g_weather = v19;
            weather_redraw();
            if (g_bpp > 8 && !((char)node & 1))
                continue;
        }
        else
        {
            if (g_bpp > 8 && !((char)node & 1))
                continue;
            blit_back_to_front(NULL);
        }
        wait_since(v13, 4);
    } while ((node += 1, node < 16));
    mem_unlock(g_front_buffer);
    fill_buffer(g_back_buffer);
    if (v14)
    {
        g_weather_draw_only = 1;
        g_weather = v14;
        weather_redraw();
    }
    g_in_transition = 0;
    node = 0;
    do
    {
        idx = node * 2;
        node += 1;
        *(unsigned short *)(idx + (char *)&g_chr_order) = 0xffff;
        *(unsigned short *)(idx + (char *)&g_chr_id[0]) = 0xffff;
    } while (node < 6);
    g_43be2c = 0xffffffff;
    g_chr_pal_slot = 0xffffffff;
    return;
}
