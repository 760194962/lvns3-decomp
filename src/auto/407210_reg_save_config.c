/* reg_save_config @ 0x407210 -- save user settings and window size index to HKCU registry */
extern PSTR g_428d68;
extern PSTR g_428d70;
extern PSTR g_428d74;
extern PSTR g_428d78;
extern PSTR g_428d7c;
extern PSTR g_428d80;
extern PSTR g_428d84;
extern PSTR g_428d8c;
extern PSTR g_428d90;
extern unsigned int g_font_choice;
extern unsigned short g_auto_cursor;
extern unsigned short g_se_enabled;
extern unsigned short g_weather_enable;
extern unsigned short g_window_mode;
extern unsigned short g_auto_skip;
extern unsigned short g_fast_datetime;
extern unsigned short g_cd_present;

void reg_save_config(void)
{
    unsigned int v0;  // [bp-0x8]
    HKEY v1;  // [bp-0x4]

    if (RegCreateKeyA(0x80000001, g_428d68, &v1))
        return;
    v0 = g_cd_present;
    RegSetValueExA(v1, g_428d70, 0, REG_DWORD_LITTLE_ENDIAN, &v0, 4);
    v0 = g_se_enabled;
    RegSetValueExA(v1, g_428d74, 0, REG_DWORD_LITTLE_ENDIAN, &v0, 4);
    v0 = g_auto_skip;
    RegSetValueExA(v1, g_428d78, 0, REG_DWORD_LITTLE_ENDIAN, &v0, 4);
    v0 = g_auto_cursor;
    RegSetValueExA(v1, g_428d7c, 0, REG_DWORD_LITTLE_ENDIAN, &v0, 4);
    v0 = g_weather_enable;
    RegSetValueExA(v1, g_428d80, 0, REG_DWORD_LITTLE_ENDIAN, &v0, 4);
    v0 = g_fast_datetime;
    RegSetValueExA(v1, g_428d84, 0, REG_DWORD_LITTLE_ENDIAN, &v0, 4);
    v0 = g_font_choice;
    RegSetValueExA(v1, g_428d8c, 0, REG_DWORD_LITTLE_ENDIAN, &v0, 4);
    v0 = g_window_mode + 25536;
    RegSetValueExA(v1, g_428d90, 0, REG_DWORD_LITTLE_ENDIAN, &v0, 4);
    RegCloseKey(v1);
    return;
}
