/* trans_out_7 @ 0x409EC0 -- out 7: vertical blinds to black */
typedef struct ustruct_3 {
    int field_0;
    unsigned int field_4;
    int field_8;
    unsigned int field_c;
} ustruct_3;

typedef struct st_409ec0_0 {
    unsigned short field_0;
    char field_2;
    char padding_3[23];
    unsigned short field_1a;
} st_409ec0_0;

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

extern unsigned int g_front_buffer;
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

void trans_out_7(void)
{
    unsigned int v24;  // d
    unsigned int v30;  // edx
    int v31;  // eax
    unsigned int v32;  // 4115
    unsigned int v33;  // id
    unsigned int v34;  // ac
    char *node;  // edi
    unsigned int v36;  // ecx
    unsigned int l;  // ecx
    st_409ec0_0 *iter;  // eax
    unsigned int v25;  // ebx
    unsigned int v26;  // esi
    unsigned int v27;  // edi
    short v28;  // ax
    unsigned int v29;  // ecx
    unsigned int v0;  // [bp-0x54]
    unsigned int v1;  // [bp-0x50]
    char *v2;  // [bp-0x4c]
    char *v3;  // [bp-0x48]
    unsigned int v4;  // [bp-0x44]
    unsigned int v5;  // [bp-0x40]
    unsigned int v6;  // [bp-0x3c]
    int v7;  // [bp-0x38]
    unsigned int v8;  // [bp-0x34]
    int v9;  // [bp-0x30]
    int v10;  // [bp-0x2c]
    int v11;  // [bp-0x28]
    unsigned int v12;  // [bp-0x24]
    int v13;  // [bp-0x20]
    unsigned int k;  // [bp-0x1c]
    unsigned int v15;  // [bp-0x1c]
    unsigned int i;  // [bp-0x18]
    unsigned int v17;  // [bp-0x18]
    unsigned int v18;  // [bp-0x14]
    short v19;  // [bp-0x10]
    unsigned int v20;  // [bp-0xc]
    int v21;  // [bp-0x8]
    char v22;  // [bp-0x4]

    v24 = 1;
    g_in_transition = 1;
    v20 = g_weather;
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
        v17 = i;
        v18 = tick();
        rect_set(&g_dirty_rect, 640, 480, 0, 0);
        v28 = v19;
        k = 16;
        do
        {
            v15 = k;
            v31 = v28;
            v21 = v31;
            v13 = v31;
            if (v31 >= 0 && v31 < 640)
            {
                v32 = _ccall(6, v31, 640, 0);
                v8 = v32 | 0x202 | v24 & 0x400 | v33 * 0x200000 & 0x200000 | v34 * 0x40000 & 0x40000;
                v7 = v31;
                v6 = v29;
                v5 = v30;
                v4 = v25;
                v3 = &v8;
                v2 = &v22;
                v1 = v26;
                v0 = v27;
                node = v12 + v13;
                v36 = 480;
                do
                {
                    l = v36;
                    *node = 228;
                    node += 640;
                    v29 = l - 1;
                    v36 = v29;
                } while (l != 1);
                v26 = v1;
                v27 = v0;
                v24 = (v8 >> 10 & 1 ? 0xffffffff : 1);
                rect_expand(&g_dirty_rect, v21, 0, v21 + 1, 480);
            }
            v28 = (unsigned short)v21 - 15;
            k = v15 - 1;
        } while (k);
        if (v20)
        {
            *(char *)&v25 = v20;
            v26 = 1;
            g_weather_draw_only = 1;
            g_weather = v20;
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
        wait_since(v18, 2);
        v19 += 16;
        i = v17 - 1;
    } while (i);
    mem_unlock(g_front_buffer);
    buf_clear_show(g_front_buffer);
    fill_buffer(g_back_buffer);
    if (v20)
    {
        g_weather_draw_only = 1;
        g_weather = v20;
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
