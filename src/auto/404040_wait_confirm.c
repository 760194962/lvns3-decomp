/* wait_confirm @ 0x404040 -- pump_messages until left-click/Enter (0x20) or Space (0x40) in g_input_flags, clearing bits before and after */
extern unsigned short g_input_flags;

void wait_confirm(void)
{
    unsigned short v1;  // ax

    v1 = g_input_flags & 0xff9f;
    g_input_flags = v1;
    if (!((char)v1 & 96))
    {
        do
        {
            pump_messages();
            v1 = g_input_flags;
        } while (!((char)g_input_flags & 96));
    }
    g_input_flags = v1 & 0xff9f;
    return;
}
