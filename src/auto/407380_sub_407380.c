/* sub_407380 @ 0x407380 */
extern char g_43236c;
extern unsigned int g_43dca4;

unsigned int sub_407380(unsigned int a0)
{
    unsigned int count;  // eax

    while (1)
    {
        sub_4035d0();
        if (g_43236c & 48)
        {
            sub_404180();
            return 1;
        }
        count = GetTickCount();
        if (g_43dca4 + a0 <= count)
            return 0;
    }
}
