/* lf2_decode @ 0x40BDA0 -- LEAF256 256-colour image decoder (LZSS ring g_lf2_lzss_ring, palette + transparency) */
typedef struct st_40bda0_1 {
    char field_0;
    char padding_1[7];
    unsigned short field_8;
    unsigned short field_a;
    unsigned short field_c;
    unsigned short field_e;
    char padding_10[2];
    unsigned short field_12;
    unsigned short field_14;
    unsigned short field_16;
} st_40bda0_1;

typedef struct st_40bda0_0 {
    char field_0;
} st_40bda0_0;

extern Byte g_427608;
extern Byte g_42761c;
extern Byte g_427630;
extern Byte g_427648;
extern st_40bda0_0 *g_42f39c;
extern unsigned int g_42f3a0;
extern void* g_42f3a4;
extern void g_42f3a8;
extern void g_42f3ac;
extern unsigned int g_42f3b0;
extern unsigned int g_42f3b4;
extern void g_42f3bc;
extern int g_42f3c0;
extern unsigned int g_42f3c4;
extern void g_42f3c8;
extern void g_42f3cc;
extern HWND g_hwnd;
extern unsigned int g_dirty_rect;
extern void g_lf2_lzss_ring;

unsigned int lf2_decode(unsigned int a0, unsigned int a1, st_40bda0_1 *a2, short a3, short a4, short a5, short a6, unsigned int a7, unsigned int a8, unsigned int a9)
{
    unsigned int v16;  // ebx
    unsigned int v17;  // esi
    unsigned int v26;  // cc_dep1
    unsigned int v27;  // cc_dep2
    unsigned int iter;  // eax
    int i;  // edx
    void* iter1;  // edi
    unsigned int v31;  // ecx
    unsigned int v32;  // 4129
    unsigned int v33;  // id
    unsigned int v34;  // ac
    char *node;  // edi
    unsigned int v18;  // edi
    void* iter2;  // esi
    int v37;  // edx
    unsigned int idx;  // ebp
    unsigned int v39;  // ecx
    unsigned int v40;  // eax
    unsigned int v42;  // 4125
    void* v43;  // esi
    char v44;  // al
    int v45;  // edx
    int v19;  // eax
    unsigned int v46;  // ecx
    int v47;  // edx
    unsigned short v48;  // ax
    unsigned int index;  // ebx
    unsigned int v50;  // eax
    char v51;  // al
    unsigned int v52;  // cc_op
    unsigned int v53;  // cc_dep1
    unsigned int v54;  // cc_dep2
    unsigned int v55;  // 4110
    unsigned int v20;  // ebx
    unsigned int v56;  // 4118
    unsigned int v57;  // cc_ndep
    unsigned int v58;  // cc_dep1
    unsigned int v59;  // ecx
    unsigned int v60;  // edi
    unsigned int v61;  // eax
    unsigned int v62;  // 4105
    unsigned int v63;  // 4112
    short v21;  // ax
    unsigned int v22;  // edi
    short v23;  // ax
    int v24;  // ecx
    unsigned int v25;  // cc_op
    unsigned int v0;  // [bp-0x40]
    unsigned int v1;  // [bp-0x3c]
    char *v2;  // [bp-0x38]
    void* v3;  // [bp-0x34]
    st_40bda0_1 *v4;  // [bp-0x30]
    char *v5;  // [bp-0x2c]
    char *v6;  // [bp-0x28]
    unsigned int v7;  // [bp-0x24]
    unsigned int v8;  // [bp-0x20]
    unsigned int v9;  // [bp-0x1c]
    unsigned int v10;  // [bp-0x18]
    unsigned int v11;  // [bp-0x14]
    unsigned int v12;  // [bp-0x10]
    unsigned int v13;  // [bp-0xc]
    unsigned int v14;  // [bp-0x8]
    char v15;  // [bp-0x4]

    g_42f39c = a0;
    v14 = v16;
    g_42f3b4 = a3;
    v13 = v17;
    g_42f3c4 = a4;
    v12 = v18;
    g_42f3a4 = a2 + 1;
    v19 = 0;
    do
    {
        if ((&a2->field_0)[v19] != *(char *)(v19 + 0x427600))
        {
            ShowCursor(1);
            MessageBoxA(g_hwnd, &g_427648, &g_427608, MB_ICONSTOP);
            ShowCursor(0);
            return 0;
        }
        v19 += 1;
    } while (v19 < 8);
    if ((int)(a2->field_14 + a2->field_16) > 236)
    {
        ShowCursor(1);
        MessageBoxA(g_hwnd, &g_427630, &g_427608, MB_ICONSTOP);
        ShowCursor(0);
        return 0;
    }
    v20 = a7;
    *(unsigned int *)&g_42f3cc = a2->field_c;
    g_42f3a0 = *(int *)&g_42f3cc;
    *(unsigned int *)&g_42f3a8 = a2->field_e;
    *(int *)&g_42f3ac = *(int *)&g_42f3a8;
    if (v20 == 0xffffffff && a2->field_12 != 0xffff)
        v20 = a2->field_12;
    if ((unsigned short)*(short *)&g_42f3cc <= 640 && (unsigned short)*(short *)&g_42f3a8 <= 480)
    {
        g_42f3c0 = *(int *)&g_42f3cc * *(int *)&g_42f3a8;
        if (g_42f3c0 <= 0)
            return 0;
        v21 = a5;
        if (a9 == 1)
        {
            v21 += a2->field_8;
            a6 += a2->field_a;
        }
        v22 = v21;
        rect_set(&g_dirty_rect, v22, a6, g_42f3a0 + v22, *(int *)&g_42f3ac + a6);
        v23 = 480 - a6 - *(short *)&g_42f3ac;
        if ((unsigned int)(v23 + *(int *)&g_42f3ac) > 480)
            v23 = 480 - *(short *)&g_42f3ac;
        v24 = 0;
        g_42f39c = &g_42f39c[v22 + g_42f3b4 * v23];
        v25 = 5;
        v26 = a2->field_16;
        v27 = 0;
        if (a2->field_16 > 0)
        {
            iter = a1 + a8 * 4 + 2;
            do
            {
                iter += 4;
                v24 += 1;
                *(char *)(iter - 4) = *(char *)g_42f3a4;
                g_42f3a4 = g_42f3a4 + 1;
                *(char *)(iter - 5) = *(char *)g_42f3a4;
                g_42f3a4 = g_42f3a4 + 1;
                *(char *)(iter - 6) = *(char *)g_42f3a4;
                g_42f3a4 = g_42f3a4 + 1;
                *(char *)(iter - 3) = 1;
                i = a2->field_16;
                v25 = 6;
                v26 = i;
                v27 = v24;
            } while (i > v24);
        }
        iter1 = &g_lf2_lzss_ring;
        g_42f3b0 = 4078;
        for (v31 = 0x404; v31; iter1 += 4)
        {
            v31 -= 1;
            *(unsigned int *)iter1 = 0;
        }
        *(char *)iter1 = 0;
        *(unsigned int *)&g_42f3bc = v20;
        *(unsigned int *)&g_42f3c8 = a8;
        v32 = _ccall(v25, v26, v27, 0);
        v11 = v32 | 0x202 | v33 * 0x200000 & 0x200000 | v34 * 0x40000 & 0x40000;
        v10 = 0;
        v9 = 0;
        v8 = a8;
        v7 = v20;
        v6 = &v11;
        v5 = &v15;
        v4 = a2;
        v3 = iter1 + 1;
        v2 = &v15;
        node = g_42f39c;
        iter2 = g_42f3a4;
        v37 = g_42f3c0;
        idx = g_42f3b0;
        v39 = *(int *)&g_42f3cc;
        while (1)
        {
            iter2 += 1;
            do
            {
                v1 = _INSERT(v40, 0, (unsigned short)v40 * 2);
                v42 = _ccall(2, 23, (unsigned short)v40 * 2, (unsigned short)v40, 0);
                if (v42 & 1)
                {
                    v43 = iter2 + 1;
                    v44 = ~*(char *)iter2;
                    (&g_lf2_lzss_ring)[idx] = ~*(char *)iter2;
                    idx = idx + 1 & 0xfff;
                    if (*(int *)&g_42f3bc == 0xffffffff || v44 != g_42f3bc)
                        *node = v44 + g_42f3c8;
                    v45 = v37 - 1;
                    if (v37 == 1)
                        return 1;
                    node += 1;
                    v46 = v39 - 1;
                    v47 = v45;
                    if (v39 == 1)
                    {
                        node = &node[g_42f3b4 + -1 * g_42f3a0];
                        if (*(int *)&g_42f3a8 == 1)
                            return 1;
                        *(unsigned int *)&g_42f3a8 = *(int *)&g_42f3a8 - 1;
                        v46 = g_42f3a0;
                        v47 = v45;
                    }
                }
                else
                {
                    v43 = iter2 + 2;
                    v48 = ~*(short *)iter2;
                    index = v48 >> 4;
                    v50 = _INSERT(CONCAT(v48, 0), 0, ((char)v48 & 15) + 3);
                    do
                    {
                        v0 = v50;
                        v51 = (&g_lf2_lzss_ring)[index];
                        (&g_lf2_lzss_ring)[idx] = (&g_lf2_lzss_ring)[index];
                        index = index + 1 & 0xfff;
                        idx = idx + 1 & 0xfff;
                        if (*(int *)&g_42f3bc == 0xffffffff || (v52 = 4, v53 = v51, v54 = g_42f3bc, v51 != g_42f3bc))
                        {
                            v52 = 1;
                            v53 = v51;
                            v54 = g_42f3c8;
                            *node = v51 + g_42f3c8;
                        }
                        v55 = _ccall(v52, v53, v54, 0);
                        v47 = v37 - 1;
                        if (v37 == 1)
                            return 1;
                        v56 = _ccall(21, v37 - 1, 0, v55);
                        node += 1;
                        v57 = v56;
                        v58 = v39 - 1;
                        v59 = v39 - 1;
                        if (v39 == 1)
                        {
                            v60 = &node[g_42f3b4];
                            node = v60 - g_42f3a0;
                            v57 = v60 < g_42f3a0;
                            v58 = *(int *)&g_42f3a8 - 1;
                            if (*(int *)&g_42f3a8 == 1)
                                return 1;
                            *(unsigned int *)&g_42f3a8 = *(int *)&g_42f3a8 - 1;
                            v59 = g_42f3a0;
                        }
                        v39 = v59;
                        v61 = v0;
                        v50 = _INSERT(v61, 0, (char)v61 - 1);
                        v62 = _ccall(21, v58, 0, v57);
                        v63 = _ccall(4, 19, (char)v61 - 1, 0, v62);
                        v37 = v47;
                        v46 = v39;
                    } while (!(v63 & 1));
                }
                iter2 = v43;
                v37 = v47;
                v39 = v46;
                if (v37 <= 0)
                    return 1;
            } while ((char)v1);
        }
    }
    ShowCursor(1);
    MessageBoxA(g_hwnd, &g_42761c, &g_427608, MB_ICONSTOP);
    ShowCursor(0);
    return 0;
}
