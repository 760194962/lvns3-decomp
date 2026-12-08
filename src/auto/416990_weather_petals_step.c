/* weather_petals_step @ 0x416990 -- weather_redraw helper for sakura petals (modes 4-9; a0: 0=30, 1=10): erase, move, draw 16x16/8x8 sprites */
typedef struct ustruct_3 {
    int field_0;
    unsigned int field_4;
    int field_8;
    unsigned int field_c;
} ustruct_3;

typedef struct st_416990_0 {
    char padding_0[306560];
    char field_4ad80;
} st_416990_0;

extern unsigned int g_416fc0[];
extern char g_petal_sprite_16;
extern char g_petal_sprite_8;
extern unsigned short g_432500;
extern int g_front_buffer;
extern char g_weather;
extern unsigned short g_in_transition;
extern unsigned short g_weather_erase;
extern unsigned short g_weather_draw_only;
extern int g_weather_buf;
extern int g_weather_pos;
extern unsigned int g_43ca54[];
extern unsigned int g_43cc30;
extern unsigned int g_43cc34;
extern unsigned int g_43cc38;

void weather_petals_step(unsigned int a0)
{
    unsigned int v26;  // d
    unsigned int index;  // eax
    int v32;  // ecx
    unsigned int v33;  // edx
    st_416990_0 *v34;  // eax
    unsigned int v35;  // 4195
    char *iter;  // edi
    char *iter1;  // esi
    int iter2;  // ebx
    unsigned int v39;  // edx
    unsigned int k;  // ecx
    unsigned int v27;  // ebx
    unsigned int v41;  // ecx
    unsigned int v42;  // ecx
    unsigned int v43;  // 4097
    unsigned int idx;  // eax
    int v45;  // ecx
    unsigned int v46;  // edx
    st_416990_0 *v47;  // eax
    unsigned int v48;  // 4245
    char *v49;  // edi
    char *v50;  // esi
    int v51;  // ebx
    unsigned int v52;  // edx
    unsigned int l;  // ecx
    unsigned int v54;  // ecx
    unsigned int v55;  // ecx
    unsigned int v56;  // 4097
    int j;  // esi
    unsigned int count;  // eax
    unsigned int v59;  // ecx
    unsigned int idx1;  // eax
    int v61;  // ecx
    unsigned int v62;  // edx
    unsigned int v63;  // eax
    unsigned int v64;  // 4234
    char *node;  // edi
    char *v66;  // esi
    unsigned int v67;  // ebx
    int v68;  // eax
    unsigned int v69;  // edx
    unsigned int m;  // ecx
    int *v28;  // edi
    unsigned int i0;  // ecx
    unsigned int v72;  // ecx
    char v73;  // 4105
    unsigned int v74;  // 4097
    unsigned int idx2;  // eax
    int v76;  // ecx
    unsigned int v77;  // edx
    unsigned int v78;  // eax
    unsigned int v79;  // 4284
    char *v80;  // edi
    char *v81;  // esi
    unsigned int v82;  // ebx
    int v83;  // eax
    unsigned int v84;  // edx
    unsigned int n;  // ecx
    unsigned int i1;  // ecx
    unsigned int v87;  // ecx
    char v88;  // 4105
    unsigned int v89;  // 4097
    unsigned int v29;  // id
    unsigned int v30;  // ac
    int v0;  // [bp-0x68]
    unsigned int v1;  // [bp-0x64]
    int *v2;  // [bp-0x60]
    int v3;  // [bp-0x5c]
    char *v4;  // [bp-0x58]
    char *v5;  // [bp-0x54]
    unsigned int v6;  // [bp-0x50]
    unsigned int v7;  // [bp-0x4c]
    int v8;  // [bp-0x48]
    char *v9;  // [bp-0x44], Other Possible Types: unsigned int
    unsigned int v10;  // [bp-0x40]
    int v11;  // [bp-0x3c]
    int v12;  // [bp-0x38]
    int v13;  // [bp-0x34]
    char *v14;  // [bp-0x30]
    unsigned int v15;  // [bp-0x2c]
    unsigned int v16;  // [bp-0x28]
    unsigned int v17;  // [bp-0x24]
    unsigned int v18;  // [bp-0x20]
    unsigned int v19;  // [bp-0x1c]
    char *v20;  // [bp-0x18]
    char *v21;  // [bp-0x14]
    int i;  // [bp-0x10]
    int v23;  // [bp-0xc]
    int v24;  // [bp-0x8], Other Possible Types: unsigned int
    char v25;  // [bp-0x4]

    v26 = 1;
    v14 = mem_lock(g_weather_buf, v11, v12, v13);
    v18 = mem_lock(g_front_buffer) + 1064;
    v19 = (a0 < 1 ? 30 : 10);
    if (g_weather_draw_only != 1)
    {
        i = 0;
        v21 = v14;
        if ((int)(a0 < 1 ? 30 : 10) > 0)
        {
            do
            {
                index = i * 8;
                v32 = *(int *)(index + (char *)&g_weather_pos);
                v33 = *(int *)(index + (char *)&g_43ca54[0]);
                v23 = v32;
                v24 = v33;
                v34 = -(v33 * 640) + v18 + v32;
                v20 = &v34->field_4ad80;
                v35 = _ccall(3, v34, 306560, 0);
                v10 = v35 | 0x202 | v26 & 0x400 | v29 * 0x200000 & 0x200000 | v30 * 0x40000 & 0x40000;
                v9 = v20;
                v8 = v32;
                v7 = v33;
                v6 = v27;
                v5 = &v10;
                v4 = &v25;
                v2 = v28;
                iter = v20;
                iter1 = v21;
                iter2 = v23;
                v39 = v24;
                k = 16;
                do
                {
                    v1 = k;
                    v41 = 16;
                    do
                    {
                        v42 = v41;
                        if ((unsigned int)iter2 < 640 && v39 < 480 && *iter1 < 220 && *iter >= 220 && *iter < 228)
                            *iter = *iter1;
                        iter1 += 1;
                        iter += 1;
                        iter2 += 1;
                        v41 = v42 - 1;
                    } while (v42 != 1);
                    iter -= 656;
                    iter2 -= 16;
                    v39 += 1;
                    k = v1 - 1;
                } while (k);
                v43 = v10;
                i += 1;
                idx = i * 8;
                v21 += 0x100;
                v45 = *(int *)(idx + (char *)&g_weather_pos);
                v46 = *(int *)(idx + (char *)&g_43ca54[0]);
                v23 = v45;
                v24 = v46;
                v47 = -(v46 * 640) + v18 + v45;
                v20 = &v47->field_4ad80;
                v48 = _ccall(3, v47, 306560, 0);
                v10 = v48 | 0x202 | (v43 >> 10 & 1 ? 0xffffffff : 1) & 0x400 | (v43 >> 21 & 1) * 0x200000 & 0x200000 | (v43 >> 18 & 1) * 0x40000 & 0x40000;
                v9 = v20;
                v8 = v45;
                v7 = v46;
                v5 = &v10;
                v4 = &v25;
                v49 = v20;
                v50 = v21;
                v51 = v23;
                v52 = v24;
                l = 8;
                do
                {
                    v1 = l;
                    v54 = 8;
                    do
                    {
                        v55 = v54;
                        if ((unsigned int)v51 < 640 && v52 < 480 && *v50 < 220 && *v49 >= 220 && *v49 < 228)
                            *v49 = *v50;
                        v50 += 1;
                        v49 += 1;
                        v51 += 1;
                        v54 = v55 - 1;
                    } while (v55 != 1);
                    v49 -= 648;
                    v51 -= 8;
                    v52 += 1;
                    l = v1 - 1;
                } while (l);
                v27 = v6;
                v28 = v2;
                v56 = v10;
                v26 = (v56 >> 10 & 1 ? 0xffffffff : 1);
                v29 = v56 >> 21 & 1;
                v30 = v56 >> 18 & 1;
                v21 += 0x100;
                i += 1;
            } while (i < (int)(a0 < 1 ? 30 : 10));
        }
    }
    j = 0;
    if (!g_in_transition)
    {
        j = 1;
        g_43cc34 = GetTickCount();
    }
    else
    {
        count = GetTickCount();
        if (count - g_43cc34 > 80)
        {
            j = 1;
            g_43cc34 = count;
        }
    }
    if (j)
    {
        j = 0;
        if ((int)(a0 < 1 ? 30 : 10) > 0)
        {
            v28 = &g_weather_pos;
            v27 = 6;
            do
            {
                v23 = *v28;
                v24 = v28[1];
                if ((j & 3) <= 3)
                    goto *((void *)(g_416fc0[j & 3]));
                if (g_weather != 6)
                {
                    if (v23 >= 656)
                        v23 -= 672;
                    if (v24 >= 496)
                        v24 -= 0x200;
                }
                else
                {
                    v23 += 8;
                    v24 += 4;
                }
                *v28 = v23;
                v28 += 2;
                j += 1;
                *(int *)((char *)v28 - 4) = v24;
            } while (j < (int)(a0 < 1 ? 30 : 10));
            v59 = g_43cc38 + 1;
        }
        else
        {
            v59 = g_43cc38 + 1;
        }
    }
    else
    {
        v59 = g_43cc38;
    }
    g_43cc38 = v59;
    v17 = 0;
    if (g_weather_erase != 1)
    {
        i = 0;
        v21 = v14;
        if ((int)(a0 < 1 ? 30 : 10) > 0)
        {
            v15 = (int)v59 / 2;
            do
            {
                idx1 = i * 8;
                v61 = *(int *)(idx1 + (char *)&g_weather_pos);
                v62 = *(int *)(idx1 + (char *)&g_43ca54[0]);
                v23 = v61;
                v24 = v62;
                v20 = -(v62 * 640) + v18 + v61 + 306560;
                v63 = (v15 + i & 7) * 0x100;
                v16 = &(&g_petal_sprite_16)[v63];
                v64 = _ccall(3, v63, &g_petal_sprite_16, 0);
                v10 = v64 | 0x202 | v26 & 0x400 | v29 * 0x200000 & 0x200000 | v30 * 0x40000 & 0x40000;
                v9 = v16;
                v8 = v61;
                v7 = v62;
                v6 = v27;
                v5 = &v10;
                v4 = &v25;
                v3 = j;
                v2 = v28;
                node = v20;
                v66 = v21;
                v67 = v16;
                v68 = v23;
                v69 = v24;
                m = 16;
                do
                {
                    v1 = m;
                    i0 = 16;
                    do
                    {
                        v72 = i0;
                        if ((unsigned int)v68 < 640 && v69 < 480)
                        {
                            v0 = v68;
                            v73 = *node;
                            *v66 = *node;
                            if (v73 < 228 && *(char *)v67)
                            {
                                *node = *(char *)v67 - 37;
                                v17 = 1;
                            }
                            v68 = v0;
                        }
                        v66 += 1;
                        node += 1;
                        v68 += 1;
                        v67 += 1;
                        i0 = v72 - 1;
                    } while (i0);
                    node -= 656;
                    v68 -= 16;
                    v69 += 1;
                    m = v1 - 1;
                } while (m);
                v74 = v10;
                i += 1;
                idx2 = i * 8;
                v21 += 0x100;
                v76 = *(int *)(idx2 + (char *)&g_weather_pos);
                v77 = *(int *)(idx2 + (char *)&g_43ca54[0]);
                v23 = v76;
                v24 = v77;
                v20 = -(v77 * 640) + v18 + v76 + 306560;
                v78 = (v15 + i & 7) * 64;
                v16 = &(&g_petal_sprite_8)[v78];
                v79 = _ccall(3, v78, &g_petal_sprite_8, 0);
                v10 = v79 | 0x202 | (v74 >> 10 & 1 ? 0xffffffff : 1) & 0x400 | (v74 >> 21 & 1) * 0x200000 & 0x200000 | (v74 >> 18 & 1) * 0x40000 & 0x40000;
                v9 = v16;
                v8 = v76;
                v7 = v77;
                v5 = &v10;
                v4 = &v25;
                v80 = v20;
                v81 = v21;
                v82 = v16;
                v83 = v23;
                v84 = v24;
                n = 8;
                do
                {
                    v1 = n;
                    i1 = 8;
                    do
                    {
                        v87 = i1;
                        if ((unsigned int)v83 < 640 && v84 < 480)
                        {
                            v0 = v83;
                            v88 = *v80;
                            *v81 = *v80;
                            if (v88 < 124 && *(char *)v82)
                            {
                                *v80 = *(char *)v82 - 37;
                                v17 = 1;
                            }
                            v83 = v0;
                        }
                        v81 += 1;
                        v80 += 1;
                        v83 += 1;
                        v82 += 1;
                        i1 = v87 - 1;
                    } while (i1);
                    v80 -= 648;
                    v83 -= 8;
                    v84 += 1;
                    n = v1 - 1;
                } while (n);
                v27 = v6;
                j = v3;
                v28 = v2;
                v89 = v10;
                v26 = (v89 >> 10 & 1 ? 0xffffffff : 1);
                v29 = v89 >> 21 & 1;
                v30 = v89 >> 18 & 1;
                v21 += 0x100;
                i += 1;
            } while (i < (int)(a0 < 1 ? 30 : 10));
        }
    }
    else
    {
        g_weather = 0;
    }
    g_43cc30 = g_43cc30 + 1;
    g_weather_draw_only = 0;
    g_weather_erase = 0;
    if (!v17 && g_weather == 6)
        g_weather = 0;
    g_432500 = 1;
    if (!g_in_transition)
        blit_back_to_front(NULL);
    mem_unlock(g_front_buffer);
    mem_unlock(g_weather_buf);
    return;
}
