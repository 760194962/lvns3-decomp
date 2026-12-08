/* trans_out_18 @ 0x40AE30 -- out 18: random horizontal scanlines to black */
typedef struct ustruct_3 {
    int field_0;
    unsigned int field_4;
    int field_8;
    unsigned int field_c;
} ustruct_3;

typedef struct st_40ae30_0 {
    unsigned short field_0;
    char field_2;
    char padding_3[23];
    unsigned short field_1a;
} st_40ae30_0;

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
extern unsigned int g_back_buffer;
extern unsigned short g_weather_erase;
extern unsigned int g_chr_pal_slot;
extern unsigned int g_43be2c;
extern unsigned short g_weather_draw_only;

void trans_out_18(void)
{
    unsigned int v22;  // d
    unsigned int *node;  // edi
    unsigned int v30;  // eax
    unsigned int v31;  // 4142
    unsigned int v32;  // id
    unsigned int v33;  // ac
    unsigned int *iter;  // edi
    unsigned int v35;  // ecx
    st_40ae30_0 *iter1;  // eax
    unsigned int v24;  // ecx
    unsigned int v25;  // ebx
    unsigned int v26;  // esi
    unsigned short v27;  // ax
    int v28;  // eax
    int v29;  // eax
    unsigned int *v0;  // [bp-0x22c]
    unsigned int v1;  // [bp-0x228]
    char *v2;  // [bp-0x224]
    char *v3;  // [bp-0x220]
    unsigned int v4;  // [bp-0x21c]
    int v5;  // [bp-0x218]
    unsigned int v6;  // [bp-0x214]
    unsigned int v7;  // [bp-0x210]
    unsigned int v8;  // [bp-0x20c]
    int v9;  // [bp-0x208]
    int v10;  // [bp-0x204]
    int v11;  // [bp-0x200]
    char v12;  // [bp-0x1fc]
    unsigned int v13;  // [bp-0x1c]
    unsigned int v14;  // [bp-0x18]
    unsigned int j;  // [bp-0x14]
    unsigned int v16;  // [bp-0x14]
    unsigned int v17;  // [bp-0x10]
    int l;  // [bp-0xc]
    unsigned int v19;  // [bp-0x8]
    char v20;  // [bp-0x4]

    v22 = 1;
    g_in_transition = 1;
    v19 = g_weather;
    if (g_weather)
    {
        g_weather_erase = 1;
        weather_redraw(v9, v10, v11);
    }
    node = &v12;
    for (v24 = 120; v24; node += 1)
    {
        v24 -= 1;
        *node = 0;
    }
    fill_buffer(g_back_buffer);
    j = 30;
    v13 = mem_lock(g_front_buffer) + 1064;
    do
    {
        v16 = j;
        l = 0;
        v17 = tick();
        do
        {
            v27 = random_byte(2);
            v28 = (int)(v27 * 30 + ((int)(v27 * 30) >> 31 & 0xff)) >> 8;
            while (1)
            {
                v29 = l + v28;
                if (!(&v12)[v29])
                    break;
                v26 = 30;
                v28 = (v28 + 1) % 30;
            }
            (&v12)[v29] = 1;
            if (v29 >= 0 && v29 < 480)
            {
                v30 = v29 * 5;
                v14 = v30 * 128;
                v31 = _ccall(24, v30 * 128, v30 * 64, 0);
                v8 = v31 | 0x202 | v22 & 0x400 | v32 * 0x200000 & 0x200000 | v33 * 0x40000 & 0x40000;
                v7 = v14;
                v6 = 0;
                v5 = v28;
                v4 = v25;
                v3 = &v8;
                v2 = &v20;
                v1 = v26;
                v0 = node;
                iter = v13 + v14;
                for (v35 = 160; v35; iter += 1)
                {
                    v35 -= 1;
                    *iter = 0xe4e4e4e4;
                }
                v25 = v4;
                v26 = v1;
                node = v0;
                v22 = (v8 >> 10 & 1 ? 0xffffffff : 1);
            }
            l += 30;
        } while (l < 480);
        if (v19)
        {
            *(char *)&v25 = v19;
            v26 = 1;
            g_weather_draw_only = 1;
            g_weather = v19;
            weather_redraw();
            blit_back_to_front(NULL);
            g_weather_erase = 1;
            g_weather = v25;
            weather_redraw();
        }
        else
        {
            blit_back_to_front(NULL);
        }
        wait_since(v17, 4);
        j = v16 - 1;
    } while (j);
    mem_unlock(g_front_buffer);
    if (v19)
    {
        g_weather_draw_only = 1;
        g_weather = v19;
        weather_redraw();
    }
    iter1 = &g_chr_order.field_0;
    g_in_transition = 0;
    do
    {
        iter1->field_0 = 0xffff;
        iter1 = &iter1->field_2;
        iter1->field_1a = 0xffff;
    } while (iter1 < &g_script_pos.field_0);
    g_43be2c = 0xffffffff;
    g_chr_pal_slot = 0xffffffff;
    return;
}
