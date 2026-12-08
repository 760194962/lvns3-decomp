/* sub_40e620 @ 0x40E620 */
typedef struct st_40e620_0 {
    unsigned short field_0;
    unsigned short field_2;
    char field_4;
    char padding_5[1995];
    unsigned short field_7d0;
    unsigned short field_7d2;
} st_40e620_0;

extern unsigned short g_434d40;
extern unsigned short g_43503e[];
extern unsigned short g_435040[];
extern unsigned short g_435042[];
extern unsigned short g_435044[];
extern struct_g_4367b2 g_4367b2;

void sub_40e620(char a0)
{
    st_40e620_0 *i;  // ecx
    st_40e620_0 *v1;  // ecx

    if (g_43503e[0] && g_43503e[2 * g_43503e[0]] == g_434d40 && g_435040[2 * g_43503e[0]] == a0)
        return;
    if (g_43503e[0] >= 2000)
    {
        i = &g_435042[0];
        do
        {
            v1 = &i->field_4;
            *(unsigned short *)((char *)v1 - 4) = i->field_7d0;
            *(short *)((char *)v1 - 2) = *(short *)&v1->padding_5[1993];
            i = v1;
        } while (i < &g_4367b2.field_0);
        g_43503e[0] = 1500;
    }
    g_435042[2 * g_43503e[0]] = g_434d40;
    g_435044[2 * g_43503e[0]] = a0;
    g_43503e[0] = g_43503e[0] + 1;
    return;
}
