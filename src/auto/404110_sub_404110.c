/* sub_404110 @ 0x404110 */
typedef struct POINT {
    int x;
    int y;
} POINT;

extern HWND g_432384;
extern unsigned short g_4324f0;
extern unsigned short g_4324f6;
extern short g_436f88;
extern unsigned short g_43ba30;

void sub_404110(unsigned short a0, unsigned short a1)
{
    POINT v0;  // [bp-0x8]

    v0 = (POINT)(CONCAT(a1, a0));
    if (g_43ba30 == 40000)
        v0.y = v0.y - g_436f88;
    ClientToScreen(g_432384, &v0);
    SetCursorPos(v0.x, v0.y);
    g_4324f6 = a0;
    g_4324f0 = a1;
    return;
}
