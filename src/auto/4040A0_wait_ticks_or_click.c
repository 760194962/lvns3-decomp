/* wait_ticks_or_click @ 0x4040A0 -- wait up to a0 x 10 ms pumping messages; returns 1 on left-click/Enter/Space, 0 on timeout or g_skip */
extern unsigned short g_input_flags;
extern unsigned short g_skip;

unsigned int wait_ticks_or_click(unsigned int a0)
{
    unsigned int v0;  // eax
    unsigned short v1;  // cx
    unsigned int count;  // eax

    v0 = tick();
    v1 = g_input_flags & 0xff9f;
    while (1)
    {
        g_input_flags = v1;
        if ((char)v1 & 96)
            return 1;
        pump_messages();
        count = GetTickCount();
        v1 = g_input_flags;
        if ((int)((count - v0 ^ (int)(count - v0) >> 31) - ((int)(count - v0) >> 31)) > (int)(a0 * 10))
        {
            return 0;
        }
        else if (g_skip == 1)
        {
            return 0;
        }
    }
}
