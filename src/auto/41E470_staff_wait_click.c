/* staff_wait_click @ 0x41E470 -- wait until g_staff_clock + ms, pumping messages; returns 1 early on click */
extern unsigned int g_staff_clock;
extern char g_input_flags;

unsigned int staff_wait_click(unsigned int a0)
{
    unsigned int count;  // eax

    input_clear();
    while (1)
    {
        pump_messages();
        if (g_input_flags & 48)
        {
            input_clear();
            return 1;
        }
        count = GetTickCount();
        if (g_staff_clock + a0 <= count)
            return 0;
    }
}
