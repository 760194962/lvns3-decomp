/* sub_40fc80 @ 0x40FC80 */
typedef struct st_40fc80_0 {
    char field_0;
} st_40fc80_0;

extern st_40fc80_0 *g_428568;
extern st_40fc80_0 *g_42856c;

void sub_40fc80(unsigned int a0, unsigned int a1, unsigned int a2)
{
    short i;  // dx
    short v1;  // dx

    i = 0;
    do
    {
        v1 = i + 1;
        *(char *)&g_42856c[i] = *(char *)&g_428568[i];
        i = v1;
    } while ((unsigned short)i < 9028);
    return;
}
