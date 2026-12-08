/* cd_poll_loop @ 0x401190 -- timer poll: restart a looping CD track once MCI reports stopped */
extern unsigned short g_cd_loop;
extern unsigned int g_cd_status;
extern unsigned int g_hwnd;
extern unsigned int g_cd_state;
extern char g_cd_current;
extern unsigned int g_cd_device;
extern unsigned short g_cd_holdoff;
extern unsigned short g_cd_present;

void cd_poll_loop(void)
{
    unsigned int v4;  // ebx
    int v5;  // ebx
    unsigned int v0;  // [bp-0x10]
    unsigned int v1;  // [bp-0xc]
    unsigned int v2;  // [bp-0x8]

    if (!g_cd_present)
    {
        return;
    }
    else if (g_cd_status != 4)
    {
        return;
    }
    else if (g_cd_current == 0xff)
    {
        return;
    }
    else if (g_cd_loop != 1)
    {
        return;
    }
    else if (g_cd_state != 1)
    {
        return;
    }
    else if (!g_cd_holdoff)
    {
        v2 = 4;
        v0 = g_hwnd;
        mciSendCommandA(g_cd_device, 2068, 0x100, &v0);
        if (v1 == 525)
        {
            v5 = _INSERT(v4, 0, g_cd_current);
            cd_stop();
            cd_play(v5, 1);
        }
        g_cd_holdoff = 10;
        return;
    }
    else
    {
        return;
    }
}
