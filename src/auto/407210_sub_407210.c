/* sub_407210 @ 0x407210 */
extern PSTR g_428d68;
extern PSTR g_428d70;
extern PSTR g_428d74;
extern PSTR g_428d78;
extern PSTR g_428d7c;
extern PSTR g_428d80;
extern PSTR g_428d84;
extern PSTR g_428d8c;
extern PSTR g_428d90;
extern unsigned int g_432354;
extern unsigned short g_43b650;
extern unsigned short g_43b65c;
extern unsigned short g_43b668;
extern unsigned short g_43ba30;
extern unsigned short g_43c264;
extern unsigned short g_43c638;
extern unsigned short g_43c648;

void sub_407210(void)
{
    unsigned int v0;  // [bp-0x8]
    HKEY v1;  // [bp-0x4]

    if (RegCreateKeyA(0x80000001, g_428d68, &v1))
        return;
    v0 = g_43c648;
    RegSetValueExA(v1, g_428d70, 0, REG_DWORD_LITTLE_ENDIAN, &v0, 4);
    v0 = g_43b65c;
    RegSetValueExA(v1, g_428d74, 0, REG_DWORD_LITTLE_ENDIAN, &v0, 4);
    v0 = g_43c264;
    RegSetValueExA(v1, g_428d78, 0, REG_DWORD_LITTLE_ENDIAN, &v0, 4);
    v0 = g_43b650;
    RegSetValueExA(v1, g_428d7c, 0, REG_DWORD_LITTLE_ENDIAN, &v0, 4);
    v0 = g_43b668;
    RegSetValueExA(v1, g_428d80, 0, REG_DWORD_LITTLE_ENDIAN, &v0, 4);
    v0 = g_43c638;
    RegSetValueExA(v1, g_428d84, 0, REG_DWORD_LITTLE_ENDIAN, &v0, 4);
    v0 = g_432354;
    RegSetValueExA(v1, g_428d8c, 0, REG_DWORD_LITTLE_ENDIAN, &v0, 4);
    v0 = g_43ba30 + 25536;
    RegSetValueExA(v1, g_428d90, 0, REG_DWORD_LITTLE_ENDIAN, &v0, 4);
    RegCloseKey(v1);
    return;
}
