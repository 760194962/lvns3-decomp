/* reg_load_config @ 0x406FA0 -- load user settings from HKCU registry (CD, SE, MesSkip, cursor, weather, datetime, fade, font) */
extern PSTR g_428d68;
extern PSTR g_428d70;
extern PSTR g_428d74;
extern PSTR g_428d78;
extern PSTR g_428d7c;
extern PSTR g_428d80;
extern PSTR g_428d84;
extern PSTR g_428d88;
extern PSTR g_428d8c;
extern unsigned int g_font_choice;
extern unsigned short g_force_fade;
extern unsigned short g_auto_cursor;
extern unsigned short g_se_enabled;
extern unsigned short g_weather_enable;
extern unsigned short g_auto_skip;
extern unsigned short g_fast_datetime;
extern unsigned short g_cd_present;

void reg_load_config(void)
{
    unsigned int v0;  // [bp-0x10]
    enum REG_VALUE_TYPE v1;  // [bp-0xc], Other Possible Types: unsigned int
    Byte v2[4];  // [bp-0x8]
    HKEY v3;  // [bp-0x4]

    if (RegOpenKeyExA(0x80000001, g_428d68, 0, KEY_ALL_ACCESS, &v3))
        return;
    v1 = 4;
    v0 = 4;
    if (!RegQueryValueExA(v3, g_428d70, NULL, &v1, v2, &v0))
        g_cd_present = *(unsigned short *)v2;
    else
        g_cd_present = 1;
    v1 = 4;
    v0 = 4;
    if (!RegQueryValueExA(v3, g_428d74, NULL, &v1, v2, &v0))
        g_se_enabled = *(unsigned short *)v2;
    else
        g_se_enabled = 1;
    v1 = 4;
    v0 = 4;
    if (!RegQueryValueExA(v3, g_428d78, NULL, &v1, v2, &v0))
        g_auto_skip = *(unsigned short *)v2;
    else
        g_auto_skip = 0;
    v1 = 4;
    v0 = 4;
    if (!RegQueryValueExA(v3, g_428d7c, NULL, &v1, v2, &v0))
        g_auto_cursor = *(unsigned short *)v2;
    else
        g_auto_cursor = 1;
    v1 = 4;
    v0 = 4;
    if (!RegQueryValueExA(v3, g_428d80, NULL, &v1, v2, &v0))
        g_weather_enable = *(unsigned short *)v2;
    else
        g_weather_enable = 1;
    v1 = 4;
    v0 = 4;
    if (!RegQueryValueExA(v3, g_428d84, NULL, &v1, v2, &v0))
        g_fast_datetime = *(unsigned short *)v2;
    else
        g_fast_datetime = 0;
    v1 = 4;
    v0 = 4;
    if (!RegQueryValueExA(v3, g_428d88, NULL, &v1, v2, &v0))
        g_force_fade = *(unsigned short *)v2;
    else
        g_force_fade = 0;
    v1 = 4;
    v0 = 4;
    if (!RegQueryValueExA(v3, g_428d8c, NULL, &v1, v2, &v0))
        *(Byte [4])&g_font_choice = v2;
    else
        g_font_choice = 0;
    RegCloseKey(v3);
    return;
}
