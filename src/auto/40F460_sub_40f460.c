/* sub_40f460 @ 0x40F460 */
extern char g_434890[];
extern char g_434891[];
extern char g_434892[];
extern HPALETTE g_43bdf8;
extern unsigned short g_43c624;
extern Byte g_43c650[];
extern char g_43c651[];
extern char g_43c652[];

void sub_40f460(short a0, short a1)
{
    short i;  // ebp
    unsigned int idx;  // esi
    unsigned int v2;  // ebx
    unsigned int v3;  // ebx
    unsigned int v4;  // ebx

    i = 0;
    do
    {
        idx = i * 4;
        v2 = (int)(a0 * g_434890[idx]) / g_43c624;
        if (a1)
            v2 += (int)(a1 * (0xff - v2)) / g_43c624;
        g_43c650[idx] = v2;
        v3 = (int)(a0 * g_434891[idx]) / g_43c624;
        if (a1)
            v3 += (int)(a1 * (0xff - v3)) / g_43c624;
        g_43c651[idx] = v3;
        v4 = (int)(a0 * g_434892[idx]) / g_43c624;
        if (a1)
            v4 += (int)(a1 * (0xff - v4)) / g_43c624;
        i += 1;
        g_43c652[idx] = v4;
    } while (i < 236);
    AnimatePalette(g_43bdf8, 0, 236, &g_43c650[0]);
    return;
}
