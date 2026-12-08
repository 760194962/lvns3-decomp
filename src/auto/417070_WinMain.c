/* WinMain @ 0x417070 -- entry point: single-instance check, register LEAF_MAX3, create 640x480 window, InitCommonControls, message loop, mem_free_all */
typedef struct MSG {
    HWND hwnd;
    unsigned int message;
    WPARAM wParam;
    LPARAM lParam;
    unsigned int time;
    POINT pt;
} MSG;

typedef struct WNDCLASSEXA {
    unsigned int cbSize;
    enum WNDCLASS_STYLES style;
    LRESULT (*lpfnWndProc)(int *, unsigned int, unsigned int *, int *);
    int cbClsExtra;
    int cbWndExtra;
    HINSTANCE hInstance;
    HICON hIcon;
    HCURSOR hCursor;
    HBRUSH hbrBackground;
    PSTR lpszMenuName;
    PSTR lpszClassName;
    HICON hIconSm;
} WNDCLASSEXA;

typedef struct POINT {
    int x;
    int y;
} POINT;

extern PSTR g_window_title;
extern enum WINDOW_STYLE g_432358;
extern HWND g_hwnd;
extern unsigned short g_screen_w;
extern unsigned short g_screen_h;
extern HWND g_existing_hwnd;
extern unsigned short g_menu_height;
extern unsigned short g_43b640;
extern unsigned short g_43b642;
extern unsigned int g_43bdf0;
extern unsigned short g_instance_found;
extern unsigned short g_43be90;
extern unsigned int g_hinst;

unsigned int WinMain(unsigned int a0)
{
    int v0;  // [bp-0x68]
    int v1;  // [bp-0x64]
    int v2;  // [bp-0x60]
    unsigned int v3[4];  // [bp-0x5c]
    WNDCLASSEXA v4;  // [bp-0x4c]
    MSG v5;  // [bp-0x1c]
    unsigned int v7;  // [bp+0x8]
    enum SHOW_WINDOW_CMD v8;  // [bp+0x10]

    g_43bdf0 = enum_find_instance;
    g_instance_found = 0;
    EnumWindows(enum_find_instance, NULL);
    if (g_instance_found == 1)
    {
        if (IsIconic(g_existing_hwnd))
            ShowWindow(g_existing_hwnd, SW_RESTORE);
        SetForegroundWindow(g_existing_hwnd);
        return 0;
    }
    else if (v7)
    {
        return 0;
    }
    else
    {
        mem_init();
        game_init_globals();
        *(unsigned int *)&v4.style = 0;
        v4.cbClsExtra = 0;
        v4.hInstance = a0;
        v4.lpfnWndProc = WndProc;
        v4.cbWndExtra = 4;
        v4.hIcon = LoadIconA(a0, "MAX_ICON");
        v4.hIconSm = LoadIconA(a0, "MAX_ICON");
        v4.hCursor = LoadCursorA(a0, "MAX_CURSOR");
        v4.lpszClassName = "LEAF_MAX3";
        v4.lpszMenuName = "MAX_MENU";
        v4.cbSize = 48;
        v4.hbrBackground = GetStockObject(NULL_BRUSH);
        if (!RegisterClassExA(&v4))
            return 0;
        g_43b642 = GetSystemMetrics(SM_CXFIXEDFRAME);
        g_43b640 = GetSystemMetrics(SM_CYFIXEDFRAME);
        g_menu_height = GetSystemMetrics(SM_CYMENU);
        g_43be90 = GetSystemMetrics(SM_CYCAPTION);
        g_screen_h = GetSystemMetrics(SM_CYSCREEN);
        g_screen_w = GetSystemMetrics(SM_CXSCREEN);
        *(unsigned int *)&g_432358 = 0x90ca0000;
        rect_set(v3, 0, 0, 640, 480);
        AdjustWindowRect(v3, g_432358, 1);
        g_hwnd = CreateWindowExA(WS_EX_RIGHTSCROLLBAR, "LEAF_MAX3", g_window_title, g_432358, (int)(g_screen_w - (*&v3[2] - *&v3[0])) / 2, (int)(g_screen_h - (*&v3[3] - *&v3[1])) / 2, *&v3[2] - *&v3[0], *&v3[3] - *&v3[1], NULL, NULL, a0, NULL);
        g_hinst = a0;
        ordinal.17.comctl32.dll(v0, v1, v2, *&v3[0], *&v3[1], *&v3[2], *&v3[3], v4.cbSize, v4.style, v4.lpfnWndProc, v4.cbClsExtra, v4.cbWndExtra);
        check_display_mode();
        ShowWindow(g_hwnd, v8);
        UpdateWindow(g_hwnd);
        SendMessageA(g_hwnd, 0x400, NULL, NULL);
        v5 = v5;
        if (GetMessageA(&v5, NULL, 0, 0))
        {
            do
            {
                TranslateMessage(&v5);
                DispatchMessageA(&v5);
                input_poll_keys();
                v5 = (MSG)*(uint224_t *)&v5;
            } while (GetMessageA(&v5, NULL, 0, 0));
        }
        mem_free_all();
        return v5.wParam;
    }
}
