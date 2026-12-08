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

extern unsigned int g_43487c;
extern ustruct_5 g_434d32;
extern ustruct_5 g_434d3e;
extern char g_436f87;
extern unsigned int g_43b630;
extern unsigned int g_43be28;
extern unsigned int g_43be2c;

void trans_out_fade_slow(void)
{
    st_40bc20_0 *iter;  // eax
    int v0;  // [bp-0x4]

    v0 = 4;
    if (g_436f87 == 1)
        pal_fade_to_black(v0);
    else
        sub_40ec20(v0);
    sub_403c40(g_43487c);
    sub_403cb0(g_43b630);
    iter = &g_434d32.field_0;
    do
    {
        iter->field_0 = 0xffff;
        iter = &iter->field_2;
        iter->field_1a = 0xffff;
    } while (iter < &g_434d3e.field_0);
    g_43be2c = 0xffffffff;
    g_43be28 = 0xffffffff;
    return;
}
