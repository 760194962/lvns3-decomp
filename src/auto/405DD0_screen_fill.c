/* screen_fill @ 0x405DD0 -- bytecode 3F: fill with a colour, shown at once */
typedef struct st_405dd0_0 {
    unsigned short field_0;
    char field_2;
    char padding_3[23];
    unsigned short field_1a;
} st_405dd0_0;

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

extern unsigned int g_pal_cur;
extern ustruct_5 g_chr_order;
extern ustruct_5 g_script_pos;
extern int g_back_buffer;
extern unsigned int g_pal_base;
extern unsigned int g_chr_pal_slot;
extern unsigned int g_43be2c;

void screen_fill(unsigned short a0)
{
    st_405dd0_0 *iter;  // eax

    iter = &g_chr_order.field_0;
    do
    {
        iter->field_0 = 0xffff;
        iter = &iter->field_2;
        iter->field_1a = 0xffff;
    } while (iter < &g_script_pos.field_0);
    chr_pal_lock(0);
    g_43be2c = 0xffffffff;
    g_chr_pal_slot = 0xffffffff;
    buf_fill_rect(g_back_buffer, 0, 0, 639, 479, a0);
    pal_copy_range(&g_pal_base, &g_pal_cur, 0, 124);
    return;
}
