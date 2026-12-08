/* sub_4040a0 @ 0x4040A0 */
extern unsigned short g_43236c;
extern unsigned short g_43be70;

unsigned int sub_4040a0(unsigned int a0)
{
    unsigned int v0;  // eax
    unsigned short v1;  // cx
    unsigned int count;  // eax

    v0 = sub_403ff0();
    v1 = g_43236c & 0xff9f;
    while (1)
    {
        g_43236c = v1;
        if ((char)v1 & 96)
            return 1;
        sub_4035d0();
        count = GetTickCount();
        v1 = g_43236c;
        if ((int)((count - v0 ^ (int)(count - v0) >> 31) - ((int)(count - v0) >> 31)) > (int)(a0 * 10))
        {
            return 0;
        }
        else if (g_43be70 == 1)
        {
            return 0;
        }
    }
}
