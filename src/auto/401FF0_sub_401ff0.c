/* sub_401ff0 @ 0x401FF0 */
typedef struct st_401ff0_0 {
    short field_0;
} st_401ff0_0;

extern short g_4250f0;
extern short g_4250f4;
extern int g_43487c;
extern int g_434890;
extern int g_434a80;
extern unsigned short g_436f84;
extern char g_436f87;
extern unsigned short g_43b628;
extern int g_43b630;
extern char g_43b645;
extern unsigned short g_43bdfc;
extern unsigned short g_43be70;
extern int g_43be80;
extern unsigned short g_43c264;
extern unsigned short g_43c624;
extern unsigned int g_43c62c;
extern st_401ff0_0 *g_43c63c;

void sub_401ff0(short a0, unsigned short a1, unsigned short a2)
{
    unsigned int v24;  // d
    short i;  // ax
    unsigned int v33;  // esi
    unsigned int v34;  // edi
    unsigned int v35;  // id
    unsigned int v36;  // ac
    int v37;  // eax
    unsigned short v38;  // ax
    short v26;  // ax
    unsigned int v39;  // eax
    unsigned int v40;  // edx
    unsigned int v41;  // ecx
    unsigned int v42;  // eax
    unsigned int v43;  // cc_op
    int v44;  // eax
    unsigned int v45;  // 4152
    unsigned int v46;  // cc_dep2
    unsigned int v47;  // eax
    unsigned int v48;  // 4147
    short j;  // ax
    unsigned int n;  // ecx
    unsigned int *node;  // edi
    unsigned int *v51;  // esi
    unsigned int v52;  // ecx
    unsigned int v54;  // 4097
    unsigned int v55;  // 4115
    unsigned int i0;  // ecx
    unsigned int *iter;  // edi
    unsigned int v58;  // ecx
    short v28;  // ax
    unsigned int v60;  // 4097
    unsigned int v61;  // eax
    short k;  // ax
    short l;  // ax
    short v64;  // ax
    unsigned int v29;  // 4121
    unsigned int v30;  // eax
    unsigned int v31;  // 4144
    unsigned int v32;  // ebx
    unsigned int v0;  // [bp-0x404]
    unsigned int v1;  // [bp-0x400]
    unsigned int v2;  // [bp-0x3fc]
    char *v3;  // [bp-0x3f8]
    unsigned int v4;  // [bp-0x3f4]
    unsigned int v5;  // [bp-0x3f0]
    unsigned int v6;  // [bp-0x3ec]
    int v7;  // [bp-0x3e8], Other Possible Types: unsigned int
    unsigned int v8;  // [bp-0x3e4]
    int v9;  // [bp-0x3e0]
    int v10;  // [bp-0x3dc]
    int v11;  // [bp-0x3d8]
    char v12;  // [bp-0x3d4]
    unsigned int v13;  // [bp-0x24]
    int v14;  // [bp-0x20]
    unsigned int v15;  // [bp-0x1c]
    unsigned int v16;  // [bp-0x18]
    int v17;  // [bp-0x14], Other Possible Types: unsigned int
    unsigned short v18;  // [bp-0xe]
    unsigned short v19;  // [bp-0xc]
    short m;  // [bp-0xa]
    unsigned short v21;  // [bp-0x8]
    uint48_t v22;  // [bp-0x6]
    char v23;  // [bp+0x0]

    v24 = 1;
    *(char **)((char *)&v22 + 2) = &v23;
    g_43c62c = sub_41cdb0(g_43487c, v9, v10, v11);
    g_43c63c = g_43c62c + 40;
    i = 128;
    do
    {
        v26 = i + 1;
        *(unsigned short *)&g_43c63c[i] = 229;
        i = v26;
    } while (i < 228);
    j = 236;
    do
    {
        v28 = j + 1;
        *(unsigned short *)&g_43c63c[j] = 229;
        j = v28;
    } while (j < 0x100);
    sub_41cdd0(g_43487c);
    sub_4039e0(&v12, &g_434890);
    sub_40e770(&g_434a80, 0, 0, 0);
    if (a1 == 1)
        sub_40fb80();
    else
        pal_scale(g_43c624 * 10 / 15, 0);
    v29 = _ccall(5, g_436f84, 1, 0);
    v18 = -(-(v29 & 1));
    if (g_43b628 > 8)
        v18 = 0;
    v15 = sub_41cdb0(g_43487c) + 1064;
    v13 = sub_41cdb0(g_43b630) + 1064;
    v30 = sub_41cdc0(g_43be80);
    sub_41cee0(16, 10, v30 + *(short *)(v30 + a0 * 2 + 2), 229, 228);
    v31 = _ccall(5, a1, 1, 0);
    v21 = -(-(v31 & 1));
    v22 = (a1 == 1 ? _INSERT(v22, 0, 0) : _INSERT(v22, 0, g_43c624 * 10 / 15));
    if (a1 == 2)
    {
        g_4250f4 = 0;
        g_4250f0 = 0;
    }
    else
    {
        g_4250f4 = 128;
    }
    while (1)
    {
        v14 = sub_403ff0();
        v19 = 0;
        v16 = 0;
        m = 0;
        do
        {
            v37 = _INSERT(CONCAT(m * 2, 0), 0, m * 2 + g_4250f0);
            v38 = sub_41c9e0(v37);
            v39 = g_4250f4 * v38;
            v40 = (int)(v39) >> 31 & 0x3ffff;
            v41 = m;
            v42 = (short)((int)(v39 + v40) >> 18);
            v43 = 3;
            v44 = v42 + v41;
            v17 = v44;
            v45 = _ccall(8, 3, v42, v41, 0);
            v46 = v41;
            if (!(v45 & 1) && !(v43 = 6, v42 = v44, v46 = 480, v44 >= 480))
            {
                v47 = v44 * 5;
                v17 = v47 * 128;
                v48 = _ccall(24, v47 * 128, v47 * 64, 0);
                v8 = v48 | 0x202 | v24 & 0x400 | v35 * 0x200000 & 0x200000 | v36 * 0x40000 & 0x40000;
                v7 = v17;
                v6 = v41;
                v5 = v40;
                v4 = v32;
                v3 = &v8;
                v2 = (char *)&v22 + 2;
                v1 = v33;
                v0 = v34;
                n = 160;
                node = v15 + v16;
                v51 = v13 + v17;
                do
                {
                    v52 = n;
                    *node = *node & 0x80808080 | *v51;
                    node += 1;
                    v51 += 1;
                    n = v52 - 1;
                } while (n);
                v33 = v1;
                v34 = v0;
                v54 = v8;
                v24 = (v54 >> 10 & 1 ? 0xffffffff : 1);
                v35 = v54 >> 21 & 1;
                v36 = v54 >> 18 & 1;
            }
            else
            {
                v55 = _ccall(v43, v42, v46, 0);
                v8 = v55 | 0x202 | v24 & 0x400 | v35 * 0x200000 & 0x200000 | v36 * 0x40000 & 0x40000;
                v7 = v44;
                v6 = v41;
                v5 = v40;
                v4 = v32;
                v3 = &v8;
                v2 = (char *)&v22 + 2;
                v1 = v33;
                v0 = v34;
                i0 = 160;
                iter = v15 + v16;
                do
                {
                    v58 = i0;
                    *iter = *iter & 0x80808080;
                    *iter = *iter | 0x7c7c7c7c;
                    iter += 1;
                    i0 = v58 - 1;
                } while (i0);
                v33 = v1;
                v34 = v0;
                v60 = v8;
                v24 = (v60 >> 10 & 1 ? 0xffffffff : 1);
                v35 = v60 >> 21 & 1;
                v36 = v60 >> 18 & 1;
            }
            v16 += 640;
            m += 1;
        } while (m < 480);
        g_4250f0 = g_4250f0 + 3;
        if (g_4250f0 >= 360)
            g_4250f0 = g_4250f0 - 360;
        if (!v21)
        {
            if (a1 == 1)
            {
                v33 = g_43c624;
                v61 = g_43c624 * 10 / 15;
                if (*(unsigned short *)&v22 < (int)v61)
                {
                    v22 = (g_43b628 <= 8 ? _INSERT(v22, 0, *(unsigned short *)&v22 + 3) : _INSERT(v22, 0, *(unsigned short *)&v22 + 6));
                    v22 = v22;
                    if (*(unsigned short *)&v22 >= g_43c624)
                        *(unsigned short *)&v22 = v61;
                    pal_scale(*(unsigned int *)&v22, 0);
                    if (g_43b628 > 8)
                        v19 = 1;
                }
                else
                {
                    v21 = 1;
                }
            }
            else if (a1 != 2)
            {
                v21 = 1;
            }
            else if (g_4250f4 >= 128)
            {
                g_4250f4 = 128;
                v21 = 1;
            }
            else if (v18)
            {
                g_4250f4 = g_4250f4 + 1;
            }
            else
            {
                g_4250f4 = g_4250f4 + 4;
            }
        }
        else
        {
            if (!g_43b645 && v21 == 1)
            {
                sub_402b50(g_43487c);
                v21 = 2;
            }
            else if (v21 == 2)
            {
                if (a2 == 1)
                {
                    if (!*(unsigned short *)&v22)
                        break;
                    v22 = (g_43b628 <= 8 ? _INSERT(v22, 0, *(unsigned short *)&v22 - 3) : _INSERT(v22, 0, *(unsigned short *)&v22 - 6));
                    v22 = v22;
                    if ((short)*(unsigned short *)&v22 < 0)
                        *(unsigned short *)&v22 = 0;
                    sub_40f360(*(unsigned int *)&v22, 0);
                    if (g_43b628 > 8)
                        v19 = 1;
                }
                else
                {
                    if (a2 != 2)
                        break;
                    if (g_4250f4 <= 0)
                    {
                        g_4250f4 = 0;
                        break;
                    }
                    else if (v18)
                    {
                        g_4250f4 = g_4250f4 - 2;
                    }
                    else
                    {
                        g_4250f4 = g_4250f4 - 8;
                    }
                }
            }
        }
        if (g_43b645)
        {
            sub_41cf80();
        }
        else if (g_43be70 == 1 || g_43c264 == 1 && g_43bdfc == 1)
        {
            break;
        }
        if (!v19)
            blit_back_to_front(0);
        wait_since(v14, 1);
    }
    sub_41cde0(g_43be80);
    sub_41cdd0(g_43487c);
    sub_41cdd0(g_43b630);
    g_43c62c = sub_41cdb0(g_43487c);
    g_43c63c = g_43c62c + 40;
    k = 128;
    do
    {
        *(short *)&g_43c63c[k] = k;
        k += 1;
    } while (k < 228);
    l = 236;
    do
    {
        v64 = l + 1;
        *(unsigned short *)&g_43c63c[l] = 0;
        l = v64;
    } while (l < 0x100);
    sub_41cdd0(g_43487c);
    if (!a2)
    {
        sub_4039e0(&g_434890, &v12);
        sub_402b50(g_43487c);
        g_436f87 = 3;
        blit_back_to_front(0);
        return;
    }
    else if (a2 == 1)
    {
        sub_4039e0(&g_434890, &v12);
        sub_40fb80();
        bg_load(0);
        sub_403c40(g_43487c);
        sub_40eb40(1);
        return;
    }
    else
    {
        if (a2 != 2)
            return;
        sub_403d00(g_43487c, g_43b630);
        sub_4039e0(&g_434890, &v12);
        pal_scale(g_43c624 * 10 / 15, 0);
        g_436f87 = 3;
        blit_back_to_front(0);
        return;
    }
}
