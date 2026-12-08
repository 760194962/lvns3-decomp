/* blood_slash @ 0x4086A0 -- bytecode 99 / bg 0xFC: diagonal blood splatter */
typedef struct ustruct_3 {
    int field_0;
    unsigned int field_4;
    int field_8;
    unsigned int field_c;
} ustruct_3;

typedef struct st_4086a0_0 {
    unsigned short field_0;
    char field_2;
    char padding_3[23];
    unsigned short field_1a;
} st_4086a0_0;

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
extern char g_pal_cur;
extern ustruct_5 g_chr_order;
extern ustruct_5 g_script_pos;
extern char g_bg_shown;
extern char g_bg_stored;
extern char g_434d4c;
extern char g_434d4d;
extern char g_color_filter;
extern unsigned int g_back_buffer;
extern unsigned int g_pal_base;
extern unsigned int g_chr_pal_slot;
extern unsigned int g_43be2c;
extern int g_bg_buf;
extern char g_pal_bg;
extern struct_g_43ca40 g_dirty_rect;

void blood_slash(unsigned int a0)
{
    st_4086a0_0 *iter;  // eax
    int v8;  // ebx
    int v9;  // edi
    int v10;  // edi
    int j;  // ebp
    int v12;  // ebp
    unsigned short v13;  // ax
    unsigned short v14;  // ax
    unsigned short v15;  // ax
    unsigned short v16;  // ax
    int v0;  // [bp-0x1c]
    int v1;  // [bp-0x18]
    int v2;  // [bp-0x14]
    int v3;  // [bp-0x10]
    int v4;  // [bp-0xc]
    unsigned int v5;  // [bp-0x8]
    unsigned int v6;  // [bp-0x4]

    if (a0 == 1)
    {
        show_back(v0, v1, v2, v3);
        pal_fade_dim_to_black(1);
        bg_free();
        g_434d4c = 0xff;
        g_434d4d = 0xff;
        iter = &g_chr_order.field_0;
        do
        {
            iter->field_0 = 0xffff;
            iter = &iter->field_2;
            iter->field_1a = 0xffff;
        } while (iter < &g_script_pos.field_0);
        g_color_filter = 0;
        g_43be2c = 0xffffffff;
        g_chr_pal_slot = 0xffffffff;
    }
    buf_clear_show(g_front_buffer);
    pal_set_entry(&g_pal_cur, 0xff, 0, 0);
    pal_restore();
    v8 = 100;
    v9 = 480;
    v6 = mem_lock(g_front_buffer) + 1064;
    v4 = 64000;
    v5 = tick();
    do
    {
        v10 = v9;
        j = (int)(v8 / 25) + 1;
        if (j > 0)
        {
            do
            {
                v12 = j;
                v13 = random_byte(2);
                v14 = random_byte(2);
                v15 = cos_deg((int)(v14 * 360 + ((int)(v14 * 360) >> 31 & 0xff)) >> 8);
                v16 = random_byte(2);
                blood_splat((int)(v8 * ((short)((unsigned short)sin_deg((int)(v16 * 360 + ((int)(v16 * 360) >> 31 & 0xff)) >> 8)) >> 8) / 100) + (int)(v4 / 100), (int)(v8 * ((short)(v15) >> 8) / 100) + v10, v6, (int)(v13 * 3 + ((int)(v13 * 3) >> 31 & 0xff)) >> 8);
                j = v12 - 1;
            } while (j);
        }
        v4 -= 0x1900;
        v8 -= 10;
        if (a0 == 1)
        {
            wait_since(v5, 1);
            blit_back_to_front(&g_dirty_rect.field_0);
            v5 = tick();
        }
        v9 = v10 - 48;
    } while (v10 - 48 >= 0);
    mem_unlock(g_front_buffer);
    buf_copy(g_back_buffer, g_front_buffer);
    if (a0 == 1)
    {
        g_bg_buf = mem_alloc(0x4b000, "BACK GRP");
        bg_backup(g_bg_buf, g_back_buffer);
        g_bg_shown = 252;
        g_bg_stored = 252;
        pal_copy_all(&g_pal_bg, &g_pal_cur);
        pal_copy_range(&g_pal_base, &g_pal_cur, 0, 124);
        wait_ticks(30);
        pal_dim();
    }
    return;
}
