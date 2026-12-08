/* sub_4157d0 @ 0x4157D0 */
typedef struct ustruct_3 {
    int field_0;
    unsigned int field_4;
    int field_8;
    unsigned int field_c;
} ustruct_3;

extern char g_43236c;
extern HWND g_432384;
extern unsigned short g_4324f0;
extern unsigned short g_4324f2;
extern unsigned short g_4324f4;
extern unsigned short g_4324f6;
extern int g_43487c;
extern char g_434d30;
extern unsigned short g_434e34;
extern unsigned short g_434e36;
extern char g_436f87;
extern unsigned short g_43b62a;
extern unsigned short g_43b62c;
extern unsigned int g_43b630;
extern unsigned short g_43b650;
extern unsigned short g_43be70;
extern unsigned short g_43be84;
extern unsigned short g_43c64a;
extern unsigned int g_43ca40;

unsigned short sub_4157d0(char **a0, unsigned short a1, unsigned int a2, unsigned short a3, unsigned short a4, unsigned short a5)
{
    char *v11;  // ebx
    char *j;  // edx
    char *v20;  // edx
    unsigned short v21;  // si
    unsigned short v22;  // si
    HWND v23;  // eax
    unsigned short v24;  // si
    int v25;  // eax
    unsigned int v26;  // ecx
    short i;  // di
    unsigned short v28;  // cx
    unsigned int v12;  // esi
    unsigned int v29;  // eax
    int v30;  // eax
    unsigned int v31;  // ecx
    char *v32;  // ecx
    char v33;  // 4107
    unsigned short v34;  // di
    unsigned short v35;  // cx
    unsigned int v36;  // edi
    char *v37;  // ecx
    unsigned short v38;  // bx
    unsigned int v13;  // esi
    unsigned int v14;  // ebp
    unsigned short v15;  // si
    char *v16;  // edi
    unsigned short v17;  // cx
    unsigned int v18;  // 4123
    char v0;  // [bp-0xf7]
    unsigned short iter;  // [bp-0xf6]
    unsigned short v2;  // [bp-0xf6]
    unsigned int v3;  // [bp-0xf4]
    unsigned short v4;  // [bp-0xf0]
    char v5;  // [bp-0xee]
    char v6;  // [bp-0xc0]
    unsigned int v7;  // [bp-0xbc]
    char v8;  // [bp-0xb8]
    unsigned int v9;  // [bp-0xb4]
    unsigned short v10;  // [bp+0x1c]

    ShowCursor(1);
    g_43be70 = 0;
    v0 = 1;
    if ((short)a1 > 12)
        a1 = 12;
    if (a3 >= a1)
        a3 = 0xffff;
    v2 = a3;
    while (1)
    {
        if (v0)
        {
            v15 = 0;
            if ((short)a1 > 0)
            {
                v11 = NULL;
                v14 = 4;
                do
                {
                    sub_403a70(&g_43ca40, 640, 480, 0, 0);
                    v16 = v15;
                    v17 = 230;
                    if (v16[a2])
                    {
                        v18 = _ccall(5, v2 - v15, 1, 0);
                        v17 = (unsigned short)-(v18 & 1) + 230;
                    }
                    while (1)
                    {
                        for (j = *(int *)((char *)a0 + 0x4 * v16); *j == 185; j += 2)
                        {
                            g_434e34 = j[1] * 8;
                        }
                        if (*j != 186)
                            break;
                        g_434e36 = j[1];
                        v20 = j + 1;
                        g_434e36 = g_434e36 + v20[1] * 0x100;
                        j = v20 + 2;
                    }
                    *(unsigned short *)((char *)&v4 + 0x4 * v16) = g_434e34;
                    *(unsigned short *)(&v5 + 0x4 * v16) = g_434e36;
                    g_43be70 = 0;
                    sub_4121a0(g_434e34, g_434e36, j, v17, 228, 0, 0);
                    v15 += 1;
                    sub_403b40(&v6 + 0x10 * v16, &g_43ca40);
                    g_434e36 = g_434e36 + 4;
                } while (v15 < a1);
            }
            v0 = 0;
            v21 = 0;
            if ((short)a1 > 0)
            {
                do
                {
                    v22 = v21 + 1;
                    sub_403b00(&g_43ca40, &(&v6)[16 * v21]);
                    v21 = v22;
                } while (v21 < a1);
            }
            blit_back_to_front(&g_43ca40);
            if (g_43b650 && v10)
            {
                v23 = GetFocus();
                if (v23 == g_432384)
                {
                    *(unsigned short *)&v11 = g_4324f6;
                    *(unsigned short *)&v14 = g_4324f0;
                    if (v2 == 0xffff)
                    {
                        v24 = v6 - 16;
                        v25 = v7 + v9;
                    }
                    else
                    {
                        v26 = v2 * 16;
                        v24 = (unsigned short)*(int *)&(&v6)[v26] + 8;
                        v25 = *(int *)((char *)&v7 + v26) + *(int *)((char *)&v9 + v26);
                    }
                    i = 0;
                    *(unsigned short *)&v3 = (unsigned short)&v25;
                    do
                    {
                        if ((unsigned short)v11 != g_4324f6 || (unsigned short)v14 != g_4324f0 || (v14 = g_4324f6, v11 = (unsigned short)((int)(v24 * g_43b62a) / g_4324f2), v28 = (int)((v3 & 0xffff) * g_43b62c) / g_4324f4, v29 = g_4324f6 - v11, (int)((g_4324f6 - v11 ^ g_4324f6 - v11 >> 31) - (g_4324f6 - v11 >> 31)) <= 1 && !(v30 = g_4324f0 - v28, (int)((g_4324f0 - v28 ^ (int)(g_4324f0 - v28) >> 31) - ((int)(g_4324f0 - v28) >> 31)) > 1)))
                            break;
                        i += 1;
                        *(unsigned short *)&v11 = &v11[g_4324f6] / 2;
                        v14 = _INSERT(g_4324f6, 0, (int)(v28 + g_4324f0) / 2);
                        sub_404110((unsigned short)v11, v14);
                        wait_ticks(1);
                    } while (i < 16);
                    if (i >= 16)
                        sub_404110((int)(v24 * g_43b62a) / g_4324f2, (int)((v3 & 0xffff) * g_43b62c) / g_4324f4);
                }
            }
            if (!g_436f87)
                sub_40eb40(1);
            sub_404180();
            v13 = v12;
        }
        if (v2 != a3)
        {
            sub_403a70(&g_43ca40, 640, 480, 0, 0);
            if ((short)a3 >= 0)
            {
                g_43be70 = 0;
                v31 = a3 * 4;
                v11 = *(int *)&(&v5)[v31];
                sub_4121a0(*(int *)((char *)&v4 + v31), (unsigned short)v11, *(int *)((char *)a0 + v31), 230, 228, 0, 0);
            }
            if ((short)v2 >= 0)
            {
                v32 = v2;
                v33 = v32[a2];
                g_43be70 = 0;
                v11 = *(int *)((char *)a0 + 0x4 * v32);
                sub_4121a0(*(int *)((char *)&v4 + 0x4 * v32), *(int *)(&v5 + 0x4 * v32), v11, 229 + (v33 < 1), 228, 0, 0);
            }
            blit_back_to_front(&g_43ca40);
        }
        iter = 0xffff;
        v34 = 0;
        a3 = v2;
        if ((short)a1 > 0)
        {
            v11 = g_4324f6;
            v3 = g_4324f2;
            do
            {
                v13 = v34 * 16;
                if ((int)(g_43b62a * *(int *)&(&v6)[v13]) / (int)v3 <= g_4324f6 && (int)(g_43b62a * *(int *)&(&v8)[v13]) / (int)v3 >= g_4324f6 && (v14 = g_4324f0, (int)(g_43b62c * *(int *)((char *)&v7 + v13)) / g_4324f4 <= g_4324f0 && (int)(g_43b62c * *(int *)((char *)&v9 + v13)) / g_4324f4 >= g_4324f0))
                {
                    iter = v34;
                    break;
                }
                v34 += 1;
            } while (v34 < a1);
        }
        if (g_43236c & 9)
        {
            v35 = a1;
            if (iter == 0xffff)
            {
                iter = v35 - 1;
            }
            else
            {
                iter = v35 + iter - 1;
                if (iter >= v35)
                    iter -= v35;
            }
        }
        else
        {
            if (!(g_43236c & 6))
                goto LABEL_415dae;
            if (iter == 0xffff)
            {
                iter = 0;
            }
            else
            {
                iter += 1;
                if (iter >= a1)
                    iter -= a1;
            }
        }
        v36 = iter * 16;
        *(unsigned short *)&v13 = (int)(g_43b62a * ((unsigned short)*(int *)&(&v6)[v36] + 8)) / g_4324f2;
        sub_404110(v13, (int)(g_43b62c * (unsigned short)((*(int *)((char *)&v7 + v36) + *(int *)((char *)&v9 + v36)) / 2)) / g_4324f4);
LABEL_415dae:
        v2 = iter;
        if (g_43236c & 16)
        {
            sub_404180();
            if (a5 && g_43be84 == 4)
            {
                sub_415110();
                g_43be70 = 0;
                if (!g_43c64a)
                {
                    sub_413920(*a0);
                    g_434e36 = g_434e36 + 12;
                    blit_back_to_front(&g_43ca40);
                    v0 = 1;
                }
                else
                {
                    v2 = 0xffff;
                    break;
                }
            }
            if (a4)
            {
                v2 = 0xffff;
                break;
            }
        }
        else if (g_43236c & 32)
        {
            sub_404180();
            if (v2 != 0xffff && !(v37 = v2, !v37[a2]))
            {
                v38 = *(int *)(&v5 + 0x4 * v37);
                g_43be70 = 0;
                sub_4121a0(*(int *)((char *)&v4 + 0x4 * v37), v38, *(int *)((char *)a0 + 0x4 * v37), 229, 228, 0, 0);
                blit_back_to_front(&g_43ca40);
                break;
            }
        }
        else if (g_43236c & 64)
        {
            sub_404180();
            if (a5 && g_43be84 == 4)
            {
                sub_403d00(g_43487c, g_43b630);
                if (!g_434d30)
                    blit_back_to_front(NULL);
                pal_undim();
                sub_404040();
                pal_dim();
                sub_413920(*a0);
                g_434e36 = g_434e36 + 12;
                blit_back_to_front(&g_43ca40);
                v0 = 1;
            }
        }
        sub_4035d0();
    }
    g_43be70 = 0;
    ShowCursor(0);
    return v2;
}
