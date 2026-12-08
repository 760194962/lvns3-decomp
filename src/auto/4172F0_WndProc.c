/* WndProc @ 0x4172F0 -- main window procedure: DIB/palette init, WM_PAINT, fullscreen/window-size/option menus (40000-40050), mouse input, 80 ms timer, WM_USER game start */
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
extern short g_wnd_sizes_short;
extern short g_window_title;
extern PSTR g_42859c;
extern PSTR g_4285a0;
extern char g_pal_default;
extern PSTR g_429db8;
extern unsigned int g_key_suppress;
extern unsigned int g_429dc0;
extern Byte g_429f70;
extern enum WINDOW_STYLE g_432358;
extern unsigned short g_43235c;
extern unsigned short g_43236a;
extern void g_input_flags;
extern unsigned short g_43236e;
extern HWND g_hwnd;
extern unsigned short g_screen_w;
extern unsigned short g_screen_h;
extern unsigned short g_mouse_y;
extern unsigned short g_fb_width;
extern unsigned short g_fb_height;
extern unsigned short g_mouse_x;
extern void* g_front_pixels;
extern int g_front_buffer;
extern char g_pal_cur;
extern char g_weather;
extern char g_cd_current;
extern char g_se_state;
extern unsigned short g_se_loops;
extern unsigned short g_se_param;
extern short g_menu_height;
extern unsigned short g_43b624;
extern void g_mouse_down;
extern unsigned short g_bpp;
extern unsigned short g_client_w;
extern unsigned short g_client_h;
extern unsigned short g_in_transition;
extern int g_back_buffer;
extern short g_43b640;
extern short g_43b642;
extern char g_se_done;
extern unsigned short g_auto_cursor;
extern unsigned short g_se_enabled;
extern unsigned short g_43b660;
extern unsigned short g_weather_enable;
extern unsigned int g_back_pixels;
extern unsigned short g_window_mode;
extern HPALETTE g_hpal;
extern unsigned short g_can_skip;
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
extern unsigned short g_skip;
extern unsigned short g_game_mode;
extern st_4172f0_1 *g_43be88;
extern unsigned int g_43be8c;
extern short g_43be90;
extern unsigned int g_43c25c;
extern st_4172f0_0 *g_43c260;
extern unsigned short g_auto_skip;
extern unsigned short g_pal_steps;
extern st_4172f0_0 *g_43c628;
extern BITMAPINFO *g_43c62c;
extern unsigned short g_cd_holdoff;
extern unsigned short g_fast_datetime;
extern unsigned short g_43c63a;
extern st_4172f0_1 *g_43c63c;
extern unsigned short g_cd_present;
extern char g_pal_disp;
extern unsigned short g_43ca00;
extern unsigned int g_43ca04;
extern unsigned short g_43ca0a;
extern unsigned int g_43ca38;

LRESULT WndProc(unsigned int a0, unsigned int a1, WPARAM a2, unsigned int a3)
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

    g_hwnd = a0;
    if (a1 <= 15)
    {
        if (a1 != 15)
        {
            switch (a1)
            {
            case 1:
                v8 = GetDC(a0);
                v9 = GetDeviceCaps(v8, 12);
                g_pal_steps = 0x100;
                g_bpp = v9;
                v10 = LocalAlloc(GMEM_MOVEABLE, 0x1da0);
                v11 = LocalLock(v10);
                *v11 = 0x300;
                v12 = v11;
                v12[1] = 236;
                pal_copy_all(v12 + 2, &g_pal_default);
                pal_copy_all(&g_pal_cur, &g_pal_default);
                pal_copy_all(&g_pal_disp, &g_pal_default);
                idx = 0;
                g_hpal = CreatePalette(v12);
                SetPaletteEntries(g_hpal, 0, 236, &g_pal_disp);
                LocalUnlock(v10);
                LocalFree(v10);
                g_43be40 = 40;
                g_43be50 = 0;
                g_43be44 = g_fb_width;
                v14 = g_fb_width * 8;
                g_43be48 = g_fb_height;
                g_43be4c = 1;
                g_43be4e = 8;
                v15 = ((int)(v14 + ((int)(v14) >> 31 & 7)) >> 3) + 3;
                g_43be58 = 0;
                g_43be5c = 0;
                g_43be60 = 0;
                v16 = g_fb_height * ((int)(v15 + (v15 >> 31 & 3)) >> 2);
                g_43be64 = 0;
                g_43be54 = v16 * 4;
                g_front_buffer = mem_alloc(v16 * 4 + 3624, "VmemDIB");
                v17 = mem_lock(g_front_buffer);
                g_43c260 = v17;
                v18 = &g_43be40;
                g_43c62c = v17;
                iter = g_43c260;
                v20 = 10;
                g_43c63c = v17 + 40;
                for (g_front_pixels = g_43c260 + 266; v20; v18 += 1)
                {
                    v20 -= 1;
                    *iter = *v18;
                    iter += 1;
                }
                g_43be00 = 40;
                g_43be10 = 0;
                g_43be04 = g_fb_width;
                v21 = g_fb_width * 8;
                g_43be08 = g_fb_height;
                g_43be0c = 1;
                g_43be0e = 8;
                v22 = ((int)(v21 + ((int)(v21) >> 31 & 7)) >> 3) + 3;
                g_43be18 = 0;
                g_43be1c = 0;
                v23 = g_fb_height * ((int)(v22 + (v22 >> 31 & 3)) >> 2);
                g_43be20 = 0;
                g_43be24 = 0;
                g_43be14 = v23 * 4;
                g_back_buffer = mem_alloc(v23 * 4 + 3624, "VbufDIB");
                v24 = mem_lock(g_back_buffer);
                g_43c628 = v24;
                v25 = &g_43be00;
                g_43be8c = v24;
                node = g_43c628;
                v27 = 10;
                g_43be88 = v24 + 40;
                for (g_back_pixels = g_43c628 + 266; v27; v25 += 1)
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
                    *((char *)g_front_pixels + v29 - 1) = 228;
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
                    *(char *)(g_back_pixels + v32 - 1) = 228;
                } while (v32 < 0x4b000);
                mem_unlock(g_back_buffer);
                mem_unlock(g_front_buffer);
                v33 = 0;
                v34 = GetMenu(g_hwnd);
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
                v36 = &g_wnd_sizes_short;
                EnableMenuItem(v34, 40000, v0);
                do
                {
                    if (*v36 > g_screen_w || v36[1] > g_screen_h)
                        EnableMenuItem(v34, v35 + 40001, 3);
                    v36 += 2;
                    v35 += 1;
                } while (v36 < &g_window_title);
                v37 = 40000;
                EnableMenuItem(v34, 40030, 3);
                g_window_mode = 40003;
                do
                {
                    v0 = (g_window_mode == v37 ? 8 : 0);
                    v38 = v37 + 1;
                    CheckMenuItem(v34, v37, (g_window_mode == v37 ? 8 : 0));
                    v37 += 1;
                } while ((int)v37 <= 40008);
                g_43ca04 = 0;
                ReleaseDC(g_hwnd, v8);
                InvalidateRect(g_hwnd, NULL, 0);
                return NULL;
            case 2:
LABEL_418af4:
                game_exit(NULL);
                break;
            case 3:
                SetPaletteEntries(g_hpal, 0, 236, &g_pal_disp);
                InvalidateRect(g_hwnd, NULL, 0);
                return DefWindowProcA(g_hwnd, a1, a2, a3);
            case 4:
LABEL_4173cc:
                return DefWindowProcA(a0, a1, a2, a3);
            case 5:
                if (g_window_mode != 40000)
                {
                    v39 = a3;
                    v40 = 0;
                    g_client_w = v39;
                    v41 = &g_wnd_sizes_short;
                    g_window_mode = 40009;
                    g_client_h = v39 >> 16;
                    do
                    {
                        if (*v41 == g_client_w && v41[1] == g_client_h)
                            g_window_mode = v40 - 25535;
                        v41 += 2;
                        v40 += 1;
                    } while (v41 < &g_window_title);
                }
                InvalidateRect(a0, NULL, 0);
                return NULL;
            case 6:
                if (g_43ca04 == IDOK)
                {
                    g_43ca04 = 0;
                    PostMessageA(a0, 126, NULL, NULL);
                }
                g_key_suppress = 1;
                *(unsigned short *)&g_input_flags = 0;
                SetPaletteEntries(g_hpal, 0, 236, &g_pal_disp);
                InvalidateRect(g_hwnd, NULL, 0);
                return DefWindowProcA(g_hwnd, a1, a2, a3);
            default:
                goto LABEL_4173cc;
            }
        }
        else
        {
            v4.top = 480;
            GetUpdateRect(a0, &v4, 0);
            BeginPaint(g_hwnd, &v6);
            if (g_bpp > 8)
                SetPaletteEntries(g_hpal, 0, 236, &g_pal_disp);
            SelectPalette(v6.hdc, g_hpal, 0);
            RealizePalette(v6.hdc);
            if (g_window_mode == 40000)
            {
                if (g_43b624 != 1 && g_menu_height > v4.top)
                    DrawMenuBar(g_hwnd);
                v42 = mem_lock(g_front_buffer);
                v43 = 480 - g_menu_height;
                g_43c62c = v42;
                g_front_pixels = &g_43c62c[24].bmiHeader.biHeight;
                SetDIBitsToDevice(v6.hdc, 0, 0, 640, v43, 0, 0, 0, v43, g_front_pixels, g_43c62c, DIB_PAL_COLORS);
            }
            else if (g_window_mode == 40003)
            {
                g_43c62c = mem_lock(g_front_buffer);
                g_front_pixels = &g_43c62c[24].bmiHeader.biHeight;
                SetDIBitsToDevice(v6.hdc, 0, 0, g_fb_width, g_fb_height, 0, 0, 0, g_fb_height, g_front_pixels, g_43c62c, DIB_PAL_COLORS);
            }
            else
            {
                SetStretchBltMode(v6.hdc, STRETCH_DELETESCANS);
                g_43c62c = mem_lock(g_front_buffer);
                g_front_pixels = &g_43c62c[24].bmiHeader.biHeight;
                StretchDIBits(v6.hdc, 0, 0, g_client_w, g_client_h, 0, 0, g_fb_width, g_fb_height, g_front_pixels, g_43c62c, DIB_PAL_COLORS, SRCCOPY);
            }
            mem_unlock(g_front_buffer);
            EndPaint(g_hwnd, &v6);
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
                    g_menu_height = GetSystemMetrics(SM_CYMENU);
                    g_43be90 = GetSystemMetrics(SM_CYCAPTION);
                    g_screen_h = GetSystemMetrics(SM_CYSCREEN);
                    v44 = GetSystemMetrics(SM_CXSCREEN);
                    v45 = g_window_mode;
                    g_screen_w = v44;
                    if ((unsigned short)v45 != 40000)
                    {
                        v46 = 0;
                        v47 = &g_wnd_sizes_short;
                        v48 = GetMenu(g_hwnd);
                        do
                        {
                            if (*v47 <= g_screen_w && v47[1] <= g_screen_h)
                                v0 = MF_UNHILITE;
                            else
                                v0 = 3;
                            v47 += 2;
                            v49 = v46 + 1;
                            EnableMenuItem(v48, v46 + 40001, v0);
                            v46 += 1;
                        } while (v47 < &g_window_title);
                        if (g_43c63a == 40009)
                            SendMessageA(a0, 273, 0x9c43, NULL);
                    }
                }
                else
                {
                    g_43ca04 = 1;
                }
                return DefWindowProcA(g_hwnd, a1, a2, a3);
            }
            else if (a1 == 28)
            {
                *(unsigned short *)&g_input_flags = 0;
                if (g_window_mode != 40000 || a2)
                    return DefWindowProcA(g_hwnd, a1, a2, a3);
                SendMessageA(a0, 273, 0x9c43, NULL);
                return DefWindowProcA(g_hwnd, a1, a2, a3);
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
                        if (g_window_mode != 40000)
                        {
                            *(unsigned int *)&v7.dmFormName[14] = 640;
                            *(unsigned int *)&v7.dmFormName[18] = 480;
                            *(unsigned int *)&v7.dmFields = 0x180000;
                            v7.dmSize = 156;
                            v7.dmDriverExtra = 0;
                            g_43c63a = g_window_mode;
                            g_window_mode = 40000;
                            if (!ChangeDisplaySettingsA(&v7, 0))
                            {
                                WINNLSEnableIME(NULL, 0);
                                if (IsZoomed(g_hwnd) == IDOK)
                                    ShowWindow(g_hwnd, SW_NORMAL);
                                SetWindowPos(g_hwnd, 0xffffffff, 0, 0, 0, 0, 3);
                                v54 = GetSystemMetrics(SM_CXFIXEDFRAME) * 2 + 640;
                                v55 = GetSystemMetrics(SM_CYFIXEDFRAME);
                                v56 = GetSystemMetrics(SM_CYCAPTION);
                                v57 = v55 * 2 + 480 + v56 + GetSystemMetrics(SM_CYMENU);
                                rect_set(v3, 0, 0, v54, v57);
                                g_client_w = 640;
                                g_client_h = 480;
                                v58 = GetSystemMetrics(SM_CYCAPTION);
                                v59 = GetSystemMetrics(SM_CYFIXEDFRAME);
                                v60 = GetSystemMetrics(SM_CXFIXEDFRAME);
                                MoveWindow(g_hwnd, -v60, -(v58 + v59), v54, v57, 1);
                                InvalidateRect(g_hwnd, NULL, 0);
                                g_43b624 = 0;
                                v61 = GetMenu(g_hwnd);
                                v62 = 40000;
                                do
                                {
                                    v0 = (g_window_mode == v62 ? 8 : 0);
                                    v63 = v62 + 1;
                                    CheckMenuItem(v61, v62, (g_window_mode == v62 ? 8 : 0));
                                    v62 += 1;
                                } while ((int)v62 <= 40008);
                                reg_save_config();
                                ShowCursor(0);
                            }
                            else
                            {
                                g_window_mode = g_43c63a;
                            }
                            g_43c63a = 40009;
                            break;
                        }
                        break;
                    case 40001: case 40002: case 40003: case 40004: case 40005: case 40006: case 40007: case 40008:
                        if (g_window_mode != (unsigned short)a2)
                        {
                            v64 = GetMenu(a0);
                            if (g_window_mode == 40000)
                            {
                                WINNLSEnableIME(NULL, 1);
                                CheckMenuItem(v64, 40000, 0);
                                g_43c63a = (unsigned short)a2;
                                g_window_mode = 40009;
                                SetWindowPos(g_hwnd, 0xfffffffe, 0, 0, 0, 0, 3);
                                ChangeDisplaySettingsA(NULL, 0);
                                g_window_mode = 40003;
                                g_43c63a = 40009;
                                ShowCursor(1);
                            }
                            v65 = v53 * 4;
                            v66 = *(short *)(v65 + (char *)&g_401474[0]);
                            v1 = *(short *)(v65 + (char *)&g_401476[0]);
                            v2 = v1;
                            if (g_screen_w >= (int)v66 && g_screen_h >= (int)v1)
                            {
                                if (g_window_mode != (unsigned short)a2)
                                {
                                    g_client_w = 0;
                                    v67 = 40000;
                                    g_client_h = 0;
                                    g_window_mode = (unsigned short)a2;
                                    do
                                    {
                                        v0 = (g_window_mode == v67 ? 8 : 0);
                                        v68 = v67 + 1;
                                        CheckMenuItem(v64, v67, (g_window_mode == v67 ? 8 : 0));
                                        v67 += 1;
                                    } while ((int)v67 <= 40008);
                                    rect_set(v3, 0, 0, v66, v1);
                                    AdjustWindowRect(v3, g_432358, 1);
                                    v69 = v3.right - v3.left;
                                    v70 = v3.bottom - v3.top;
                                    MoveWindow(g_hwnd, (int)(g_screen_w - v69) / 2, (int)(g_screen_h - v70) / 2, v69, v70, 1);
                                    do
                                    { } while (!g_client_w && !g_client_h);
                                    if (g_client_w != v66 || g_client_h != v2)
                                    {
                                        g_window_mode = (unsigned short)a2;
                                        v71 = v69 - g_client_w + v66;
                                        v72 = v70 - g_client_h + v2;
                                        MoveWindow(g_hwnd, (int)(g_screen_w - v71) / 2, (int)(g_screen_h - v72) / 2, v71, v72, 1);
                                    }
                                    DrawMenuBar(g_hwnd);
                                    InvalidateRect(g_hwnd, NULL, 0);
                                    reg_save_config();
                                    break;
                                }
                                else
                                {
                                    v73 = 40000;
                                    do
                                    {
                                        v0 = (g_window_mode == v73 ? 8 : 0);
                                        v74 = v73 + 1;
                                        CheckMenuItem(v64, v73, (g_window_mode == v73 ? 8 : 0));
                                        v73 += 1;
                                    } while ((int)v73 <= 40008);
                                    rect_set(v3, 0, 0, v66, v1);
                                    AdjustWindowRect(&v3, g_432358, 1);
                                    v75 = v3.right - v3.left;
                                    v76 = v3.bottom - v3.top;
                                    MoveWindow(g_hwnd, (int)(g_screen_w - v75) / 2, (int)(g_screen_h - v76) / 2, v75, v76, 1);
                                    if (g_client_w != v66 || g_client_h != v2)
                                    {
                                        g_window_mode = (unsigned short)a2;
                                        v77 = v75 - g_client_w + v66;
                                        v78 = v76 - g_client_h + v2;
                                        MoveWindow(g_hwnd, (int)(g_screen_w - v77) / 2, (int)(g_screen_h - v78) / 2, v77, v78, 1);
                                    }
                                    DrawMenuBar(g_hwnd);
                                    InvalidateRect(g_hwnd, NULL, 0);
                                }
                            }
                            reg_save_config();
                            break;
                        }
                        break;
                    case 40021:
                        if (!g_43ca0a)
                        {
                            v79 = g_cd_present;
                            g_43ca0a = g_43ca0a + 1;
                            v80 = GetMenu(a0);
                            if (g_cd_present)
                            {
                                g_cd_present = 0;
                                v0 = 0;
                            }
                            else
                            {
                                g_cd_present = 1;
                                v0 = 8;
                            }
                            CheckMenuItem(v80, 40021, v0);
                            v81 = g_cd_present;
                            reg_save_config();
                            if (g_cd_present != v79)
                            {
                                g_cd_present = v79;
                                cd_stop();
                                g_cd_present = v81;
                                v0 = 1;
                                cd_play(g_cd_current);
                            }
                            g_43ca0a = g_43ca0a - 1;
                            break;
                        }
                        break;
                    case 40022:
                        if (!g_43ca0a)
                        {
                            v82 = g_se_enabled;
                            g_43ca0a = g_43ca0a + 1;
                            v83 = GetMenu(a0);
                            if (g_se_enabled)
                            {
                                g_se_enabled = 0;
                                v0 = 0;
                            }
                            else
                            {
                                g_se_enabled = 1;
                                v0 = 8;
                            }
                            CheckMenuItem(v83, 40022, v0);
                            v84 = g_se_enabled;
                            reg_save_config();
                            if (g_se_enabled != v82)
                            {
                                g_se_enabled = v82;
                                v85 = (unsigned int)se_stop();
                                v86 = g_se_loops;
                                g_se_enabled = v84;
                                if ((unsigned short)v86 != 1)
                                {
                                    v87 = _INSERT(v85, 0, g_se_param);
                                    *(unsigned short *)&v88 = g_se_loops;
                                    se_play(v88, v87);
                                }
                            }
                            g_43ca0a = g_43ca0a - 1;
                            break;
                        }
                        break;
                    case 40023:
                        v89 = GetMenu(a0);
                        if (g_auto_skip)
                        {
                            g_auto_skip = 0;
                            CheckMenuItem(v89, 40023, 0);
                            reg_save_config();
                            break;
                        }
                        else
                        {
                            g_auto_skip = 1;
                            CheckMenuItem(v89, 40023, 8);
                            reg_save_config();
                            break;
                        }
                    case 40024:
                        v90 = GetMenu(a0);
                        if (g_auto_cursor)
                        {
                            g_auto_cursor = 0;
                            CheckMenuItem(v90, 40024, 0);
                            reg_save_config();
                            break;
                        }
                        else
                        {
                            g_auto_cursor = 1;
                            CheckMenuItem(v90, 40024, 8);
                            reg_save_config();
                            break;
                        }
                    case 40025:
                        if (!g_in_transition)
                        {
                            v91 = GetMenu(a0);
                            if (g_weather_enable)
                            {
                                weather_stop();
                                g_weather = g_weather;
                                g_weather_enable = 0;
                                CheckMenuItem(v91, 40025, 0);
                                reg_save_config();
                                break;
                            }
                            else
                            {
                                g_weather_enable = 1;
                                CheckMenuItem(v91, 40025, 8);
                                reg_save_config();
                                break;
                            }
                        }
                        break;
                    case 40026:
                        v92 = GetMenu(a0);
                        if (g_fast_datetime)
                        {
                            g_fast_datetime = 0;
                            CheckMenuItem(v92, 40026, 0);
                            reg_save_config();
                            break;
                        }
                        else
                        {
                            g_fast_datetime = 1;
                            CheckMenuItem(v92, 40026, 8);
                            reg_save_config();
                            break;
                        }
                    case 40030:
                        if (g_game_mode == 4 && g_can_skip == 1)
                        {
                            g_skip = 1;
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
                        MessageBoxA(g_hwnd, g_429db8, g_4285a0, MB_ICONINFORMATION);
                        ShowCursor(0);
                        g_43ca38 = 0;
                        break;
                    case 40050:
                        g_43ca38 = 1;
                        ShowCursor(1);
                        v93 = MessageBoxA(g_hwnd, &g_429f70, g_42859c, 33);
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
                    if (g_window_mode == 40000)
                    {
                        if (v51 == IDOK)
                        {
                            g_429dc0 = 1;
                            if (g_43b624 == 1)
                            {
                                ShowCursor(0);
                                SetCursor(LoadCursorA(NULL, "MAX_CURSOR"));
                                g_43b624 = 0;
                                DrawMenuBar(g_hwnd);
                                return 0x1;
                            }
                        }
                        else
                        {
                            *(unsigned short *)&g_input_flags = 0;
                            g_429dc0 = 0;
                            if (!g_43b624)
                            {
                                ShowCursor(1);
                                g_43b624 = 1;
                                DrawMenuBar(g_hwnd);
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
                        *(unsigned short *)&g_input_flags = 0;
                        g_429dc0 = 0;
                    }
                    return v51;
                }
                else if (a1 == 133)
                {
                    if (g_window_mode != 40000 || g_43b624)
                        return DefWindowProcA(a0, a1, a2, a3);
                    v50 = GetWindowDC(a0);
                    SelectPalette(v50, g_hpal, 0);
                    RealizePalette(v50);
                    SetDIBitsToDevice(v50, g_43b642, g_43b640 + g_43be90, 640, g_menu_height, 0, 480 - g_menu_height, 0, 480, g_front_pixels, g_43c62c, DIB_PAL_COLORS);
                    ReleaseDC(g_hwnd, v50);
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
                        if (g_window_mode != 40000 || g_43b624)
                            return DefWindowProcA(g_hwnd, a1, a2, a3);
                        g_43b624 = 1;
                        ShowCursor(1);
                        DrawMenuBar(g_hwnd);
                        return DefWindowProcA(g_hwnd, a1, a2, a3);
                    }
                    if (a1 != 274)
                    {
                        if (a1 == 275)
                        {
                            g_43b660 = g_43b660 + 1;
                            if (g_cd_holdoff > 0)
                                g_cd_holdoff = g_cd_holdoff - 1;
                            if (g_43235c > 0)
                                g_43235c = g_43235c - 1;
                            if (g_43ca00 > 0)
                                g_43ca00 = g_43ca00 - 1;
                            if (!g_weather)
                                return NULL;
                            if (!g_in_transition)
                            {
                                if (!g_43ca38)
                                {
                                    weather_redraw();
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
                        v94 = MessageBoxA(g_hwnd, &g_429f70, g_42859c, 33);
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
                            SelectPalette(v102, g_hpal, 0);
                            if (RealizePalette(v102))
                                UpdateColors(v102);
                            ReleaseDC(g_hwnd, v102);
                            return NULL;
                        }
                        else
                        {
                            return NULL;
                        }
                    }
                    if (a1 == 957)
                    {
                        g_se_done = 1;
                        if (!g_se_state)
                            return NULL;
                        se_wave_close();
                        return NULL;
                    }
                    if (a1 != 0x400)
                        goto LABEL_4173cc;
                    g_key_suppress = 0;
                    if (game_init() == IDOK)
                        game_main(); /* do not return */
                }
                else if (a1 != 783)
                {
                    switch (a1)
                    {
                    case 512:
                        v95 = a3;
                        g_mouse_x = v95;
                        v96 = g_window_mode;
                        g_mouse_y = v95 >> 16;
                        if ((unsigned short)v96 != 40000)
                            return NULL;
                        g_mouse_y = g_mouse_y + g_menu_height;
                        return NULL;
                    case 513:
                        if (g_key_suppress == IDOK)
                        {
                            g_key_suppress = 0;
                            return NULL;
                        }
                        else if (g_429dc0)
                        {
                            g_mouse_down = g_mouse_down | 32;
                            return NULL;
                        }
                        else
                        {
                            return NULL;
                        }
                    case 514:
                        if (g_key_suppress == IDOK)
                        {
                            g_key_suppress = 0;
                            return NULL;
                        }
                        else if (g_429dc0)
                        {
                            v97 = a3;
                            g_43236a = v97;
                            v98 = g_window_mode;
                            g_43236e = v97 >> 16;
                            if ((unsigned short)v98 == 40000)
                                g_43236e = g_43236e + g_menu_height;
                            if (g_mouse_down & 32)
                                g_input_flags = g_input_flags | 32;
                            *(unsigned short *)&g_mouse_down = *(short *)&g_mouse_down & 0xffdf;
                            return NULL;
                        }
                        else
                        {
                            return NULL;
                        }
                    case 516:
                        if (g_key_suppress == IDOK)
                        {
                            g_key_suppress = 0;
                            return NULL;
                        }
                        else if (g_429dc0)
                        {
                            g_mouse_down = g_mouse_down | 16;
                            return NULL;
                        }
                        else
                        {
                            return NULL;
                        }
                    case 517:
                        if (g_key_suppress == IDOK)
                        {
                            g_key_suppress = 0;
                            return NULL;
                        }
                        else if (g_429dc0)
                        {
                            v99 = a3;
                            g_43236a = v99;
                            v100 = g_window_mode;
                            g_43236e = v99 >> 16;
                            if ((unsigned short)v100 == 40000)
                                g_43236e = g_43236e + g_menu_height;
                            if (g_mouse_down & 16)
                                g_input_flags = g_input_flags | 16;
                            *(unsigned short *)&g_mouse_down = *(short *)&g_mouse_down & 0xffef;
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
                    SelectPalette(v101, g_hpal, 0);
                    if (RealizePalette(v101))
                        InvalidateRect(g_hwnd, NULL, 0);
                    ReleaseDC(g_hwnd, v101);
                    return NULL;
                }
            }
        }
    }
    return NULL;
}
