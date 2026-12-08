/* sub_419f30 @ 0x419F30 */
typedef struct ustruct_3 {
    int field_0;
    unsigned int field_4;
    int field_8;
    unsigned int field_c;
} ustruct_3;

extern unsigned short g_429fd0[];
extern int g_43487c;
extern char g_434d30;
extern unsigned short g_436f84;
extern unsigned short g_43b62e;
extern int g_43b630;
extern unsigned short g_43b652;
extern unsigned short g_43bdfc;
extern unsigned short g_43be70;
extern unsigned short g_43c264;
extern unsigned short g_43ca08;
extern unsigned int g_43ca40;

void sub_419f30(char a0)
{
    unsigned int v21;  // d
    unsigned int v28;  // edx
    unsigned int v29;  // 4112
    unsigned int v30;  // id
    unsigned int v31;  // ac
    unsigned int v32;  // ecx
    unsigned int *iter;  // esi
    unsigned int *iter1;  // edi
    unsigned int k;  // ecx
    unsigned int v36;  // ecx
    unsigned int v22;  // esi
    unsigned int v37;  // edx
    unsigned int v23;  // edi
    unsigned int v24;  // ebx
    unsigned int v25;  // ecx
    unsigned int v26;  // eax
    unsigned int v27;  // ecx
    unsigned int v0;  // [bp-0x5c]
    unsigned int v1;  // [bp-0x58]
    char *v2;  // [bp-0x54]
    char *v3;  // [bp-0x50]
    unsigned int v4;  // [bp-0x4c]
    unsigned int v5;  // [bp-0x48]
    unsigned int v6;  // [bp-0x44]
    unsigned int v7;  // [bp-0x40]
    unsigned int v8;  // [bp-0x3c]
    unsigned int v9;  // [bp-0x2c]
    unsigned int v10;  // [bp-0x28]
    unsigned int j;  // [bp-0x24]
    unsigned int v12;  // [bp-0x24]
    unsigned int v13;  // [bp-0x20]
    unsigned int v14;  // [bp-0x1c]
    unsigned int *node;  // [bp-0x18]
    unsigned int *v16;  // [bp-0x14]
    int i;  // [bp-0x10]
    int iter2;  // [bp-0xc]
    unsigned int v19;  // [bp-0x8]
    char v20;  // [bp-0x4]

    v21 = 1;
    if (g_43be70 != 1 && g_436f84 != 1 && (g_43c264 != 1 || g_43bdfc != 1))
    {
        g_43b62e = 1;
        v19 = g_434d30;
        if (g_434d30)
        {
            g_43b652 = 1;
            sub_4165d0();
        }
        v9 = sub_41cdb0(g_43487c) + 1064;
        v10 = sub_41cdb0(g_43b630) + 1064;
        i = 0;
        v13 = &g_429fd0[(char)(a0 % 3)];
        do
        {
            v14 = sub_403ff0();
            iter2 = i;
            v24 = v10;
            v25 = ((unsigned short)(*(short *)v13) >> 2) + ((int)((479 - i) * 640 + ((int)((479 - i) * 640) >> 31 & 3)) >> 2);
            node = v9 + v25 * 4;
            v16 = v24 + v25 * 4;
            v26 = (unsigned int)sub_403a70(&g_43ca40, 640, 480, 0, 0);
            j = 16;
            do
            {
                v12 = j;
                if (iter2 >= 0 && iter2 < 480)
                {
                    v29 = _ccall(6, iter2, 480, 0);
                    v8 = v29 | 0x202 | v21 & 0x400 | v30 * 0x200000 & 0x200000 | v31 * 0x40000 & 0x40000;
                    v7 = v26;
                    v6 = v27;
                    v5 = v28;
                    v4 = v24;
                    v3 = &v8;
                    v2 = &v20;
                    v1 = v22;
                    v0 = v23;
                    v32 = 80;
                    iter = v16;
                    iter1 = node;
                    while (k)
                    {
                        k = v32;
                        if (!k)
                            break;
                        v36 = k - 1;
                        *iter1 = *iter;
                        iter1 += 1;
                        iter += 1;
                        v32 = v36;
                        break;
                    }
                    v22 = v1;
                    v23 = v0;
                    v21 = (v8 >> 10 & 1 ? 0xffffffff : 1);
                    node += 2720;
                    v37 = *(short *)v13;
                    v16 += 2720;
                    v26 = (unsigned int)sub_403a90(&g_43ca40, v37, iter2, v37 + 320, iter2 + 1);
                    v27 = v36;
                }
                else
                {
                    v26 = 10880;
                    node += 2720;
                    v16 += 2720;
                }
                iter2 -= 0x11;
                j = v12 - 1;
            } while (j);
            if (v19)
            {
                v22 = 1;
                g_43ca08 = 1;
                g_434d30 = v19;
                sub_4165d0();
                blit_back_to_front(NULL);
                wait_since(v14, 2);
                g_43b652 = 1;
                g_434d30 = v19;
                sub_4165d0();
            }
            else
            {
                blit_back_to_front(&g_43ca40);
                wait_since(v14, 2);
            }
            i += 16;
        } while (i < 736);
        sub_41cdd0(g_43487c);
        sub_41cdd0(g_43b630);
        if (v19)
        {
            g_43ca08 = 1;
            g_434d30 = v19;
            sub_4165d0();
        }
        g_43b62e = 0;
        return;
    }
    sub_418c10(a0);
    return;
}
