/* sub_401930 @ 0x401930 */
extern char g_434d44;
extern char g_43b644;
extern unsigned short g_43b65c;

void sub_401930(void)
{
    unsigned int count;  // eax
    char i;  // cl
    unsigned int count1;  // eax

    if (!g_434d44)
    {
        return;
    }
    else if (g_43b65c == 1)
    {
        g_43b644 = 0;
        sub_4019a0();
        count = GetTickCount();
        i = g_43b644;
        while (!i)
        {
            sub_4035d0();
            count1 = GetTickCount();
            i = g_43b644;
            if ((int)((count1 - count ^ (int)(count1 - count) >> 31) - ((int)(count1 - count) >> 31)) > 2000)
            {
                return;
            }
            else if (!g_43b65c)
            {
                return;
            }
        }
        return;
    }
    else
    {
        sub_4019a0();
        return;
    }
}
