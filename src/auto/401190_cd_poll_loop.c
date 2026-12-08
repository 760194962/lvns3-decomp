/* cd_poll_loop @ 0x401190 -- timer poll: restart a looping CD track once MCI reports stopped */
extern unsigned short g_432352;
extern unsigned int g_432360;
extern unsigned int g_432384;
extern unsigned int g_434880;
extern char g_434d42;
extern unsigned int g_43c630;
extern unsigned short g_43c634;
extern unsigned short g_43c648;

void cd_poll_loop(void)
{
    unsigned int v4;  // ebx
    int v5;  // ebx
    unsigned int v0;  // [bp-0x10]
    unsigned int v1;  // [bp-0xc]
    unsigned int v2;  // [bp-0x8]

    if (!g_43c648)
    {
        return;
    }
    else if (g_432360 != 4)
    {
        return;
    }
    else if (g_434d42 == 0xff)
    {
        return;
    }
    else if (g_432352 != 1)
    {
        return;
    }
    else if (g_434880 != 1)
    {
        return;
    }
    else if (!g_43c634)
    {
        v2 = 4;
        v0 = g_432384;
        mciSendCommandA(g_43c630, 2068, 0x100, &v0);
        if (v1 == 525)
        {
            v5 = _INSERT(v4, 0, g_434d42);
            cd_stop();
            cd_play(v5, 1);
        }
        g_43c634 = 10;
        return;
    }
    else
    {
        return;
    }
}
