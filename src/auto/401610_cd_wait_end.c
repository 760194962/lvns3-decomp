/* cd_wait_end @ 0x401610 -- poll MCI mode every 600 ms until a one-shot track stops */
extern unsigned short g_432352;
extern unsigned int g_432360;
extern unsigned int g_432384;
extern unsigned int g_434880;
extern char g_434d42;
extern unsigned int g_43c630;
extern unsigned short g_43c648;

void cd_wait_end(void)
{
    unsigned int v4;  // eax
    unsigned int v5;  // ecx
    unsigned int v0;  // [bp-0x10]
    unsigned int v1;  // [bp-0xc]
    unsigned int v2;  // [bp-0x8]

    if (g_434880 != 1)
        return;
    if (g_432360 == 4 && g_43c648 == 1 && g_434d42 != 0xff && !g_432352)
    {
        v4 = g_43c630;
        v5 = g_432384;
        while (1)
        {
            v0 = v5;
            v2 = 4;
            mciSendCommandA(v4, 2068, 0x100, &v0);
            if (v1 == 525)
                break;
            wait_ticks(60);
            v4 = g_43c630;
            v5 = g_432384;
        }
    }
    cd_stop();
    return;
}
