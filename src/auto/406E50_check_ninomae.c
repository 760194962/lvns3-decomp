/* check_ninomae @ 0x406E50 -- read HKCU\\SoftWare\\Leaf\\ToHeart\\Ninomae (unlocks right-click items 8-9) */
extern PSTR g_428d68;
extern PSTR g_428d94;

Byte check_ninomae(void)
{
    enum WIN32_ERROR v5;  // eax
    HKEY v0;  // [bp-0x10]
    unsigned int v1;  // [bp-0xc]
    enum REG_VALUE_TYPE v2;  // [bp-0x8], Other Possible Types: unsigned int
    Byte v3;  // [bp-0x4]

    if (RegOpenKeyExA(0x80000001, g_428d68, 0, KEY_ALL_ACCESS, &v0))
        return 0;
    v2 = 4;
    v1 = 4;
    v5 = RegQueryValueExA(v0, g_428d94, NULL, &v2, &v3, &v1);
    RegCloseKey(v0);
    if (v5)
        return 0;
    return v3;
}
