/* text_draw_glyph @ 0x414540 -- glyph into the FRONT buffer, shadow at (+2,+2) per pixel */
extern unsigned short g_fb_width;
extern unsigned short g_fb_height;
extern unsigned int g_front_pixels;
extern int g_front_buffer;
extern int g_font;
extern unsigned int g_43c62c;
extern unsigned int g_43c63c;
extern int g_dirty_rect;

void text_draw_glyph(unsigned short a0, unsigned short a1, short a2, unsigned short a3, unsigned short a4)
{
    unsigned int v14;  // edi
    unsigned int v15;  // edi
    unsigned int v23;  // ac
    unsigned int v109;  // 4129
    char *v110;  // edi
    unsigned int v111;  // 4129
    char *v112;  // edi
    unsigned int v113;  // 4129
    unsigned int v114;  // id
    char v24;  // dl
    char v25;  // dh
    char *iter;  // edi
    char *node;  // esi
    unsigned int i;  // ebx
    unsigned int v29;  // ebx
    unsigned int l;  // ecx
    unsigned int v31;  // ecx
    char v32;  // 4105
    unsigned int v16;  // esi
    char v33;  // al
    unsigned int v34;  // 4125
    char *v35;  // edi
    char v36;  // al
    unsigned int v37;  // 4129
    char *v38;  // edi
    char v39;  // al
    unsigned int v40;  // 4129
    char *v41;  // edi
    char v42;  // al
    unsigned int v17;  // esi
    unsigned int v43;  // 4129
    char *v44;  // edi
    char v45;  // al
    unsigned int v46;  // 4129
    char *v47;  // edi
    char v48;  // al
    unsigned int v49;  // 4129
    char *v50;  // edi
    unsigned int v51;  // 4129
    char *v52;  // edi
    unsigned int v18;  // ebx
    unsigned int v53;  // 4129
    unsigned int v54;  // 4113
    char v55;  // dl
    char *iter1;  // edi
    char *iter2;  // esi
    unsigned int j;  // ebx
    unsigned int v59;  // ebx
    unsigned int m;  // ecx
    unsigned int v19;  // eax
    unsigned int v61;  // ecx
    char v62;  // 4105
    char v63;  // al
    unsigned int v64;  // 4125
    char *v65;  // edi
    char v66;  // al
    unsigned int v67;  // 4129
    char *v68;  // edi
    char v69;  // al
    unsigned int v70;  // 4129
    char *v20;  // ecx
    char *v71;  // edi
    char v72;  // al
    unsigned int v73;  // 4129
    char *v74;  // edi
    char v75;  // al
    unsigned int v76;  // 4129
    char *v77;  // edi
    char v78;  // al
    unsigned int v79;  // 4129
    char *v80;  // edi
    unsigned int v21;  // cc_dep1
    unsigned int v81;  // 4129
    char *v82;  // edi
    unsigned int v83;  // 4129
    unsigned int v84;  // 4116
    char v85;  // dl
    char *v86;  // edi
    char *v87;  // esi
    unsigned int k;  // ebx
    unsigned int v22;  // 4114
    unsigned int v89;  // ebx
    unsigned int n;  // ecx
    unsigned int v91;  // ecx
    char v92;  // 4105
    char v93;  // al
    unsigned int v94;  // 4125
    char *v95;  // edi
    char v96;  // al
    unsigned int v97;  // 4129
    char *v98;  // edi
    char v99;  // al
    unsigned int v100;  // 4129
    char *v101;  // edi
    char v102;  // al
    unsigned int v103;  // 4129
    char *v104;  // edi
    char v105;  // al
    unsigned int v106;  // 4129
    char *v107;  // edi
    char v108;  // al
    unsigned int v0;  // [bp-0x44]
    unsigned int v1;  // [bp-0x40]
    char *v2;  // [bp-0x3c]
    char *v3;  // [bp-0x38]
    unsigned int v4;  // [bp-0x34]
    unsigned int v5;  // [bp-0x30]
    char *v6;  // [bp-0x2c]
    unsigned int v7;  // [bp-0x28]
    unsigned int v8;  // [bp-0x24]
    char *v9;  // [bp-0x14]
    unsigned int v10;  // [bp-0x10]
    unsigned int v11;  // [bp-0xc]
    char *v12;  // [bp-0x8], Other Possible Types: unsigned int
    char v13;  // [bp-0x4]

    v15 = _INSERT(v14, 0, a0);
    if ((unsigned short)v15 > 614)
        return;
    v17 = _INSERT(v16, 0, a1);
    if ((unsigned short)v17 > 454)
    {
        return;
    }
    else if (!a2)
    {
        rect_expand(&g_dirty_rect, (short)v15, (short)v17, (unsigned short)v15 + 26, (unsigned short)v17 + 26);
        return;
    }
    else
    {
        v12 = mem_lock(g_font);
        g_43c62c = mem_lock(g_front_buffer);
        v18 = (short)v17;
        g_43c63c = g_43c62c + 40;
        v19 = g_43c63c + 0x400;
        v12 += (a2 - 1) * 72;
        g_front_pixels = v19;
        v10 = v18;
        v11 = (short)v15;
        v20 = g_fb_width * (g_fb_height - v18 - 1) + v19 + v11;
        v9 = v20;
        if (a3 != 0xffff)
        {
            v21 = a4;
            if (a4 == 0xffff)
                goto LABEL_4146c8;
            v22 = _ccall(5, v21, 0xffff, 0);
            v8 = v22 | 0x202 | v114 * 0x200000 & 0x200000 | v23 * 0x40000 & 0x40000;
            v7 = v19;
            v6 = v20;
            v5 = g_fb_width;
            v4 = v18;
            v3 = &v8;
            v2 = &v13;
            v1 = v17;
            v0 = v15;
            v24 = a3;
            v25 = a4;
            iter = v9;
            node = v12;
            i = 24;
            do
            {
                v29 = i;
                l = 3;
                do
                {
                    v31 = l;
                    v32 = *node;
                    node += 1;
                    v33 = v32 * 2;
                    v34 = _ccall(2, 22, v32 * 2, v32, 0);
                    if (v34 & 1)
                    {
                        *(iter - 1278) = v25;
                        *iter = v24;
                    }
                    v35 = iter + 1;
                    v36 = v33 * 2;
                    v37 = _ccall(2, 22, v33 * 2, v33, 0);
                    if (v37 & 1)
                    {
                        *(v35 - 1278) = v25;
                        *v35 = v24;
                    }
                    v38 = v35 + 1;
                    v39 = v36 * 2;
                    v40 = _ccall(2, 22, v36 * 2, v36, 0);
                    if (v40 & 1)
                    {
                        *(v38 - 1278) = v25;
                        *v38 = v24;
                    }
                    v41 = v38 + 1;
                    v42 = v39 * 2;
                    v43 = _ccall(2, 22, v39 * 2, v39, 0);
                    if (v43 & 1)
                    {
                        *(v41 - 1278) = v25;
                        *v41 = v24;
                    }
                    v44 = v41 + 1;
                    v45 = v42 * 2;
                    v46 = _ccall(2, 22, v42 * 2, v42, 0);
                    if (v46 & 1)
                    {
                        *(v44 - 1278) = v25;
                        *v44 = v24;
                    }
                    v47 = v44 + 1;
                    v48 = v45 * 2;
                    v49 = _ccall(2, 22, v45 * 2, v45, 0);
                    if (v49 & 1)
                    {
                        *(v47 - 1278) = v25;
                        *v47 = v24;
                    }
                    v50 = v47 + 1;
                    v51 = _ccall(2, 22, v48 * 2, v48, 0);
                    if (v51 & 1)
                    {
                        *(v50 - 1278) = v25;
                        *v50 = v24;
                    }
                    v52 = v50 + 1;
                    v53 = _ccall(2, 22, v48 * 2 * 2, v48 * 2, 0);
                    if (v53 & 1)
                    {
                        *(v52 - 1278) = v25;
                        *v52 = v24;
                    }
                    iter = v52 + 1;
                    l = v31 - 1;
                } while (l);
                iter -= 664;
                i = v29 - 1;
            } while (i);
        }
        else
        {
            v21 = a4;
            if (a4 == 0xffff)
            {
LABEL_4146c8:
                v54 = _ccall(5, v21, 0xffff, 0);
                v8 = v54 | 0x202 | v114 * 0x200000 & 0x200000 | v23 * 0x40000 & 0x40000;
                v7 = v19;
                v6 = v20;
                v5 = g_fb_width;
                v4 = v18;
                v3 = &v8;
                v2 = &v13;
                v1 = v17;
                v0 = v15;
                v55 = a3;
                iter1 = v9;
                iter2 = v12;
                j = 24;
                do
                {
                    v59 = j;
                    m = 3;
                    do
                    {
                        v61 = m;
                        v62 = *iter2;
                        iter2 += 1;
                        v63 = v62 * 2;
                        v64 = _ccall(2, 22, v62 * 2, v62, 0);
                        if (v64 & 1)
                            *iter1 = v55;
                        v65 = iter1 + 1;
                        v66 = v63 * 2;
                        v67 = _ccall(2, 22, v63 * 2, v63, 0);
                        if (v67 & 1)
                            *v65 = v55;
                        v68 = v65 + 1;
                        v69 = v66 * 2;
                        v70 = _ccall(2, 22, v66 * 2, v66, 0);
                        if (v70 & 1)
                            *v68 = v55;
                        v71 = v68 + 1;
                        v72 = v69 * 2;
                        v73 = _ccall(2, 22, v69 * 2, v69, 0);
                        if (v73 & 1)
                            *v71 = v55;
                        v74 = v71 + 1;
                        v75 = v72 * 2;
                        v76 = _ccall(2, 22, v72 * 2, v72, 0);
                        if (v76 & 1)
                            *v74 = v55;
                        v77 = v74 + 1;
                        v78 = v75 * 2;
                        v79 = _ccall(2, 22, v75 * 2, v75, 0);
                        if (v79 & 1)
                            *v77 = v55;
                        v80 = v77 + 1;
                        v81 = _ccall(2, 22, v78 * 2, v78, 0);
                        if (v81 & 1)
                            *v80 = v55;
                        v82 = v80 + 1;
                        v83 = _ccall(2, 22, v78 * 2 * 2, v78 * 2, 0);
                        if (v83 & 1)
                            *v82 = v55;
                        iter1 = v82 + 1;
                        m = v61 - 1;
                    } while (m);
                    iter1 -= 664;
                    j = v59 - 1;
                } while (j);
            }
            else if (a3 == 0xffff)
            {
                v84 = _ccall(5, a3, 0xffff, 0);
                v8 = v84 | 0x202 | v114 * 0x200000 & 0x200000 | v23 * 0x40000 & 0x40000;
                v7 = v19;
                v6 = v20;
                v5 = g_fb_width;
                v4 = v18;
                v3 = &v8;
                v2 = &v13;
                v1 = v17;
                v0 = v15;
                v85 = a4;
                v86 = v9 - 1278;
                v87 = v12;
                k = 24;
                do
                {
                    v89 = k;
                    n = 3;
                    do
                    {
                        v91 = n;
                        v92 = *v87;
                        v87 += 1;
                        v93 = v92 * 2;
                        v94 = _ccall(2, 22, v92 * 2, v92, 0);
                        if (v94 & 1)
                            *v86 = v85;
                        v95 = v86 + 1;
                        v96 = v93 * 2;
                        v97 = _ccall(2, 22, v93 * 2, v93, 0);
                        if (v97 & 1)
                            *v95 = v85;
                        v98 = v95 + 1;
                        v99 = v96 * 2;
                        v100 = _ccall(2, 22, v96 * 2, v96, 0);
                        if (v100 & 1)
                            *v98 = v85;
                        v101 = v98 + 1;
                        v102 = v99 * 2;
                        v103 = _ccall(2, 22, v99 * 2, v99, 0);
                        if (v103 & 1)
                            *v101 = v85;
                        v104 = v101 + 1;
                        v105 = v102 * 2;
                        v106 = _ccall(2, 22, v102 * 2, v102, 0);
                        if (v106 & 1)
                            *v104 = v85;
                        v107 = v104 + 1;
                        v108 = v105 * 2;
                        v109 = _ccall(2, 22, v105 * 2, v105, 0);
                        if (v109 & 1)
                            *v107 = v85;
                        v110 = v107 + 1;
                        v111 = _ccall(2, 22, v108 * 2, v108, 0);
                        if (v111 & 1)
                            *v110 = v85;
                        v112 = v110 + 1;
                        v113 = _ccall(2, 22, v108 * 2 * 2, v108 * 2, 0);
                        if (v113 & 1)
                            *v112 = v85;
                        v86 = v112 + 1;
                        n = v91 - 1;
                    } while (n);
                    v86 -= 664;
                    k = v89 - 1;
                } while (k);
            }
        }
        rect_expand(&g_dirty_rect, v11, v10, v11 + 26, v10 + 26);
        mem_unlock(g_front_buffer);
        mem_unlock(g_font);
        return;
    }
}
