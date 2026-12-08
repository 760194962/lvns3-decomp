/* sub_409bd0 @ 0x409BD0 */
typedef struct ustruct_3 {
    int field_0;
    unsigned int field_4;
    int field_8;
    unsigned int field_c;
} ustruct_3;

typedef struct st_409bd0_1 {
    unsigned short field_0;
    char field_2;
    char padding_3[23];
    unsigned short field_1a;
} st_409bd0_1;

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

typedef struct st_409bd0_0 {
    char padding_0[10256];
    char field_2810;
} st_409bd0_0;

extern int g_43487c;
extern char g_434d30;
extern ustruct_5 g_434d32;
extern ustruct_5 g_434d3e;
extern unsigned short g_43b628;
extern unsigned short g_43b62e;
extern unsigned int g_43b630;
extern unsigned short g_43b652;
extern unsigned int g_43be28;
extern unsigned int g_43be2c;
extern unsigned short g_43ca08;

void sub_409bd0(void)
{
    unsigned int v22;  // d
    unsigned int v28;  // edx
    st_409bd0_0 *v29;  // eax
    unsigned int v30;  // cc_dep1
    unsigned int v31;  // 4111
    unsigned int v32;  // id
    unsigned int v33;  // ac
    unsigned int k;  // ecx
    unsigned int v35;  // ecx
    unsigned int v23;  // ebx
    unsigned int v37;  // 4115
    st_409bd0_0 *iter;  // edi
    unsigned int v39;  // edx
    unsigned int l;  // ecx
    unsigned int v41;  // ecx
    st_409bd0_0 *v43;  // edi
    unsigned int v44;  // edx
    unsigned int v45;  // edx
    unsigned int v46;  // 4133
    unsigned int v47;  // 4135
    unsigned int m;  // ecx
    unsigned int v49;  // ecx
    st_409bd0_0 *v51;  // edi
    unsigned int v52;  // edx
    unsigned int v53;  // edx
    unsigned int v54;  // 4133
    unsigned int v24;  // esi
    unsigned int v55;  // 4135
    unsigned int n;  // ecx
    unsigned int v57;  // ecx
    st_409bd0_0 *v59;  // edi
    unsigned int v60;  // edx
    unsigned int v61;  // edx
    unsigned int v62;  // 4133
    unsigned int v63;  // 4135
    unsigned int i0;  // ecx
    unsigned int v65;  // ecx
    st_409bd0_0 *v67;  // edi
    unsigned int v68;  // 4133
    unsigned int v69;  // 4135
    st_409bd0_1 *iter1;  // eax
    unsigned int v25;  // edi
    unsigned int v27;  // ecx
    unsigned int v0;  // [bp-0x54]
    unsigned int v1;  // [bp-0x50]
    char *v2;  // [bp-0x4c]
    char *v3;  // [bp-0x48]
    unsigned int v4;  // [bp-0x44]
    unsigned int v5;  // [bp-0x40]
    unsigned int v6;  // [bp-0x3c]
    st_409bd0_0 *v7;  // [bp-0x38]
    unsigned int v8;  // [bp-0x34]
    int v9;  // [bp-0x30]
    int v10;  // [bp-0x2c]
    int v11;  // [bp-0x28]
    unsigned int v12;  // [bp-0x24]
    unsigned int v13;  // [bp-0x20]
    unsigned int v14;  // [bp-0x1c]
    int j;  // [bp-0x18]
    unsigned int v16;  // [bp-0x14]
    unsigned int v17;  // [bp-0x10]
    int v18;  // [bp-0xc]
    st_409bd0_0 *node;  // [bp-0x8]
    char v20;  // [bp-0x4]

    v22 = 1;
    g_43b62e = 1;
    v17 = g_434d30;
    if (g_434d30)
    {
        g_43b652 = 1;
        sub_4165d0(v9, v10, v11);
    }
    v18 = 0;
    v12 = sub_41cdb0(g_43487c) + 1064;
    do
    {
        v14 = sub_403ff0();
        v13 = 0;
        j = 0;
        do
        {
            v16 = v18 - v13;
            if ((int)(v18 - v13) >= 0)
            {
                v29 = v16 + j + v12 + 10256;
                v30 = v16;
                node = v29;
                if (!v16)
                {
                    v31 = _ccall(6, v30, 0, 0);
                    v8 = v31 | 0x202 | v22 & 0x400 | v32 * 0x200000 & 0x200000 | v33 * 0x40000 & 0x40000;
                    v7 = v29;
                    v6 = v27;
                    v5 = v28;
                    v4 = v23;
                    v3 = &v8;
                    v2 = &v20;
                    v1 = v24;
                    v0 = v25;
                    k = 15;
                    do
                    {
                        v35 = k;
                        node->padding_0[0] = 228;
                        node = &node[1].padding_0[10223];
                        k = v35 - 1;
                    } while (k);
                    v27 = v6;
                    v28 = v5;
                    v23 = v4;
                    v24 = v1;
                    v25 = v0;
                    v22 = (v8 >> 10 & 1 ? 0xffffffff : 1);
                }
                else
                {
                    v37 = _ccall(6, v30, 0, 0);
                    v8 = v37 | 0x202 | v22 & 0x400 | v32 * 0x200000 & 0x200000 | v33 * 0x40000 & 0x40000;
                    v7 = v29;
                    v6 = v27;
                    v5 = v28;
                    v4 = v23;
                    v3 = &v8;
                    v2 = &v20;
                    v1 = v24;
                    v0 = v25;
                    iter = node;
                    v39 = _INSERT(v16, 1, 0);
                    do
                    {
                        if ((char)v39 < 16 && (char)*(char *)((void*)&v39 + 1) < 16)
                        {
                            l = 15;
                            do
                            {
                                v41 = l;
                                iter->padding_0[0] = 228;
                                iter = &iter[1].padding_0[10223];
                                l = v41 - 1;
                            } while (l);
                        }
                        v43 = node;
                        iter = &v43->padding_0[639];
                        node = iter;
                        v44 = _INSERT(v39, 1, *(char *)((void*)&v39 + 1) + 1);
                        v45 = _INSERT(v44, 0, (char)v44 - 1);
                        v46 = _ccall(16, *(char *)((void*)&v39 + 1) + 1, 0, &v43->padding_0[639] < v43);
                        v47 = _ccall(4, 19, (char)v44 - 1, 0, v46);
                        v39 = v45;
                    } while (!(v47 & 1));
                    do
                    {
                        if ((char)v45 >= 240 && (char)*(char *)((void*)&v45 + 1) < 16)
                        {
                            m = 15;
                            do
                            {
                                v49 = m;
                                iter->padding_0[0] = 228;
                                iter = &iter[1].padding_0[10223];
                                m = v49 - 1;
                            } while (m);
                        }
                        v51 = node;
                        iter = (char *)v51 - 641;
                        node = iter;
                        v52 = _INSERT(v45, 0, (char)v45 - 1);
                        v53 = _INSERT(v52, 1, *(char *)((void*)&v52 + 1) - 1);
                        v54 = _ccall(19, (char)v45 - 1, 0, (char *)v51 - 641 < v51);
                        v55 = _ccall(4, 19, *(char *)((void*)&v52 + 1) - 1, 0, v54);
                        v45 = v53;
                    } while (!(v55 & 1));
                    do
                    {
                        if ((char)v53 >= 240 && (char)*(char *)((void*)&v53 + 1) >= 240)
                        {
                            n = 15;
                            do
                            {
                                v57 = n;
                                iter->padding_0[0] = 228;
                                iter = &iter[1].padding_0[10223];
                                n = v57 - 1;
                            } while (n);
                        }
                        v59 = node;
                        iter = (char *)v59 - 639;
                        node = iter;
                        v60 = _INSERT(v53, 1, *(char *)((void*)&v53 + 1) - 1);
                        v61 = _INSERT(v60, 0, (char)v60 + 1);
                        v62 = _ccall(19, *(char *)((void*)&v53 + 1) - 1, 0, (char *)v59 - 639 < v59);
                        v63 = _ccall(4, 16, (char)v60 + 1, 0, v62);
                        v53 = v61;
                    } while (!(v63 & 1));
                    do
                    {
                        if ((char)v61 < 16 && (char)*(char *)((void*)&v61 + 1) >= 240)
                        {
                            i0 = 15;
                            do
                            {
                                v65 = i0;
                                iter->padding_0[0] = 228;
                                iter = &iter[1].padding_0[10223];
                                i0 = v65 - 1;
                            } while (i0);
                        }
                        v67 = node;
                        iter = &v67->padding_0[641];
                        node = iter;
                        v68 = _ccall(16, (char)v61 + 1, 0, &v67->padding_0[641] < v67);
                        v69 = _ccall(4, 16, (char)((_INSERT(v61, 0, (char)v61 + 1) & 0xffff) >> 8) + 1, 0, v68);
                    } while (!(v69 & 1));
                    v27 = v6;
                    v28 = v5;
                    v23 = v4;
                    v24 = v1;
                    v25 = v0;
                    v22 = (v8 >> 10 & 1 ? 0xffffffff : 1);
                }
            }
            j += 32;
            v13 += 1;
        } while (j < 640);
        if (v17)
        {
            g_43ca08 = 1;
            *(char *)&v23 = v17;
            g_434d30 = v17;
            sub_4165d0();
            if (g_43b628 <= 8 || (char)v18 & 1)
                blit_back_to_front(NULL);
            g_43b652 = 1;
            g_434d30 = v23;
            sub_4165d0();
            if (g_43b628 > 8 && !((char)v18 & 1))
                continue;
        }
        else
        {
            if (g_43b628 > 8 && !((char)v18 & 1))
                continue;
            blit_back_to_front(NULL);
        }
        wait_since(v14, 3);
    } while ((v18 += 1, v18 < 52));
    sub_41cdd0(g_43487c);
    sub_403cb0(g_43b630);
    if (v17)
    {
        g_43ca08 = 1;
        g_434d30 = v17;
        sub_4165d0();
    }
    iter1 = &g_434d32.field_0;
    g_43b62e = 0;
    do
    {
        iter1->field_0 = 0xffff;
        iter1 = &iter1->field_2;
        iter1->field_1a = 0xffff;
    } while (iter1 < &g_434d3e.field_0);
    g_43be2c = 0xffffffff;
    g_43be28 = 0xffffffff;
    return;
}
