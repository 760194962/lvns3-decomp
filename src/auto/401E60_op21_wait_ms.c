/* op21_wait_ms @ 0x401E60 -- bytecode 21 08: reset g_op21_clock if *a0 == 0xFFFFFFFF, else wait pumping messages until |GetTickCount - g_op21_clock| >= *a0 */
extern unsigned short g_skip;
extern unsigned int g_op21_clock;

unsigned int op21_wait_ms(unsigned int *a0)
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
        g_op21_clock = count;
        return v2;
    }
    do
    {
        pump_messages();
        count1 = GetTickCount();
        if ((count1 - g_op21_clock ^ (int)(count1 - g_op21_clock) >> 31) - ((int)(count1 - g_op21_clock) >> 31) >= v1)
            return v2;
    } while (g_skip != 1);
    v5 = count1 - v1;
    if (g_op21_clock <= v5)
        return v2;
    g_op21_clock = v5;
    return v2;
}
