/* sub_40fcb0 @ 0x40FCB0 */
typedef struct st_40fcb0_0 {
    char field_0;
} st_40fcb0_0;

extern st_40fcb0_0 *g_428564;
extern st_40fcb0_0 *g_428570;

void sub_40fcb0(void)
{
    short i;  // dx
    short v2;  // dx

    i = 0;
    do
    {
        v2 = i + 1;
        *(char *)&g_428570[i] = *(char *)&g_428564[i];
        i = v2;
    } while ((unsigned short)i < 9028);
    return;
}
