/* sub_40fc50 @ 0x40FC50 */
typedef struct st_40fc50_0 {
    char field_0;
} st_40fc50_0;

extern st_40fc50_0 *g_428568;
extern st_40fc50_0 *g_42856c;

void sub_40fc50(void)
{
    short i;  // dx
    short v2;  // dx

    i = 0;
    do
    {
        v2 = i + 1;
        *(char *)&g_428568[i] = *(char *)&g_42856c[i];
        i = v2;
    } while ((unsigned short)i < 9028);
    return;
}
