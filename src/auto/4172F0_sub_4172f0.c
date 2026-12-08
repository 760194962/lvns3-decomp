/* sub_4172f0 @ 0x4172F0 */
typedef struct RECT {
    int left;
    int top;
    int right;
    int bottom;
} RECT;

typedef struct DEVMODEA {
    Byte dmDeviceName[32];
    unsigned short dmSpecVersion;
    unsigned short dmDriverVersion;
    unsigned short dmSize;
    unsigned short dmDriverExtra;
    enum DEVMODE_FIELD_FLAGS dmFields;
    union {
        _Anonymous1_e__Struct Anonymous1;
        _Anonymous2_e__Struct Anonymous2;
    } Anonymous1;
    enum DEVMODE_COLOR dmColor;
    enum DEVMODE_DUPLEX dmDuplex;
    short dmYResolution;
    enum DEVMODE_TRUETYPE_OPTION dmTTOption;
    enum DEVMODE_COLLATE dmCollate;
    Byte dmFormName[32];
    unsigned short dmLogPixels;
    unsigned int dmBitsPerPel;
    unsigned int dmPelsWidth;
    unsigned int dmPelsHeight;
    union {
        unsigned int dmDisplayFlags;
        unsigned int dmNup;
    } Anonymous2;
    unsigned int dmDisplayFrequency;
    unsigned int dmICMMethod;
    unsigned int dmICMIntent;
    unsigned int dmMediaType;
    unsigned int dmDitherType;
    unsigned int dmReserved1;
    unsigned int dmReserved2;
    unsigned int dmPanningWidth;
    unsigned int dmPanningHeight;
} DEVMODEA;

typedef struct _Anonymous2_e__Struct {
    unsigned int TlNumberOfBuffers;
    unsigned int TlMinimumBuffers;
    unsigned int TlMaximumBuffers;
    unsigned int TlFreeBuffers;
    unsigned int TlBufferSize;
    unsigned int TlEventsLost;
    unsigned int TlLoggerThreadId;
    unsigned int TlBuffersWritten;
    unsigned int TlLogHandle;
    PWSTR TlLogFileName;
} _Anonymous2_e__Struct;

typedef struct _Anonymous1_e__Struct {
    unsigned int PdlAutoNameInterval;
    unsigned int PdlAutoNameUnits;
    PWSTR PdlCommandFilename;
    PWSTR PdlCounterList;
    unsigned int PdlAutoNameFormat;
    unsigned int PdlSampleInterval;
    FILETIME PdlLogStartTime;
    FILETIME PdlLogEndTime;
} _Anonymous1_e__Struct;

typedef struct PAINTSTRUCT {
    HDC hdc;
    int fErase;
    RECT rcPaint;
    int fRestore;
    int fIncUpdate;
    Byte rgbReserved[32];
} PAINTSTRUCT;

typedef struct FILETIME {
    unsigned int dwLowDateTime;
    unsigned int dwHighDateTime;
} FILETIME;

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

typedef struct st_4172f0_0 {
    unsigned int field_0;
} st_4172f0_0;

typedef struct st_4172f0_1 {
    unsigned short field_0;
} st_4172f0_1;

extern short g_401474[];
extern short g_401476[];
extern short g_428578;
extern short g_428598;
extern PSTR g_42859c;
extern PSTR g_4285a0;
extern char g_4285b8;
extern PSTR g_429db8;
extern unsigned int g_429dbc;
extern unsigned int g_429dc0;
extern Byte g_429f70;
extern enum WINDOW_STYLE g_432358;
extern unsigned short g_43235c;
extern unsigned short g_43236a;
extern void g_43236c;
extern unsigned short g_43236e;
extern HWND g_432384;
extern unsigned short g_432388;
extern unsigned short g_43238a;
extern unsigned short g_4324f0;
extern unsigned short g_4324f2;
extern unsigned short g_4324f4;
extern unsigned short g_4324f6;
extern void* g_4324fc;
extern int g_43487c;
extern char g_434890;
extern char g_434d30;
extern char g_434d42;
extern char g_434d44;
extern unsigned short g_434d46;
extern unsigned short g_434d48;
extern short g_436f88;
extern unsigned short g_43b624;
extern void g_43b626;
extern unsigned short g_43b628;
extern unsigned short g_43b62a;
extern unsigned short g_43b62c;
extern unsigned short g_43b62e;
extern int g_43b630;
extern short g_43b640;
extern short g_43b642;
extern char g_43b644;
extern unsigned short g_43b650;
extern unsigned short g_43b65c;
extern unsigned short g_43b660;
extern unsigned short g_43b668;
extern unsigned int g_43b66c;
extern unsigned short g_43ba30;
extern HPALETTE g_43bdf8;
extern unsigned short g_43bdfc;
extern unsigned int g_43be00;
extern unsigned int g_43be04;
extern unsigned int g_43be08;
extern unsigned short g_43be0c;
extern unsigned short g_43be0e;
extern unsigned int g_43be10;
extern unsigned int g_43be14;
extern unsigned int g_43be18;
extern unsigned int g_43be1c;
extern unsigned int g_43be20;
extern unsigned int g_43be24;
extern unsigned int g_43be40;
extern unsigned int g_43be44;
extern unsigned int g_43be48;
extern unsigned short g_43be4c;
extern unsigned short g_43be4e;
extern unsigned int g_43be50;
extern unsigned int g_43be54;
extern unsigned int g_43be58;
extern unsigned int g_43be5c;
extern unsigned int g_43be60;
extern unsigned int g_43be64;
extern unsigned short g_43be70;
extern unsigned short g_43be84;
extern st_4172f0_1 *g_43be88;
extern unsigned int g_43be8c;
extern short g_43be90;
extern unsigned int g_43c25c;
extern st_4172f0_0 *g_43c260;
extern unsigned short g_43c264;
extern unsigned short g_43c624;
extern st_4172f0_0 *g_43c628;
extern BITMAPINFO *g_43c62c;
extern unsigned short g_43c634;
extern unsigned short g_43c638;
extern unsigned short g_43c63a;
extern st_4172f0_1 *g_43c63c;
extern unsigned short g_43c648;
extern char g_43c650;
extern unsigned short g_43ca00;
extern unsigned int g_43ca04;
extern unsigned short g_43ca0a;
extern unsigned int g_43ca38;

LRESULT sub_4172f0(unsigned int a0, unsigned int a1, WPARAM a2, unsigned int a3)
{
    HDC v8;  // ebx
    unsigned short v9;  // ax
    unsigned int *v18;  // esi
    unsigned int *iter;  // edi
    unsigned int v20;  // ecx
    unsigned int v21;  // eax
    int v22;  // eax
    unsigned int v23;  // eax
    unsigned int v24;  // eax
    unsigned int *v25;  // esi
    unsigned int *node;  // edi
    unsigned int v27;  // ecx
    HGLOBAL v10;  // esi
    unsigned int v28;  // eax
    int v29;  // eax
    int index;  // eax
    unsigned int v31;  // eax
    int v32;  // eax
    enum ENUM_DISPLAY_SETTINGS_MODE v33;  // esi
    HMENU v34;  // edi
    unsigned int v35;  // esi
    short *v36;  // ebp
    unsigned int v37;  // ebp
    unsigned short *v11;  // eax
    unsigned int v38;  // ebp
    unsigned int v39;  // eax
    unsigned int v40;  // edx
    short *v41;  // edi
    unsigned int v42;  // eax
    unsigned int v43;  // ecx
    unsigned short v44;  // ax
    unsigned int v45;  // 4110
    unsigned int v46;  // edi
    short *v47;  // ebp
    unsigned short *v12;  // edi
    HMENU v48;  // ebx
    unsigned int v49;  // edi
    HDC v50;  // esi
    LRESULT v51;  // esi
    unsigned int v53;  // ebx
    unsigned int v54;  // ebx
    int v55;  // eax
    int v56;  // eax
    unsigned int v57;  // esi
    int idx;  // ebp
    int v58;  // eax
    int v59;  // eax
    int v60;  // eax
    HMENU v61;  // eax
    unsigned int v62;  // edi
    unsigned int v63;  // edi
    HMENU v64;  // edi
    unsigned int v65;  // eax
    unsigned int v66;  // ebx
    unsigned int v67;  // ebp
    unsigned int v14;  // eax
    unsigned int v68;  // ebp
    int v69;  // esi
    int v70;  // ebp
    int v71;  // esi
    int v72;  // ebp
    unsigned int v73;  // ebp
    unsigned int v74;  // ebp
    int v75;  // esi
    int v76;  // ebp
    int v77;  // esi
    int v15;  // eax
    int v78;  // ebp
    unsigned short v79;  // di
    HMENU v80;  // eax
    unsigned short v81;  // si
    unsigned short v82;  // di
    HMENU v83;  // eax
    unsigned short v84;  // si
    unsigned int v85;  // eax
    unsigned int v86;  // 4110
    int v87;  // eax
    unsigned int v16;  // eax
    int v88;  // ecx
    HMENU v89;  // eax
    HMENU v90;  // eax
    HMENU v91;  // esi
    HMENU v92;  // eax
    enum MESSAGEBOX_RESULT v93;  // esi
    enum MESSAGEBOX_RESULT v94;  // esi
    unsigned int v95;  // eax
    unsigned int v96;  // 4134
    unsigned int v97;  // eax
    unsigned int v17;  // eax
    unsigned int v98;  // 4134
    unsigned int v99;  // eax
    unsigned int v100;  // 4134
    HDC v101;  // esi
    HDC v102;  // esi
    enum MENU_ITEM_FLAGS v0;  // [bp-0x118], Other Possible Types: unsigned int
    unsigned int v1;  // [bp-0x104]
    unsigned int v2;  // [bp-0x100]
    RECT v3;  // [bp-0xfc], Other Possible Types: unsigned int (32 bits)[4]
    RECT v4;  // [bp-0xec]
    PAINTSTRUCT v6;  // [bp-0xdc]
    DEVMODEA v7;  // [bp-0x9c]

    g_432384 = a0;
    if (a1 <= 15)
    {
        if (a1 != 15)
        {
            switch (a1)
            {
            case 1:
                v8 = GetDC(a0);
                v9 = GetDeviceCaps(v8, 12);
                g_43c624 = 0x100;
                g_43b628 = v9;
                v10 = LocalAlloc(GMEM_MOVEABLE, 0x1da0);
                v11 = LocalLock(v10);
                *v11 = 0x300;
                v12 = v11;
                v12[1] = 236;
                sub_4039e0(v12 + 2, &g_4285b8);
                sub_4039e0(&g_434890, &g_4285b8);
                sub_4039e0(&g_43c650, &g_4285b8);
                idx = 0;
                g_43bdf8 = CreatePalette(v12);
                SetPaletteEntries(g_43bdf8, 0, 236, &g_43c650);
                LocalUnlock(v10);
                LocalFree(v10);
                g_43be40 = 40;
                g_43be50 = 0;
                g_43be44 = g_4324f2;
                v14 = g_4324f2 * 8;
                g_43be48 = g_4324f4;
                g_43be4c = 1;
                g_43be4e = 8;
                v15 = ((int)(v14 + ((int)(v14) >> 31 & 7)) >> 3) + 3;
                g_43be58 = 0;
                g_43be5c = 0;
                g_43be60 = 0;
                v16 = g_4324f4 * ((int)(v15 + (v15 >> 31 & 3)) >> 2);
                g_43be64 = 0;
                g_43be54 = v16 * 4;
                g_43487c = sub_41cbc0(v16 * 4 + 3624, "VmemDIB");
                v17 = sub_41cdb0(g_43487c);
                g_43c260 = v17;
                v18 = &g_43be40;
                g_43c62c = v17;
                iter = g_43c260;
                v20 = 10;
                g_43c63c = v17 + 40;
                for (g_4324fc = g_43c260 + 266; v20; v18 += 1)
                {
                    v20 -= 1;
                    *iter = *v18;
                    iter += 1;
                }
                g_43be00 = 40;
                g_43be10 = 0;
                g_43be04 = g_4324f2;
                v21 = g_4324f2 * 8;
                g_43be08 = g_4324f4;
                g_43be0c = 1;
                g_43be0e = 8;
                v22 = ((int)(v21 + ((int)(v21) >> 31 & 7)) >> 3) + 3;
                g_43be18 = 0;
                g_43be1c = 0;
                v23 = g_4324f4 * ((int)(v22 + (v22 >> 31 & 3)) >> 2);
                g_43be20 = 0;
                g_43be24 = 0;
                g_43be14 = v23 * 4;
                g_43b630 = sub_41cbc0(v23 * 4 + 3624, "VbufDIB");
                v24 = sub_41cdb0(g_43b630);
                g_43c628 = v24;
                v25 = &g_43be00;
                g_43be8c = v24;
                node = g_43c628;
                v27 = 10;
                g_43be88 = v24 + 40;
                for (g_43b66c = g_43c628 + 266; v27; v25 += 1)
                {
                    v27 -= 1;
                    *node = *v25;
                    node += 1;
                }
                do
                {
                    *(unsigned short *)&g_43c63c[idx] = idx;
                    idx += 1;
                } while (idx < 236);
                if (idx < 0x100)
                {
                    v28 = idx * 2;
                    do
                    {
                        v28 += 2;
                        *(unsigned short *)((char *)g_43c63c + v28 - 2) = 0;
                    } while ((int)v28 < 0x200);
                }
                v29 = 0;
                do
                {
                    v29 += 1;
                    *((char *)g_4324fc + v29 - 1) = 228;
                } while (v29 < 0x4b000);
                index = 0;
                do
                {
                    *(unsigned short *)&g_43be88[index] = index;
                    index += 1;
                } while (index < 236);
                if (index < 0x100)
                {
                    v31 = index * 2;
                    do
                    {
                        v31 += 2;
                        *(unsigned short *)((char *)g_43be88 + v31 - 2) = 0;
                    } while ((int)v31 < 0x200);
                }
                v32 = 0;
                do
                {
                    v32 += 1;
                    *(char *)(g_43b66c + v32 - 1) = 228;
                } while (v32 < 0x4b000);
                sub_41cdd0(g_43b630);
                sub_41cdd0(g_43487c);
                v33 = 0;
                v34 = GetMenu(g_432384);
                while (1)
                {
                    if (!EnumDisplaySettingsA(NULL, v33, &v7))
                    {
                        v0 = 3;
                        break;
                    }
                    else if (*(unsigned int *)((void*)&v7 + 108) != 640 || *(unsigned int *)((void*)&v7 + 112) != 480)
                    {
                        v33 += 1;
                    }
                    else
                    {
                        v0 = MF_UNHILITE;
                        break;
                    }
                }
                v35 = 0;
                v36 = &g_428578;
                EnableMenuItem(v34, 40000, v0);
                do
                {
                    if (*v36 > g_432388 || v36[1] > g_43238a)
                        EnableMenuItem(v34, v35 + 40001, 3);
                    v36 += 2;
                    v35 += 1;
                } while (v36 < &g_428598);
                v37 = 40000;
                EnableMenuItem(v34, 40030, 3);
                g_43ba30 = 40003;
                do
                {
                    v0 = (g_43ba30 == v37 ? 8 : 0);
                    v38 = v37 + 1;
                    CheckMenuItem(v34, v37, (g_43ba30 == v37 ? 8 : 0));
                    v37 += 1;
                } while ((int)v37 <= 40008);
                g_43ca04 = 0;
                ReleaseDC(g_432384, v8);
                InvalidateRect(g_432384, NULL, 0);
                return NULL;
            case 2:
LABEL_418af4:
                sub_403530(NULL);
                break;
            case 3:
                SetPaletteEntries(g_43bdf8, 0, 236, &g_43c650);
                InvalidateRect(g_432384, NULL, 0);
                return DefWindowProcA(g_432384, a1, a2, a3);
            case 4:
LABEL_4173cc:
                return DefWindowProcA(a0, a1, a2, a3);
            case 5:
                if (g_43ba30 != 40000)
                {
                    v39 = a3;
                    v40 = 0;
                    g_43b62a = v39;
                    v41 = &g_428578;
                    g_43ba30 = 40009;
                    g_43b62c = v39 >> 16;
                    do
                    {
                        if (*v41 == g_43b62a && v41[1] == g_43b62c)
                            g_43ba30 = v40 - 25535;
                        v41 += 2;
                        v40 += 1;
                    } while (v41 < &g_428598);
                }
                InvalidateRect(a0, NULL, 0);
                return NULL;
            case 6:
                if (g_43ca04 == IDOK)
                {
                    g_43ca04 = 0;
                    PostMessageA(a0, 126, NULL, NULL);
                }
                g_429dbc = 1;
                *(unsigned short *)&g_43236c = 0;
                SetPaletteEntries(g_43bdf8, 0, 236, &g_43c650);
                InvalidateRect(g_432384, NULL, 0);
                return DefWindowProcA(g_432384, a1, a2, a3);
            default:
                goto LABEL_4173cc;
            }
        }
        else
        {
            v4.top = 480;
            GetUpdateRect(a0, &v4, 0);
            BeginPaint(g_432384, &v6);
            if (g_43b628 > 8)
                SetPaletteEntries(g_43bdf8, 0, 236, &g_43c650);
            SelectPalette(v6.hdc, g_43bdf8, 0);
            RealizePalette(v6.hdc);
            if (g_43ba30 == 40000)
            {
                if (g_43b624 != 1 && g_436f88 > v4.top)
                    DrawMenuBar(g_432384);
                v42 = sub_41cdb0(g_43487c);
                v43 = 480 - g_436f88;
                g_43c62c = v42;
                g_4324fc = &g_43c62c[24].bmiHeader.biHeight;
                SetDIBitsToDevice(v6.hdc, 0, 0, 640, v43, 0, 0, 0, v43, g_4324fc, g_43c62c, DIB_PAL_COLORS);
            }
            else if (g_43ba30 == 40003)
            {
                g_43c62c = sub_41cdb0(g_43487c);
                g_4324fc = &g_43c62c[24].bmiHeader.biHeight;
                SetDIBitsToDevice(v6.hdc, 0, 0, g_4324f2, g_4324f4, 0, 0, 0, g_4324f4, g_4324fc, g_43c62c, DIB_PAL_COLORS);
            }
            else
            {
                SetStretchBltMode(v6.hdc, STRETCH_DELETESCANS);
                g_43c62c = sub_41cdb0(g_43487c);
                g_4324fc = &g_43c62c[24].bmiHeader.biHeight;
                StretchDIBits(v6.hdc, 0, 0, g_43b62a, g_43b62c, 0, 0, g_4324f2, g_4324f4, g_4324fc, g_43c62c, DIB_PAL_COLORS, SRCCOPY);
            }
            sub_41cdd0(g_43487c);
            EndPaint(g_432384, &v6);
            g_43c25c = 1;
            return NULL;
        }
    }
    else
    {
        if (a1 <= 126)
        {
            if (a1 == 126)
            {
                if (IsIconic(a0) != IDOK)
                {
                    g_43b642 = GetSystemMetrics(SM_CXFIXEDFRAME);
                    g_43b640 = GetSystemMetrics(SM_CYFIXEDFRAME);
                    g_436f88 = GetSystemMetrics(SM_CYMENU);
                    g_43be90 = GetSystemMetrics(SM_CYCAPTION);
                    g_43238a = GetSystemMetrics(SM_CYSCREEN);
                    v44 = GetSystemMetrics(SM_CXSCREEN);
                    v45 = g_43ba30;
                    g_432388 = v44;
                    if ((unsigned short)v45 != 40000)
                    {
                        v46 = 0;
                        v47 = &g_428578;
                        v48 = GetMenu(g_432384);
                        do
                        {
                            if (*v47 <= g_432388 && v47[1] <= g_43238a)
                                v0 = MF_UNHILITE;
                            else
                                v0 = 3;
                            v47 += 2;
                            v49 = v46 + 1;
                            EnableMenuItem(v48, v46 + 40001, v0);
                            v46 += 1;
                        } while (v47 < &g_428598);
                        if (g_43c63a == 40009)
                            SendMessageA(a0, 273, 0x9c43, NULL);
                    }
                }
                else
                {
                    g_43ca04 = 1;
                }
                return DefWindowProcA(g_432384, a1, a2, a3);
            }
            else if (a1 == 28)
            {
                *(unsigned short *)&g_43236c = 0;
                if (g_43ba30 != 40000 || a2)
                    return DefWindowProcA(g_432384, a1, a2, a3);
                SendMessageA(a0, 273, 0x9c43, NULL);
                return DefWindowProcA(g_432384, a1, a2, a3);
            }
        }
        else
        {
            if (a1 <= 273)
            {
                if (a1 == 273)
                {
                    v53 = a2 & 0xffff;
                    switch (v53)
                    {
                    case 40000:
                        if (g_43ba30 != 40000)
                        {
                            *(unsigned int *)&v7.dmFormName[14] = 640;
                            *(unsigned int *)&v7.dmFormName[18] = 480;
                            *(unsigned int *)&v7.dmFields = 0x180000;
                            v7.dmSize = 156;
                            v7.dmDriverExtra = 0;
                            g_43c63a = g_43ba30;
                            g_43ba30 = 40000;
                            if (!ChangeDisplaySettingsA(&v7, 0))
                            {
                                WINNLSEnableIME(NULL, 0);
                                if (IsZoomed(g_432384) == IDOK)
                                    ShowWindow(g_432384, SW_NORMAL);
                                SetWindowPos(g_432384, 0xffffffff, 0, 0, 0, 0, 3);
                                v54 = GetSystemMetrics(SM_CXFIXEDFRAME) * 2 + 640;
                                v55 = GetSystemMetrics(SM_CYFIXEDFRAME);
                                v56 = GetSystemMetrics(SM_CYCAPTION);
                                v57 = v55 * 2 + 480 + v56 + GetSystemMetrics(SM_CYMENU);
                                sub_403a70(v3, 0, 0, v54, v57);
                                g_43b62a = 640;
                                g_43b62c = 480;
                                v58 = GetSystemMetrics(SM_CYCAPTION);
                                v59 = GetSystemMetrics(SM_CYFIXEDFRAME);
                                v60 = GetSystemMetrics(SM_CXFIXEDFRAME);
                                MoveWindow(g_432384, -v60, -(v58 + v59), v54, v57, 1);
                                InvalidateRect(g_432384, NULL, 0);
                                g_43b624 = 0;
                                v61 = GetMenu(g_432384);
                                v62 = 40000;
                                do
                                {
                                    v0 = (g_43ba30 == v62 ? 8 : 0);
                                    v63 = v62 + 1;
                                    CheckMenuItem(v61, v62, (g_43ba30 == v62 ? 8 : 0));
                                    v62 += 1;
                                } while ((int)v62 <= 40008);
                                sub_407210();
                                ShowCursor(0);
                            }
                            else
                            {
                                g_43ba30 = g_43c63a;
                            }
                            g_43c63a = 40009;
                            break;
                        }
                        break;
                    case 40001: case 40002: case 40003: case 40004: case 40005: case 40006: case 40007: case 40008:
                        if (g_43ba30 != (unsigned short)a2)
                        {
                            v64 = GetMenu(a0);
                            if (g_43ba30 == 40000)
                            {
                                WINNLSEnableIME(NULL, 1);
                                CheckMenuItem(v64, 40000, 0);
                                g_43c63a = (unsigned short)a2;
                                g_43ba30 = 40009;
                                SetWindowPos(g_432384, 0xfffffffe, 0, 0, 0, 0, 3);
                                ChangeDisplaySettingsA(NULL, 0);
                                g_43ba30 = 40003;
                                g_43c63a = 40009;
                                ShowCursor(1);
                            }
                            v65 = v53 * 4;
                            v66 = *(short *)(v65 + (char *)&g_401474[0]);
                            v1 = *(short *)(v65 + (char *)&g_401476[0]);
                            v2 = v1;
                            if (g_432388 >= (int)v66 && g_43238a >= (int)v1)
                            {
                                if (g_43ba30 != (unsigned short)a2)
                                {
                                    g_43b62a = 0;
                                    v67 = 40000;
                                    g_43b62c = 0;
                                    g_43ba30 = (unsigned short)a2;
                                    do
                                    {
                                        v0 = (g_43ba30 == v67 ? 8 : 0);
                                        v68 = v67 + 1;
                                        CheckMenuItem(v64, v67, (g_43ba30 == v67 ? 8 : 0));
                                        v67 += 1;
                                    } while ((int)v67 <= 40008);
                                    sub_403a70(v3, 0, 0, v66, v1);
                                    AdjustWindowRect(v3, g_432358, 1);
                                    v69 = v3.right - v3.left;
                                    v70 = v3.bottom - v3.top;
                                    MoveWindow(g_432384, (int)(g_432388 - v69) / 2, (int)(g_43238a - v70) / 2, v69, v70, 1);
                                    do
                                    { } while (!g_43b62a && !g_43b62c);
                                    if (g_43b62a != v66 || g_43b62c != v2)
                                    {
                                        g_43ba30 = (unsigned short)a2;
                                        v71 = v69 - g_43b62a + v66;
                                        v72 = v70 - g_43b62c + v2;
                                        MoveWindow(g_432384, (int)(g_432388 - v71) / 2, (int)(g_43238a - v72) / 2, v71, v72, 1);
                                    }
                                    DrawMenuBar(g_432384);
                                    InvalidateRect(g_432384, NULL, 0);
                                    sub_407210();
                                    break;
                                }
                                else
                                {
                                    v73 = 40000;
                                    do
                                    {
                                        v0 = (g_43ba30 == v73 ? 8 : 0);
                                        v74 = v73 + 1;
                                        CheckMenuItem(v64, v73, (g_43ba30 == v73 ? 8 : 0));
                                        v73 += 1;
                                    } while ((int)v73 <= 40008);
                                    sub_403a70(v3, 0, 0, v66, v1);
                                    AdjustWindowRect(&v3, g_432358, 1);
                                    v75 = v3.right - v3.left;
                                    v76 = v3.bottom - v3.top;
                                    MoveWindow(g_432384, (int)(g_432388 - v75) / 2, (int)(g_43238a - v76) / 2, v75, v76, 1);
                                    if (g_43b62a != v66 || g_43b62c != v2)
                                    {
                                        g_43ba30 = (unsigned short)a2;
                                        v77 = v75 - g_43b62a + v66;
                                        v78 = v76 - g_43b62c + v2;
                                        MoveWindow(g_432384, (int)(g_432388 - v77) / 2, (int)(g_43238a - v78) / 2, v77, v78, 1);
                                    }
                                    DrawMenuBar(g_432384);
                                    InvalidateRect(g_432384, NULL, 0);
                                }
                            }
                            sub_407210();
                            break;
                        }
                        break;
                    case 40021:
                        if (!g_43ca0a)
                        {
                            v79 = g_43c648;
                            g_43ca0a = g_43ca0a + 1;
                            v80 = GetMenu(a0);
                            if (g_43c648)
                            {
                                g_43c648 = 0;
                                v0 = 0;
                            }
                            else
                            {
                                g_43c648 = 1;
                                v0 = 8;
                            }
                            CheckMenuItem(v80, 40021, v0);
                            v81 = g_43c648;
                            sub_407210();
                            if (g_43c648 != v79)
                            {
                                g_43c648 = v79;
                                cd_stop();
                                g_43c648 = v81;
                                v0 = 1;
                                cd_play(g_434d42);
                            }
                            g_43ca0a = g_43ca0a - 1;
                            break;
                        }
                        break;
                    case 40022:
                        if (!g_43ca0a)
                        {
                            v82 = g_43b65c;
                            g_43ca0a = g_43ca0a + 1;
                            v83 = GetMenu(a0);
                            if (g_43b65c)
                            {
                                g_43b65c = 0;
                                v0 = 0;
                            }
                            else
                            {
                                g_43b65c = 1;
                                v0 = 8;
                            }
                            CheckMenuItem(v83, 40022, v0);
                            v84 = g_43b65c;
                            sub_407210();
                            if (g_43b65c != v82)
                            {
                                g_43b65c = v82;
                                v85 = (unsigned int)sub_401930();
                                v86 = g_434d46;
                                g_43b65c = v84;
                                if ((unsigned short)v86 != 1)
                                {
                                    v87 = _INSERT(v85, 0, g_434d48);
                                    *(unsigned short *)&v88 = g_434d46;
                                    se_play(v88, v87);
                                }
                            }
                            g_43ca0a = g_43ca0a - 1;
                            break;
                        }
                        break;
                    case 40023:
                        v89 = GetMenu(a0);
                        if (g_43c264)
                        {
                            g_43c264 = 0;
                            CheckMenuItem(v89, 40023, 0);
                            sub_407210();
                            break;
                        }
                        else
                        {
                            g_43c264 = 1;
                            CheckMenuItem(v89, 40023, 8);
                            sub_407210();
                            break;
                        }
                    case 40024:
                        v90 = GetMenu(a0);
                        if (g_43b650)
                        {
                            g_43b650 = 0;
                            CheckMenuItem(v90, 40024, 0);
                            sub_407210();
                            break;
                        }
                        else
                        {
                            g_43b650 = 1;
                            CheckMenuItem(v90, 40024, 8);
                            sub_407210();
                            break;
                        }
                    case 40025:
                        if (!g_43b62e)
                        {
                            v91 = GetMenu(a0);
                            if (g_43b668)
                            {
                                sub_416570();
                                g_434d30 = g_434d30;
                                g_43b668 = 0;
                                CheckMenuItem(v91, 40025, 0);
                                sub_407210();
                                break;
                            }
                            else
                            {
                                g_43b668 = 1;
                                CheckMenuItem(v91, 40025, 8);
                                sub_407210();
                                break;
                            }
                        }
                        break;
                    case 40026:
                        v92 = GetMenu(a0);
                        if (g_43c638)
                        {
                            g_43c638 = 0;
                            CheckMenuItem(v92, 40026, 0);
                            sub_407210();
                            break;
                        }
                        else
                        {
                            g_43c638 = 1;
                            CheckMenuItem(v92, 40026, 8);
                            sub_407210();
                            break;
                        }
                    case 40030:
                        if (g_43be84 == 4 && g_43bdfc == 1)
                        {
                            g_43be70 = 1;
                            break;
                        }
                        break;
                    case 40040:
                        WinHelpA(a0, "LVNS3HLP.HLP", 0x101, NULL);
                        break;
                    case 40041:
                        WinHelpA(a0, NULL, 4, NULL);
                        break;
                    case 40042:
                        g_43ca38 = 1;
                        ShowCursor(1);
                        MessageBoxA(g_432384, g_429db8, g_4285a0, MB_ICONINFORMATION);
                        ShowCursor(0);
                        g_43ca38 = 0;
                        break;
                    case 40050:
                        g_43ca38 = 1;
                        ShowCursor(1);
                        v93 = MessageBoxA(g_432384, &g_429f70, g_42859c, 33);
                        ShowCursor(0);
                        g_43ca38 = 0;
                        if (v93 != IDOK)
                        {
                            if (v93 == IDCANCEL)
                            {
                                g_43ca38 = 0;
                                break;
                            }
                        }
                        else
                        {
                            g_43ca38 = 1;
                            goto LABEL_418af4;
                        }
                        break;
                    default:
                        break;
                    }
                }
                else if (a1 == 132)
                {
                    v51 = DefWindowProcA(a0, a1, a2, a3);
                    if (g_43ba30 == 40000)
                    {
                        if (v51 == IDOK)
                        {
                            g_429dc0 = 1;
                            if (g_43b624 == 1)
                            {
                                ShowCursor(0);
                                SetCursor(LoadCursorA(NULL, "MAX_CURSOR"));
                                g_43b624 = 0;
                                DrawMenuBar(g_432384);
                                return 0x1;
                            }
                        }
                        else
                        {
                            *(unsigned short *)&g_43236c = 0;
                            g_429dc0 = 0;
                            if (!g_43b624)
                            {
                                ShowCursor(1);
                                g_43b624 = 1;
                                DrawMenuBar(g_432384);
                                return v51;
                            }
                        }
                    }
                    else
                    {
                        if (v51 == IDOK)
                        {
                            g_429dc0 = 1;
                            return 0x1;
                        }
                        *(unsigned short *)&g_43236c = 0;
                        g_429dc0 = 0;
                    }
                    return v51;
                }
                else if (a1 == 133)
                {
                    if (g_43ba30 != 40000 || g_43b624)
                        return DefWindowProcA(a0, a1, a2, a3);
                    v50 = GetWindowDC(a0);
                    SelectPalette(v50, g_43bdf8, 0);
                    RealizePalette(v50);
                    SetDIBitsToDevice(v50, g_43b642, g_43b640 + g_43be90, 640, g_436f88, 0, 480 - g_436f88, 0, 480, g_4324fc, g_43c62c, DIB_PAL_COLORS);
                    ReleaseDC(g_432384, v50);
                    return NULL;
                    return DefWindowProcA(a0, a1, a2, a3);
                }
            }
            else
            {
                if (a1 <= 287)
                {
                    if (a1 == 287)
                    {
                        if (g_43ba30 != 40000 || g_43b624)
                            return DefWindowProcA(g_432384, a1, a2, a3);
                        g_43b624 = 1;
                        ShowCursor(1);
                        DrawMenuBar(g_432384);
                        return DefWindowProcA(g_432384, a1, a2, a3);
                    }
                    if (a1 != 274)
                    {
                        if (a1 == 275)
                        {
                            g_43b660 = g_43b660 + 1;
                            if (g_43c634 > 0)
                                g_43c634 = g_43c634 - 1;
                            if (g_43235c > 0)
                                g_43235c = g_43235c - 1;
                            if (g_43ca00 > 0)
                                g_43ca00 = g_43ca00 - 1;
                            if (!g_434d30)
                                return NULL;
                            if (!g_43b62e)
                            {
                                if (!g_43ca38)
                                {
                                    sub_4165d0();
                                    return NULL;
                                }
                                return NULL;
                            }
                            else
                            {
                                return NULL;
                            }
                        }
                    }
                    else
                    {
                        if (a2 != 0xf060)
                            return DefWindowProcA(a0, a1, a2, a3);
                        g_43ca38 = 1;
                        ShowCursor(1);
                        v94 = MessageBoxA(g_432384, &g_429f70, g_42859c, 33);
                        ShowCursor(0);
                        g_43ca38 = 0;
                        if (v94 != IDOK)
                        {
                            if (v94 == IDCANCEL)
                            {
                                g_43ca38 = 0;
                                return NULL;
                            }
                        }
                        else
                        {
                            g_43ca38 = 1;
                            goto LABEL_418af4;
                        }
                    }
                }
                else if (a1 > 783)
                {
                    if (a1 == 785)
                    {
                        if ((unsigned short)a2 != (unsigned short)a0)
                        {
                            v102 = GetDC(a0);
                            SelectPalette(v102, g_43bdf8, 0);
                            if (RealizePalette(v102))
                                UpdateColors(v102);
                            ReleaseDC(g_432384, v102);
                            return NULL;
                        }
                        else
                        {
                            return NULL;
                        }
                    }
                    if (a1 == 957)
                    {
                        g_43b644 = 1;
                        if (!g_434d44)
                            return NULL;
                        sub_4019a0();
                        return NULL;
                    }
                    if (a1 != 0x400)
                        goto LABEL_4173cc;
                    g_429dbc = 0;
                    if (sub_402e90() == IDOK)
                        sub_40dd80(); /* do not return */
                }
                else if (a1 != 783)
                {
                    switch (a1)
                    {
                    case 512:
                        v95 = a3;
                        g_4324f6 = v95;
                        v96 = g_43ba30;
                        g_4324f0 = v95 >> 16;
                        if ((unsigned short)v96 != 40000)
                            return NULL;
                        g_4324f0 = g_4324f0 + g_436f88;
                        return NULL;
                    case 513:
                        if (g_429dbc == IDOK)
                        {
                            g_429dbc = 0;
                            return NULL;
                        }
                        else if (g_429dc0)
                        {
                            g_43b626 = g_43b626 | 32;
                            return NULL;
                        }
                        else
                        {
                            return NULL;
                        }
                    case 514:
                        if (g_429dbc == IDOK)
                        {
                            g_429dbc = 0;
                            return NULL;
                        }
                        else if (g_429dc0)
                        {
                            v97 = a3;
                            g_43236a = v97;
                            v98 = g_43ba30;
                            g_43236e = v97 >> 16;
                            if ((unsigned short)v98 == 40000)
                                g_43236e = g_43236e + g_436f88;
                            if (g_43b626 & 32)
                                g_43236c = g_43236c | 32;
                            *(unsigned short *)&g_43b626 = *(short *)&g_43b626 & 0xffdf;
                            return NULL;
                        }
                        else
                        {
                            return NULL;
                        }
                    case 516:
                        if (g_429dbc == IDOK)
                        {
                            g_429dbc = 0;
                            return NULL;
                        }
                        else if (g_429dc0)
                        {
                            g_43b626 = g_43b626 | 16;
                            return NULL;
                        }
                        else
                        {
                            return NULL;
                        }
                    case 517:
                        if (g_429dbc == IDOK)
                        {
                            g_429dbc = 0;
                            return NULL;
                        }
                        else if (g_429dc0)
                        {
                            v99 = a3;
                            g_43236a = v99;
                            v100 = g_43ba30;
                            g_43236e = v99 >> 16;
                            if ((unsigned short)v100 == 40000)
                                g_43236e = g_43236e + g_436f88;
                            if (g_43b626 & 16)
                                g_43236c = g_43236c | 16;
                            *(unsigned short *)&g_43b626 = *(short *)&g_43b626 & 0xffef;
                            return NULL;
                        }
                        else
                        {
                            return NULL;
                        }
                    case 515:
                        break;
                    default:
                        break;
                    }
                    goto LABEL_4173cc;
                }
                else
                {
                    v101 = GetDC(a0);
                    SelectPalette(v101, g_43bdf8, 0);
                    if (RealizePalette(v101))
                        InvalidateRect(g_432384, NULL, 0);
                    ReleaseDC(g_432384, v101);
                    return NULL;
                }
            }
        }
    }
    return NULL;
}
