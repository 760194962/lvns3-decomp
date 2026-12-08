/* cg_load_h @ 0x40FF70 -- event CG H%02x.LF2 */
extern unsigned int g_434890;
extern char g_434d4a;
extern char g_434d4c;
extern char g_434d4d;
extern char g_434d5a;
extern char g_434dee;
extern char g_434e29;
extern unsigned int g_43b630;
extern unsigned int g_43b680;
extern unsigned int g_43be28;
extern unsigned int g_43be2c;
extern unsigned short g_43be84;

void cg_load_h(unsigned short a0)
{
    int v0;  // [bp-0x2c]
    int v1;  // [bp-0x28]
    unsigned int v2;  // [bp-0x24]
    char v3;  // [bp-0x20]

    sub_4218c0(0, v0);
    g_43be2c = 0xffffffff;
    g_43be28 = 0xffffffff;
    g_434e29 = 0;
    g_434d4a = 0xff;
    sub_405db0();
    g_434d4c = 0xff;
    if (g_434d4d == (char)a0)
        return;
    g_434d4d = a0;
    g_434d5a = 0;
    sub_403cb0(g_43b630);
    if (a0)
    {
        sub_41dd20(&v3, "H%02x.LF2", a0);
        v1 = sub_40c6b0(&v3, &v2, 0);
        sub_40bcc0(g_43b630, v1, 0, 0, 0);
        sub_403500(&v1);
    }
    sub_403a20(&g_43b680, &g_434890, 0, 220);
    if (g_434dee)
    {
        sub_406160(g_434dee, 0);
        g_434dee = 0;
    }
    if (g_43be84 != 4)
        return;
    sub_410930(0);
    sub_4108f0();
    return;
}
