/* sub_408a20 @ 0x408A20 */
typedef struct RGBQUAD {
    Byte rgbBlue;
    Byte rgbGreen;
    Byte rgbRed;
    Byte rgbReserved;
} RGBQUAD;

typedef struct BITMAPINFOHEADER {
    unsigned int biSize;
    int biWidth;
    int biHeight;
    unsigned short biPlanes;
    unsigned short biBitCount;
    unsigned int biCompression;
    unsigned int biSizeImage;
    int biXPelsPerMeter;
    int biYPelsPerMeter;
    unsigned int biClrUsed;
    unsigned int biClrImportant;
} BITMAPINFOHEADER;

typedef struct BITMAPINFO {
    BITMAPINFOHEADER bmiHeader;
    struct RGBQUAD *bmiColors;
} BITMAPINFO;

extern HWND g_432384;
extern unsigned short g_4324f2;
extern unsigned short g_4324f4;
extern void* g_4324fc;
extern int g_43487c;
extern char g_434d30;
extern char g_434d43;
extern char g_434d44;
extern unsigned short g_43b62a;
extern unsigned short g_43b62c;
extern unsigned short g_43b62e;
extern short g_43b640;
extern short g_43b642;
extern unsigned short g_43b652;
extern unsigned short g_43ba30;
extern HPALETTE g_43bdf8;
extern unsigned short g_43be70;
extern short g_43be90;
extern BITMAPINFO *g_43c62c;
extern unsigned short g_43ca08;

void sub_408a20(unsigned int a0)
{
    unsigned int v12;  // 4126
    int v13;  // eax
    int v22;  // eax
    int v23;  // eax
    int v24;  // eax
    int v25;  // eax
    int v26;  // eax
    int v27;  // eax
    int v28;  // eax
    unsigned int v29;  // 4109
    unsigned int v14;  // 4126
    unsigned int v16;  // 4121
    int v17;  // edi
    unsigned int v18;  // esi
    unsigned int v19;  // ebx
    int v20;  // ebp
    unsigned int v21;  // ecx
    unsigned int v0;  // [bp-0x60]
    int v1;  // [bp-0x5c]
    unsigned int v2;  // [bp-0x58]
    unsigned int v3;  // [bp-0x54]
    unsigned int v4;  // [bp-0x34]
    uint40_t v5;  // [bp-0x1d]
    unsigned int v6;  // [bp-0x18]
    HDC v7;  // [bp-0x14]
    unsigned int count;  // [bp-0x10]
    int v9;  // [bp-0xc]
    unsigned int i;  // [bp-0x8]
    unsigned int v11;  // [bp-0x4]

    if (!a0)
    {
        v12 = _ccall(5, g_43be70 - 1, 1, 0);
        v13 = (-(v12 & 1) & 0xfffffbc8) + 1200;
    }
    else
    {
        v14 = _ccall(5, g_43be70 - 1, 1, 0);
        v13 = (-(v14 & 1) & 0xfffff8f8) + 2000;
    }
    v9 = v13;
    g_43b62e = 1;
    v6 = g_434d30;
    if (g_434d30)
    {
        g_43b652 = 1;
        sub_4165d0();
    }
    v7 = (g_43ba30 == 40000 ? GetWindowDC(g_432384) : GetDC(g_432384));
    SelectPalette(v7, g_43bdf8, 0);
    RealizePalette(v7);
    g_43c62c = sub_41cdb0(g_43487c);
    *(char *)&v5 = 0xff;
    v16 = g_434d44;
    g_4324fc = &g_43c62c[24].bmiHeader.biHeight;
    if (!(char)v16)
    {
        *(char *)&v5 = g_434d43;
        v4 = (!a0 ? 24 : 40);
        se_load((!a0 ? 24 : 40));
        se_play(1, 0);
    }
    i = 1;
    count = GetTickCount();
    v17 = count;
    v18 = count;
    v19 = count;
    do
    {
        v20 = GetTickCount() - count;
        v11 = sub_403ff0();
        if (v9 < v20)
        {
            v21 = 0;
            i = 0;
        }
        else
        {
            v21 = (short)sub_41c9e0(v20 * 180 / v9);
        }
        switch (a0)
        {
        case 0:
            *(unsigned int *)((char *)&v5 + 1) = (int)(v21 * 160 + ((int)(v21 * 160) >> 31 & 0x7fff)) >> 15;
            v17 = (int)(v21 * 120 + ((int)(v21 * 120) >> 31 & 0x7fff)) >> 15;
            v18 = g_4324f2 - *(unsigned int *)((void*)&v5 + 1) * 2;
            v19 = g_4324f4 - v17 * 2;
            break;
        case 1:
            *(unsigned int *)((char *)&v5 + 1) = 0;
            v22 = (int)(v21 * 240 + ((int)(v21 * 240) >> 31 & 0x7fff)) >> 15;
            v19 = g_4324f4 - v22;
            v17 = v22;
            v18 = g_4324f2 + ((int)(-(v21 * 320) + ((int)(-(v21 * 320)) >> 31 & 0x7fff)) >> 15);
            break;
        case 2:
            *(unsigned int *)((char *)&v5 + 1) = (int)(v21 * 320 + ((int)(v21 * 320) >> 31 & 0x7fff)) >> 15;
            v18 = g_4324f2 - *(unsigned int *)((void*)&v5 + 1);
            v23 = (int)(v21 * 240 + ((int)(v21 * 240) >> 31 & 0x7fff)) >> 15;
            v19 = g_4324f4 - v23;
            v17 = v23;
            break;
        case 3:
            v24 = (int)(v21 * 320 + ((int)(v21 * 320) >> 31 & 0x7fff)) >> 15;
            v18 = g_4324f2 - v24;
            v25 = (int)(v21 * 240 + ((int)(v21 * 240) >> 31 & 0x7fff)) >> 15;
            v19 = g_4324f4 - v25;
            v17 = v25;
            *(int *)((char *)&v5 + 1) = v24 / 2;
            break;
        case 4:
            v26 = (int)(v21 * 320 + ((int)(v21 * 320) >> 31 & 0x7fff)) >> 15;
            v18 = g_4324f2 - v26;
            v19 = g_4324f4 + ((int)(-(v21 * 240) + ((int)(-(v21 * 240)) >> 31 & 0x7fff)) >> 15);
            v17 = 0;
            *(int *)((char *)&v5 + 1) = v26 / 2;
            break;
        case 5:
            v27 = (int)(v21 * 320 + ((int)(v21 * 320) >> 31 & 0x7fff)) >> 15;
            v18 = g_4324f2 - v27;
            v28 = (int)(v21 * 240 + ((int)(v21 * 240) >> 31 & 0x7fff)) >> 15;
            v19 = g_4324f4 - v28;
            *(int *)((char *)&v5 + 1) = v27 / 2;
            v17 = v28 / 2;
            break;
        }
        if (v6)
        {
            g_43ca08 = 1;
            g_434d30 = v6;
            sub_4165d0();
        }
        if (g_43ba30 == 40000)
        {
            v3 = g_43b62c;
            v2 = g_43b62a;
            v1 = g_43b640 + g_43be90;
            v0 = g_43b642;
        }
        else
        {
            v3 = g_43b62c;
            v2 = g_43b62a;
            v1 = 0;
            v0 = 0;
        }
        StretchDIBits(v7, v0, v1, v2, v3, *(unsigned int *)((void*)&v5 + 1), v17, v18, v19, g_4324fc, g_43c62c, DIB_PAL_COLORS, SRCCOPY);
        wait_since(v11, 2);
        if (v6)
        {
            g_43b652 = 1;
            g_434d30 = v6;
            sub_4165d0();
        }
    } while (i);
    sub_41cdd0(g_43487c);
    ReleaseDC(g_432384, v7);
    DrawMenuBar(g_432384);
    if (v6)
    {
        g_43ca08 = 1;
        g_434d30 = v6;
        sub_4165d0();
    }
    v29 = g_434d43;
    g_43b62e = 0;
    if ((char)v29 != 0xff)
    {
        sub_401af0();
        sub_401a90();
    }
    if (*(char *)&v5 != 0xff)
        se_load(*(char *)&v5);
    return;
}
