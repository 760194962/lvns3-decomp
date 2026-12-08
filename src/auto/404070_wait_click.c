/* wait_click @ 0x404070 -- wait for a click or key */
extern void g_input_flags;

void wait_click(void)
{
    *(unsigned short *)&g_input_flags = *(short *)&g_input_flags & 0xff8f;
    if ((char)*(short *)&g_input_flags & 112)
        return;
    do
    {
        pump_messages();
    } while (!(g_input_flags & 112));
    return;
}
