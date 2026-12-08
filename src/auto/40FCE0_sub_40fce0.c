/* sub_40fce0 @ 0x40FCE0 */
typedef struct st_40fce0_0 {
    char field_0;
} st_40fce0_0;

extern st_40fce0_0 *g_428564;
extern st_40fce0_0 *g_428568;
extern char g_436f86;

void sub_40fce0(void)
{
    short i;  // dx
    short v2;  // dx

    i = 0;
    do
    {
        v2 = i + 1;
        *(char *)&g_428568[i] = *(char *)&g_428564[i];
        i = v2;
    } while ((unsigned short)i < 9028);
    g_436f86 = 1;
    return;
}
