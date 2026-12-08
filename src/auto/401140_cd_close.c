/* cd_close @ 0x401140 -- MCI stop + close */
extern unsigned int g_cd_status;
extern unsigned int g_hwnd;
extern unsigned int g_cd_device;

void cd_close(void)
{
    unsigned int v0;  // [bp-0x4]

    if (g_cd_status == 4)
    {
        v0 = g_hwnd;
        mciSendCommandA(g_cd_device, 0x808, 0x1, &v0);
        mciSendCommandA(g_cd_device, 2052, 0x1, &v0);
    }
    return;
}
