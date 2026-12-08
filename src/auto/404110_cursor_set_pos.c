/* cursor_set_pos @ 0x404110 -- ClientToScreen + SetCursorPos to client (a0, a1) with fullscreen menu-height offset, updating g_mouse_x/g_mouse_y */
typedef struct POINT {
    int x;
    int y;
} POINT;

extern HWND g_hwnd;
extern unsigned short g_mouse_y;
extern unsigned short g_mouse_x;
extern short g_menu_height;
extern unsigned short g_window_mode;

void cursor_set_pos(unsigned short a0, unsigned short a1)
{
    POINT v0;  // [bp-0x8]

    v0 = (POINT)(CONCAT(a1, a0));
    if (g_window_mode == 40000)
        v0.y = v0.y - g_menu_height;
    ClientToScreen(g_hwnd, &v0);
    SetCursorPos(v0.x, v0.y);
    g_mouse_x = a0;
    g_mouse_y = a1;
    return;
}
