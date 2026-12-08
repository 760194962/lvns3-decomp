/* bg_erase @ 0x405C40 -- bytecode 3D: erase characters */
typedef struct st_405c40_0 {
    unsigned short field_0;
    char field_2;
    char padding_3[3];
    char field_6;
    char padding_7[15];
    unsigned short field_16;
    char padding_18[2];
    unsigned short field_1a;
} st_405c40_0;

extern unsigned int g_434890;
extern struct_g_434d32 g_434d32;
extern struct_g_434d34 g_434d34;
extern struct_g_434d3e g_434d3e;
extern char g_434d4a;
extern char g_434d4b;
extern unsigned int g_43b630;
extern unsigned int g_43be28;
extern unsigned int g_43be2c;
extern int g_43be74;
extern unsigned int g_43bea0;

void bg_erase(char a0)
{
    st_405c40_0 *iter;  // eax
    st_405c40_0 *node;  // eax
    st_405c40_0 *iter1;  // eax
    st_405c40_0 *iter2;  // eax

    sub_403a20(&g_434890, &g_43bea0, 0, 124);
    if (!g_43be74)
    {
        sub_403cb0(g_43b630);
        return;
    }
    switch (a0)
    {
    case 0:
        sub_405ea0(g_43b630, g_43be74);
        iter = &g_434d32.field_0;
        g_434d4a = g_434d4b;
        do
        {
            iter->field_0 = 0xffff;
            iter = &iter->field_2;
            iter->field_1a = 0xffff;
        } while (iter < &g_434d3e.field_0);
        goto LABEL_405d67;
    case 1:
        sub_405f00(g_43b630, g_43be74, 0);
        node = &g_434d32.field_0;
        do
        {
            node->field_0 = 0xffff;
            node = &node->field_6;
            node->field_16 = 0xffff;
        } while (node < &g_434d3e.field_0);
        sub_421870();
        break;
    case 2:
        sub_405f00(g_43b630, g_43be74, 320);
        iter1 = &g_434d34.field_0;
        do
        {
            iter1->field_0 = 0xffff;
            iter1 = &iter1->field_6;
            iter1->field_16 = 0xffff;
        } while (iter1 < &g_434d3e.field_0);
        sub_421870();
        break;
    case 3:
        sub_405f00(g_43b630, g_43be74, 160);
        iter2 = &g_434d32.field_0;
        do
        {
            iter2->field_0 = 0xffff;
            iter2 = &iter2->field_2;
            iter2->field_1a = 0xffff;
        } while (iter2 < &g_434d3e.field_0);
LABEL_405d67:
        g_43be2c = 0xffffffff;
        g_43be28 = 0xffffffff;
        break;
    }
    sub_403a20(&g_434890, &g_43bea0, 0, 124);
    return;
}
