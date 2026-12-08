/* sub_40fb80 @ 0x40FB80 */
typedef struct ustruct_3 {
    int field_0;
    unsigned int field_4;
    int field_8;
    unsigned int field_c;
} ustruct_3;

typedef struct PALETTEENTRY {
    Byte peRed;
    Byte peGreen;
    Byte peBlue;
    Byte peFlags;
} PALETTEENTRY;

extern char g_436f87;
extern unsigned short g_43b628;
extern HPALETTE g_43bdf8;
extern struct_g_43c650 g_43c650;

void sub_40fb80(void)
{
    unsigned int v1;  // ecx
    unsigned int v2;  // ecx

    v1 = 0;
    do
    {
        v2 = _INSERT(v1, 0, (unsigned short)v1 + 1);
        memset(&(&g_43c650.peRed)[4 * (unsigned short)v1], 0, 3);
        v1 = v2;
    } while ((short)v1 < 236);
    AnimatePalette(g_43bdf8, 0, 236, &g_43c650.peRed);
    if (g_43b628 > 8)
        blit_back_to_front(NULL);
    g_436f87 = 0;
    return;
}
