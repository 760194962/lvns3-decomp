/* cd_stop @ 0x401490 -- MCI stop; state 0; current = 0xFF */
extern unsigned int g_cd_status;
extern unsigned int g_hwnd;
extern char g_cd_previous;
extern unsigned int g_cd_state;
extern char g_cd_current;
extern unsigned int g_cd_device;
extern unsigned short g_cd_present;

void cd_stop(void)
{
    char v2;  // 4109
    char v3;  // 4104
    unsigned int v0;  // [bp-0x4]

    if (!g_cd_state)
        return;
    if (g_cd_status == 4 && g_cd_present)
    {
        v0 = g_hwnd;
        mciSendCommandA(g_cd_device, 0x808, 0x1, &v0);
        g_cd_state = 0;
        v2 = g_cd_current;
        g_cd_current = 0xff;
        g_cd_previous = v2;
        return;
    }
    g_cd_state = 0;
    v3 = g_cd_current;
    g_cd_current = 0xff;
    g_cd_previous = v3;
    return;
}
