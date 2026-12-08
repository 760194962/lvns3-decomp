/* pal_dim @ 0x40ED00 -- bytecode 7A: dim to 2/3 over 300 ms */
typedef struct ustruct_3 {
    int field_0;
    unsigned int field_4;
    int field_8;
    unsigned int field_c;
} ustruct_3;

typedef struct PALETTEENTRY {
    Byte peRed;
    Byte peGreen;
    Byte peBlue;
    Byte peFlags;
} PALETTEENTRY;

extern char g_43488d;
extern char g_43488e;
extern char g_434890;
extern char g_434891;
extern char g_434892;
extern char g_434d30;
extern char g_436f87;
extern unsigned short g_43b628;
extern unsigned short g_43b62e;
extern unsigned short g_43b652;
extern HPALETTE g_43bdf8;
extern unsigned short g_43bdfc;
extern unsigned short g_43be70;
extern unsigned short g_43c264;
extern unsigned short g_43c624;
extern char g_43c64c;
extern char g_43c64d;
extern char g_43c64e;
extern struct_g_43c650 g_43c650;
extern char g_43c651;
extern unsigned short g_43ca08;

void pal_dim(void)
{
    int iter;  // eax
    char v3;  // 4113
    int l;  // ebp
    int index;  // ebp
    char v4;  // 4116
    unsigned int v5;  // ebx
    unsigned int j;  // edi
    unsigned int v7;  // ebp
    int v8;  // eax
    unsigned int v9;  // esi
    int k;  // ebp
    int idx;  // ebp
    unsigned int count;  // [bp-0x4]

    if (g_436f87 != 1 && g_436f87 != 2)
        return;
    iter = 912;
    do
    {
        v3 = (&g_434891)[iter];
        v4 = (&g_434892)[iter];
        (&g_43c650.peRed)[iter] = (&g_434890)[iter];
        (&g_43c651)[iter] = v3;
        iter += 4;
        (&g_43c64e)[iter] = v4;
    } while (iter < 944);
    if (g_43be70 != 1 && (g_43c264 != 1 || g_43bdfc != 1))
    {
        if (g_43b628 > 8)
        {
            g_43b62e = 1;
            v5 = g_434d30;
            if (g_434d30)
            {
                g_43b652 = 1;
                sub_4165d0();
            }
        }
        else
        {
            v5 = 0;
        }
        j = 1;
        v7 = g_43c624;
        count = GetTickCount();
        do
        {
            v8 = GetTickCount() - count;
            if (g_43be70)
                v8 = 300;
            if (v8 >= 300)
            {
                v8 = 300;
                j = 0;
            }
            v9 = (int)(g_43c624 * (900 - v8) / 300) / 3;
            if (v7 != v9 || !j)
            {
                if (v5)
                {
                    k = 0;
                    g_434d30 = v5;
                    g_43ca08 = 1;
                    sub_4165d0();
                    do
                    {
                        idx = k + 4;
                        (&g_43c64c)[idx] = (int)(v9 * (&g_434890)[k]) / g_43c624;
                        (&g_43c64d)[idx] = (int)(v9 * (&g_43488d)[idx]) / g_43c624;
                        (&g_43c64e)[idx] = (int)(v9 * (&g_43488e)[idx]) / g_43c624;
                        k = idx;
                    } while (k < 912);
                    AnimatePalette(g_43bdf8, 0, 236, &g_43c650.peRed);
                    if (g_43b628 > 8)
                        blit_back_to_front(NULL);
                    g_43b652 = 1;
                    g_434d30 = v5;
                    sub_4165d0();
                }
                else
                {
                    l = 0;
                    do
                    {
                        index = l + 4;
                        (&g_43c64c)[index] = (int)(v9 * (&g_434890)[l]) / g_43c624;
                        (&g_43c64d)[index] = (int)(v9 * (&g_43488d)[index]) / g_43c624;
                        (&g_43c64e)[index] = (int)(v9 * (&g_43488e)[index]) / g_43c624;
                        l = index;
                    } while (l < 912);
                    AnimatePalette(g_43bdf8, 0, 236, &g_43c650.peRed);
                    if (g_43b628 > 8)
                        blit_back_to_front(NULL);
                }
            }
            v7 = v9;
            sub_4035d0();
        } while (j);
        if (v5)
        {
            g_43ca08 = 1;
            g_434d30 = v5;
            sub_4165d0();
        }
        g_43b62e = 0;
    }
    else
    {
        pal_scale(g_43c624 * 10 / 15, 0);
    }
    g_436f87 = 3;
    return;
}
