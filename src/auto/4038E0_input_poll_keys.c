/* input_poll_keys @ 0x4038E0 -- poll GetAsyncKeyState (arrows/Esc/Home/Enter/Space) when focused, update held g_key_state, edge flags, latched g_input_flags */
extern char g_key_prev;
extern unsigned int g_key_suppress;
extern unsigned short g_input_flags;
extern HWND g_hwnd;
extern char g_43b65e;
extern char g_key_state;

void input_poll_keys(void)
{
    HWND v1;  // eax
    char v2;  // bl
    char v3;  // 4107
    unsigned int v4;  // 4104

    v1 = GetFocus();
    if (v1 != g_hwnd)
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
    v3 = g_key_prev;
    g_key_state = v2;
    v4 = g_key_suppress;
    g_43b65e = ~v3 & v2;
    if (v4 == 1)
    {
        g_key_prev = v2;
        g_key_suppress = 0;
    }
    else
    {
        g_key_prev = v2;
        g_input_flags = g_input_flags | g_43b65e;
    }
    return;
}
