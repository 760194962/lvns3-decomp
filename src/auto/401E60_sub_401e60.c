/* sub_401e60 @ 0x401E60 */
extern unsigned short g_43be70;
extern unsigned int g_43dca8;

unsigned int sub_401e60(unsigned int *a0)
{
    unsigned int count;  // eax
    unsigned int v1;  // ebx
    unsigned int v2;  // edi
    unsigned int count1;  // eax
    unsigned int v5;  // ecx

    count = GetTickCount();
    v1 = *a0;
    v2 = a0 + 1;
    if (v1 == 0xffffffff)
    {
        g_43dca8 = count;
        return v2;
    }
    do
    {
        sub_4035d0();
        count1 = GetTickCount();
        if ((count1 - g_43dca8 ^ (int)(count1 - g_43dca8) >> 31) - ((int)(count1 - g_43dca8) >> 31) >= v1)
            return v2;
    } while (g_43be70 != 1);
    v5 = count1 - v1;
    if (g_43dca8 <= v5)
        return v2;
    g_43dca8 = v5;
    return v2;
}
