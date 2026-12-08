/* sub_40fc20 @ 0x40FC20 */
typedef struct st_40fc20_0 {
    char field_0;
} st_40fc20_0;

extern st_40fc20_0 *g_428564;
extern st_40fc20_0 *g_42856c;

void sub_40fc20(void)
{
    short i;  // dx
    short v2;  // dx

    i = 0;
    do
    {
        v2 = i + 1;
        *(char *)&g_42856c[i] = *(char *)&g_428564[i];
        i = v2;
    } while ((unsigned short)i < 9028);
    return;
}
