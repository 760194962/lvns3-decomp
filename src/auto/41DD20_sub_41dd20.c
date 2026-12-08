/* sub_41dd20 @ 0x41DD20 */
extern unsigned short g_42a3f8;
extern char g_42a400;
extern char g_42a488;
extern unsigned int g_42f424;
extern short g_42f428;
extern short g_42f42c;

void sub_41dd20(int a0, char *a1)
{
    unsigned short v1;  // ax
    char v2;  // 4110
    unsigned int v3;  // eax
    char v0;  // [bp+0xc]

    g_42f424 = &v0;
    g_42a3f8 = 0;
    g_42f42c = 0;
    g_42f428 = 0;
    v1 = *a1;
    g_42f42c = 1;
    if (v1)
    {
        do
        {
            if (v1 == 94)
            {
                v2 = a1[g_42f42c];
                g_42f42c = g_42f42c + 1;
                *(char *)(g_42f428 + a0) = v2;
                g_42f428 = g_42f428 + 1;
            }
            else if (v1 == 37)
            {
                sub_41ded0(a0, a1);
            }
            else if (v1 == 38)
            {
                g_42a3f8 = 0;
            }
            else if (v1 == 64)
            {
                g_42a3f8 = 1;
            }
            else if (v1 == 35)
            {
                g_42a3f8 = 2;
            }
            else if ((short)v1 < 128)
            {
                *(char *)(g_42f428 + a0) = v1;
                g_42f428 = g_42f428 + 1;
            }
            else if ((short)v1 < 160 || (short)v1 > 223)
            {
                *(char *)(g_42f428 + a0) = v1;
                g_42f428 = g_42f428 + 1;
                *(char *)(g_42f428 + a0) = a1[g_42f42c];
                g_42f42c = g_42f42c + 1;
                g_42f428 = g_42f428 + 1;
            }
            else if (!g_42a3f8)
            {
                *(char *)(g_42f428 + a0) = v1;
                g_42f428 = g_42f428 + 1;
            }
            else
            {
                v3 = (short)(v1 * 2 - 320);
                *(short *)(g_42f428 + a0) = (g_42a3f8 == 1 ? *(short *)&(&g_42a488)[v3] : *(short *)&(&g_42a400)[v3]);
                g_42f428 = g_42f428 + 2;
            }
            v1 = a1[g_42f42c];
            g_42f42c = g_42f42c + 1;
        } while (v1);
    }
    *(char *)(g_42f428 + a0) = 0;
    return;
}
