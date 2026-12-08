/* sub_417070 @ 0x417070 */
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

extern PSTR g_428598;
extern enum WINDOW_STYLE g_432358;
extern HWND g_432384;
extern unsigned short g_432388;
extern unsigned short g_43238a;
extern HWND g_432520;
extern unsigned short g_436f88;
extern unsigned short g_43b640;
extern unsigned short g_43b642;
extern unsigned int g_43bdf0;
extern unsigned short g_43be68;
extern unsigned short g_43be90;
extern unsigned int g_43c254;

unsigned int sub_417070(unsigned int a0)
{
    int v0;  // [bp-0x68]
    int v1;  // [bp-0x64]
    int v2;  // [bp-0x60]
    unsigned int v3[4];  // [bp-0x5c]
    WNDCLASSEXA v4;  // [bp-0x4c]
    MSG v5;  // [bp-0x1c]
    unsigned int v7;  // [bp+0x8]
    enum SHOW_WINDOW_CMD v8;  // [bp+0x10]

    g_43bdf0 = sub_416fd0;
    g_43be68 = 0;
    EnumWindows(sub_416fd0, NULL);
    if (g_43be68 == 1)
    {
        if (IsIconic(g_432520))
            ShowWindow(g_432520, SW_RESTORE);
        SetForegroundWindow(g_432520);
        return 0;
    }
    else if (v7)
    {
        return 0;
    }
    else
    {
        sub_41cb60();
        sub_4031f0();
        *(unsigned int *)&v4.style = 0;
        v4.cbClsExtra = 0;
        v4.hInstance = a0;
        v4.lpfnWndProc = sub_4172f0;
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
        g_436f88 = GetSystemMetrics(SM_CYMENU);
        g_43be90 = GetSystemMetrics(SM_CYCAPTION);
        g_43238a = GetSystemMetrics(SM_CYSCREEN);
        g_432388 = GetSystemMetrics(SM_CXSCREEN);
        *(unsigned int *)&g_432358 = 0x90ca0000;
        sub_403a70(v3, 0, 0, 640, 480);
        AdjustWindowRect(v3, g_432358, 1);
        g_432384 = CreateWindowExA(WS_EX_RIGHTSCROLLBAR, "LEAF_MAX3", g_428598, g_432358, (int)(g_432388 - (*&v3[2] - *&v3[0])) / 2, (int)(g_43238a - (*&v3[3] - *&v3[1])) / 2, *&v3[2] - *&v3[0], *&v3[3] - *&v3[1], NULL, NULL, a0, NULL);
        g_43c254 = a0;
        ordinal.17.comctl32.dll(v0, v1, v2, *&v3[0], *&v3[1], *&v3[2], *&v3[3], v4.cbSize, v4.style, v4.lpfnWndProc, v4.cbClsExtra, v4.cbWndExtra);
        check_display_mode();
        ShowWindow(g_432384, v8);
        UpdateWindow(g_432384);
        SendMessageA(g_432384, 0x400, NULL, NULL);
        v5 = v5;
        if (GetMessageA(&v5, NULL, 0, 0))
        {
            do
            {
                TranslateMessage(&v5);
                DispatchMessageA(&v5);
                sub_4038e0();
                v5 = (MSG)*(uint224_t *)&v5;
            } while (GetMessageA(&v5, NULL, 0, 0));
        }
        sub_41ce70();
        return v5.wParam;
    }
}
