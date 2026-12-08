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

extern unsigned int g_434890;
extern ustruct_5 g_434d32;
extern ustruct_5 g_434d3e;
extern int g_43b630;
extern unsigned int g_43b680;
extern unsigned int g_43be28;
extern unsigned int g_43be2c;

void screen_fill(unsigned short a0)
{
    st_405dd0_0 *iter;  // eax

    iter = &g_434d32.field_0;
    do
    {
        iter->field_0 = 0xffff;
        iter = &iter->field_2;
        iter->field_1a = 0xffff;
    } while (iter < &g_434d3e.field_0);
    sub_4218c0(0);
    g_43be2c = 0xffffffff;
    g_43be28 = 0xffffffff;
    sub_403b60(g_43b630, 0, 0, 639, 479, a0);
    sub_403a20(&g_43b680, &g_434890, 0, 124);
    return;
}
