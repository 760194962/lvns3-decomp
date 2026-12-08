/* font_scan @ 0x414920 -- which LVNS3_01..07.KNJ exist */
extern unsigned int g_font_present;
extern unsigned short g_4392dc;
extern char g_4392de;

void font_scan(unsigned int a0, unsigned int a1, unsigned int a2, unsigned int a3)
{
    int v1;  // ebx
    int i;  // esi
    char v0;  // [bp-0x104]

    v1 = 0;
    g_font_present = 0;
    g_4392dc = 0;
    g_4392de = 0;
    do
    {
        i = v1 + 1;
        str_format(&v0, "LVNS3_%02d.KNJ", i);
        *(v1 + (char *)&g_font_present) = file_exists(&v0);
        v1 = i;
    } while (i < 7);
    return;
}
