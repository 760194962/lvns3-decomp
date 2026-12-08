/* font_select @ 0x4147F0 -- load LVNS3_%02d.KNJ or KNJ_ALL.KNJ, save choice in the registry */
extern PSTR g_428d68;
extern PSTR g_428d8c;
extern int g_font_choice;
extern unsigned int g_font;

void font_select(void)
{
    int v6;  // esi
    unsigned int v7;  // eax
    char *v0;  // [bp-0x94]
    HKEY v1;  // [bp-0x8c]
    unsigned int v2;  // [bp-0x88]
    int v3;  // [bp-0x84]
    char v4;  // [bp-0x80]

    v6 = g_font_choice;
    if (g_font_choice)
    {
        if (g_font_choice > 7 || (str_format(&v4, "LVNS3_%02d.KNJ", g_font_choice), !file_exists(&v4)))
            v6 = 0;
        if (!v6)
            goto LABEL_414830;
        handle_free(&g_font);
        str_format(&v4, "LVNS3_%02d.KNJ", v6);
        v0 = &v2;
        v7 = file_load(&v4);
    }
    else
    {
LABEL_414830:
        handle_free(&g_font);
        v7 = pak_load("KNJ_ALL.KNJ", &v2, 0);
    }
    g_font = v7;
    g_font_choice = v6;
    if (!RegCreateKeyA(0x80000001, g_428d68, &v1))
    {
        v3 = g_font_choice;
        RegSetValueExA(v1, g_428d8c, 0, REG_DWORD_LITTLE_ENDIAN, &v3, 4);
        RegCloseKey(v1);
    }
    return;
}
