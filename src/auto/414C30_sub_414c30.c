/* sub_414c30 @ 0x414C30 */
typedef struct ustruct_3 {
    int field_0;
    unsigned int field_4;
    int field_8;
    unsigned int field_c;
} ustruct_3;

typedef struct ustruct_10 {
    unsigned short field_0;
    char field_2;
    char padding_3[9];
    unsigned short field_c;
    char field_e;
    char field_f;
    char field_10;
    char field_11;
    char field_12;
    char field_13;
    char field_14;
} ustruct_10;

extern char *g_4294b8[];
extern char g_43236c;
extern HWND g_432384;
extern unsigned short g_4324f0;
extern unsigned short g_4324f2;
extern unsigned short g_4324f4;
extern unsigned short g_4324f6;
extern char g_436f87;
extern unsigned short g_43b62a;
extern unsigned short g_43b62c;
extern unsigned short g_43b650;
extern char g_43b670;

unsigned short sub_414c30(short a0)
{
    unsigned short v7;  // bx
    unsigned int v8;  // edi
    unsigned int v17;  // eax
    short i;  // ebp
    unsigned short v19;  // di
    unsigned int v20;  // ecx
    unsigned int v21;  // eax
    int v22;  // eax
    unsigned short v23;  // si
    unsigned short v24;  // bx
    unsigned int v25;  // edi
    unsigned int v26;  // 4105
    unsigned int v9;  // edi
    unsigned int v10;  // esi
    ustruct_10 *v11;  // ebp
    unsigned int v12;  // 4134
    HWND v13;  // eax
    unsigned short v14;  // si
    unsigned short v15;  // di
    unsigned short v16;  // ax
    uint48_t v0;  // [bp-0xca]
    int v1;  // [bp-0xc4], Other Possible Types: unsigned int
    char v2;  // [bp-0xc0]
    char v3;  // [bp-0xbc]
    char v4;  // [bp-0xb8]
    char v5;  // [bp-0xb4]
    char v6;  // [bp-0x70]

    ShowCursor(1);
    v7 = 0;
    sub_4121a0(64, 8, g_4294b8[a0], 229, 228, 0, 0);
    if (g_43b670 < 5)
        v7 = g_43b670;
    v9 = _INSERT(v8, 0, 0);
    do
    {
        v10 = (short)v9;
        v11 = &(&v6)[22 * v10];
        sub_404f40(v9, v11);
        v12 = _ccall(5, (unsigned short)v9 - v7, 1, 0);
        sub_414980(v9, v11, -(v12 & 1) + 230, 228);
        *(unsigned short *)&v9 = (unsigned short)v9 + 1;
        sub_403a70(&(&v2)[16 * v10], 64, v10 * 86 + 40, 576, v10 * 86 + 126);
    } while ((short)v9 < 5);
    blit_back_to_front(NULL);
    if (g_43b650)
    {
        v13 = GetFocus();
        if (v13 == g_432384)
        {
            v14 = g_4324f6;
            v15 = g_4324f0;
            if (v7 == 0xffff)
            {
                v16 = 32;
                *(unsigned short *)((char *)&v0 + 2) = 32;
            }
            else
            {
                v17 = v7 * 16;
                v16 = (unsigned short)*(int *)&(&v3)[v17] + 32;
                *(unsigned short *)((char *)&v0 + 2) = (unsigned short)*(int *)&(&v4)[v17] - 16;
            }
            i = 0;
            *(unsigned short *)&v0 = v16;
            do
            {
                if (v14 != g_4324f6 || v15 != g_4324f0 || (*(unsigned short *)&v1 = (int)((*(unsigned int *)((void*)&v0 + 2) & 0xffff) * g_43b62a) / g_4324f2, v19 = (int)((*(unsigned int *)&v0 & 0xffff) * g_43b62c) / g_4324f4, v20 = v1 & 0xffff, v21 = g_4324f6 - v20, (int)((g_4324f6 - v20 ^ (int)(g_4324f6 - v20) >> 31) - ((int)(g_4324f6 - v20) >> 31)) <= 1 && !(v22 = g_4324f0 - v19, (int)((g_4324f0 - v19 ^ (int)(g_4324f0 - v19) >> 31) - ((int)(g_4324f0 - v19) >> 31)) > 1)))
                    break;
                i += 1;
                v14 = (int)(v20 + g_4324f6) / 2;
                v15 = (int)(v19 + g_4324f0) / 2;
                sub_404110(v14, v15);
                wait_ticks(1);
            } while (i < 16);
            if (i >= 16)
                sub_404110((int)((*(unsigned int *)((void*)&v0 + 2) & 0xffff) * g_43b62a) / g_4324f2, (int)((*(unsigned int *)&v0 & 0xffff) * g_43b62c) / g_4324f4);
        }
    }
    if (!g_436f87)
        sub_40eb40(1);
    *(unsigned short *)&v0 = v7;
    while (1)
    {
        if (*(unsigned short *)&v0 != v7)
        {
            if (*(unsigned short *)&v0 != 0xffff)
                sub_414980(*(unsigned short *)&v0, &(&v6)[22 * *(unsigned short *)&v0], 230, 0xffff);
            if (v7 != 0xffff)
                sub_414980(v7, &(&v6)[22 * v7], 229, 0xffff);
            blit_back_to_front(NULL);
        }
        *(unsigned int *)((char *)&v0 + 2) = 0;
        v1 = 0;
        v23 = 0;
        *(unsigned short *)&v0 = v7;
        v24 = 0xffff;
        *(unsigned short *)((char *)&v0 + 2) = g_4324f2;
        *(unsigned short *)&v1 = g_4324f6;
        do
        {
            v25 = v23 * 16;
            if ((int)(g_43b62a * *(int *)&(&v2)[v25]) / (int)*(unsigned int *)((void*)&v0 + 2) <= v1 && (int)(g_43b62a * *(int *)&(&v4)[v25]) / (int)*(unsigned int *)((void*)&v0 + 2) >= v1 && (int)(g_43b62c * *(int *)&(&v3)[v25]) / g_4324f4 <= g_4324f0 && (int)(g_43b62c * *(int *)&(&v5)[v25]) / g_4324f4 >= g_4324f0)
            {
                v24 = v23;
                break;
            }
            v23 += 1;
        } while ((short)v23 < 5);
        if (!(g_43236c & 16))
        {
            if (g_43236c & 32)
            {
                sub_404180();
                v7 = v24;
                if (v7 != 0xffff)
                    break;
            }
            else if (g_43236c & 1)
            {
                v7 = 4;
                v26 = _ccall(14, 14, v24, 0, 0);
                if (!(v26 & 1))
                    v7 = *(unsigned short *)&v0 - 1;
                sub_404110((int)(g_43b62a * ((unsigned short)*(int *)&(&v4)[16 * v7] - 16)) / (int)*(unsigned int *)((void*)&v0 + 2), (int)(g_43b62c * ((unsigned short)*(int *)&(&v3)[16 * v7] + 32)) / g_4324f4);
                sub_4035d0();
                continue;
            }
            else
            {
                v7 = v24;
                if (g_43236c & 4)
                {
                    v7 = 0;
                    if ((short)v24 < 4)
                        v7 = *(unsigned short *)&v0 + 1;
                    sub_404110((int)(g_43b62a * ((unsigned short)*(int *)&(&v4)[16 * v7] - 16)) / (int)*(unsigned int *)((void*)&v0 + 2), (int)(g_43b62c * ((unsigned short)*(int *)&(&v3)[16 * v7] + 32)) / g_4324f4);
                }
            }
            sub_4035d0();
        }
        else
        {
            v24 = 0xffff;
            sub_404180();
            break;
        }
    }
    if (v24 != 0xffff)
        g_43b670 = v24;
    ShowCursor(0);
    return v24;
}
