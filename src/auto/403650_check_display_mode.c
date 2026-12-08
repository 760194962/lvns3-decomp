/* check_display_mode @ 0x403650 -- called once from WinMain: colour depth check / warning dialog */
extern Byte g_42514c;
extern Byte g_42518c;
extern Byte g_42519c;
extern Byte g_4251f0;
extern Byte g_42523c;
extern PSTR g_42859c;
extern HWND g_432384;

void check_display_mode(void)
{
    HDC v2;  // esi
    enum DISP_CHANGE v3;  // ebx
    enum DISP_CHANGE v4;  // ebx
    uint1440_t v0;  // [bp-0x9c]

    v2 = GetDC(g_432384);
    if (GetDeviceCaps(v2, 12) > 8)
    {
        *(unsigned int *)((char *)&v0 + 104) = 8;
        *(unsigned int *)((char *)&v0 + 40) = 0x40000;
        *(unsigned short *)((char *)&v0 + 36) = 156;
        *(unsigned short *)((char *)&v0 + 38) = 0;
        v3 = ChangeDisplaySettingsA(&v0, CDS_TEST);
        if (v3 && v3 != DISP_CHANGE_RESTART)
            goto LABEL_403844;
        ShowCursor(1);
        if (MessageBoxA(g_432384, &g_42523c, g_42859c, 33) == DISP_CHANGE_RESTART)
        {
            if (v3 == DISP_CHANGE_RESTART && MessageBoxA(g_432384, &g_4251f0, g_42859c, 33) == DISP_CHANGE_RESTART)
                v3 = DISP_CHANGE_SUCCESSFUL;
            if (!v3 && ChangeDisplaySettingsA(&v0, CDS_UPDATEREGISTRY) == DISP_CHANGE_RESTART)
            {
                ExitWindowsEx(EWX_REBOOT, SHTDN_REASON_MINOR_OTHER);
                goto LABEL_403840;
            }
        }
    }
    else if (GetDeviceCaps(v2, 12) < 8)
    {
        *(unsigned int *)((char *)&v0 + 104) = 8;
        *(unsigned int *)((char *)&v0 + 40) = 0x40000;
        *(unsigned short *)((char *)&v0 + 36) = 156;
        *(unsigned short *)((char *)&v0 + 38) = 0;
        v4 = ChangeDisplaySettingsA(&v0, CDS_TEST);
        if (v4 && v4 != DISP_CHANGE_RESTART)
        {
            ShowCursor(1);
            MessageBoxA(g_432384, &g_42514c, g_42859c, MB_ICONINFORMATION);
            ShowCursor(0);
            sub_403530(NULL);
        }
        else
        {
            ShowCursor(1);
            if (MessageBoxA(g_432384, &g_42519c, g_42859c, 33) == DISP_CHANGE_RESTART)
            {
                if (v4 == DISP_CHANGE_RESTART && MessageBoxA(g_432384, &g_4251f0, g_42859c, 33) == DISP_CHANGE_RESTART)
                    v4 = DISP_CHANGE_SUCCESSFUL;
                if (!v4 && ChangeDisplaySettingsA(&v0, CDS_UPDATEREGISTRY) == DISP_CHANGE_RESTART)
                    ExitWindowsEx(EWX_REBOOT, SHTDN_REASON_MINOR_OTHER);
            }
            else
            {
                MessageBoxA(g_432384, &g_42518c, g_42859c, MB_ICONINFORMATION);
                sub_403530(NULL);
            }
LABEL_403840:
            ShowCursor(0);
        }
    }
LABEL_403844:
    ReleaseDC(g_432384, v2);
    return;
}
