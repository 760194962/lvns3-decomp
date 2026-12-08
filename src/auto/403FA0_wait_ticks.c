/* wait_ticks @ 0x403FA0 -- busy wait n x 10 ms, pumping messages */
extern unsigned short g_43be70;

void wait_ticks(short a0)
{
    unsigned int count;  // eax

    if (!a0)
        return;
    count = GetTickCount();
    while (1)
    {
        sub_4035d0();
        if ((int)((GetTickCount() - count ^ (int)(GetTickCount() - count) >> 31) - ((int)(GetTickCount() - count) >> 31)) > a0 * 10)
        {
            return;
        }
        else if (g_43be70 == 1)
        {
            return;
        }
    }
}
