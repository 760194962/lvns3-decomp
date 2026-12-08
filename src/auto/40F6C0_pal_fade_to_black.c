/* pal_fade_to_black @ 0x40F6C0 -- bytecode 72: n x 800 ms */
extern char g_434d30;
extern char g_436f87;
extern unsigned short g_43b628;
extern unsigned short g_43b62e;
extern unsigned short g_43b652;
extern unsigned short g_43bdfc;
extern unsigned short g_43be70;
extern unsigned short g_43c264;
extern unsigned short g_43c624;
extern unsigned short g_43ca08;

void pal_fade_to_black(short a0)
{
    unsigned int v2;  // ebx
    unsigned int i;  // esi
    unsigned int v4;  // edi
    unsigned int v5;  // eax
    unsigned int v6;  // ebp
    unsigned int v0;  // [bp-0x8]
    unsigned int count;  // [bp-0x4]

    if (!g_436f87)
        return;
    if (g_43be70 != 1 && a0 && (g_43c264 != 1 || g_43bdfc != 1))
    {
        if (g_43b628 > 8)
        {
            g_43b62e = 1;
            v2 = g_434d30;
            if (g_434d30)
            {
                g_43b652 = 1;
                sub_4165d0();
            }
        }
        else
        {
            v2 = 0;
        }
        i = 1;
        v0 = 0;
        v4 = a0 * 800;
        *(unsigned short *)&v0 = g_43c624;
        count = GetTickCount();
        do
        {
            v5 = GetTickCount() - count;
            if (g_43be70)
                v5 = v4;
            if ((int)v4 <= (int)v5)
            {
                v5 = v4;
                i = 0;
            }
            v6 = (int)(g_43c624 * (v4 - v5)) / (int)v4;
            if (v0 != v6 || !i)
            {
                if (v2)
                {
                    g_43ca08 = 1;
                    g_434d30 = v2;
                    sub_4165d0();
                    sub_40f360(v6, 0);
                    g_434d30 = v2;
                    g_43b652 = 1;
                    sub_4165d0();
                }
                else
                {
                    sub_40f360(v6, 0);
                }
            }
            v0 = v6;
            sub_4035d0();
        } while (i);
        if (v2)
        {
            g_43ca08 = 1;
            g_434d30 = v2;
            sub_4165d0();
        }
        g_43b62e = 0;
    }
    else
    {
        sub_40fb80();
    }
    g_436f87 = 0;
    return;
}
