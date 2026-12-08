/* sub_41eff0 @ 0x41EFF0 */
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

int sub_41eff0(short a0)
{
    unsigned int v2;  // ebx
    unsigned int i;  // edi
    unsigned int v4;  // ebp
    unsigned int v5;  // eax
    unsigned int v6;  // esi
    unsigned int v7;  // eax
    unsigned int v8;  // eax
    unsigned int v0;  // [bp-0x8]
    unsigned int count;  // [bp-0x4]

    if (g_436f87 == 2)
        return v8;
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
        count = GetTickCount();
        do
        {
            v5 = GetTickCount() - count;
            if ((int)v4 < (int)v5)
            {
                v5 = v4;
                i = 0;
            }
            v6 = (int)(v5 * g_43c624) / (int)v4;
            if (v0 != v6 || !i)
            {
                if (v2)
                {
                    g_43ca08 = 1;
                    g_434d30 = v2;
                    sub_4165d0();
                    pal_scale(g_43c624, v6);
                    g_434d30 = v2;
                    g_43b652 = 1;
                    sub_4165d0();
                }
                else
                {
                    pal_scale(g_43c624, v6);
                }
            }
            v0 = v6;
            v7 = sub_4035d0();
        } while (i);
        if (v2)
        {
            g_43ca08 = 1;
            g_434d30 = v2;
            v7 = (unsigned int)sub_4165d0();
        }
        g_43b62e = 0;
    }
    else
    {
        v7 = (unsigned int)pal_scale(0, g_43c624);
    }
    g_436f87 = 2;
    return v7;
}
