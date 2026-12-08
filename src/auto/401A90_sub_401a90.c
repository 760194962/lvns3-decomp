/* sub_401a90 @ 0x401A90 */
extern char g_434d43;
extern char g_434d44;
extern unsigned int g_43c620;
extern unsigned int g_43c644;

void sub_401a90(void)
{
    if (g_434d44)
        sub_401930();
    if (g_43c620)
    {
        sub_403500(&g_43c620);
        g_43c644 = 0;
    }
    g_434d44 = 0;
    g_434d43 = 0xff;
    return;
}
