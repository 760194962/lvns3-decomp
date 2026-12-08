/* sub_40a620 @ 0x40A620 */
typedef struct st_40a620_0 {
    unsigned short field_0;
    char field_2;
    char padding_3[23];
    unsigned short field_1a;
} st_40a620_0;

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
extern unsigned int g_43b630;
extern unsigned int g_43be28;
extern unsigned int g_43be2c;

void sub_40a620(void)
{
    st_40a620_0 *iter;  // eax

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
