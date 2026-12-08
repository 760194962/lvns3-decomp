/* trans_out_fade_slow @ 0x40BC20 -- out 31: fade to black, 4 units */
typedef struct st_40bc20_0 {
    unsigned short field_0;
    char field_2;
    char padding_3[23];
    unsigned short field_1a;
} st_40bc20_0;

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
extern ustruct_5 g_chr_order;
extern ustruct_5 g_script_pos;
extern char g_disp_state;
extern unsigned int g_back_buffer;
extern unsigned int g_chr_pal_slot;
extern unsigned int g_43be2c;

void trans_out_fade_slow(void)
{
    st_40bc20_0 *iter;  // eax
    int v0;  // [bp-0x4]

    v0 = 4;
    if (g_disp_state == 1)
        pal_fade_to_black(v0);
    else
        pal_fade_dim_to_black(v0);
    buf_clear_show(g_front_buffer);
    fill_buffer(g_back_buffer);
    iter = &g_chr_order.field_0;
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
