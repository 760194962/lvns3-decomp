/* sub_4038e0 @ 0x4038E0 */
extern char g_425128;
extern unsigned int g_429dbc;
extern unsigned short g_43236c;
extern HWND g_432384;
extern char g_43b65e;
extern char g_43ca34;

void sub_4038e0(void)
{
    HWND v1;  // eax
    char v2;  // bl
    char v3;  // 4107
    unsigned int v4;  // 4104

    v1 = GetFocus();
    if (v1 != g_432384)
        return;
    v2 = 0;
    if ((unsigned short)((unsigned short)(GetAsyncKeyState(38)) >> 16))
        v2 = 1;
    if ((unsigned short)((unsigned short)(GetAsyncKeyState(39)) >> 16))
        v2 |= 2;
    if ((unsigned short)((unsigned short)(GetAsyncKeyState(40)) >> 16))
        v2 |= 4;
    if ((unsigned short)((unsigned short)(GetAsyncKeyState(37)) >> 16))
        v2 |= 8;
    if ((unsigned short)((unsigned short)(GetAsyncKeyState(32)) >> 16))
        v2 |= 64;
    if ((unsigned short)((unsigned short)(GetAsyncKeyState(13)) >> 16))
        v2 |= 32;
    if ((unsigned short)((unsigned short)(GetAsyncKeyState(27)) >> 16))
        v2 |= 16;
    if ((unsigned short)((unsigned short)(GetAsyncKeyState(36)) >> 16))
        v2 |= 16;
    v3 = g_425128;
    g_43ca34 = v2;
    v4 = g_429dbc;
    g_43b65e = ~v3 & v2;
    if (v4 == 1)
    {
        g_425128 = v2;
        g_429dbc = 0;
    }
    else
    {
        g_425128 = v2;
        g_43236c = g_43236c | g_43b65e;
    }
    return;
}
