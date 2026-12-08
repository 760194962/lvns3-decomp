/* sub_41e470 @ 0x41E470 */
extern unsigned int g_42f718;
extern char g_43236c;

unsigned int sub_41e470(unsigned int a0)
{
    unsigned int count;  // eax

    sub_404180();
    while (1)
    {
        sub_4035d0();
        if (g_43236c & 48)
        {
            sub_404180();
            return 1;
        }
        count = GetTickCount();
        if (g_42f718 + a0 <= count)
            return 0;
    }
}
