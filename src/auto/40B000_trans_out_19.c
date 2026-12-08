/* trans_out_19 @ 0x40B000 -- out 19: melting columns falling off to black */
typedef struct ustruct_3 {
    int field_0;
    unsigned int field_4;
    int field_8;
    unsigned int field_c;
} ustruct_3;

typedef struct st_40b000_0 {
    unsigned short field_0;
    char field_2;
    char padding_3[23];
    unsigned short field_1a;
} st_40b000_0;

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

extern int g_front_buffer;
extern ustruct_5 g_chr_order;
extern ustruct_5 g_script_pos;
extern unsigned short g_in_transition;
extern unsigned int g_back_buffer;
extern unsigned int g_chr_pal_slot;
extern unsigned int g_43be2c;

void trans_out_19(void)
{
    unsigned int v26;  // d
    unsigned short *node;  // eax
    int v36;  // edx
    unsigned int v37;  // eax
    unsigned short v38;  // ax
    unsigned int v39;  // 4121
    unsigned int v40;  // id
    unsigned int v41;  // ac
    char *v42;  // esi
    char *iter;  // edi
    int i0;  // ecx
    int v45;  // ecx
    unsigned int *iter1;  // edi
    unsigned int i1;  // ecx
    unsigned int v48;  // ecx
    unsigned int v50;  // 4116
    char *iter2;  // edi
    unsigned int i2;  // ecx
    unsigned int v53;  // ecx
    unsigned int v29;  // ecx
    st_40b000_0 *k;  // eax
    unsigned short v30;  // ax
    unsigned int v31;  // ebx
    int v32;  // ecx
    unsigned int v33;  // edi
    int v34;  // eax
    unsigned int idx;  // esi
    unsigned int v0;  // [bp-0xcd8]
    unsigned int v1;  // [bp-0xcd4]
    char *v2;  // [bp-0xcd0]
    char *v3;  // [bp-0xccc]
    unsigned int v4;  // [bp-0xcc8]
    int v5;  // [bp-0xcc4]
    int v6;  // [bp-0xcc0]
    int v7;  // [bp-0xcbc]
    unsigned int v8;  // [bp-0xcb8]
    char v9;  // [bp-0xca8]
    char v10;  // [bp-0xb68], Other Possible Types: short
    short v11;  // [bp-0xb66], Other Possible Types: unsigned short
    char v12;  // [bp-0x2a8]
    char v13;  // [bp-0x258]
    int v14;  // [bp-0x28]
    unsigned int n;  // [bp-0x24]
    unsigned int v16;  // [bp-0x24]
    unsigned int v17;  // [bp-0x20]
    int v18;  // [bp-0x1c]
    unsigned int v19;  // [bp-0x18]
    unsigned int j;  // [bp-0x14]
    unsigned int v21;  // [bp-0x10]
    int m;  // [bp-0xc]
    unsigned int v23;  // [bp-0x8]
    char v24;  // [bp-0x4]

    v26 = 1;
    g_in_transition = 1;
    node = &v9;
    do
    {
        *node = 0;
        node += 2;
        *(unsigned short *)((char *)node - 2) = 1;
    } while (node < &v12);
    v21 = mem_lock(g_front_buffer) + 1064;
    do
    {
        random_byte(1);
        iter1 = &v12;
        v29 = 160;
        v17 = tick();
        for (j = 0; v29; iter1 = &iter1[v26])
        {
            v29 -= 1;
            *iter1 = 0;
        }
        m = 0;
        do
        {
            n = 40;
            do
            {
                v16 = n;
                v30 = random_byte(2);
                v31 = 0;
                v32 = 0;
                v33 = 480;
                v34 = (int)(v30 * 80 + ((int)(v30 * 80) >> 31 & 0xff)) >> 8;
                do
                {
                    idx = m + v34;
                    if (!(&v12)[idx] && *(short *)&(&v9)[4 * idx] < 480)
                    {
                        v31 = 1;
                        v33 = &(&v9)[4 * idx];
                        v13 = 1;
                        v37 = v11;
                        v10 = *(short *)&v10 + (unsigned short)v37;
                        v23 = v37;
                        v38 = random_byte(2);
                        v11 += (unsigned short)((int)(v38 * 4 + ((int)(v38 * 4) >> 31 & 0xff)) >> 8);
                        v36 = v10;
                        v32 = 480 - v36;
                        v18 = v32;
                        v34 = v23 * 640 + idx;
                        v19 = idx;
                        v14 = v34;
                        break;
                    }
                    idx = 80;
                    v36 = (v34 + 7) % 80;
                    v34 = v36;
                    v32 += 1;
                } while (v32 < 80);
                if (v31 == 1)
                {
                    j = 1;
                    if (v18 > 0)
                    {
                        v39 = _ccall(6, v18, 0, 0);
                        v8 = v39 | 0x202 | v26 & 0x400 | v40 * 0x200000 & 0x200000 | v41 * 0x40000 & 0x40000;
                        v7 = v34;
                        v6 = v32;
                        v5 = v36;
                        v4 = 1;
                        v3 = &v8;
                        v2 = &v24;
                        v1 = idx;
                        v0 = v33;
                        v42 = v21 + v14;
                        iter = v21 + v19;
                        i0 = v18;
                        do
                        {
                            v45 = i0;
                            *iter = *v42;
                            v42 += 640;
                            iter += 640;
                            i0 = v45 - 1;
                        } while (i0);
                        i1 = v23;
                        do
                        {
                            v48 = i1;
                            *iter = 228;
                            iter += 640;
                            i1 = v48 - 1;
                        } while (i1);
                        v26 = (v8 >> 10 & 1 ? 0xffffffff : 1);
                    }
                    else
                    {
                        v50 = _ccall(6, v18, 0, 0);
                        v8 = v50 | 0x202 | v26 & 0x400 | v40 * 0x200000 & 0x200000 | v41 * 0x40000 & 0x40000;
                        v7 = v34;
                        v6 = v32;
                        v5 = v36;
                        v4 = 1;
                        v3 = &v8;
                        v2 = &v24;
                        v1 = idx;
                        v0 = v33;
                        iter2 = v21 + v19;
                        i2 = v23;
                        do
                        {
                            v53 = i2;
                            *iter2 = 228;
                            iter2 += 640;
                            i2 = v53 - 1;
                        } while (i2);
                        v26 = (v8 >> 10 & 1 ? 0xffffffff : 1);
                    }
                }
                n = v16 - 1;
            } while (n);
            m += 80;
        } while (m < 640);
        blit_back_to_front(NULL);
        wait_since(v17, 2);
    } while (j);
    mem_unlock(g_front_buffer);
    fill_buffer(g_back_buffer);
    k = &g_chr_order.field_0;
    g_in_transition = 0;
    do
    {
        k->field_0 = 0xffff;
        k = &k->field_2;
        k->field_1a = 0xffff;
    } while (k < &g_script_pos.field_0);
    g_43be2c = 0xffffffff;
    g_chr_pal_slot = 0xffffffff;
    return;
}
