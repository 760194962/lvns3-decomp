/* trans_in_3 @ 0x41ABB0 -- in 3: diamonds in 32x32 cells */
typedef struct ustruct_3 {
    int field_0;
    unsigned int field_4;
    int field_8;
    unsigned int field_c;
} ustruct_3;

typedef struct st_41abb0_0 {
    char padding_0[10256];
    char field_2810;
} st_41abb0_0;

extern int g_front_buffer;
extern char g_weather;
extern unsigned short g_bpp;
extern unsigned short g_in_transition;
extern int g_back_buffer;
extern unsigned short g_weather_erase;
extern unsigned short g_weather_draw_only;

void trans_in_3(void)
{
    unsigned int v21;  // d
    unsigned int v26;  // ac
    unsigned int v28;  // 4134
    unsigned int v29;  // ecx
    unsigned int v30;  // edx
    char *iter;  // edi
    char *iter1;  // esi
    unsigned int i;  // ebx
    unsigned int v34;  // ebx
    unsigned int j;  // ecx
    unsigned int v22;  // ebx
    unsigned int v36;  // ecx
    unsigned int v38;  // 4097
    st_41abb0_0 *v39;  // eax
    unsigned int v40;  // 4161
    char *iter2;  // edi
    char *node;  // esi
    unsigned int v43;  // edx
    unsigned int k;  // ebx
    unsigned int v45;  // ebx
    unsigned int i0;  // ecx
    unsigned int v47;  // ecx
    char *v49;  // esi
    unsigned int v50;  // edx
    unsigned int v51;  // edx
    unsigned int v52;  // 4144
    unsigned int v53;  // 4146
    unsigned int v23;  // esi
    unsigned int l;  // ebx
    unsigned int v55;  // ebx
    unsigned int i1;  // ecx
    unsigned int v57;  // ecx
    char *v59;  // esi
    unsigned int v60;  // edx
    unsigned int v61;  // edx
    unsigned int v62;  // 4144
    unsigned int v63;  // 4146
    unsigned int m;  // ebx
    unsigned int v65;  // ebx
    unsigned int i2;  // ecx
    unsigned int v67;  // ecx
    char *v69;  // esi
    unsigned int v70;  // edx
    unsigned int v71;  // edx
    unsigned int v72;  // 4144
    unsigned int v73;  // 4146
    unsigned int v24;  // edi
    unsigned int n;  // ebx
    unsigned int v75;  // ebx
    unsigned int i3;  // ecx
    unsigned int v77;  // ecx
    char *v79;  // esi
    unsigned int v80;  // 4144
    unsigned int v81;  // 4146
    unsigned int v82;  // 4097
    unsigned int v25;  // id
    unsigned int v0;  // [bp-0x5c]
    unsigned int v1;  // [bp-0x58]
    char *v2;  // [bp-0x54]
    char *v3;  // [bp-0x50]
    unsigned int v4;  // [bp-0x4c]
    unsigned int v5;  // [bp-0x48]
    unsigned int v6;  // [bp-0x44]
    char *v7;  // [bp-0x40]
    unsigned int v8;  // [bp-0x3c]
    char *v9;  // [bp-0x2c]
    char *v10;  // [bp-0x28]
    int v11;  // [bp-0x24]
    st_41abb0_0 *v12;  // [bp-0x20]
    st_41abb0_0 *v13;  // [bp-0x1c]
    unsigned int v14;  // [bp-0x18]
    unsigned int v15;  // [bp-0x14]
    char *v16;  // [bp-0x10]
    char *v17;  // [bp-0xc]
    int v18;  // [bp-0x8]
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
    v12 = mem_lock(g_front_buffer) + 1064;
    v18 = 0;
    v13 = mem_lock(g_back_buffer) + 1064;
    do
    {
        v14 = tick();
        if (!v18)
        {
            v9 = &v12->field_2810;
            v10 = &v13->field_2810;
            v28 = _ccall(6, v18, 0, 0);
            v8 = v28 | 0x202 | v21 & 0x400 | v25 * 0x200000 & 0x200000 | v26 * 0x40000 & 0x40000;
            v7 = v10;
            v6 = v29;
            v5 = v30;
            v4 = v22;
            v3 = &v8;
            v2 = &v19;
            v1 = v23;
            v0 = v24;
            iter = v9;
            iter1 = v10;
            i = 15;
            do
            {
                v34 = i;
                j = 20;
                do
                {
                    v36 = j;
                    *iter = *iter1;
                    iter += 32;
                    iter1 += 32;
                    j = v36 - 1;
                } while (j);
                iter += 19840;
                iter1 += 19840;
                i = v34 - 1;
            } while (i);
            v22 = v4;
            v23 = v1;
            v24 = v0;
            v38 = v8;
            v21 = (v38 >> 10 & 1 ? 0xffffffff : 1);
            v25 = v38 >> 21 & 1;
            v26 = v38 >> 18 & 1;
        }
        else
        {
            v11 = v18;
            v16 = &(&v12->field_2810)[v18];
            v39 = &v13->padding_0[v18];
            v17 = &v39->field_2810;
            v40 = _ccall(3, v39, 10256, 0);
            v8 = v40 | 0x202 | v21 & 0x400 | v25 * 0x200000 & 0x200000 | v26 * 0x40000 & 0x40000;
            v7 = v17;
            v6 = v29;
            v5 = v30;
            v4 = v22;
            v3 = &v8;
            v2 = &v19;
            v1 = v23;
            v0 = v24;
            iter2 = v16;
            node = v17;
            v43 = _INSERT(v11, 1, 0);
            do
            {
                if ((char)v43 < 16 && (char)*(char *)((void*)&v43 + 1) < 16)
                {
                    k = 15;
                    do
                    {
                        v45 = k;
                        i0 = 20;
                        do
                        {
                            v47 = i0;
                            *iter2 = *node;
                            iter2 += 32;
                            node += 32;
                            i0 = v47 - 1;
                        } while (i0);
                        iter2 += 19840;
                        node += 19840;
                        k = v45 - 1;
                    } while (k);
                }
                iter2 = v16 + 639;
                v16 = iter2;
                v49 = v17;
                node = v49 + 639;
                v17 = node;
                v50 = _INSERT(v43, 1, *(char *)((void*)&v43 + 1) + 1);
                v51 = _INSERT(v50, 0, (char)v50 - 1);
                v52 = _ccall(16, *(char *)((void*)&v43 + 1) + 1, 0, v49 + 639 < v49);
                v53 = _ccall(4, 19, (char)v50 - 1, 0, v52);
                v43 = v51;
            } while (!(v53 & 1));
            do
            {
                if ((char)v51 >= 240 && (char)*(char *)((void*)&v51 + 1) < 16)
                {
                    l = 15;
                    do
                    {
                        v55 = l;
                        i1 = 20;
                        do
                        {
                            v57 = i1;
                            *iter2 = *node;
                            iter2 += 32;
                            node += 32;
                            i1 = v57 - 1;
                        } while (i1);
                        iter2 += 19840;
                        node += 19840;
                        l = v55 - 1;
                    } while (l);
                }
                iter2 = v16 - 641;
                v16 = iter2;
                v59 = v17;
                node = v59 - 641;
                v17 = node;
                v60 = _INSERT(v51, 0, (char)v51 - 1);
                v61 = _INSERT(v60, 1, *(char *)((void*)&v60 + 1) - 1);
                v62 = _ccall(19, (char)v51 - 1, 0, v59 - 641 < v59);
                v63 = _ccall(4, 19, *(char *)((void*)&v60 + 1) - 1, 0, v62);
                v51 = v61;
            } while (!(v63 & 1));
            do
            {
                if ((char)v61 >= 240 && (char)*(char *)((void*)&v61 + 1) >= 240)
                {
                    m = 15;
                    do
                    {
                        v65 = m;
                        i2 = 20;
                        do
                        {
                            v67 = i2;
                            *iter2 = *node;
                            iter2 += 32;
                            node += 32;
                            i2 = v67 - 1;
                        } while (i2);
                        iter2 += 19840;
                        node += 19840;
                        m = v65 - 1;
                    } while (m);
                }
                iter2 = v16 - 639;
                v16 = iter2;
                v69 = v17;
                node = v69 - 639;
                v17 = node;
                v70 = _INSERT(v61, 1, *(char *)((void*)&v61 + 1) - 1);
                v71 = _INSERT(v70, 0, (char)v70 + 1);
                v72 = _ccall(19, *(char *)((void*)&v61 + 1) - 1, 0, v69 - 639 < v69);
                v73 = _ccall(4, 16, (char)v70 + 1, 0, v72);
                v61 = v71;
            } while (!(v73 & 1));
            do
            {
                if ((char)v71 < 16 && (char)*(char *)((void*)&v71 + 1) >= 240)
                {
                    n = 15;
                    do
                    {
                        v75 = n;
                        i3 = 20;
                        do
                        {
                            v77 = i3;
                            *iter2 = *node;
                            iter2 += 32;
                            node += 32;
                            i3 = v77 - 1;
                        } while (i3);
                        iter2 += 19840;
                        node += 19840;
                        n = v75 - 1;
                    } while (n);
                }
                iter2 = v16 + 641;
                v16 = iter2;
                v79 = v17;
                node = v79 + 641;
                v17 = node;
                v80 = _ccall(16, (char)v71 + 1, 0, v79 + 641 < v79);
                v81 = _ccall(4, 16, (char)((_INSERT(v71, 0, (char)v71 + 1) & 0xffff) >> 8) + 1, 0, v80);
            } while (!(v81 & 1));
            v22 = v4;
            v23 = v1;
            v24 = v0;
            v82 = v8;
            v21 = (v82 >> 10 & 1 ? 0xffffffff : 1);
            v25 = v82 >> 21 & 1;
            v26 = v82 >> 18 & 1;
        }
        if (v15)
        {
            g_weather_draw_only = 1;
            *(char *)&v22 = v15;
            g_weather = v15;
            weather_redraw();
            if (g_bpp <= 8 || !((char)v18 & 1))
                blit_back_to_front(NULL);
            g_weather_erase = 1;
            g_weather = v22;
            weather_redraw();
            if (g_bpp > 8 && (char)v18 & 1)
                continue;
        }
        else
        {
            if (g_bpp > 8 && (char)v18 & 1)
                continue;
            blit_back_to_front(NULL);
        }
        wait_since(v14, 3);
    } while ((v18 += 1, v18 <= 32));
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
