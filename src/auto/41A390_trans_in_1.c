/* trans_in_1 @ 0x41A390 -- in 1 */
typedef struct ustruct_3 {
    int field_0;
    unsigned int field_4;
    int field_8;
    unsigned int field_c;
} ustruct_3;

extern char g_429fd8;
extern char g_429fd9;
extern char g_42a04e;
extern char g_42a04f;
extern int g_front_buffer;
extern char g_weather;
extern unsigned short g_in_transition;
extern int g_back_buffer;
extern unsigned short g_weather_erase;
extern unsigned short g_weather_draw_only;
extern unsigned int g_dirty_rect;

void trans_in_1(void)
{
    unsigned int v29;  // d
    unsigned int v30;  // eax
    unsigned int v35;  // ecx
    unsigned int v117;  // ecx
    unsigned int *v118;  // edi
    unsigned int *v119;  // esi
    unsigned int *v120;  // edi
    unsigned int *v121;  // esi
    unsigned int *v122;  // edi
    unsigned int *v123;  // esi
    unsigned int v125;  // 4097
    unsigned int v126;  // eax
    unsigned int v36;  // eax
    unsigned int v127;  // eax
    unsigned int v128;  // id
    unsigned int v129;  // ac
    unsigned int v37;  // ecx
    unsigned int v38;  // cc_op
    unsigned int v39;  // cc_dep1
    unsigned int v40;  // cc_dep2
    unsigned int v41;  // eax
    unsigned int v42;  // id
    unsigned int v43;  // ac
    unsigned int v44;  // 4120
    unsigned int *v45;  // edi
    unsigned int *v46;  // esi
    unsigned int k;  // ecx
    unsigned int v48;  // ecx
    unsigned int *v49;  // edi
    unsigned int *v50;  // esi
    unsigned int *v51;  // edi
    unsigned int *v52;  // esi
    unsigned int v31;  // ebx
    unsigned int *v53;  // edi
    unsigned int *v54;  // esi
    unsigned int v56;  // 4097
    unsigned int v57;  // eax
    unsigned int v58;  // eax
    unsigned int v59;  // eax
    unsigned int v60;  // ecx
    unsigned int v61;  // cc_op
    unsigned int v62;  // cc_dep1
    unsigned int v63;  // cc_dep2
    unsigned int v64;  // eax
    unsigned int v65;  // id
    unsigned int v66;  // ac
    unsigned int v67;  // 4120
    unsigned int *v68;  // edi
    unsigned int *v69;  // esi
    unsigned int l;  // ecx
    unsigned int v32;  // esi
    unsigned int v71;  // ecx
    unsigned int *v72;  // edi
    unsigned int *v73;  // esi
    unsigned int *v74;  // edi
    unsigned int *v75;  // esi
    unsigned int *v76;  // edi
    unsigned int *v77;  // esi
    unsigned int v79;  // 4097
    unsigned int v80;  // eax
    unsigned int v81;  // eax
    unsigned int v82;  // eax
    unsigned int v83;  // ecx
    unsigned int v84;  // cc_op
    unsigned int v85;  // cc_dep1
    unsigned int v86;  // cc_dep2
    unsigned int v87;  // eax
    unsigned int v88;  // id
    unsigned int v33;  // edi
    unsigned int v89;  // ac
    unsigned int v90;  // 4120
    unsigned int *v91;  // edi
    unsigned int *v92;  // esi
    unsigned int m;  // ecx
    unsigned int v94;  // ecx
    unsigned int *v95;  // edi
    unsigned int *v96;  // esi
    unsigned int *v97;  // edi
    unsigned int *v98;  // esi
    unsigned int *v99;  // edi
    unsigned int *v100;  // esi
    unsigned int v102;  // 4097
    unsigned int v103;  // eax
    unsigned int v104;  // eax
    unsigned int v105;  // eax
    unsigned int v106;  // ecx
    unsigned int v107;  // cc_op
    unsigned int v108;  // cc_dep1
    unsigned int v34;  // edx
    unsigned int v109;  // cc_dep2
    unsigned int v110;  // eax
    unsigned int v111;  // id
    unsigned int v112;  // ac
    unsigned int v113;  // 4120
    unsigned int *v114;  // edi
    unsigned int *v115;  // esi
    unsigned int n;  // ecx
    unsigned int v0;  // [bp-0x74]
    char *v1;  // [bp-0x6c]
    char *v2;  // [bp-0x68]
    unsigned int v3;  // [bp-0x64]
    unsigned int v4;  // [bp-0x60]
    unsigned int v5;  // [bp-0x5c]
    unsigned int v6;  // [bp-0x58]
    unsigned int v7;  // [bp-0x54]
    unsigned int v8;  // [bp-0x44]
    unsigned int v9;  // [bp-0x40]
    unsigned int v10;  // [bp-0x3c]
    unsigned int v11;  // [bp-0x38]
    unsigned int v12;  // [bp-0x34]
    unsigned int v13;  // [bp-0x30]
    unsigned int v14;  // [bp-0x2c]
    unsigned int v15;  // [bp-0x28]
    unsigned int v16;  // [bp-0x24]
    unsigned int v17;  // [bp-0x20]
    unsigned int v18;  // [bp-0x1c]
    unsigned int node;  // [bp-0x18]
    unsigned int v20;  // [bp-0x14]
    short v21;  // [bp-0x10]
    unsigned short i;  // [bp-0xe]
    unsigned short j;  // [bp-0xc]
    unsigned short iter2;  // [bp-0xa]
    unsigned short iter;  // [bp-0x8]
    unsigned short iter1;  // [bp-0x6]
    char v27;  // [bp-0x4]

    v29 = 1;
    g_in_transition = 1;
    v18 = g_weather;
    if (g_weather)
    {
        g_weather_erase = 1;
        weather_redraw();
    }
    pal_restore();
    v16 = mem_lock(g_front_buffer) + 1064;
    v30 = mem_lock(g_back_buffer);
    v21 = 116;
    iter = g_42a04e;
    v17 = v30 + 1064;
    iter1 = g_42a04f;
    iter2 = 0;
    node = (-(g_42a04f * 640) + g_42a04e + 19160) * 16;
    v20 = tick();
    rect_set(&g_dirty_rect, 640, 480, 0, 0);
    while (1)
    {
        v35 = v21;
        i = (&g_429fd8)[v35];
        *(short *)&v34 = (&g_429fd9)[v35];
        j = v34;
        if (i != iter)
        {
            if ((short)i > (short)iter)
            {
                if ((short)i > (short)iter)
                {
                    v36 = iter1;
                    v37 = (v36 + 1) * 16;
                    v38 = 24;
                    v39 = v36 * 16;
                    v40 = v36 * 8;
                    v41 = v36 * 16;
                    v8 = v37;
                    v9 = v41;
                    v42 = v128;
                    v43 = v129;
                    do
                    {
                        v44 = _ccall(v38, v39, v40, 0);
                        v7 = v44 | 0x202 | v29 & 0x400 | v42 * 0x200000 & 0x200000 | v43 * 0x40000 & 0x40000;
                        v6 = v41;
                        v5 = v37;
                        v4 = v34;
                        v3 = v31;
                        v2 = &v7;
                        v1 = &v27;
                        v0 = v33;
                        v45 = v16 + node;
                        v46 = v17 + node;
                        k = 16;
                        do
                        {
                            v48 = k;
                            *v45 = *v46;
                            v49 = v45 + 1;
                            v50 = v46 + 1;
                            *v49 = *v50;
                            v51 = v49 + 1;
                            v52 = v50 + 1;
                            *v51 = *v52;
                            v53 = v51 + 1;
                            v54 = v52 + 1;
                            *v53 = *v54;
                            v45 = (char *)v53 - 652;
                            v46 = (char *)v54 - 652;
                            k = v48 - 1;
                        } while (k);
                        v33 = v0;
                        v56 = v7;
                        v29 = (v56 >> 10 & 1 ? 0xffffffff : 1);
                        v42 = v56 >> 21 & 1;
                        v43 = v56 >> 18 & 1;
                        node += 16;
                        v57 = (unsigned int)rect_expand(&g_dirty_rect, iter * 16, v9, (iter + 1) * 16, v8);
                        iter2 += 1;
                        if (!((char)iter2 & 7))
                        {
                            v7 = 2;
                            v6 = v20;
                            if (v18)
                            {
                                v32 = 1;
                                wait_since(v6, v7);
                                v58 = tick();
                                g_weather_draw_only = 1;
                                *(char *)&v31 = v18;
                                v20 = v58;
                                g_weather = v18;
                                weather_redraw();
                                blit_back_to_front(NULL);
                                g_weather_erase = 1;
                                g_weather = v31;
                                v57 = (unsigned int)weather_redraw();
                            }
                            else
                            {
                                wait_since(v6, v7);
                                v20 = tick();
                                v57 = (unsigned int)blit_back_to_front(&g_dirty_rect);
                            }
                        }
                        iter += 1;
                        v41 = _INSERT(v57, 0, iter);
                        v38 = 5;
                        v39 = i;
                        v40 = (unsigned short)v41;
                    } while ((short)i > (short)v41);
                }
            }
            else
            {
                if (i < iter)
                {
                    v59 = iter1;
                    v60 = (v59 + 1) * 16;
                    v61 = 24;
                    v62 = v59 * 16;
                    v63 = v59 * 8;
                    v64 = v59 * 16;
                    v10 = v60;
                    v11 = v64;
                    v65 = v128;
                    v66 = v129;
                    do
                    {
                        v67 = _ccall(v61, v62, v63, 0);
                        v7 = v67 | 0x202 | v29 & 0x400 | v65 * 0x200000 & 0x200000 | v66 * 0x40000 & 0x40000;
                        v6 = v64;
                        v5 = v60;
                        v4 = v34;
                        v3 = v31;
                        v2 = &v7;
                        v1 = &v27;
                        v0 = v33;
                        v68 = v16 + node;
                        v69 = v17 + node;
                        l = 16;
                        do
                        {
                            v71 = l;
                            *v68 = *v69;
                            v72 = v68 + 1;
                            v73 = v69 + 1;
                            *v72 = *v73;
                            v74 = v72 + 1;
                            v75 = v73 + 1;
                            *v74 = *v75;
                            v76 = v74 + 1;
                            v77 = v75 + 1;
                            *v76 = *v77;
                            v68 = (char *)v76 - 652;
                            v69 = (char *)v77 - 652;
                            l = v71 - 1;
                        } while (l);
                        v33 = v0;
                        v79 = v7;
                        v29 = (v79 >> 10 & 1 ? 0xffffffff : 1);
                        v65 = v79 >> 21 & 1;
                        v66 = v79 >> 18 & 1;
                        node -= 16;
                        v80 = (unsigned int)rect_expand(&g_dirty_rect, iter * 16, v11, (iter + 1) * 16, v10);
                        iter2 += 1;
                        if (!((char)iter2 & 7))
                        {
                            v7 = 2;
                            v6 = v20;
                            if (v18)
                            {
                                v32 = 1;
                                wait_since(v6, v7);
                                v81 = tick();
                                g_weather_draw_only = 1;
                                *(char *)&v31 = v18;
                                v20 = v81;
                                g_weather = v18;
                                weather_redraw();
                                blit_back_to_front(NULL);
                                g_weather_erase = 1;
                                g_weather = v31;
                                v80 = (unsigned int)weather_redraw();
                            }
                            else
                            {
                                wait_since(v6, v7);
                                v20 = tick();
                                v80 = (unsigned int)blit_back_to_front(&g_dirty_rect);
                            }
                        }
                        iter -= 1;
                        v64 = _INSERT(v80, 0, iter);
                        v61 = 5;
                        v62 = i;
                        v63 = (unsigned short)v64;
                    } while (i < (unsigned short)v64);
                }
            }
        }
        else
        {
            if ((short)j > (short)iter1)
            {
                v82 = iter;
                v83 = (v82 + 1) * 16;
                v84 = 24;
                v85 = v82 * 16;
                v86 = v82 * 8;
                v87 = v82 * 16;
                v12 = v83;
                v13 = v87;
                v88 = v128;
                v89 = v129;
                do
                {
                    v90 = _ccall(v84, v85, v86, 0);
                    v7 = v90 | 0x202 | v29 & 0x400 | v88 * 0x200000 & 0x200000 | v89 * 0x40000 & 0x40000;
                    v6 = v87;
                    v5 = v83;
                    v4 = v34;
                    v3 = v31;
                    v2 = &v7;
                    v1 = &v27;
                    v0 = v33;
                    v91 = v16 + node;
                    v92 = v17 + node;
                    m = 16;
                    do
                    {
                        v94 = m;
                        *v91 = *v92;
                        v95 = v91 + 1;
                        v96 = v92 + 1;
                        *v95 = *v96;
                        v97 = v95 + 1;
                        v98 = v96 + 1;
                        *v97 = *v98;
                        v99 = v97 + 1;
                        v100 = v98 + 1;
                        *v99 = *v100;
                        v91 = (char *)v99 - 652;
                        v92 = (char *)v100 - 652;
                        m = v94 - 1;
                    } while (m);
                    v33 = v0;
                    v102 = v7;
                    v29 = (v102 >> 10 & 1 ? 0xffffffff : 1);
                    v88 = v102 >> 21 & 1;
                    v89 = v102 >> 18 & 1;
                    node -= 0x2800;
                    v103 = (unsigned int)rect_expand(&g_dirty_rect, v13, iter1 * 16, v12, (iter1 + 1) * 16);
                    iter2 += 1;
                    if (!((char)iter2 & 7))
                    {
                        v7 = 2;
                        v6 = v20;
                        if (v18)
                        {
                            v32 = 1;
                            wait_since(v6, v7);
                            v104 = tick();
                            g_weather_draw_only = 1;
                            *(char *)&v31 = v18;
                            v20 = v104;
                            g_weather = v18;
                            weather_redraw();
                            blit_back_to_front(NULL);
                            g_weather_erase = 1;
                            g_weather = v31;
                            v103 = (unsigned int)weather_redraw();
                        }
                        else
                        {
                            wait_since(v6, v7);
                            v20 = tick();
                            v103 = (unsigned int)blit_back_to_front(&g_dirty_rect);
                        }
                    }
                    iter1 += 1;
                    v87 = _INSERT(v103, 0, iter1);
                    v84 = 5;
                    v85 = j;
                    v86 = (unsigned short)v87;
                } while ((short)j > (short)v87);
            }
            else if (j < iter1)
            {
                v105 = iter;
                v106 = (v105 + 1) * 16;
                v107 = 24;
                v108 = v105 * 16;
                v109 = v105 * 8;
                v110 = v105 * 16;
                v14 = v106;
                v15 = v110;
                v111 = v128;
                v112 = v129;
                do
                {
                    v113 = _ccall(v107, v108, v109, 0);
                    v7 = v113 | 0x202 | v29 & 0x400 | v111 * 0x200000 & 0x200000 | v112 * 0x40000 & 0x40000;
                    v6 = v110;
                    v5 = v106;
                    v4 = v34;
                    v3 = v31;
                    v2 = &v7;
                    v1 = &v27;
                    v0 = v33;
                    v114 = v16 + node;
                    v115 = v17 + node;
                    n = 16;
                    do
                    {
                        v117 = n;
                        *v114 = *v115;
                        v118 = v114 + 1;
                        v119 = v115 + 1;
                        *v118 = *v119;
                        v120 = v118 + 1;
                        v121 = v119 + 1;
                        *v120 = *v121;
                        v122 = v120 + 1;
                        v123 = v121 + 1;
                        *v122 = *v123;
                        v114 = (char *)v122 - 652;
                        v115 = (char *)v123 - 652;
                        n = v117 - 1;
                    } while (n);
                    v33 = v0;
                    v125 = v7;
                    v29 = (v125 >> 10 & 1 ? 0xffffffff : 1);
                    v111 = v125 >> 21 & 1;
                    v112 = v125 >> 18 & 1;
                    node += 0x2800;
                    v126 = (unsigned int)rect_expand(&g_dirty_rect, v15, iter1 * 16, v14, (iter1 + 1) * 16);
                    iter2 += 1;
                    if (!((char)iter2 & 7))
                    {
                        v7 = 2;
                        v6 = v20;
                        if (v18)
                        {
                            v32 = 1;
                            wait_since(v6, v7);
                            v127 = tick();
                            g_weather_draw_only = 1;
                            *(char *)&v31 = v18;
                            v20 = v127;
                            g_weather = v18;
                            weather_redraw();
                            blit_back_to_front(NULL);
                            g_weather_erase = 1;
                            g_weather = v31;
                            v126 = (unsigned int)weather_redraw();
                        }
                        else
                        {
                            wait_since(v6, v7);
                            v20 = tick();
                            v126 = (unsigned int)blit_back_to_front(&g_dirty_rect);
                        }
                    }
                    iter1 -= 1;
                    v110 = _INSERT(v126, 0, iter1);
                    v107 = 5;
                    v108 = j;
                    v109 = (unsigned short)v110;
                } while (j < (unsigned short)v110);
            }
        }
        if (!v21)
            break;
        v21 -= 2;
    }
    blit_back_to_front(NULL);
    mem_unlock(g_back_buffer);
    mem_unlock(g_front_buffer);
    if (v18)
    {
        g_weather_draw_only = 1;
        g_weather = v18;
        weather_redraw();
    }
    g_in_transition = 0;
    return;
}
