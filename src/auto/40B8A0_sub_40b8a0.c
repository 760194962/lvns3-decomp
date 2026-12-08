/* sub_40b8a0 @ 0x40B8A0 */
typedef struct st_40b8a0_0 {
    unsigned short field_0;
    char field_2;
    char padding_3[23];
    unsigned short field_1a;
} st_40b8a0_0;

typedef struct ustruct_5 {
    unsigned short field_0;
    char field_2;
    char padding_3[3];
    char field_6;
    char padding_7[15];
    unsigned short field_16;
    char padding_18[2];
    unsigned short field_1a;
} ustruct_5;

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
extern unsigned int g_43487c;
extern char g_43488d;
extern char g_43488e;
extern char g_434890;
extern char g_434891;
extern char g_434d30;
extern ustruct_5 g_434d32;
extern ustruct_5 g_434d3e;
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
extern unsigned int g_43be28;
extern unsigned int g_43be2c;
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

void sub_40b8a0(void)
{
    unsigned int v19;  // ebx
    int v20;  // edi
    unsigned int v29;  // ecx
    st_40b8a0_0 *node;  // eax
    int v21;  // esi
    int v22;  // edi
    int k;  // ecx
    int index;  // ecx
    int iter;  // eax
    char v26;  // 4113
    char v27;  // 4119
    unsigned int v28;  // eax
    unsigned int v0;  // [bp-0x54]
    int v1;  // [bp-0x50]
    unsigned int v2;  // [bp-0x4c]
    unsigned int v3;  // [bp-0x48]
    int v4;  // [bp-0x44]
    int v5;  // [bp-0x40]
    int v6;  // [bp-0x3c]
    int v7;  // [bp-0x38]
    unsigned int v8;  // [bp-0x28]
    int v9;  // [bp-0x24]
    int v10;  // [bp-0x20]
    int v11;  // [bp-0x1c]
    int v12;  // [bp-0x18]
    HDC v13;  // [bp-0x14]
    int v14;  // [bp-0x10]
    unsigned int i;  // [bp-0xc]
    unsigned int count;  // [bp-0x8]
    unsigned int v17;  // [bp-0x4]

    g_43b62e = 1;
    v19 = g_434d30;
    if (v19)
    {
        g_43b652 = 1;
        sub_4165d0(v9, v10, v11, v12);
    }
    v8 = g_432384;
    v13 = (g_43ba30 == 40000 ? g_440488 : g_4403f0)();
    SelectPalette(v13, g_43bdf8, 0);
    RealizePalette(v13);
    g_43c62c = sub_41cdb0(g_43487c);
    i = 1;
    g_4324fc = g_43c62c + 1064;
    count = GetTickCount();
    do
    {
        v20 = GetTickCount() - count;
        v17 = sub_403ff0();
        if (v20 > 1200)
        {
            i = 0;
            v20 = 1200;
        }
        v21 = v20 * 320 / 1200;
        v14 = v20 * 240 / 1200;
        v22 = g_43c624 * (1200 - v20) / 1200;
        if (g_43b628 <= 8)
        {
            sub_40f360(v22, 0);
        }
        else
        {
            k = 0;
            do
            {
                index = k + 4;
                (&g_43c64c)[index] = (int)(v22 * (&g_434890)[k]) / g_43c624;
                (&g_43c64d)[index] = (int)(v22 * (&g_43488d)[index]) / g_43c624;
                (&g_43c64e)[index] = (int)(v22 * (&g_43488e)[index]) / g_43c624;
                k = index;
            } while (k < 912);
            iter = 912;
            do
            {
                v26 = (&g_434891)[iter];
                (&g_43c650.peRed)[iter] = (&g_434890)[iter];
                iter += 4;
                v27 = (&g_43488e)[iter];
                (&g_43c64d)[iter] = v26;
                (&g_43c64e)[iter] = v27;
            } while (iter < 944);
            AnimatePalette(g_43bdf8, 0, 236, &g_43c650.peRed);
            SetPaletteEntries(g_43bdf8, 0, 236, &g_43c650.peRed);
        }
        v28 = g_43c62c;
        v29 = g_4324fc;
        if (v19)
        {
            g_43ca08 = 1;
            g_434d30 = v19;
            sub_4165d0();
            v28 = g_43c62c;
            v29 = g_4324fc;
        }
        if (g_43ba30 == 40000)
        {
            v7 = g_4324f4 - v14 * 2;
            v6 = g_4324f2 - v21 * 2;
            v5 = v14;
            v4 = v21;
            v3 = g_43b62c;
            v2 = g_43b62a;
            v1 = g_43b640 + g_43be90;
            v0 = g_43b642;
        }
        else
        {
            v7 = g_4324f4 - v14 * 2;
            v6 = g_4324f2 - v21 * 2;
            v5 = v14;
            v4 = v21;
            v3 = g_43b62c;
            v2 = g_43b62a;
            v1 = 0;
            v0 = 0;
        }
        StretchDIBits(v13, v0, v1, v2, v3, v4, v5, v6, v7, v29, v28, DIB_PAL_COLORS, SRCCOPY);
        wait_since(v17, 2);
        if (v19)
        {
            g_43b652 = 1;
            g_434d30 = v19;
            sub_4165d0();
        }
    } while (i);
    sub_41cdd0(g_43487c);
    ReleaseDC(g_432384, v13);
    sub_403c40(g_43487c);
    sub_403cb0(g_43b630);
    DrawMenuBar(g_432384);
    if (v19)
    {
        g_43ca08 = 1;
        g_434d30 = v19;
        sub_4165d0();
    }
    node = &g_434d32.field_0;
    g_43b62e = 0;
    do
    {
        node->field_0 = 0xffff;
        node = &node->field_2;
        node->field_1a = 0xffff;
    } while (node < &g_434d3e.field_0);
    g_43be2c = 0xffffffff;
    g_43be28 = 0xffffffff;
    return;
}
