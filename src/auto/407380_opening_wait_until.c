/* opening_wait_until @ 0x407380 -- wait until opening clock + ms; 1 if clicked */
extern char g_input_flags;
extern unsigned int g_43dca4;

unsigned int opening_wait_until(unsigned int a0)
{
    unsigned int count;  // eax

    while (1)
    {
        pump_messages();
        if (g_input_flags & 48)
        {
            input_clear();
            return 1;
        }
        count = GetTickCount();
        if (g_43dca4 + a0 <= count)
            return 0;
    }
}
