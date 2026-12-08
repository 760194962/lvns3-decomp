/* sub_402e90 @ 0x402E90 */
typedef struct SECURITY_ATTRIBUTES {
    unsigned int nLength;
    void* lpSecurityDescriptor;
    int bInheritHandle;
} SECURITY_ATTRIBUTES;

extern PSTR g_428d68;
extern PSTR g_428d6c;
extern PSTR g_428d90;
extern HWND g_432384;
extern Byte g_4323f0;
extern unsigned short g_43b650;
extern unsigned int g_43b658;
extern unsigned short g_43b65c;
extern unsigned short g_43b668;
extern unsigned int g_43be6c;
extern unsigned int g_43be7c;
extern unsigned short g_43c264;
extern unsigned short g_43c638;
extern unsigned int g_43c640;
extern unsigned short g_43c648;
extern unsigned int g_43ca30;

unsigned int sub_402e90(void)
{
    enum WIN32_ERROR v10;  // ebx
    HMENU v11;  // ebx
    Byte v20;  // eax
    unsigned int v12;  // 4125
    unsigned int v13;  // 4123
    unsigned int v14;  // 4123
    unsigned int v15;  // 4123
    unsigned int v16;  // 4123
    unsigned int v17;  // 4123
    enum WIN32_ERROR v18;  // eax
    Byte v19;  // eax
    int v0;  // [bp-0x24]
    int v1;  // [bp-0x20]
    int v2;  // [bp-0x1c]
    int v3;  // [bp-0x18]
    HKEY v4;  // [bp-0x14]
    unsigned int v5;  // [bp-0x10]
    enum REG_VALUE_TYPE v6;  // [bp-0xc], Other Possible Types: unsigned int
    char v7;  // [bp-0x8]
    Byte v8;  // [bp-0x4]

    v5 = 0x100;
    v10 = RegOpenKeyExA(0x80000001, g_428d68, 0, KEY_ALL_ACCESS, &v4);
    if (!v10)
    {
        v6 = 1;
        v10 = RegQueryValueExA(v4, g_428d6c, NULL, &v6, &g_4323f0, &v5);
        RegCloseKey(v4);
    }
    if (v10)
        GetCurrentDirectoryA(v5, &g_4323f0);
    sub_401000(0);
    if (!sub_40c330())
        return 0;
    g_43be7c = sub_40c6b0("KNJ_ALL.KNJ", &v7, 0);
    if (!g_43be7c)
        return 0;
    g_43c640 = sub_40c6b0("CHR_PAL.DAT", &v7, 0);
    if (!g_43c640)
        return 0;
    SetTimer(g_432384, 0x1, 80, NULL);
    sub_410880(v0, v1, v2, v3);
    v11 = GetMenu(g_432384);
    v12 = _ccall(5, g_43c648, 1, 0);
    CheckMenuItem(v11, 40021, 0xffffffff + (v12 & 1) & 8);
    v13 = _ccall(5, g_43b65c, 1, 0);
    CheckMenuItem(v11, 40022, 0xffffffff + (v13 & 1) & 8);
    v14 = _ccall(5, g_43c264, 1, 0);
    CheckMenuItem(v11, 40023, 0xffffffff + (v14 & 1) & 8);
    v15 = _ccall(5, g_43b650, 1, 0);
    CheckMenuItem(v11, 40024, 0xffffffff + (v15 & 1) & 8);
    v16 = _ccall(5, g_43b668, 1, 0);
    CheckMenuItem(v11, 40025, 0xffffffff + (v16 & 1) & 8);
    v17 = _ccall(5, g_43c638, 1, 0);
    CheckMenuItem(v11, 40026, 0xffffffff + (v17 & 1) & 8);
    sub_4147f0(v0, v1, v2);
    g_43ca30 = sub_41cbc0(0x3c00, "WEATHER BUF");
    g_43be6c = CreateSemaphoreA(NULL, 1, 1, "sWtr");
    g_43b658 = sub_408260(v0, v1, v2, v3);
    if (!RegOpenKeyExA(0x80000001, g_428d68, 0, KEY_ALL_ACCESS, &v4))
    {
        v6 = 4;
        v5 = 4;
        v18 = RegQueryValueExA(v4, g_428d90, NULL, &v6, &v8, &v5);
        RegCloseKey(v4);
        if (v18)
            goto LABEL_4030f7;
        v19 = v8;
    }
    else
    {
LABEL_4030f7:
        v19 = 3;
    }
    v20 = v19 + 40000;
    if (v20 < 40000)
    {
        return 1;
    }
    else if (v20 <= 40008)
    {
        if (v20 == 40003)
            return 1;
        SendMessageA(g_432384, 273, *(unsigned short *)&v20, NULL);
        wait_ticks(100);
        return 1;
    }
    else
    {
        return 1;
    }
}
