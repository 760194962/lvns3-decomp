/* wait_since @ 0x404000 -- wait until GetTickCount - t0 > n x 10 ms */
extern unsigned short g_43be70;

void wait_since(unsigned int a0, short a1)
{
    while (1)
    {
        sub_4035d0();
        if ((int)((GetTickCount() - a0 ^ (int)(GetTickCount() - a0) >> 31) - ((int)(GetTickCount() - a0) >> 31)) > a1 * 10)
        {
            return;
        }
        else if (g_43be70 == 1)
        {
            return;
        }
    }
}
