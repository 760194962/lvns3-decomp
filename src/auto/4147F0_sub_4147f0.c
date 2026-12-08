/* sub_4147f0 @ 0x4147F0 */
extern PSTR g_428d68;
extern PSTR g_428d8c;
extern int g_432354;
extern unsigned int g_43be7c;

void sub_4147f0(void)
{
    int v6;  // esi
    unsigned int v7;  // eax
    char *v0;  // [bp-0x94]
    HKEY v1;  // [bp-0x8c]
    unsigned int v2;  // [bp-0x88]
    int v3;  // [bp-0x84]
    char v4;  // [bp-0x80]

    v6 = g_432354;
    if (g_432354)
    {
        if (g_432354 > 7 || (sub_41dd20(&v4, "LVNS3_%02d.KNJ", g_432354), !sub_40c2b0(&v4)))
            v6 = 0;
        if (!v6)
            goto LABEL_414830;
        sub_403500(&g_43be7c);
        sub_41dd20(&v4, "LVNS3_%02d.KNJ", v6);
        v0 = &v2;
        v7 = sub_40c110(&v4);
    }
    else
    {
LABEL_414830:
        sub_403500(&g_43be7c);
        v7 = sub_40c6b0("KNJ_ALL.KNJ", &v2, 0);
    }
    g_43be7c = v7;
    g_432354 = v6;
    if (!RegCreateKeyA(0x80000001, g_428d68, &v1))
    {
        v3 = g_432354;
        RegSetValueExA(v1, g_428d8c, 0, REG_DWORD_LITTLE_ENDIAN, &v3, 4);
        RegCloseKey(v1);
    }
    return;
}
