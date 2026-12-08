/* cd_stop @ 0x401490 -- MCI stop; state 0; current = 0xFF */
extern unsigned int g_432360;
extern unsigned int g_432384;
extern char g_4324f8;
extern unsigned int g_434880;
extern char g_434d42;
extern unsigned int g_43c630;
extern unsigned short g_43c648;

void cd_stop(void)
{
    char v2;  // 4109
    char v3;  // 4104
    unsigned int v0;  // [bp-0x4]

    if (!g_434880)
        return;
    if (g_432360 == 4 && g_43c648)
    {
        v0 = g_432384;
        mciSendCommandA(g_43c630, 0x808, 0x1, &v0);
        g_434880 = 0;
        v2 = g_434d42;
        g_434d42 = 0xff;
        g_4324f8 = v2;
        return;
    }
    g_434880 = 0;
    v3 = g_434d42;
    g_434d42 = 0xff;
    g_4324f8 = v3;
    return;
}
