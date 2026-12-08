/* sub_4035d0 @ 0x4035D0 */
typedef struct MSG {
    HWND hwnd;
    unsigned int message;
    WPARAM wParam;
    LPARAM lParam;
    unsigned int time;
    POINT pt;
} MSG;

typedef struct POINT {
    int x;
    int y;
} POINT;

unsigned int sub_4035d0(void)
{
    unsigned int v2;  // esi
    MSG v0;  // [bp-0x1c]

    v2 = 0;
    if (PeekMessageA(&v0, NULL, 0, 0, PM_NOREMOVE))
    {
        if (v0.message == 18)
        {
            sub_403530(NULL);
            v2 = 1;
        }
        else
        {
            v2 = 0;
            PeekMessageA(&v0, NULL, 0, 0, PM_REMOVE);
            TranslateMessage(&v0);
            DispatchMessageA(&v0);
        }
    }
    sub_403860(2);
    sub_4038e0();
    cd_poll_loop();
    return v2;
}
