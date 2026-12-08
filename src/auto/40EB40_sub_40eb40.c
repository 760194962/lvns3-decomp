/* sub_40eb40 @ 0x40EB40 */
extern char g_434890[];
extern char g_434891[];
extern char g_434892[];
extern char g_436f87;
extern unsigned short g_43bdfc;
extern unsigned short g_43be70;
extern unsigned short g_43c264;

void sub_40eb40(int a0)
{
    short i;  // si
    unsigned int idx;  // edi
    char v0[944];  // [bp-0x3b0]

    if (g_436f87)
        return;
    i = 0;
    sub_4039e0(v0, &g_434890[0]);
    do
    {
        idx = i * 4;
        i += 1;
        g_434890[idx] = g_434890[idx] * 10 / 15;
        g_434891[idx] = g_434891[idx] * 10 / 15;
        g_434892[idx] = g_434892[idx] * 10 / 15;
    } while (i < 228);
    if (g_43be70 != 1 && (g_43c264 != 1 || g_43bdfc != 1))
        pal_fade_from_black(a0);
    else
        pal_restore();
    sub_4039e0(&g_434890[0], v0);
    g_436f87 = 3;
    return;
}
