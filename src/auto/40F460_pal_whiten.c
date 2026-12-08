/* pal_whiten @ 0x40F460 -- display palette = current blended toward white by a1/256 */
extern char g_pal_cur[];
extern char g_434891[];
extern char g_434892[];
extern HPALETTE g_hpal;
extern unsigned short g_pal_steps;
extern Byte g_pal_disp[];
extern char g_43c651[];
extern char g_43c652[];

void pal_whiten(short a0, short a1)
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
        v2 = (int)(a0 * g_pal_cur[idx]) / g_pal_steps;
        if (a1)
            v2 += (int)(a1 * (0xff - v2)) / g_pal_steps;
        g_pal_disp[idx] = v2;
        v3 = (int)(a0 * g_434891[idx]) / g_pal_steps;
        if (a1)
            v3 += (int)(a1 * (0xff - v3)) / g_pal_steps;
        g_43c651[idx] = v3;
        v4 = (int)(a0 * g_434892[idx]) / g_pal_steps;
        if (a1)
            v4 += (int)(a1 * (0xff - v4)) / g_pal_steps;
        i += 1;
        g_43c652[idx] = v4;
    } while (i < 236);
    AnimatePalette(g_hpal, 0, 236, &g_pal_disp[0]);
    return;
}
