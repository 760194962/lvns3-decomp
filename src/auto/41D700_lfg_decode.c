/* lfg_decode @ 0x41D700 -- LEAFCODE 16-colour image (LZSS, nibble table 0x428EF8, 2-px columns) */
typedef struct st_41d700_0 {
    char field_0;
    char padding_1[31];
    short field_20;
    short field_22;
    short field_24;
    short field_26;
    char field_28;
    char field_29;
    char padding_2a[2];
    unsigned int field_2c;
} st_41d700_0;

extern Byte g_427648;
extern char g_428ef8;
extern Byte g_42a3a0;
extern Byte g_42a3c0;
extern unsigned int g_42f3d0;
extern char *g_42f3d8;
extern char g_42f3dc;
extern unsigned int g_42f3e0;
extern unsigned int g_42f3ec;
extern unsigned int g_42f3f0;
extern unsigned int g_42f3f4;
extern int g_42f3f8;
extern unsigned int g_42f404;
extern unsigned int g_42f408;
extern void* g_42f40c;
extern unsigned int g_42f410;
extern void g_lzss_ring;
extern HWND g_hwnd;
extern char g_pal_cur;
extern char g_4348cc;
extern char g_4348cd;
extern char g_4348ce;
extern unsigned int g_dirty_rect;

unsigned int lfg_decode(unsigned int a0, unsigned short *a1, st_41d700_0 *a2, short a3, short a4, short a5, short a6, unsigned int a7)
{
    unsigned int v18;  // ebx
    unsigned int v19;  // esi
    int i0;  // edi
    char *v30;  // ebx
    char v31;  // 4123
    char v32;  // 4129
    unsigned int v33;  // ebx
    int idx;  // eax
    st_41d700_0 *v35;  // edx
    short v36;  // dx
    short v37;  // ax
    unsigned int v20;  // edi
    unsigned int v38;  // edx
    unsigned int v39;  // esi
    void* node;  // edi
    unsigned int v41;  // ecx
    void* v42;  // edi
    st_41d700_0 *v43;  // ecx
    char v44;  // 4110
    unsigned int v45;  // eax
    unsigned int v46;  // 4117
    unsigned int v47;  // id
    int v21;  // eax
    unsigned int v48;  // ac
    unsigned int v49;  // edx
    char *v50;  // edi
    void* iter;  // esi
    int m;  // edx
    unsigned int idx1;  // ebp
    unsigned int v54;  // ecx
    unsigned int v55;  // eax
    unsigned int v57;  // 4125
    unsigned int v22;  // edx
    void* v58;  // esi
    char v59;  // 4128
    char v60;  // ah
    char *v61;  // edi
    unsigned int v62;  // edx
    unsigned int v63;  // ecx
    unsigned int v64;  // edx
    unsigned short v65;  // ax
    unsigned int v66;  // ebx
    unsigned int v67;  // eax
    char *iter1;  // eax
    char v68;  // 4123
    char v69;  // ah
    char *v70;  // edi
    char *v71;  // edi
    unsigned int v72;  // cc_ndep
    unsigned int v73;  // cc_op
    unsigned int v74;  // cc_dep1
    unsigned int v75;  // cc_dep2
    unsigned int v76;  // ecx
    unsigned int v77;  // eax
    char v24;  // 4126
    unsigned int v78;  // 4105
    unsigned int v79;  // 4112
    unsigned int v80;  // 4117
    unsigned int v81;  // id
    unsigned int v82;  // ac
    unsigned int v83;  // edx
    char *v84;  // edi
    void* iter2;  // esi
    int n;  // edx
    unsigned int index;  // ebp
    unsigned int v88;  // ecx
    unsigned int v89;  // eax
    unsigned int v91;  // 4125
    void* v92;  // esi
    char v93;  // 4128
    char v94;  // ah
    char *v95;  // edi
    unsigned int v96;  // edx
    unsigned int v97;  // ecx
    char *v26;  // esi
    unsigned int v98;  // edx
    unsigned short v99;  // ax
    unsigned int v100;  // ebx
    unsigned int v101;  // eax
    char v102;  // 4123
    char v103;  // ah
    char *v104;  // edi
    unsigned int v105;  // cc_op
    unsigned int v106;  // cc_dep1
    unsigned int v107;  // cc_dep2
    int j;  // ecx
    unsigned int v108;  // cc_ndep
    unsigned int v109;  // ecx
    unsigned int v110;  // edi
    unsigned int v111;  // eax
    unsigned int v112;  // 4105
    unsigned int v113;  // 4112
    unsigned int v0;  // [bp-0x74]
    unsigned int v1;  // [bp-0x70]
    char *v2;  // [bp-0x6c]
    void* v3;  // [bp-0x68]
    unsigned int v4;  // [bp-0x64]
    char *v5;  // [bp-0x60]
    char *v6;  // [bp-0x5c]
    unsigned int v7;  // [bp-0x58]
    unsigned int v8;  // [bp-0x54]
    st_41d700_0 *v9;  // [bp-0x50]
    unsigned int v10;  // [bp-0x4c]
    unsigned int v11;  // [bp-0x48]
    unsigned int v12;  // [bp-0x44]
    unsigned int v13;  // [bp-0x40]
    unsigned int v14;  // [bp-0x3c]
    char v15;  // [bp-0x38]
    unsigned int v16;  // [bp-0x8]
    char v17;  // [bp-0x4]

    g_42f3d8 = a0;
    g_42f408 = a3;
    g_42f3d0 = a4;
    v14 = v18;
    v13 = v19;
    v12 = v20;
    g_42f40c = a2 + 1;
    v21 = 0;
    do
    {
        if ((&a2->field_0)[v21] != *(char *)(v21 + 4367288))
        {
            ShowCursor(1);
            MessageBoxA(g_hwnd, &g_427648, &g_42a3a0, MB_ICONSTOP);
            ShowCursor(0);
            return 0;
        }
        v21 += 1;
    } while (v21 < 8);
    v22 = 0;
    iter1 = &v15;
    do
    {
        iter1 += 2;
        v24 = a2->padding_1[7 + v22];
        *(iter1 - 2) = a2->padding_1[7 + v22] >> 4;
        *(iter1 - 1) = v24 & 15;
        v22 += 1;
    } while (iter1 < &v16);
    v26 = &g_pal_cur;
    j = 0;
    do
    {
        i0 = 0;
        do
        {
            v30 = &(&v15)[i0 + j];
            v16 = 15;
            *v30 = *v30 * 0xff / v16;
            i0 += 1;
        } while (i0 < 3);
        v31 = (&v15)[1 + j];
        v32 = (&v15)[2 + j];
        v33 = _INSERT(v30, 0, (&v15)[2 + j]);
        *v26 = (&v15)[j];
        v26[1] = v31;
        v26 += 4;
        j += 3;
        *(v26 - 2) = v32;
        *(v26 - 1) = 1;
    } while (j < 48);
    g_4348ce = 0xff;
    g_4348cd = 0xff;
    g_4348cc = 0xff;
    idx = 0;
    do
    {
        a1[idx] = idx;
        idx += 1;
    } while (idx < 16);
    if ((char)a2->field_28 >= 2)
    {
        ShowCursor(1);
        MessageBoxA(g_hwnd, &g_42a3c0, &g_42a3a0, MB_ICONSTOP);
        ShowCursor(0);
        return 0;
    }
    v35 = a2;
    g_42f3f4 = (a2->field_24 - a2->field_20) * 8 + 8;
    g_42f3e0 = g_42f3f4;
    g_42f3f0 = v35->field_26 - v35->field_22 + 1;
    g_42f410 = g_42f3f0;
    g_42f3dc = v35->field_29;
    g_42f3f8 = v35->field_2c;
    if (g_42f3f8 <= 0)
        return 0;
    g_42f3ec = g_42f408 * g_42f3f0;
    g_42f3d8 = &g_42f3d8[g_42f408 * (g_42f3d0 - 1)];
    if (a7 == 1)
    {
        v36 = a5 + a2->field_20 * 8;
        v37 = a6 + a2->field_22;
    }
    else
    {
        v36 = a5;
        v37 = a6;
    }
    v38 = v36;
    v39 = v37;
    g_42f3d8 = &g_42f3d8[v38 + -1 * v39 * g_42f408];
    node = &g_lzss_ring;
    rect_set(&g_dirty_rect, v38, v39, g_42f3e0 + v38, g_42f410 + v39);
    g_42f404 = 4078;
    for (v41 = 0x404; v41; node += 4)
    {
        v41 -= 1;
        *(unsigned int *)node = 0;
    }
    *(char *)node = 0;
    v42 = node + 1;
    v43 = a2;
    v44 = v43->field_28;
    v45 = v44;
    if (!v44)
    {
        v46 = _ccall(13, v44, 0, 0);
        v11 = v46 | 0x202 | v47 * 0x200000 & 0x200000 | v48 * 0x40000 & 0x40000;
        v10 = v45;
        v9 = v43;
        v8 = v49;
        v7 = v33;
        v6 = &v11;
        v5 = &v17;
        v4 = v39;
        v3 = v42;
        v2 = &v17;
        v50 = g_42f3d8;
        iter = g_42f40c;
        m = g_42f3f8;
        idx1 = g_42f404;
        v54 = g_42f3f0;
        do
        {
            iter += 1;
            do
            {
                v1 = _INSERT(v55, 0, (unsigned short)v55 * 2);
                v57 = _ccall(2, 23, (unsigned short)v55 * 2, (unsigned short)v55, 0);
                if (v57 & 1)
                {
                    v58 = iter + 1;
                    v59 = (&g_428ef8)[*(char *)iter];
                    (&g_lzss_ring)[idx1] = v59;
                    idx1 = idx1 + 1 & 0xfff;
                    v60 = v59;
                    if (v59 >> 4 != g_42f3dc)
                        *v50 = v59 >> 4;
                    v61 = v50 + 1;
                    if ((v60 & 15) != g_42f3dc)
                        *v61 = v60 & 15;
                    v62 = m - 1;
                    if (m == 1)
                        return 1;
                    v50 = v61 - g_42f408 - 1;
                    v63 = v54 - 1;
                    v64 = v62;
                    iter = v58;
                    if (v54 == 1)
                    {
                        v50 = &v50[g_42f3ec + 2];
                        if (g_42f3f4 == 2)
                            return 1;
                        g_42f3f4 = g_42f3f4 - 2;
                        v63 = g_42f410;
                        v64 = v62;
                        iter = v58;
                    }
                }
                else
                {
                    v65 = *(short *)iter;
                    iter += 2;
                    v66 = v65 >> 4;
                    v67 = _INSERT(CONCAT(v65, 0), 0, ((char)v65 & 15) + 3);
                    do
                    {
                        v0 = v67;
                        v68 = (&g_lzss_ring)[v66];
                        (&g_lzss_ring)[idx1] = v68;
                        v66 = v66 + 1 & 0xfff;
                        idx1 = idx1 + 1 & 0xfff;
                        v69 = v68;
                        if (v68 >> 4 != g_42f3dc)
                            *v50 = v68 >> 4;
                        v70 = v50 + 1;
                        if ((v69 & 15) != g_42f3dc)
                            *v70 = v69 & 15;
                        v64 = m - 1;
                        if (m == 1)
                            return 1;
                        v71 = v70 - 1;
                        v50 = &v71[-1 * g_42f408];
                        v72 = v71 < g_42f408;
                        v73 = 21;
                        v74 = v54 - 1;
                        v75 = 0;
                        v76 = v54 - 1;
                        if (v54 == 1)
                        {
                            v50 = &v50[g_42f3ec + 2];
                            v73 = 6;
                            v74 = g_42f3f4;
                            v75 = 2;
                            v72 = 0;
                            if (g_42f3f4 == 2)
                                return 1;
                            g_42f3f4 = g_42f3f4 - 2;
                            v76 = g_42f410;
                        }
                        v54 = v76;
                        v77 = v0;
                        v67 = _INSERT(v77, 0, (char)v77 - 1);
                        v78 = _ccall(v73, v74, v75, v72);
                        v79 = _ccall(4, 19, (char)v77 - 1, 0, v78);
                        m = v64;
                        v63 = v54;
                    } while (!(v79 & 1));
                }
                m = v64;
                v54 = v63;
            } while ((char)v1);
        } while (m > 0);
        return 1;
    }
    else if ((char)v45 == 1)
    {
        v80 = _ccall(4, (char)v45, 1, 0);
        v11 = v80 | 0x202 | v81 * 0x200000 & 0x200000 | v82 * 0x40000 & 0x40000;
        v10 = v45;
        v9 = v43;
        v8 = v83;
        v7 = v33;
        v6 = &v11;
        v5 = &v17;
        v4 = v39;
        v3 = v42;
        v2 = &v17;
        v84 = g_42f3d8;
        iter2 = g_42f40c;
        n = g_42f3f8;
        index = g_42f404;
        v88 = g_42f3f4;
        do
        {
            iter2 += 1;
            do
            {
                v1 = _INSERT(v89, 0, (unsigned short)v89 * 2);
                v91 = _ccall(2, 23, (unsigned short)v89 * 2, (unsigned short)v89, 0);
                if (v91 & 1)
                {
                    v92 = iter2 + 1;
                    v93 = (&g_428ef8)[*(char *)iter2];
                    (&g_lzss_ring)[index] = v93;
                    index = index + 1 & 0xfff;
                    v94 = v93;
                    if (v93 >> 4 != g_42f3dc)
                        *v84 = v93 >> 4;
                    v95 = v84 + 1;
                    if ((v94 & 15) != g_42f3dc)
                        *v95 = v94 & 15;
                    v96 = n - 1;
                    if (n == 1)
                        return 1;
                    v84 = v95 + 1;
                    v97 = v88 - 2;
                    v98 = v96;
                    iter2 = v92;
                    if (v88 == 2)
                    {
                        v84 = &v84[-1 * g_42f408 + -1 * g_42f3e0];
                        if (g_42f3f0 == 1)
                            return 1;
                        g_42f3f0 = g_42f3f0 - 1;
                        v97 = g_42f3e0;
                        v98 = v96;
                        iter2 = v92;
                    }
                }
                else
                {
                    v99 = *(short *)iter2;
                    iter2 += 2;
                    v100 = v99 >> 4;
                    v101 = _INSERT(CONCAT(v99, 0), 0, ((char)v99 & 15) + 3);
                    do
                    {
                        v0 = v101;
                        v102 = (&g_lzss_ring)[v100];
                        (&g_lzss_ring)[index] = v102;
                        v100 = v100 + 1 & 0xfff;
                        index = index + 1 & 0xfff;
                        v103 = v102;
                        if (v102 >> 4 != g_42f3dc)
                            *v84 = v102 >> 4;
                        v104 = v84 + 1;
                        if ((v103 & 15) != g_42f3dc)
                            *v104 = v103 & 15;
                        v98 = n - 1;
                        if (n == 1)
                            return 1;
                        v84 = v104 + 1;
                        v105 = 6;
                        v106 = v88;
                        v107 = 2;
                        v108 = 0;
                        v109 = v88 - 2;
                        if (v88 == 2)
                        {
                            v110 = &v84[-1 * g_42f408];
                            v84 = v110 - g_42f3e0;
                            v108 = v110 < g_42f3e0;
                            v105 = 21;
                            v106 = g_42f3f0 - 1;
                            v107 = 0;
                            if (g_42f3f0 == 1)
                                return 1;
                            g_42f3f0 = g_42f3f0 - 1;
                            v109 = g_42f3e0;
                        }
                        v88 = v109;
                        v111 = v0;
                        v101 = _INSERT(v111, 0, (char)v111 - 1);
                        v112 = _ccall(v105, v106, v107, v108);
                        v113 = _ccall(4, 19, (char)v111 - 1, 0, v112);
                        n = v98;
                        v97 = v88;
                    } while (!(v113 & 1));
                }
                n = v98;
                v88 = v97;
            } while ((char)v1);
        } while (n > 0);
        return 1;
    }
    else
    {
        return 1;
    }
}
