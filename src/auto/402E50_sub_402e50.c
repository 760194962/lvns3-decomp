/* sub_402e50 @ 0x402E50 */
extern unsigned short g_434d40;
extern int g_43be30;
extern int g_43be80;

void sub_402e50(unsigned short a0)
{
    if (g_434d40 != a0)
    {
        sub_403500(&g_43be30);
        sub_403500(&g_43be80);
        g_434d40 = 0xffff;
    }
    return;
}
