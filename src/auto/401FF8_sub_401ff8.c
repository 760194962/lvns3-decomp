/* sub_401ff8 @ 0x401FF8 */
typedef struct st_401ff8_0 {
    short field_0;
} st_401ff8_0;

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
extern st_401ff8_0 *g_43c63c;

unsigned int sub_401ff8(void)
{
    unsigned int v13;  // d
    int v14;  // eax
    unsigned int v23;  // 4144
    unsigned int v24;  // 4145
    unsigned int v25;  // ebx
    unsigned int v26;  // esi
    unsigned int v27;  // edi
    void* v28;  // ebp
    short i;  // ax
    unsigned int v29;  // id
    unsigned int v30;  // ac
    int v31;  // eax
    unsigned short v32;  // ax
    unsigned int v33;  // eax
    unsigned int v34;  // edx
    unsigned int v35;  // ecx
    unsigned int v36;  // eax
    unsigned int v37;  // cc_op
    short v16;  // ax
    unsigned int v38;  // cc_dep1
    unsigned int v39;  // cc_dep2
    int v40;  // eax
    unsigned int v41;  // 4152
    unsigned int v42;  // eax
    unsigned int v43;  // eax
    unsigned int v44;  // 4147
    unsigned int m;  // ecx
    unsigned int *node;  // edi
    unsigned int *v47;  // esi
    short j;  // ax
    unsigned int v48;  // ecx
    unsigned int v50;  // 4097
    unsigned int v51;  // 4115
    unsigned int n;  // ecx
    unsigned int *iter;  // edi
    unsigned int v54;  // ecx
    unsigned int v56;  // 4097
    unsigned int v57;  // eax
    short v18;  // ax
    short k;  // ax
    short l;  // ax
    short v60;  // ax
    unsigned int v61;  // eax
    void* v19;  // ebp
    unsigned int v20;  // 4121
    unsigned short v21;  // 4111
    unsigned int v22;  // eax
    unsigned int v0;  // [bp-0x400]
    unsigned int v1;  // [bp-0x3fc]
    void* v2;  // [bp-0x3f8]
    char *v3;  // [bp-0x3f4]
    unsigned int v4;  // [bp-0x3f0]
    unsigned int v5;  // [bp-0x3ec]
    unsigned int v6;  // [bp-0x3e8]
    int v7;  // [bp-0x3e4], Other Possible Types: unsigned int
    unsigned int v8;  // [bp-0x3e0]
    int v9;  // [bp-0x3dc]
    int v10;  // [bp-0x3d8]
    int v11;  // [bp-0x3d4]

    v13 = 1;
    g_43c62c = sub_41cdb0(v14, v9, v10, v11);
    g_43c63c = g_43c62c + 40;
    i = 128;
    do
    {
        v16 = i + 1;
        *(unsigned short *)&g_43c63c[i] = 229;
        i = v16;
    } while (i < 228);
    j = 236;
    do
    {
        v18 = j + 1;
        *(unsigned short *)&g_43c63c[j] = 229;
        j = v18;
    } while (j < 0x100);
    sub_41cdd0(g_43487c);
    sub_4039e0(v19 - 976, &g_434890);
    sub_40e770(&g_434a80, 0, 0, 0);
    if ((short)v19[12] == 1)
        sub_40fb80();
    else
        pal_scale(g_43c624 * 10 / 15, 0);
    v20 = _ccall(5, g_436f84, 1, 0);
    v21 = g_43b628;
    *(unsigned short *)((char *)v19 - 10) = -(-(v20 & 1));
    if (v21 > 8)
        *(unsigned short *)((char *)v19 - 10) = 0;
    *(unsigned int *)((char *)v19 - 24) = sub_41cdb0(g_43487c) + 1064;
    *(unsigned int *)((char *)v19 - 32) = sub_41cdb0(g_43b630) + 1064;
    v22 = sub_41cdc0(g_43be80);
    sub_41cee0(16, 10, v22 + *(short *)(v22 + (short)v19[8] * 2 + 2), 229, 228);
    v23 = _ccall(5, (short)v19[12], 1, 0);
    v24 = (short)v19[12];
    *(unsigned short *)((char *)v19 - 4) = -(-(v23 & 1));
    if ((unsigned short)v24 == 1)
        *(unsigned short *)((char *)v19 - 2) = 0;
    else
        *(unsigned short *)((char *)v19 - 2) = g_43c624 * 10 / 15;
    if ((short)v19[12] == 2)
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
        *(unsigned int *)((char *)v28 - 28) = sub_403ff0();
        *(unsigned short *)((char *)v28 - 8) = 0;
        *(unsigned int *)((char *)v28 - 20) = 0;
        *(unsigned short *)((char *)v28 - 6) = 0;
        do
        {
            v31 = _INSERT(CONCAT(*(short *)((char *)v28 - 6) * 2, 0), 0, *(short *)((char *)v28 - 6) * 2 + g_4250f0);
            v32 = sub_41c9e0(v31);
            v33 = g_4250f4 * v32;
            v34 = (int)(v33) >> 31 & 0x3ffff;
            v35 = *(short *)((char *)v28 - 6);
            v36 = (short)((int)(v33 + v34) >> 18);
            v37 = 3;
            v38 = v36;
            v39 = v35;
            v40 = v36 + v35;
            *(int *)((char *)v28 - 16) = v40;
            v41 = _ccall(8, 3, v36, v35, 0);
            if (!(v41 & 1) && !(v37 = 6, v38 = v40, v39 = 480, v40 >= 480))
            {
                v42 = v40 * 5;
                v43 = v42 * 128;
                *(unsigned int *)((char *)v28 - 16) = v43;
                v44 = _ccall(24, v42 * 128, v42 * 64, 0);
                v8 = v44 | 0x202 | v13 & 0x400 | v29 * 0x200000 & 0x200000 | v30 * 0x40000 & 0x40000;
                v7 = v43;
                v6 = v35;
                v5 = v34;
                v4 = v25;
                v3 = &v8;
                v2 = v28;
                v1 = v26;
                v0 = v27;
                m = 160;
                node = *(int *)((char *)v28 - 24) + *(int *)((char *)v28 - 20);
                v47 = *(int *)((char *)v28 - 32) + *(int *)((char *)v28 - 16);
                do
                {
                    v48 = m;
                    *node = *node & 0x80808080 | *v47;
                    node += 1;
                    v47 += 1;
                    m = v48 - 1;
                } while (m);
                v28 = v2;
                v26 = v1;
                v27 = v0;
                v50 = v8;
                v13 = (v50 >> 10 & 1 ? 0xffffffff : 1);
                v29 = v50 >> 21 & 1;
                v30 = v50 >> 18 & 1;
            }
            else
            {
                v51 = _ccall(v37, v38, v39, 0);
                v8 = v51 | 0x202 | v13 & 0x400 | v29 * 0x200000 & 0x200000 | v30 * 0x40000 & 0x40000;
                v7 = v40;
                v6 = v35;
                v5 = v34;
                v4 = v25;
                v3 = &v8;
                v2 = v28;
                v1 = v26;
                v0 = v27;
                n = 160;
                iter = *(int *)((char *)v28 - 24) + *(int *)((char *)v28 - 20);
                do
                {
                    v54 = n;
                    *iter = *iter & 0x80808080;
                    *iter = *iter | 0x7c7c7c7c;
                    iter += 1;
                    n = v54 - 1;
                } while (n);
                v28 = v2;
                v26 = v1;
                v27 = v0;
                v56 = v8;
                v13 = (v56 >> 10 & 1 ? 0xffffffff : 1);
                v29 = v56 >> 21 & 1;
                v30 = v56 >> 18 & 1;
            }
            *(unsigned int *)((char *)v28 - 20) = *(int *)((char *)v28 - 20) + 640;
            *(unsigned short *)((char *)v28 - 6) = *(short *)((char *)v28 - 6) + 1;
        } while (*(short *)((char *)v28 - 6) < 480);
        g_4250f0 = g_4250f0 + 3;
        if (g_4250f0 >= 360)
            g_4250f0 = g_4250f0 - 360;
        if (!*(short *)((char *)v28 - 4))
        {
            if ((short)v28[12] == 1)
            {
                v26 = g_43c624;
                v57 = g_43c624 * 10 / 15;
                if (*(short *)((char *)v28 - 2) < (int)v57)
                {
                    if (g_43b628 <= 8)
                        *(unsigned short *)((char *)v28 - 2) = *(short *)((char *)v28 - 2) + 3;
                    else
                        *(unsigned short *)((char *)v28 - 2) = *(short *)((char *)v28 - 2) + 6;
                    if (*(short *)((char *)v28 - 2) >= g_43c624)
                        *(unsigned short *)((char *)v28 - 2) = v57;
                    pal_scale(*(int *)((char *)v28 - 2), 0);
                    if (g_43b628 > 8)
                        *(unsigned short *)((char *)v28 - 8) = 1;
                }
                else
                {
                    *(unsigned short *)((char *)v28 - 4) = 1;
                }
            }
            else if ((short)v28[12] != 2)
            {
                *(unsigned short *)((char *)v28 - 4) = 1;
            }
            else if (g_4250f4 >= 128)
            {
                g_4250f4 = 128;
                *(unsigned short *)((char *)v28 - 4) = 1;
            }
            else if (*(short *)((char *)v28 - 10))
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
            if (!g_43b645 && *(short *)((char *)v28 - 4) == 1)
            {
                sub_402b50(g_43487c);
                *(unsigned short *)((char *)v28 - 4) = 2;
            }
            else if (*(short *)((char *)v28 - 4) == 2)
            {
                if ((short)v28[16] == 1)
                {
                    if (!*(short *)((char *)v28 - 2))
                        break;
                    if (g_43b628 <= 8)
                        *(unsigned short *)((char *)v28 - 2) = *(short *)((char *)v28 - 2) - 3;
                    else
                        *(unsigned short *)((char *)v28 - 2) = *(short *)((char *)v28 - 2) - 6;
                    if (*(short *)((char *)v28 - 2) < 0)
                        *(unsigned short *)((char *)v28 - 2) = 0;
                    sub_40f360(*(int *)((char *)v28 - 2), 0);
                    if (g_43b628 > 8)
                        *(unsigned short *)((char *)v28 - 8) = 1;
                }
                else
                {
                    if ((short)v28[16] != 2)
                        break;
                    if (g_4250f4 <= 0)
                    {
                        g_4250f4 = 0;
                        break;
                    }
                    else if (*(short *)((char *)v28 - 10))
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
        if (!*(short *)((char *)v28 - 8))
            blit_back_to_front(0);
        wait_since(*(int *)((char *)v28 - 28), 1);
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
        v60 = l + 1;
        *(unsigned short *)&g_43c63c[l] = 0;
        l = v60;
    } while (l < 0x100);
    v61 = sub_41cdd0(g_43487c);
    if (!(short)v28[16])
    {
        sub_4039e0(&g_434890, v28 - 976);
        sub_402b50(g_43487c);
        g_436f87 = 3;
        return blit_back_to_front(0);
    }
    else if ((short)v28[16] == 1)
    {
        sub_4039e0(&g_434890, v28 - 976);
        sub_40fb80();
        bg_load(0);
        sub_403c40(g_43487c);
        return sub_40eb40(1);
    }
    else if ((short)v28[16] == 2)
    {
        sub_403d00(g_43487c, g_43b630);
        sub_4039e0(&g_434890, v28 - 976);
        pal_scale(g_43c624 * 10 / 15, 0);
        g_436f87 = 3;
        return blit_back_to_front(0);
    }
    else
    {
        return v61;
    }
}
