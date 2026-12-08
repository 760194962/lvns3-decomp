/* trans_out_8 @ 0x40A090 -- out 8: wipe to black */
typedef struct ustruct_3 {
    int field_0;
    unsigned int field_4;
    int field_8;
    unsigned int field_c;
} ustruct_3;

typedef struct st_40a090_0 {
    unsigned short field_0;
    char field_2;
    char padding_3[23];
    unsigned short field_1a;
} st_40a090_0;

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

extern unsigned short g_dither4x4;
extern unsigned short g_429fc0;
extern int g_front_buffer;
extern char g_weather;
extern ustruct_5 g_chr_order;
extern ustruct_5 g_script_pos;
extern unsigned short g_in_transition;
extern unsigned int g_back_buffer;
extern unsigned short g_weather_erase;
extern unsigned int g_chr_pal_slot;
extern unsigned int g_43be2c;
extern unsigned short g_weather_draw_only;
extern unsigned int g_dirty_rect;

void trans_out_8(void)
{
    unsigned int v24;  // d
    unsigned int v31;  // 4140
    unsigned int v32;  // id
    unsigned int v33;  // ac
    char *v34;  // edi
    unsigned int l;  // ecx
    unsigned int v36;  // ecx
    char *v37;  // edi
    char *v38;  // edi
    char *v39;  // edi
    unsigned int v25;  // ebx
    st_40a090_0 *iter;  // eax
    unsigned int v26;  // esi
    unsigned int v27;  // edi
    unsigned short *v28;  // edx
    unsigned int v29;  // eax
    unsigned int v30;  // ecx
    unsigned int v0;  // [bp-0x58]
    unsigned int v1;  // [bp-0x54]
    char *v2;  // [bp-0x50]
    char *v3;  // [bp-0x4c]
    unsigned int v4;  // [bp-0x48]
    unsigned short *v5;  // [bp-0x44]
    unsigned int v6;  // [bp-0x40]
    unsigned int v7;  // [bp-0x3c]
    unsigned int v8;  // [bp-0x38]
    int v9;  // [bp-0x34]
    int v10;  // [bp-0x30]
    int v11;  // [bp-0x2c]
    unsigned int v12;  // [bp-0x28]
    unsigned int v13;  // [bp-0x24]
    unsigned int i;  // [bp-0x20]
    unsigned int v15;  // [bp-0x20]
    unsigned int v16;  // [bp-0x1c]
    unsigned int v17;  // [bp-0x18]
    unsigned short *k;  // [bp-0x14]
    short v19;  // [bp-0x10]
    short v20;  // [bp-0xc]
    unsigned int v21;  // [bp-0x8]
    char v22;  // [bp-0x4]

    v24 = 1;
    g_in_transition = 1;
    v21 = g_weather;
    if (g_weather)
    {
        g_weather_erase = 1;
        weather_redraw(v9, v10, v11);
    }
    i = 56;
    v19 = 0;
    v12 = mem_lock(g_front_buffer) + 1064;
    do
    {
        v15 = i;
        v16 = tick();
        rect_set(&g_dirty_rect, 640, 480, 0, 0);
        k = &g_dither4x4;
        v20 = v19;
        do
        {
            if (v20 >= 0 && v20 < 640)
            {
                v28 = k;
                v29 = v20;
                v30 = *v28;
                v17 = v29;
                v13 = v30 + v29;
                v31 = _ccall(3, v30, v29, 0);
                v8 = v31 | 0x202 | v24 & 0x400 | v32 * 0x200000 & 0x200000 | v33 * 0x40000 & 0x40000;
                v7 = v29;
                v6 = v13;
                v5 = v28;
                v4 = v25;
                v3 = &v8;
                v2 = &v22;
                v1 = v26;
                v0 = v27;
                v34 = v12 + v13;
                l = 120;
                do
                {
                    v36 = l;
                    *v34 = 228;
                    v37 = v34 + 4;
                    *v37 = 228;
                    v38 = v37 + 4;
                    *v38 = 228;
                    v39 = v38 + 4;
                    *v39 = 228;
                    v34 = v39 + 2548;
                    l = v36 - 1;
                } while (l);
                v26 = v1;
                v27 = v0;
                v24 = (v8 >> 10 & 1 ? 0xffffffff : 1);
                rect_expand(&g_dirty_rect, v17, 0, v17 + 16, 480);
            }
            k += 1;
            v20 -= 16;
        } while (k < &g_429fc0);
        if (v21)
        {
            *(char *)&v25 = v21;
            v26 = 1;
            g_weather_draw_only = 1;
            g_weather = v21;
            weather_redraw();
            blit_back_to_front(NULL);
            g_weather_erase = 1;
            g_weather = v25;
            weather_redraw();
        }
        else
        {
            blit_back_to_front(&g_dirty_rect);
        }
        wait_since(v16, 2);
        v19 += 16;
        i = v15 - 1;
    } while (i);
    mem_unlock(g_front_buffer);
    fill_buffer(g_back_buffer);
    if (v21)
    {
        g_weather_draw_only = 1;
        g_weather = v21;
        weather_redraw();
    }
    iter = &g_chr_order.field_0;
    g_in_transition = 0;
    do
    {
        iter->field_0 = 0xffff;
        iter = &iter->field_2;
        iter->field_1a = 0xffff;
    } while (iter < &g_script_pos.field_0);
    g_43be2c = 0xffffffff;
    g_chr_pal_slot = 0xffffffff;
    return;
}
