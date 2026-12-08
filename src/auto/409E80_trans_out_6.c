/* trans_out_6 @ 0x409E80 -- out 6: clear back, horizontal blinds wipe to black (via chr_blinds_all) */
typedef struct st_409e80_0 {
    unsigned short field_0;
    char field_2;
    char padding_3[23];
    unsigned short field_1a;
} st_409e80_0;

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

extern ustruct_5 g_chr_order;
extern ustruct_5 g_script_pos;
extern unsigned int g_back_buffer;
extern unsigned int g_chr_pal_slot;
extern unsigned int g_43be2c;

void trans_out_6(void)
{
    st_409e80_0 *iter;  // eax

    fill_buffer(g_back_buffer);
    chr_blinds_all();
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
