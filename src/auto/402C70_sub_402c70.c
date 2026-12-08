/* sub_402c70 @ 0x402C70 */
extern HWND g_432384;
extern char g_4324f9;
extern unsigned int g_434880;
extern unsigned short g_434d3e;
extern unsigned short g_434d40;
extern char g_434ded;
extern char g_434e3e;
extern unsigned short g_43bdfc;
extern int g_43be30;
extern unsigned short g_43be70;
extern unsigned int g_43be80;

void sub_402c70(unsigned short a0)
{
    unsigned int idx;  // ebx
    int v6;  // edi
    unsigned short *v7;  // ebx
    char v0;  // [bp-0x24]
    char v1;  // [bp-0x20]
    char v2;  // [bp+0x8]

    if (!(*&(&g_434e3e)[a0 >> 3] & 1 << ((char)a0 & 7 & 31)) && (a0 < 32 || a0 >= 128))
    {
        EnableMenuItem(GetMenu(g_432384), 40030, 3);
        DrawMenuBar(g_432384);
        g_43bdfc = 0;
        g_43be70 = 0;
    }
    else
    {
        EnableMenuItem(GetMenu(g_432384), 40030, MF_UNHILITE);
        DrawMenuBar(g_432384);
        g_43bdfc = 1;
    }
    if ((short)(g_434d40 & 0xfff8) < 0x1000)
    {
        idx = g_434d40 >> 3;
        (&g_434e3e)[idx] = (&g_434e3e)[idx] | (char)(1 << ((char)g_434d40 & 7 & 31));
    }
    if (g_434d40 != a0)
    {
        sub_403500(&g_43be30);
        sub_403500(&g_43be80);
        sub_41dd20(&v1, "%04x.SCN", a0);
        v6 = sub_40c6b0(&v1, &v0, 1);
        v7 = sub_41cdb0(v6);
        g_43be30 = sub_41dcb0(&v7[8 * *v7], "EVENT DATA");
        g_43be80 = sub_41dcb0(&v7[8 * v7[1]], "MESSAGE DATA");
        sub_41cdd0(v6);
        sub_41ccb0(v6);
        g_434d40 = a0;
    }
    if (!v2)
        return;
    g_4324f9 = 0;
    if (g_434880 != 1)
        cd_fade_out();
    g_434d3e = *(short *)(sub_41cdb0(g_43be30) + 2);
    sub_41cdd0(g_43be30);
    g_434ded = 1;
    return;
}
