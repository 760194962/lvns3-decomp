/* pump_messages @ 0x4035D0 -- PeekMessageA (exit on WM_QUIT, else TranslateMessage/DispatchMessageA), step random_byte(2), input_poll_keys, cd_poll_loop */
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

unsigned int pump_messages(void)
{
    unsigned int v2;  // esi
    MSG v0;  // [bp-0x1c]

    v2 = 0;
    if (PeekMessageA(&v0, NULL, 0, 0, PM_NOREMOVE))
    {
        if (v0.message == 18)
        {
            game_exit(NULL);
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
    random_byte(2);
    input_poll_keys();
    cd_poll_loop();
    return v2;
}
