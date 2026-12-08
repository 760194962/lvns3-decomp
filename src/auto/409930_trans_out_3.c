/* trans_out_3 @ 0x409930 -- out 3: diamonds to black */
typedef struct ustruct_3 {
    int field_0;
    unsigned int field_4;
    int field_8;
    unsigned int field_c;
} ustruct_3;

typedef struct st_409930_2 {
    unsigned short field_0;
    char field_2;
    char padding_3[23];
    unsigned short field_1a;
} st_409930_2;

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

typedef struct st_409930_1 {
    char padding_0[10256];
    char field_2810;
} st_409930_1;

typedef struct st_409930_0 {
    char padding_0[11320];
    char field_2c38;
} st_409930_0;

extern int g_front_buffer;
extern char g_weather;
extern ustruct_5 g_chr_order;
extern ustruct_5 g_script_pos;
extern unsigned short g_bpp;
extern unsigned short g_in_transition;
extern unsigned int g_back_buffer;
extern unsigned short g_weather_erase;
extern unsigned int g_chr_pal_slot;
extern unsigned int g_43be2c;
extern unsigned short g_weather_draw_only;

void trans_out_3(void)
{
    unsigned int v21;  // d
    unsigned int v26;  // ac
    unsigned int v28;  // 4122
    unsigned int v29;  // ecx
    unsigned int v30;  // edx
    st_409930_0 *iter;  // edi
    unsigned int j;  // ebx
    unsigned int v33;  // ebx
    unsigned int k;  // ecx
    unsigned int v35;  // ecx
    unsigned int v22;  // ebx
    unsigned int v37;  // 4097
    st_409930_1 *v38;  // eax
    unsigned int v39;  // 4140
    st_409930_1 *iter1;  // edi
    unsigned int v41;  // edx
    unsigned int l;  // ebx
    unsigned int v43;  // ebx
    unsigned int i1;  // ecx
    unsigned int v45;  // ecx
    st_409930_1 *v47;  // edi
    unsigned int v48;  // edx
    unsigned int v49;  // edx
    unsigned int v50;  // 4133
    unsigned int v51;  // 4135
    unsigned int m;  // ebx
    unsigned int v53;  // ebx
    unsigned int v23;  // esi
    unsigned int i2;  // ecx
    unsigned int v55;  // ecx
    st_409930_1 *v57;  // edi
    unsigned int v58;  // edx
    unsigned int v59;  // edx
    unsigned int v60;  // 4133
    unsigned int v61;  // 4135
    unsigned int n;  // ebx
    unsigned int v63;  // ebx
    unsigned int i3;  // ecx
    unsigned int v65;  // ecx
    st_409930_1 *v67;  // edi
    unsigned int v68;  // edx
    unsigned int v69;  // edx
    unsigned int v70;  // 4133
    unsigned int v71;  // 4135
    unsigned int i0;  // ebx
    unsigned int v73;  // ebx
    unsigned int v24;  // edi
    unsigned int i4;  // ecx
    unsigned int v75;  // ecx
    st_409930_1 *v77;  // edi
    unsigned int v78;  // 4133
    unsigned int v79;  // 4135
    unsigned int v80;  // 4097
    st_409930_2 *node;  // eax
    unsigned int v25;  // id
    unsigned int v0;  // [bp-0x50]
    unsigned int v1;  // [bp-0x4c]
    char *v2;  // [bp-0x48]
    char *v3;  // [bp-0x44]
    unsigned int v4;  // [bp-0x40]
    unsigned int v5;  // [bp-0x3c]
    unsigned int v6;  // [bp-0x38]
    st_409930_0 *v7;  // [bp-0x34], Other Possible Types: st_409930_1 *
    unsigned int v8;  // [bp-0x30]
    int v9;  // [bp-0x2c]
    int v10;  // [bp-0x28]
    int v11;  // [bp-0x24]
    st_409930_0 *v12;  // [bp-0x20]
    int v13;  // [bp-0x1c]
    st_409930_0 *v14;  // [bp-0x18]
    unsigned int v15;  // [bp-0x14]
    unsigned int v16;  // [bp-0x10]
    int v17;  // [bp-0xc]
    st_409930_1 *v18;  // [bp-0x8]
    char v19;  // [bp-0x4]

    v21 = 1;
    g_in_transition = 1;
    v16 = g_weather;
    if (g_weather)
    {
        g_weather_erase = 1;
        weather_redraw(v9, v10, v11);
    }
    v17 = 0;
    v14 = mem_lock(g_front_buffer) + 1064;
    do
    {
        v15 = tick();
        if (!v17)
        {
            v12 = &v14->padding_0[10256];
            v28 = _ccall(6, v17, 0, 0);
            v8 = v28 | 0x202 | v21 & 0x400 | v25 * 0x200000 & 0x200000 | v26 * 0x40000 & 0x40000;
            v7 = v12;
            v6 = v29;
            v5 = v30;
            v4 = v22;
            v3 = &v8;
            v2 = &v19;
            v1 = v23;
            v0 = v24;
            iter = v12;
            j = 15;
            do
            {
                v33 = j;
                k = 20;
                do
                {
                    v35 = k;
                    iter->padding_0[0] = 228;
                    iter = &iter->padding_0[32];
                    k = v35 - 1;
                } while (k);
                iter = &iter[1].padding_0[8519];
                j = v33 - 1;
            } while (j);
            v22 = v4;
            v23 = v1;
            v24 = v0;
            v37 = v8;
            v21 = (v37 >> 10 & 1 ? 0xffffffff : 1);
            v25 = v37 >> 21 & 1;
            v26 = v37 >> 18 & 1;
        }
        else
        {
            v13 = v17;
            v38 = &v14->padding_0[v17];
            v18 = &v38->field_2810;
            v39 = _ccall(3, v38, 10256, 0);
            v8 = v39 | 0x202 | v21 & 0x400 | v25 * 0x200000 & 0x200000 | v26 * 0x40000 & 0x40000;
            v7 = v18;
            v6 = v29;
            v5 = v30;
            v4 = v22;
            v3 = &v8;
            v2 = &v19;
            v1 = v23;
            v0 = v24;
            iter1 = v18;
            v41 = _INSERT(v13, 1, 0);
            do
            {
                if ((char)v41 < 16 && (char)*(char *)((void*)&v41 + 1) < 16)
                {
                    l = 15;
                    do
                    {
                        v43 = l;
                        i1 = 20;
                        do
                        {
                            v45 = i1;
                            iter1->padding_0[0] = 228;
                            iter1 = &iter1->padding_0[32];
                            i1 = v45 - 1;
                        } while (i1);
                        iter1 = &iter1[1].padding_0[9583];
                        l = v43 - 1;
                    } while (l);
                }
                v47 = v18;
                iter1 = &v47->padding_0[639];
                v18 = iter1;
                v48 = _INSERT(v41, 1, *(char *)((void*)&v41 + 1) + 1);
                v49 = _INSERT(v48, 0, (char)v48 - 1);
                v50 = _ccall(16, *(char *)((void*)&v41 + 1) + 1, 0, &v47->padding_0[639] < v47);
                v51 = _ccall(4, 19, (char)v48 - 1, 0, v50);
                v41 = v49;
            } while (!(v51 & 1));
            do
            {
                if ((char)v49 >= 240 && (char)*(char *)((void*)&v49 + 1) < 16)
                {
                    m = 15;
                    do
                    {
                        v53 = m;
                        i2 = 20;
                        do
                        {
                            v55 = i2;
                            iter1->padding_0[0] = 228;
                            iter1 = &iter1->padding_0[32];
                            i2 = v55 - 1;
                        } while (i2);
                        iter1 = &iter1[1].padding_0[9583];
                        m = v53 - 1;
                    } while (m);
                }
                v57 = v18;
                iter1 = (char *)v57 - 641;
                v18 = iter1;
                v58 = _INSERT(v49, 0, (char)v49 - 1);
                v59 = _INSERT(v58, 1, *(char *)((void*)&v58 + 1) - 1);
                v60 = _ccall(19, (char)v49 - 1, 0, (char *)v57 - 641 < v57);
                v61 = _ccall(4, 19, *(char *)((void*)&v58 + 1) - 1, 0, v60);
                v49 = v59;
            } while (!(v61 & 1));
            do
            {
                if ((char)v59 >= 240 && (char)*(char *)((void*)&v59 + 1) >= 240)
                {
                    n = 15;
                    do
                    {
                        v63 = n;
                        i3 = 20;
                        do
                        {
                            v65 = i3;
                            iter1->padding_0[0] = 228;
                            iter1 = &iter1->padding_0[32];
                            i3 = v65 - 1;
                        } while (i3);
                        iter1 = &iter1[1].padding_0[9583];
                        n = v63 - 1;
                    } while (n);
                }
                v67 = v18;
                iter1 = (char *)v67 - 639;
                v18 = iter1;
                v68 = _INSERT(v59, 1, *(char *)((void*)&v59 + 1) - 1);
                v69 = _INSERT(v68, 0, (char)v68 + 1);
                v70 = _ccall(19, *(char *)((void*)&v59 + 1) - 1, 0, (char *)v67 - 639 < v67);
                v71 = _ccall(4, 16, (char)v68 + 1, 0, v70);
                v59 = v69;
            } while (!(v71 & 1));
            do
            {
                if ((char)v69 < 16 && (char)*(char *)((void*)&v69 + 1) >= 240)
                {
                    i0 = 15;
                    do
                    {
                        v73 = i0;
                        i4 = 20;
                        do
                        {
                            v75 = i4;
                            iter1->padding_0[0] = 228;
                            iter1 = &iter1->padding_0[32];
                            i4 = v75 - 1;
                        } while (i4);
                        iter1 = &iter1[1].padding_0[9583];
                        i0 = v73 - 1;
                    } while (i0);
                }
                v77 = v18;
                iter1 = &v77->padding_0[641];
                v18 = iter1;
                v78 = _ccall(16, (char)v69 + 1, 0, &v77->padding_0[641] < v77);
                v79 = _ccall(4, 16, (char)((_INSERT(v69, 0, (char)v69 + 1) & 0xffff) >> 8) + 1, 0, v78);
            } while (!(v79 & 1));
            v22 = v4;
            v23 = v1;
            v24 = v0;
            v80 = v8;
            v21 = (v80 >> 10 & 1 ? 0xffffffff : 1);
            v25 = v80 >> 21 & 1;
            v26 = v80 >> 18 & 1;
        }
        if (v16)
        {
            g_weather_draw_only = 1;
            *(char *)&v22 = v16;
            g_weather = v16;
            weather_redraw();
            if (g_bpp <= 8 || !((char)v17 & 1))
                blit_back_to_front(NULL);
            g_weather_erase = 1;
            g_weather = v22;
            weather_redraw();
            if (g_bpp > 8 && (char)v17 & 1)
                continue;
        }
        else
        {
            if (g_bpp > 8 && (char)v17 & 1)
                continue;
            blit_back_to_front(NULL);
        }
        wait_since(v15, 3);
    } while ((v17 += 1, v17 <= 32));
    mem_unlock(g_front_buffer);
    fill_buffer(g_back_buffer);
    if (v16)
    {
        g_weather_draw_only = 1;
        g_weather = v16;
        weather_redraw();
    }
    node = &g_chr_order.field_0;
    g_in_transition = 0;
    do
    {
        node->field_0 = 0xffff;
        node = &node->field_2;
        node->field_1a = 0xffff;
    } while (node < &g_script_pos.field_0);
    g_43be2c = 0xffffffff;
    g_chr_pal_slot = 0xffffffff;
    return;
}
