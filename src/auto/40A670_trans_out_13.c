/* trans_out_13 @ 0x40A670 -- out 13: iris-out shrinking circle to black, 700 ms */
typedef struct ustruct_3 {
    int field_0;
    unsigned int field_4;
    int field_8;
    unsigned int field_c;
} ustruct_3;

typedef struct st_40a670_0 {
    unsigned short field_0;
    char field_2;
    char padding_3[23];
    unsigned short field_1a;
} st_40a670_0;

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
extern char g_dirty_rect;

void trans_out_13(void)
{
    unsigned int v15;  // eax
    unsigned int v16;  // esi
    st_40a670_0 *iter;  // ecx
    unsigned int v17;  // ebp
    int j;  // ebx
    unsigned int v19;  // edi
    unsigned short v20;  // ax
    unsigned int v21;  // ecx
    unsigned int v22;  // eax
    unsigned short v23;  // si
    unsigned short v24;  // ebp
    int v0;  // [bp-0x38]
    int v1;  // [bp-0x34]
    int v2;  // [bp-0x30]
    int v3;  // [bp-0x2c]
    unsigned int v4;  // [bp-0x28]
    unsigned int v5;  // [bp-0x24]
    unsigned int v6;  // [bp-0x20]
    unsigned int v7;  // [bp-0x1c]
    unsigned int v8;  // [bp-0x18]
    unsigned int v9;  // [bp-0x14]
    unsigned int v10;  // [bp-0x10]
    unsigned int v11;  // [bp-0xc]
    unsigned int v12;  // [bp-0x8]
    unsigned int count;  // [bp-0x4]

    g_in_transition = 1;
    v6 = g_weather;
    if (g_weather)
    {
        g_weather_erase = 1;
        weather_redraw(v0, v1, v2, v3);
    }
    mem_lock(g_front_buffer);
    rect_set(&g_dirty_rect, 0, 0, 639, 479);
    v8 = 384;
    count = GetTickCount();
    while (1)
    {
        v15 = GetTickCount() - count;
        if (v15 >= 700)
            break;
        v4 = 384 - (unsigned int)(v15 * 384 / 700);
        if (v8 != v4)
        {
            v8 = v4;
            v16 = v4 * (short)sin_half_deg(0) >> 15;
            if (v16 >= 320)
                v16 = 320;
            v17 = v4 * (short)cos_half_deg(0) >> 15;
            v7 = v17;
            if (v17 >= 240)
                v17 = 240;
            j = 1;
            v9 = 1;
            do
            {
                v19 = v4 * (short)cos_half_deg(j) >> 15;
                if (v19 > 240)
                    v19 = 240;
                v20 = sin_half_deg(j);
                v21 = g_front_buffer;
                v5 = v4 * v20 >> 15;
                if (v5 > 320)
                    v5 = 320;
                if (v19 == v17)
                    v16 = v5;
                v22 = 0;
                if (v19 < v17 && v5 > v16 && v16 && v17 || j == 180 && v19 < v17 && v16 && v17)
                    v22 = 1;
                if (v22)
                {
                    if (v9 == 1)
                    {
                        if (v17 <= 239)
                        {
                            buf_fill_rect(g_front_buffer, 0, 0, 639, 240 - (unsigned short)v17, 228);
                            buf_fill_rect(g_front_buffer, 0, v17 + 239, 639, 479, 228);
                            v21 = g_front_buffer;
                        }
                        v9 = 0;
                    }
                    if (v16 <= 320)
                    {
                        v23 = (unsigned short)v16 + 319;
                        *(unsigned short *)&v11 = 240 - (unsigned short)v19;
                        *(unsigned short *)&v10 = 320 - (unsigned short)v16;
                        v24 = (unsigned short)v17 + 239;
                        *(unsigned short *)&v12 = 240 - (unsigned short)v17;
                        buf_fill_rect(v21, 0, v12, v10, v11, 228);
                        buf_fill_rect(g_front_buffer, 0, (unsigned short)v19 + 239, v10, v24, 228);
                        buf_fill_rect(g_front_buffer, v23, v12, 639, v11, 228);
                        buf_fill_rect(g_front_buffer, v23, (unsigned short)v19 + 240, 639, v24, 228);
                    }
                    v16 = v5;
                    v17 = v19;
                }
                j += 1;
            } while (j < 181);
            if (v6)
            {
                g_weather_draw_only = 1;
                g_weather = v6;
                weather_redraw();
                blit_back_to_front(NULL);
                g_weather_erase = 1;
                g_weather = v6;
                weather_redraw();
            }
            else
            {
                blit_back_to_front(&g_dirty_rect);
                rect_set(&g_dirty_rect, 320 - v7, 240 - v7, v7 + 320, v7 + 240);
            }
        }
    }
    mem_unlock(g_front_buffer);
    buf_clear_show(g_front_buffer);
    fill_buffer(g_back_buffer);
    if (v6)
    {
        g_weather_draw_only = 1;
        g_weather = v6;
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
