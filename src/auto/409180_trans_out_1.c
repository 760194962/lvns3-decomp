/* trans_out_1 @ 0x409180 -- out 1: 16x16 tiles along table 0x4274E8 path to black */
typedef struct ustruct_3 {
    int field_0;
    unsigned int field_4;
    int field_8;
    unsigned int field_c;
} ustruct_3;

typedef struct st_409180_0 {
    unsigned short field_0;
    char field_2;
    char padding_3[23];
    unsigned short field_1a;
} st_409180_0;

typedef struct ustruct_5 {
    unsigned short field_0;
    char field_2;
    char padding_3[3];
    char field_6;
    char padding_7[15];
    unsigned short field_16;
    char padding_18[2];
    unsigned short field_1a;
} ustruct_5;

extern char g_4274e8;
extern char g_4274e9;
extern int g_front_buffer;
extern char g_weather;
extern ustruct_5 g_chr_order;
extern ustruct_5 g_script_pos;
extern unsigned short g_in_transition;
extern unsigned int g_back_buffer;
extern unsigned short g_weather_erase;
extern unsigned int g_chr_pal_slot;
extern unsigned int g_43be2c;
extern unsigned short g_weather_draw_only;
extern unsigned int g_dirty_rect;

void trans_out_1(void)
{
    unsigned int v32;  // d
    unsigned int v33;  // eax
    unsigned int v38;  // ecx
    unsigned int v112;  // id
    unsigned int v113;  // ac
    unsigned int v39;  // eax
    unsigned int v40;  // ecx
    unsigned int v41;  // cc_op
    unsigned int v42;  // cc_dep1
    unsigned int v43;  // cc_dep2
    unsigned int v44;  // eax
    unsigned int v45;  // id
    unsigned int v46;  // ac
    unsigned int v47;  // 4115
    unsigned int *v48;  // edi
    unsigned int m;  // ecx
    unsigned int v50;  // ecx
    unsigned int *v51;  // edi
    unsigned int *v52;  // edi
    unsigned int *v53;  // edi
    unsigned int v55;  // 4097
    unsigned int v34;  // ebx
    unsigned int v56;  // eax
    unsigned int v57;  // eax
    unsigned int v58;  // ecx
    unsigned int v59;  // cc_op
    unsigned int v60;  // cc_dep1
    unsigned int v61;  // cc_dep2
    unsigned int v62;  // eax
    unsigned int v63;  // id
    unsigned int v64;  // ac
    unsigned int v65;  // 4115
    unsigned int *v66;  // edi
    unsigned int n;  // ecx
    unsigned int v68;  // ecx
    unsigned int *v69;  // edi
    unsigned int *v70;  // edi
    unsigned int *v71;  // edi
    unsigned int v73;  // 4097
    unsigned int v35;  // esi
    unsigned int v74;  // eax
    unsigned int v75;  // eax
    unsigned int v76;  // ecx
    unsigned int v77;  // cc_op
    unsigned int v78;  // cc_dep1
    unsigned int v79;  // cc_dep2
    unsigned int v80;  // eax
    unsigned int v81;  // id
    unsigned int v82;  // ac
    unsigned int v83;  // 4115
    unsigned int *v84;  // edi
    unsigned int i0;  // ecx
    unsigned int v86;  // ecx
    unsigned int *v87;  // edi
    unsigned int *v88;  // edi
    unsigned int *v89;  // edi
    unsigned int v91;  // 4097
    unsigned int v36;  // edi
    unsigned int v92;  // eax
    unsigned int v93;  // eax
    unsigned int v94;  // ecx
    unsigned int v95;  // cc_op
    unsigned int v96;  // cc_dep1
    unsigned int v97;  // cc_dep2
    unsigned int v98;  // eax
    unsigned int v99;  // id
    unsigned int v100;  // ac
    unsigned int v101;  // 4115
    unsigned int *v102;  // edi
    unsigned int i1;  // ecx
    unsigned int v104;  // ecx
    unsigned int *v105;  // edi
    unsigned int *v106;  // edi
    unsigned int *v107;  // edi
    unsigned int v109;  // 4097
    unsigned int v37;  // edx
    unsigned int v110;  // eax
    st_409180_0 *iter;  // ecx
    unsigned int v0;  // [bp-0x70]
    unsigned int v1;  // [bp-0x6c]
    char *v2;  // [bp-0x68]
    char *v3;  // [bp-0x64]
    unsigned int v4;  // [bp-0x60]
    unsigned int v5;  // [bp-0x5c]
    unsigned int v6;  // [bp-0x58]
    unsigned int v7;  // [bp-0x54]
    unsigned int v8;  // [bp-0x50]
    int v9;  // [bp-0x4c]
    int v10;  // [bp-0x48]
    int v11;  // [bp-0x44]
    unsigned int v12;  // [bp-0x40]
    unsigned int v13;  // [bp-0x3c]
    unsigned int v14;  // [bp-0x38]
    unsigned int v15;  // [bp-0x34]
    unsigned int v16;  // [bp-0x30]
    unsigned int v17;  // [bp-0x2c]
    unsigned int v18;  // [bp-0x28]
    unsigned int v19;  // [bp-0x24]
    unsigned int v20;  // [bp-0x20]
    unsigned int node;  // [bp-0x1c]
    unsigned int v22;  // [bp-0x18]
    unsigned int v23;  // [bp-0x14]
    short i;  // [bp-0x10]
    unsigned short k;  // [bp-0xe]
    unsigned short l;  // [bp-0xc]
    unsigned short v27;  // [bp-0xa]
    unsigned short iter1;  // [bp-0x8]
    unsigned short iter2;  // [bp-0x6]
    char v30;  // [bp-0x4]

    v32 = 1;
    g_in_transition = 1;
    v22 = g_weather;
    if (g_weather)
    {
        g_weather_erase = 1;
        weather_redraw(v9, v10, v11);
    }
    v33 = mem_lock(g_front_buffer);
    i = 2;
    iter1 = g_4274e8;
    v20 = v33 + 1064;
    iter2 = g_4274e9;
    v27 = 0;
    node = (-(g_4274e9 * 640) + g_4274e8 + 19160) * 16;
    v23 = tick();
    rect_set(&g_dirty_rect, 640, 480, 0, 0);
    do
    {
        v38 = i;
        k = (&g_4274e8)[v38];
        *(short *)&v37 = (&g_4274e9)[v38];
        l = v37;
        if (k != iter1)
        {
            if ((short)k > (short)iter1)
            {
                if ((short)k > (short)iter1)
                {
                    v39 = iter2;
                    v40 = (v39 + 1) * 16;
                    v41 = 24;
                    v42 = v39 * 16;
                    v43 = v39 * 8;
                    v44 = v39 * 16;
                    v12 = v40;
                    v13 = v44;
                    v45 = v112;
                    v46 = v113;
                    do
                    {
                        v47 = _ccall(v41, v42, v43, 0);
                        v8 = v47 | 0x202 | v32 & 0x400 | v45 * 0x200000 & 0x200000 | v46 * 0x40000 & 0x40000;
                        v7 = v44;
                        v6 = v40;
                        v5 = v37;
                        v4 = v34;
                        v3 = &v8;
                        v2 = &v30;
                        v1 = v35;
                        v0 = v36;
                        v48 = v20 + node;
                        m = 16;
                        do
                        {
                            v50 = m;
                            *v48 = 0xe4e4e4e4;
                            v51 = v48 + 1;
                            *v51 = 0xe4e4e4e4;
                            v52 = v51 + 1;
                            *v52 = 0xe4e4e4e4;
                            v53 = v52 + 1;
                            *v53 = 0xe4e4e4e4;
                            v48 = (char *)v53 - 652;
                            m = v50 - 1;
                        } while (m);
                        v35 = v1;
                        v36 = v0;
                        v55 = v8;
                        v32 = (v55 >> 10 & 1 ? 0xffffffff : 1);
                        v45 = v55 >> 21 & 1;
                        v46 = v55 >> 18 & 1;
                        node += 16;
                        v56 = (unsigned int)rect_expand(&g_dirty_rect, iter1 * 16, v13, (iter1 + 1) * 16, v12);
                        v27 += 1;
                        if (!((char)v27 & 7))
                        {
                            if (v22)
                            {
                                *(char *)&v34 = v22;
                                v35 = 1;
                                g_weather_draw_only = 1;
                                g_weather = v22;
                                weather_redraw();
                                blit_back_to_front(NULL);
                                g_weather_erase = 1;
                                g_weather = v34;
                                weather_redraw();
                            }
                            else
                            {
                                blit_back_to_front(&g_dirty_rect);
                            }
                            wait_since(v23, 2);
                            v56 = tick();
                            v23 = v56;
                        }
                        iter1 += 1;
                        v44 = _INSERT(v56, 0, iter1);
                        v41 = 5;
                        v42 = k;
                        v43 = (unsigned short)v44;
                    } while ((short)k > (short)v44);
                }
            }
            else
            {
                if (k < iter1)
                {
                    v57 = iter2;
                    v58 = (v57 + 1) * 16;
                    v59 = 24;
                    v60 = v57 * 16;
                    v61 = v57 * 8;
                    v62 = v57 * 16;
                    v14 = v58;
                    v15 = v62;
                    v63 = v112;
                    v64 = v113;
                    do
                    {
                        v65 = _ccall(v59, v60, v61, 0);
                        v8 = v65 | 0x202 | v32 & 0x400 | v63 * 0x200000 & 0x200000 | v64 * 0x40000 & 0x40000;
                        v7 = v62;
                        v6 = v58;
                        v5 = v37;
                        v4 = v34;
                        v3 = &v8;
                        v2 = &v30;
                        v1 = v35;
                        v0 = v36;
                        v66 = v20 + node;
                        n = 16;
                        do
                        {
                            v68 = n;
                            *v66 = 0xe4e4e4e4;
                            v69 = v66 + 1;
                            *v69 = 0xe4e4e4e4;
                            v70 = v69 + 1;
                            *v70 = 0xe4e4e4e4;
                            v71 = v70 + 1;
                            *v71 = 0xe4e4e4e4;
                            v66 = (char *)v71 - 652;
                            n = v68 - 1;
                        } while (n);
                        v35 = v1;
                        v36 = v0;
                        v73 = v8;
                        v32 = (v73 >> 10 & 1 ? 0xffffffff : 1);
                        v63 = v73 >> 21 & 1;
                        v64 = v73 >> 18 & 1;
                        node -= 16;
                        v74 = (unsigned int)rect_expand(&g_dirty_rect, iter1 * 16, v15, (iter1 + 1) * 16, v14);
                        v27 += 1;
                        if (!((char)v27 & 7))
                        {
                            if (v22)
                            {
                                *(char *)&v34 = v22;
                                v35 = 1;
                                g_weather_draw_only = 1;
                                g_weather = v22;
                                weather_redraw();
                                blit_back_to_front(NULL);
                                g_weather_erase = 1;
                                g_weather = v34;
                                weather_redraw();
                            }
                            else
                            {
                                blit_back_to_front(&g_dirty_rect);
                            }
                            wait_since(v23, 2);
                            v74 = tick();
                            v23 = v74;
                        }
                        iter1 -= 1;
                        v62 = _INSERT(v74, 0, iter1);
                        v59 = 5;
                        v60 = k;
                        v61 = (unsigned short)v62;
                    } while (k < (unsigned short)v62);
                }
            }
        }
        else
        {
            if ((short)l > (short)iter2)
            {
                v75 = iter1;
                v76 = (v75 + 1) * 16;
                v77 = 24;
                v78 = v75 * 16;
                v79 = v75 * 8;
                v80 = v75 * 16;
                v16 = v76;
                v17 = v80;
                v81 = v112;
                v82 = v113;
                do
                {
                    v83 = _ccall(v77, v78, v79, 0);
                    v8 = v83 | 0x202 | v32 & 0x400 | v81 * 0x200000 & 0x200000 | v82 * 0x40000 & 0x40000;
                    v7 = v80;
                    v6 = v76;
                    v5 = v37;
                    v4 = v34;
                    v3 = &v8;
                    v2 = &v30;
                    v1 = v35;
                    v0 = v36;
                    v84 = v20 + node;
                    i0 = 16;
                    do
                    {
                        v86 = i0;
                        *v84 = 0xe4e4e4e4;
                        v87 = v84 + 1;
                        *v87 = 0xe4e4e4e4;
                        v88 = v87 + 1;
                        *v88 = 0xe4e4e4e4;
                        v89 = v88 + 1;
                        *v89 = 0xe4e4e4e4;
                        v84 = (char *)v89 - 652;
                        i0 = v86 - 1;
                    } while (i0);
                    v35 = v1;
                    v36 = v0;
                    v91 = v8;
                    v32 = (v91 >> 10 & 1 ? 0xffffffff : 1);
                    v81 = v91 >> 21 & 1;
                    v82 = v91 >> 18 & 1;
                    node -= 0x2800;
                    v92 = (unsigned int)rect_expand(&g_dirty_rect, v17, iter2 * 16, v16, (iter2 + 1) * 16);
                    v27 += 1;
                    if (!((char)v27 & 7))
                    {
                        if (v22)
                        {
                            *(char *)&v34 = v22;
                            v35 = 1;
                            g_weather_draw_only = 1;
                            g_weather = v22;
                            weather_redraw();
                            blit_back_to_front(NULL);
                            g_weather_erase = 1;
                            g_weather = v34;
                            weather_redraw();
                        }
                        else
                        {
                            blit_back_to_front(&g_dirty_rect);
                        }
                        wait_since(v23, 2);
                        v92 = tick();
                        v23 = v92;
                    }
                    iter2 += 1;
                    v80 = _INSERT(v92, 0, iter2);
                    v77 = 5;
                    v78 = l;
                    v79 = (unsigned short)v80;
                } while ((short)l > (short)v80);
            }
            else if (l < iter2)
            {
                v93 = iter1;
                v94 = (v93 + 1) * 16;
                v95 = 24;
                v96 = v93 * 16;
                v97 = v93 * 8;
                v98 = v93 * 16;
                v18 = v94;
                v19 = v98;
                v99 = v112;
                v100 = v113;
                do
                {
                    v101 = _ccall(v95, v96, v97, 0);
                    v8 = v101 | 0x202 | v32 & 0x400 | v99 * 0x200000 & 0x200000 | v100 * 0x40000 & 0x40000;
                    v7 = v98;
                    v6 = v94;
                    v5 = v37;
                    v4 = v34;
                    v3 = &v8;
                    v2 = &v30;
                    v1 = v35;
                    v0 = v36;
                    v102 = v20 + node;
                    i1 = 16;
                    do
                    {
                        v104 = i1;
                        *v102 = 0xe4e4e4e4;
                        v105 = v102 + 1;
                        *v105 = 0xe4e4e4e4;
                        v106 = v105 + 1;
                        *v106 = 0xe4e4e4e4;
                        v107 = v106 + 1;
                        *v107 = 0xe4e4e4e4;
                        v102 = (char *)v107 - 652;
                        i1 = v104 - 1;
                    } while (i1);
                    v35 = v1;
                    v36 = v0;
                    v109 = v8;
                    v32 = (v109 >> 10 & 1 ? 0xffffffff : 1);
                    v99 = v109 >> 21 & 1;
                    v100 = v109 >> 18 & 1;
                    node += 0x2800;
                    v110 = (unsigned int)rect_expand(&g_dirty_rect, v19, iter2 * 16, v18, (iter2 + 1) * 16);
                    v27 += 1;
                    if (!((char)v27 & 7))
                    {
                        if (v22)
                        {
                            *(char *)&v34 = v22;
                            v35 = 1;
                            g_weather_draw_only = 1;
                            g_weather = v22;
                            weather_redraw();
                            blit_back_to_front(NULL);
                            g_weather_erase = 1;
                            g_weather = v34;
                            weather_redraw();
                        }
                        else
                        {
                            blit_back_to_front(&g_dirty_rect);
                        }
                        wait_since(v23, 2);
                        v110 = tick();
                        v23 = v110;
                    }
                    iter2 -= 1;
                    v98 = _INSERT(v110, 0, iter2);
                    v95 = 5;
                    v96 = l;
                    v97 = (unsigned short)v98;
                } while (l < (unsigned short)v98);
            }
        }
        i += 2;
    } while ((unsigned short)i < 120);
    blit_back_to_front(NULL);
    mem_unlock(g_front_buffer);
    fill_buffer(g_back_buffer);
    if (v22)
    {
        g_weather_draw_only = 1;
        g_weather = v22;
        weather_redraw();
    }
    iter = &g_chr_order.field_0;
    g_in_transition = 0;
    do
    {
        iter->field_0 = 0xffff;
        iter = &iter->field_2;
        iter->field_1a = 0xffff;
    } while (iter < &g_script_pos.field_0);
    g_43be2c = 0xffffffff;
    g_chr_pal_slot = 0xffffffff;
    return;
}
