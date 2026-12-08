/* pal_set_black @ 0x40FB80 -- bytecode 71: set display palette to all black immediately (disp_state = 0) */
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

extern char g_disp_state;
extern unsigned short g_bpp;
extern HPALETTE g_hpal;
extern struct_g_43c650 g_pal_disp;

void pal_set_black(void)
{
    unsigned int v1;  // ecx
    unsigned int v2;  // ecx

    v1 = 0;
    do
    {
        v2 = _INSERT(v1, 0, (unsigned short)v1 + 1);
        memset(&(&g_pal_disp.peRed)[4 * (unsigned short)v1], 0, 3);
        v1 = v2;
    } while ((short)v1 < 236);
    AnimatePalette(g_hpal, 0, 236, &g_pal_disp.peRed);
    if (g_bpp > 8)
        blit_back_to_front(NULL);
    g_disp_state = 0;
    return;
}
