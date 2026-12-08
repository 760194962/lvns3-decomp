/* sub_40e790 @ 0x40E790 */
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

extern char g_434890;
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
extern struct_g_43c650 g_43c650;
extern struct_g_43c9e0 g_43c9e0;
extern unsigned short g_43ca08;

void sub_40e790(char *a0, char *a1, unsigned int a2)
{
    unsigned int v6;  // esi
    unsigned int v7;  // eax
    char *v16;  // edi
    char *v17;  // ecx
    char v18;  // al
    char v19;  // al
    char v20;  // al
    unsigned int v8;  // ebp
    PALETTEENTRY *iter;  // esi
    char *v10;  // edi
    char *v11;  // ecx
    char v12;  // al
    char v13;  // al
    char v14;  // al
    PALETTEENTRY *node;  // esi
    int v0;  // [bp-0x18]
    unsigned int v1;  // [bp-0x14]
    unsigned int v2;  // [bp-0x10]
    unsigned int v3;  // [bp-0xc]
    unsigned int i;  // [bp-0x8]
    unsigned int count;  // [bp-0x4]

    if (g_43be70 != 1 && a2 && (g_43c264 != 1 || g_43bdfc != 1))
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
        v6 = 0;
        i = 1;
        v3 = a2 * 800;
        count = GetTickCount();
        do
        {
            v7 = GetTickCount() - count;
            if (g_43be70)
                v7 = v3;
            if ((int)v3 <= (int)v7)
            {
                i = 0;
                v7 = v3;
            }
            v8 = (int)(g_43c624 * v7) / (int)v3;
            if (v6 != v8 || !i)
            {
                if (v2)
                {
                    g_43ca08 = 1;
                    iter = &g_43c650.peRed;
                    g_434d30 = v2;
                    sub_4165d0();
                    v10 = a0;
                    v11 = a1;
                    v1 = g_43c624 - v8;
                    do
                    {
                        v12 = (int)(v1 * *v10 + v8 * *v11) / g_43c624;
                        if (g_436f87 == 3)
                        {
                            v0 = 15;
                            v12 = (int)(v12 * 10) / v0;
                        }
                        iter->peRed = v12;
                        v13 = (int)(v8 * v11[1] + v1 * v10[1]) / g_43c624;
                        if (g_436f87 == 3)
                        {
                            v0 = 15;
                            v13 = (int)(v13 * 10) / v0;
                        }
                        iter->peGreen = v13;
                        v14 = (int)(v8 * v11[2] + v1 * v10[2]) / g_43c624;
                        if (g_436f87 == 3)
                        {
                            v0 = 15;
                            v14 = (int)(v14 * 10) / v0;
                        }
                        iter->peBlue = v14;
                        iter += 1;
                        v10 += 4;
                        v11 += 4;
                    } while (iter < &g_43c9e0.peRed);
                    AnimatePalette(g_43bdf8, 0, 236, &g_43c650.peRed);
                    if (g_43b628 > 8)
                        blit_back_to_front(NULL);
                    g_43b652 = 1;
                    g_434d30 = v2;
                    sub_4165d0();
                }
                else
                {
                    node = &g_43c650.peRed;
                    v16 = a0;
                    v17 = a1;
                    v1 = g_43c624 - v8;
                    do
                    {
                        v18 = (int)(v1 * *v16 + v8 * *v17) / g_43c624;
                        if (g_436f87 == 3)
                        {
                            v0 = 15;
                            v18 = (int)(v18 * 10) / v0;
                        }
                        node->peRed = v18;
                        v19 = (int)(v8 * v17[1] + v1 * v16[1]) / g_43c624;
                        if (g_436f87 == 3)
                        {
                            v0 = 15;
                            v19 = (int)(v19 * 10) / v0;
                        }
                        node->peGreen = v19;
                        v20 = (int)(v8 * v17[2] + v1 * v16[2]) / g_43c624;
                        if (g_436f87 == 3)
                        {
                            v0 = 15;
                            v20 = (int)(v20 * 10) / v0;
                        }
                        node->peBlue = v20;
                        node += 1;
                        v16 += 4;
                        v17 += 4;
                    } while (node < &g_43c9e0.peRed);
                    AnimatePalette(g_43bdf8, 0, 236, &g_43c650.peRed);
                    if (g_43b628 > 8)
                        blit_back_to_front(NULL);
                }
            }
            v6 = v8;
            sub_4035d0();
        } while (i);
        if (v2)
        {
            g_43ca08 = 1;
            g_434d30 = v2;
            sub_4165d0();
        }
        g_43b62e = 0;
        return;
    }
    sub_4039e0(&g_434890, a1);
    pal_restore();
    return;
}
