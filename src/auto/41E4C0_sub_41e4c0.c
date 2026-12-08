/* sub_41e4c0 @ 0x41E4C0 */
extern unsigned int g_42f718;

unsigned int sub_41e4c0(unsigned int a0)
{
    unsigned int count;  // eax

    sub_404180();
    do
    {
        sub_4035d0();
        count = GetTickCount();
    } while (g_42f718 + a0 > count);
    return 0;
}
