/* cd_open @ 0x401000 -- open cdaudio (TMSF); arg: quiet */
extern int g_4250b8;
extern int g_4250bc;
extern Byte g_4250c0;
extern unsigned short g_432352;
extern unsigned int g_432360;
extern unsigned int g_432384;
extern unsigned int g_434880;
extern char g_434d42;
extern unsigned int g_43c630;

void cd_open(unsigned int a0)
{
    unsigned int v6;  // eax
    unsigned int v7;  // 4098
    unsigned int v0;  // [bp-0x120]
    unsigned int v1;  // [bp-0x11c]
    unsigned int v2;  // [bp-0x114]
    unsigned int v3;  // [bp-0x110]
    unsigned int v4;  // [bp-0x10c]
    Byte v5[256];  // [bp-0x100]

    auxGetNumDevs();
    if (!a0)
        g_434d42 = 0xff;
    g_432360 = 4;
    g_434880 = 0;
    v4 = "cdaudio";
    g_432352 = 1;
    v2 = g_432384;
    v6 = mciSendCommandA(0, 2051, 0x2001, &v2);
    if (v6)
    {
        g_43c630 = 0;
        g_432360 = 0;
        if (a0)
            return;
        if (v6 != 265 && v6 != 291)
            sub_41dd20(v5, g_4250b8);
        else
            sub_41dd20(v5, "%s%s", g_4250b8, g_4250bc);
        ShowCursor(1);
        MessageBoxA(g_432384, v5, &g_4250c0, MB_ICONSTOP);
        ShowCursor(0);
        return;
    }
    else
    {
        v7 = g_432360;
        g_43c630 = v3;
        if (v7 != 4)
            return;
        v1 = 10;
        v0 = g_432384;
        mciSendCommandA(v3, 2061, 0x400, &v0);
        return;
    }
}
