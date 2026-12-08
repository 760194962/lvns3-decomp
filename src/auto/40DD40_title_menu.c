/* title_menu @ 0x40DD40 -- 0x429070: 6 items at (240,280) */
extern int g_427710;
extern int g_429070;
extern unsigned short g_434e34;
extern unsigned short g_434e36;

int title_menu(int a0)
{
    g_434e34 = 240;
    g_434e36 = 280;
    return menu_run(&g_429070, 6, &g_427710, a0, 1, 0, 1);
}
