/* cd_wait_end @ 0x401610 -- poll MCI mode every 600 ms until a one-shot track stops */
extern unsigned short g_cd_loop;
extern unsigned int g_cd_status;
extern unsigned int g_hwnd;
extern unsigned int g_cd_state;
extern char g_cd_current;
extern unsigned int g_cd_device;
extern unsigned short g_cd_present;

void cd_wait_end(void)
{
    unsigned int v4;  // eax
    unsigned int v5;  // ecx
    unsigned int v0;  // [bp-0x10]
    unsigned int v1;  // [bp-0xc]
    unsigned int v2;  // [bp-0x8]

    if (g_cd_state != 1)
        return;
    if (g_cd_status == 4 && g_cd_present == 1 && g_cd_current != 0xff && !g_cd_loop)
    {
        v4 = g_cd_device;
        v5 = g_hwnd;
        while (1)
        {
            v0 = v5;
            v2 = 4;
            mciSendCommandA(v4, 2068, 0x100, &v0);
            if (v1 == 525)
                break;
            wait_ticks(60);
            v4 = g_cd_device;
            v5 = g_hwnd;
        }
    }
    cd_stop();
    return;
}
