/* trans_in_4 @ 0x41AEB0 -- in 4: diamonds column by column */
typedef struct ustruct_3 {
    int field_0;
    unsigned int field_4;
    int field_8;
    unsigned int field_c;
} ustruct_3;

extern int g_front_buffer;
extern char g_weather;
extern unsigned short g_bpp;
extern unsigned short g_in_transition;
extern int g_back_buffer;
extern unsigned short g_weather_erase;
extern unsigned short g_weather_draw_only;

void trans_in_4(void)
{
    unsigned int v21;  // d
    unsigned int v27;  // eax
    char *v28;  // ecx
    char *v29;  // eax
    unsigned int v30;  // 4112
    unsigned int v31;  // id
    unsigned int v32;  // ac
    unsigned int j;  // ecx
    unsigned int v34;  // ecx
    unsigned int v36;  // 4116
    unsigned int v22;  // ebx
    char *iter;  // edi
    char *iter1;  // esi
    unsigned int v39;  // edx
    unsigned int k;  // ecx
    unsigned int v41;  // ecx
    char *v43;  // esi
    unsigned int v44;  // edx
    unsigned int v45;  // edx
    unsigned int v46;  // 4144
    unsigned int v47;  // 4146
    unsigned int l;  // ecx
    unsigned int v49;  // ecx
    char *v51;  // esi
    unsigned int v52;  // edx
    unsigned int v53;  // edx
    unsigned int v54;  // 4144
    unsigned int v23;  // esi
    unsigned int v55;  // 4146
    unsigned int m;  // ecx
    unsigned int v57;  // ecx
    char *v59;  // esi
    unsigned int v60;  // edx
    unsigned int v61;  // edx
    unsigned int v62;  // 4144
    unsigned int v63;  // 4146
    unsigned int n;  // ecx
    unsigned int v65;  // ecx
    char *v67;  // esi
    unsigned int v68;  // 4144
    unsigned int v69;  // 4146
    unsigned int v24;  // edi
    unsigned int v26;  // edx
    unsigned int v0;  // [bp-0x5c]
    unsigned int v1;  // [bp-0x58]
    char *v2;  // [bp-0x54]
    char *v3;  // [bp-0x50]
    unsigned int v4;  // [bp-0x4c]
    unsigned int v5;  // [bp-0x48]
    char *v6;  // [bp-0x44]
    char *v7;  // [bp-0x40]
    unsigned int v8;  // [bp-0x3c]
    unsigned int v9;  // [bp-0x2c]
    unsigned int v10;  // [bp-0x28]
    unsigned int v11;  // [bp-0x24]
    unsigned int v12;  // [bp-0x20]
    int i;  // [bp-0x1c]
    unsigned int v14;  // [bp-0x18]
    unsigned int v15;  // [bp-0x14]
    int v16;  // [bp-0x10]
    char *node;  // [bp-0xc]
    char *iter2;  // [bp-0x8]
    char v19;  // [bp-0x4]

    v21 = 1;
    g_in_transition = 1;
    v15 = g_weather;
    if (g_weather)
    {
        g_weather_erase = 1;
        weather_redraw();
    }
    pal_restore();
    v9 = mem_lock(g_front_buffer) + 1064;
    v16 = 0;
    v10 = mem_lock(g_back_buffer) + 1064;
    do
    {
        v12 = tick();
        v11 = 0;
        i = 0;
        do
        {
            v14 = v16 - v11;
            if ((int)(v16 - v11) >= 0)
            {
                v27 = i + v14;
                v28 = v9 + v27 + 10256;
                v29 = v27 + v10 + 10256;
                node = v28;
                iter2 = v29;
                if (!v14)
                {
                    v30 = _ccall(6, v14, 0, 0);
                    v8 = v30 | 0x202 | v21 & 0x400 | v31 * 0x200000 & 0x200000 | v32 * 0x40000 & 0x40000;
                    v7 = v29;
                    v6 = v28;
                    v5 = v26;
                    v4 = v22;
                    v3 = &v8;
                    v2 = &v19;
                    v1 = v23;
                    v0 = v24;
                    j = 15;
                    do
                    {
                        v34 = j;
                        *node = *iter2;
                        node += 0x5000;
                        iter2 += 0x5000;
                        j = v34 - 1;
                    } while (j);
                    v26 = v5;
                    v22 = v4;
                    v23 = v1;
                    v24 = v0;
                    v21 = (v8 >> 10 & 1 ? 0xffffffff : 1);
                }
                else
                {
                    v36 = _ccall(6, v14, 0, 0);
                    v8 = v36 | 0x202 | v21 & 0x400 | v31 * 0x200000 & 0x200000 | v32 * 0x40000 & 0x40000;
                    v7 = v29;
                    v6 = v28;
                    v5 = v26;
                    v4 = v22;
                    v3 = &v8;
                    v2 = &v19;
                    v1 = v23;
                    v0 = v24;
                    iter = node;
                    iter1 = iter2;
                    v39 = _INSERT(v14, 1, 0);
                    do
                    {
                        if ((char)v39 < 16 && (char)*(char *)((void*)&v39 + 1) < 16)
                        {
                            k = 15;
                            do
                            {
                                v41 = k;
                                *iter = *iter1;
                                iter += 0x5000;
                                iter1 += 0x5000;
                                k = v41 - 1;
                            } while (k);
                        }
                        iter = node + 639;
                        node = iter;
                        v43 = iter2;
                        iter1 = v43 + 639;
                        iter2 = iter1;
                        v44 = _INSERT(v39, 1, *(char *)((void*)&v39 + 1) + 1);
                        v45 = _INSERT(v44, 0, (char)v44 - 1);
                        v46 = _ccall(16, *(char *)((void*)&v39 + 1) + 1, 0, v43 + 639 < v43);
                        v47 = _ccall(4, 19, (char)v44 - 1, 0, v46);
                        v39 = v45;
                    } while (!(v47 & 1));
                    do
                    {
                        if ((char)v45 >= 240 && (char)*(char *)((void*)&v45 + 1) < 16)
                        {
                            l = 15;
                            do
                            {
                                v49 = l;
                                *iter = *iter1;
                                iter += 0x5000;
                                iter1 += 0x5000;
                                l = v49 - 1;
                            } while (l);
                        }
                        iter = node - 641;
                        node = iter;
                        v51 = iter2;
                        iter1 = v51 - 641;
                        iter2 = iter1;
                        v52 = _INSERT(v45, 0, (char)v45 - 1);
                        v53 = _INSERT(v52, 1, *(char *)((void*)&v52 + 1) - 1);
                        v54 = _ccall(19, (char)v45 - 1, 0, v51 - 641 < v51);
                        v55 = _ccall(4, 19, *(char *)((void*)&v52 + 1) - 1, 0, v54);
                        v45 = v53;
                    } while (!(v55 & 1));
                    do
                    {
                        if ((char)v53 >= 240 && (char)*(char *)((void*)&v53 + 1) >= 240)
                        {
                            m = 15;
                            do
                            {
                                v57 = m;
                                *iter = *iter1;
                                iter += 0x5000;
                                iter1 += 0x5000;
                                m = v57 - 1;
                            } while (m);
                        }
                        iter = node - 639;
                        node = iter;
                        v59 = iter2;
                        iter1 = v59 - 639;
                        iter2 = iter1;
                        v60 = _INSERT(v53, 1, *(char *)((void*)&v53 + 1) - 1);
                        v61 = _INSERT(v60, 0, (char)v60 + 1);
                        v62 = _ccall(19, *(char *)((void*)&v53 + 1) - 1, 0, v59 - 639 < v59);
                        v63 = _ccall(4, 16, (char)v60 + 1, 0, v62);
                        v53 = v61;
                    } while (!(v63 & 1));
                    do
                    {
                        if ((char)v61 < 16 && (char)*(char *)((void*)&v61 + 1) >= 240)
                        {
                            n = 15;
                            do
                            {
                                v65 = n;
                                *iter = *iter1;
                                iter += 0x5000;
                                iter1 += 0x5000;
                                n = v65 - 1;
                            } while (n);
                        }
                        iter = node + 641;
                        node = iter;
                        v67 = iter2;
                        iter1 = v67 + 641;
                        iter2 = iter1;
                        v68 = _ccall(16, (char)v61 + 1, 0, v67 + 641 < v67);
                        v69 = _ccall(4, 16, (char)((_INSERT(v61, 0, (char)v61 + 1) & 0xffff) >> 8) + 1, 0, v68);
                    } while (!(v69 & 1));
                    v26 = v5;
                    v22 = v4;
                    v23 = v1;
                    v24 = v0;
                    v21 = (v8 >> 10 & 1 ? 0xffffffff : 1);
                }
            }
            i += 32;
            v11 += 1;
        } while (i < 640);
        if (v15)
        {
            g_weather_draw_only = 1;
            *(char *)&v22 = v15;
            g_weather = v15;
            weather_redraw();
            if (g_bpp <= 8 || (char)v16 & 1)
                blit_back_to_front(NULL);
            g_weather_erase = 1;
            g_weather = v22;
            weather_redraw();
            if (g_bpp > 8 && !((char)v16 & 1))
                continue;
        }
        else
        {
            if (g_bpp > 8 && !((char)v16 & 1))
                continue;
            blit_back_to_front(NULL);
        }
        wait_since(v12, 3);
    } while ((v16 += 1, v16 < 52));
    mem_unlock(g_back_buffer);
    mem_unlock(g_front_buffer);
    if (v15)
    {
        g_weather_draw_only = 1;
        g_weather = v15;
        weather_redraw();
    }
    g_in_transition = 0;
    return;
}
