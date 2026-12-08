/* trans_in_30 @ 0x41C640 -- in 30 */
typedef struct PALETTEENTRY {
    Byte peRed;
    Byte peGreen;
    Byte peBlue;
    Byte peFlags;
} PALETTEENTRY;

extern unsigned int g_432384;
extern unsigned short g_4324f2;
extern unsigned short g_4324f4;
extern unsigned int g_4324fc;
extern int g_43487c;
extern char g_43488d;
extern char g_43488e;
extern char g_434890;
extern char g_434891;
extern char g_434d30;
extern unsigned short g_43b628;
extern unsigned short g_43b62a;
extern unsigned short g_43b62c;
extern unsigned short g_43b62e;
extern unsigned int g_43b630;
extern short g_43b640;
extern short g_43b642;
extern unsigned short g_43b652;
extern unsigned short g_43ba30;
extern HPALETTE g_43bdf8;
extern short g_43be90;
extern unsigned short g_43c624;
extern unsigned int g_43c62c;
extern char g_43c64c;
extern char g_43c64d;
extern char g_43c64e;
extern struct_g_43c650 g_43c650;
extern unsigned short g_43ca08;
extern unsigned int g_4403f0;
extern unsigned int g_440488;

void trans_in_30(void)
{
    unsigned int v15;  // ebx
    int v16;  // edi
    unsigned int v25;  // eax
    unsigned int v26;  // ecx
    unsigned int v17;  // esi
    int v18;  // esi
    int v19;  // edi
    int j;  // ecx
    int index;  // ecx
    int iter;  // eax
    char v23;  // 4113
    char v24;  // 4119
    unsigned int v0;  // [bp-0x54]
    int v1;  // [bp-0x50]
    unsigned int v2;  // [bp-0x4c]
    unsigned int v3;  // [bp-0x48]
    int v4;  // [bp-0x44]
    int v5;  // [bp-0x40]
    int v6;  // [bp-0x3c]
    int v7;  // [bp-0x38]
    unsigned int v8;  // [bp-0x28]
    HDC v9;  // [bp-0x14]
    int v10;  // [bp-0x10]
    unsigned int i;  // [bp-0xc]
    unsigned int count;  // [bp-0x8]
    unsigned int v13;  // [bp-0x4]

    sub_40fb80();
    sub_403d00(g_43487c, g_43b630);
    g_43b62e = 1;
    v15 = g_434d30;
    if (v15)
    {
        g_43b652 = 1;
        sub_4165d0();
    }
    v8 = g_432384;
    v9 = (g_43ba30 == 40000 ? g_440488 : g_4403f0)();
    SelectPalette(v9, g_43bdf8, 0);
    RealizePalette(v9);
    g_43c62c = sub_41cdb0(g_43487c);
    i = 1;
    g_4324fc = g_43c62c + 1064;
    count = GetTickCount();
    do
    {
        v16 = GetTickCount() - count;
        v13 = sub_403ff0();
        if (v16 > 1200)
        {
            i = 0;
            v16 = 1200;
        }
        v17 = 1200 - v16;
        v10 = v17 * 320 / 1200;
        v18 = v17 * 240 / 1200;
        v19 = g_43c624 * v16 / 1200;
        if (g_43b628 <= 8)
        {
            sub_40f360(v19, 0);
        }
        else
        {
            j = 0;
            do
            {
                index = j + 4;
                (&g_43c64c)[index] = (int)(v19 * (&g_434890)[j]) / g_43c624;
                (&g_43c64d)[index] = (int)(v19 * (&g_43488d)[index]) / g_43c624;
                (&g_43c64e)[index] = (int)(v19 * (&g_43488e)[index]) / g_43c624;
                j = index;
            } while (j < 912);
            iter = 912;
            do
            {
                v23 = (&g_434891)[iter];
                (&g_43c650.peRed)[iter] = (&g_434890)[iter];
                iter += 4;
                v24 = (&g_43488e)[iter];
                (&g_43c64d)[iter] = v23;
                (&g_43c64e)[iter] = v24;
            } while (iter < 944);
            AnimatePalette(g_43bdf8, 0, 236, &g_43c650.peRed);
            SetPaletteEntries(g_43bdf8, 0, 236, &g_43c650.peRed);
        }
        v25 = g_43c62c;
        v26 = g_4324fc;
        if (v15)
        {
            g_43ca08 = 1;
            g_434d30 = v15;
            sub_4165d0();
            v25 = g_43c62c;
            v26 = g_4324fc;
        }
        if (g_43ba30 == 40000)
        {
            v7 = g_4324f4 - v18 * 2;
            v6 = g_4324f2 - v10 * 2;
            v5 = v18;
            v4 = v10;
            v3 = g_43b62c;
            v2 = g_43b62a;
            v1 = g_43b640 + g_43be90;
            v0 = g_43b642;
        }
        else
        {
            v7 = g_4324f4 - v18 * 2;
            v6 = g_4324f2 - v10 * 2;
            v5 = v18;
            v4 = v10;
            v3 = g_43b62c;
            v2 = g_43b62a;
            v1 = 0;
            v0 = 0;
        }
        StretchDIBits(v9, v0, v1, v2, v3, v4, v5, v6, v7, v26, v25, DIB_PAL_COLORS, SRCCOPY);
        wait_since(v13, 2);
        if (v15)
        {
            g_43b652 = 1;
            g_434d30 = v15;
            sub_4165d0();
        }
    } while (i);
    sub_41cdd0(g_43487c);
    ReleaseDC(g_432384, v9);
    DrawMenuBar(g_432384);
    if (v15)
    {
        g_43ca08 = 1;
        g_434d30 = v15;
        sub_4165d0();
    }
    g_43b62e = 0;
    pal_restore();
    return;
}
