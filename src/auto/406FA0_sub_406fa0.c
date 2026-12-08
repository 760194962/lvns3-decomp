/* sub_406fa0 @ 0x406FA0 */
extern PSTR g_428d68;
extern PSTR g_428d70;
extern PSTR g_428d74;
extern PSTR g_428d78;
extern PSTR g_428d7c;
extern PSTR g_428d80;
extern PSTR g_428d84;
extern PSTR g_428d88;
extern PSTR g_428d8c;
extern unsigned int g_432354;
extern unsigned short g_436f84;
extern unsigned short g_43b650;
extern unsigned short g_43b65c;
extern unsigned short g_43b668;
extern unsigned short g_43c264;
extern unsigned short g_43c638;
extern unsigned short g_43c648;

void sub_406fa0(void)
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
        g_43c648 = *(unsigned short *)v2;
    else
        g_43c648 = 1;
    v1 = 4;
    v0 = 4;
    if (!RegQueryValueExA(v3, g_428d74, NULL, &v1, v2, &v0))
        g_43b65c = *(unsigned short *)v2;
    else
        g_43b65c = 1;
    v1 = 4;
    v0 = 4;
    if (!RegQueryValueExA(v3, g_428d78, NULL, &v1, v2, &v0))
        g_43c264 = *(unsigned short *)v2;
    else
        g_43c264 = 0;
    v1 = 4;
    v0 = 4;
    if (!RegQueryValueExA(v3, g_428d7c, NULL, &v1, v2, &v0))
        g_43b650 = *(unsigned short *)v2;
    else
        g_43b650 = 1;
    v1 = 4;
    v0 = 4;
    if (!RegQueryValueExA(v3, g_428d80, NULL, &v1, v2, &v0))
        g_43b668 = *(unsigned short *)v2;
    else
        g_43b668 = 1;
    v1 = 4;
    v0 = 4;
    if (!RegQueryValueExA(v3, g_428d84, NULL, &v1, v2, &v0))
        g_43c638 = *(unsigned short *)v2;
    else
        g_43c638 = 0;
    v1 = 4;
    v0 = 4;
    if (!RegQueryValueExA(v3, g_428d88, NULL, &v1, v2, &v0))
        g_436f84 = *(unsigned short *)v2;
    else
        g_436f84 = 0;
    v1 = 4;
    v0 = 4;
    if (!RegQueryValueExA(v3, g_428d8c, NULL, &v1, v2, &v0))
        *(Byte [4])&g_432354 = v2;
    else
        g_432354 = 0;
    RegCloseKey(v3);
    return;
}
