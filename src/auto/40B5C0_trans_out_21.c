/* trans_out_21 @ 0x40B5C0 -- out 21: wavy curtain melt down to black */
typedef struct st_40b5c0_3 {
    unsigned short field_0;
    char field_2;
    char padding_3[23];
    unsigned short field_1a;
} st_40b5c0_3;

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

typedef struct st_40b5c0_1 {
    char padding_0[308263];
    char field_4b427;
} st_40b5c0_1;

typedef struct st_40b5c0_4 {
    char padding_0[639];
    char field_27f;
} st_40b5c0_4;

extern unsigned int g_4275b0;
extern unsigned int g_4275fc;
extern unsigned int g_front_buffer;
extern ustruct_5 g_chr_order;
extern ustruct_5 g_script_pos;
extern unsigned short g_in_transition;
extern unsigned int g_back_buffer;
extern unsigned int g_chr_pal_slot;
extern unsigned int g_43be2c;
extern char g_dirty_rect;

void trans_out_21(void)
{
    unsigned int v32;  // d
    void* node;  // edi
    unsigned int v40;  // esi
    unsigned short v41;  // ax
    unsigned short *iter;  // esi
    int n;  // edx
    short *v44;  // eax
    unsigned int v45;  // ecx
    unsigned short v46;  // cx
    char *i0;  // esi
    char *v48;  // esi
    int i1;  // edx
    unsigned int v34;  // ecx
    unsigned int *iter1;  // esi
    unsigned short *iter2;  // edi
    unsigned int v52;  // ecx
    unsigned int i3;  // eax
    unsigned int v54;  // eax
    int v55;  // ebx
    int v56;  // edx
    unsigned short *v57;  // ebx
    unsigned int *v58;  // edi
    unsigned int v59;  // esi
    void* j;  // edi
    unsigned int v60;  // eax
    int v61;  // ecx
    unsigned int v62;  // eax
    unsigned int v63;  // 4153
    char *v64;  // edi
    char *v65;  // esi
    unsigned int i2;  // ebx
    unsigned int v67;  // edx
    unsigned int i4;  // ecx
    unsigned int v69;  // ecx
    unsigned int v36;  // ecx
    unsigned int i5;  // ecx
    unsigned int v72;  // ecx
    unsigned int v74;  // 4097
    st_40b5c0_3 *l;  // ecx
    unsigned int v37;  // id
    unsigned int v38;  // ac
    unsigned int m;  // esi
    char *v0;  // [bp-0x5e8]
    char *v1;  // [bp-0x5e4]
    unsigned int *v2;  // [bp-0x5e0]
    unsigned int v3;  // [bp-0x5dc]
    char *v4;  // [bp-0x5d8]
    char *v5;  // [bp-0x5d4]
    unsigned short *v6;  // [bp-0x5d0]
    int v7;  // [bp-0x5cc]
    int v8;  // [bp-0x5c8]
    unsigned int v9;  // [bp-0x5c4]
    unsigned int v10;  // [bp-0x5c0]
    int v11;  // [bp-0x5bc]
    int v12;  // [bp-0x5b8]
    int v13;  // [bp-0x5b4]
    char v14;  // [bp-0x5b0]
    short v15;  // [bp-0xb0]
    char v17;  // [bp-0x6e]
    char v18;  // [bp-0x6c]
    char v19;  // [bp-0x4a]
    int v21;  // [bp-0x24]
    unsigned int v22;  // [bp-0x20]
    unsigned int v23;  // [bp-0x1c]
    unsigned int v24;  // [bp-0x18]
    st_40b5c0_1 *v25;  // [bp-0x14], Other Possible Types: st_40b5c0_4 *
    unsigned int k;  // [bp-0x10]
    unsigned int v27;  // [bp-0xc]
    unsigned int v28;  // [bp-0xc]
    unsigned int v29;  // [bp-0x8]
    char v30;  // [bp-0x4]

    v32 = 1;
    g_in_transition = 1;
    v23 = mem_lock(g_front_buffer, v11, v12, v13);
    node = &v19 + 2;
    v34 = 8;
    v25 = mem_lock(g_back_buffer);
    v24 = 307624;
    v23 += 307624;
    for (v25 = &v25->padding_0[307624]; v34; node += 4)
    {
        v34 -= 1;
        *(unsigned int *)node = 65537;
    }
    *(unsigned short *)node = 1;
    j = &v18;
    for (v36 = 8; v36; j += 4)
    {
        v36 -= 1;
        *(unsigned int *)j = 0;
    }
    *(unsigned short *)j = 0;
    do
    {
        m = 16;
        v22 = tick();
        random_byte(1);
        k = 0;
        v29 = 479;
        do
        {
            v40 = m;
            v41 = random_byte(2);
            *(unsigned short *)&(&v19)[2 + 2 * ((int)(v41 * 0x11 + ((int)(v41 * 0x11) >> 31 & 0xff)) >> 8)] = *(short *)&(&v19)[2 + 2 * ((int)(v41 * 0x11 + ((int)(v41 * 0x11) >> 31 & 0xff)) >> 8)] + 1;
            m = v40 - 1;
        } while (m);
        iter = &v15;
        n = 0;
        do
        {
            v44 = &(&v18)[n];
            v45 = *v44;
            if ((int)v45 < (int)v29)
                v29 = v45;
            iter += 2;
            n += 2;
            v46 = (unsigned short)v45 + *(short *)&(&v19)[n];
            *(unsigned short *)((char *)iter - 4) = v46;
            *v44 = v46;
        } while (n < 0x22);
        i0 = &v15 + 1;
        do
        {
            v48 = i0 + 4;
            *(unsigned short *)(v48 - 4) = (*(short *)&i0[2] + *(short *)(i0 - 2)) / 2;
            i0 = v48;
        } while (i0 < &v17);
        i1 = 0;
        v27 = 0;
        do
        {
            iter1 = &g_4275fc;
            v28 = v27 + 20;
            iter2 = &(&v14)[2 * v27];
            v52 = (&v15)[1 + i1];
            v21 = (&v15)[i1] - v52;
            i3 = 20;
            do
            {
                v54 = i3;
                v55 = ((int)(v21 * *iter1) >> 16) + v52;
                if (v55 < 480)
                    k = 1;
                else
                    v55 = 479;
                *iter2 = v55;
                iter2 += 1;
                iter1 = (char *)iter1 - 4;
                i3 = v54 - 1;
            } while (i3);
            v56 = i1 + 1;
            v27 = v28 + 20;
            v57 = &(&v14)[2 * v28];
            v58 = &g_4275b0;
            v59 = (&v15)[v56];
            v60 = (&v15)[1 + v56];
            do
            {
                v61 = ((int)((v60 - v59) * *v58) >> 16) + v59;
                if (v61 < 480)
                    k = 1;
                else
                    v61 = 479;
                *v57 = v61;
                v57 += 1;
                v58 += 1;
            } while (v58 < "LEAF256");
            i1 = v56 + 1;
        } while (i1 < 32);
        v62 = v29 * 5;
        v24 = v62 * 128;
        v63 = _ccall(24, v62 * 128, v62 * 64, 0);
        v10 = v63 | 0x202 | v32 & 0x400 | v37 * 0x200000 & 0x200000 | v38 * 0x40000 & 0x40000;
        v9 = v24;
        v8 = v61;
        v7 = i1;
        v6 = v57;
        v5 = &v10;
        v4 = &v30;
        v3 = v59;
        v2 = v58;
        v64 = v23 - v24 + 639;
        v65 = &v25->field_27f;
        i2 = 640;
        do
        {
            i2 -= 1;
            v1 = v65;
            v0 = v64;
            v67 = *(short *)&(&v14)[2 * i2];
            i4 = v67 - v29 + 1;
            do
            {
                v69 = i4;
                *v64 = 228;
                v64 -= 640;
                i4 = v69 - 1;
            } while (i4);
            i5 = 479 - v67;
            if (479 > (int)v67)
            {
                do
                {
                    v72 = i5;
                    *v64 = *v65;
                    v64 -= 640;
                    v65 -= 640;
                    i5 = v72 - 1;
                } while (i5);
            }
            v64 = v0 - 1;
            v65 = v1 - 1;
        } while (i2);
        v74 = v10;
        v32 = (v74 >> 10 & 1 ? 0xffffffff : 1);
        v37 = v74 >> 21 & 1;
        v38 = v74 >> 18 & 1;
        rect_set(&g_dirty_rect, 0, v29, 639, 479);
        blit_back_to_front(&g_dirty_rect);
        wait_since(v22, 2);
    } while (k);
    mem_unlock(g_front_buffer);
    fill_buffer(g_back_buffer);
    buf_clear_show(g_front_buffer);
    l = &g_chr_order.field_0;
    g_in_transition = 0;
    do
    {
        l->field_0 = 0xffff;
        l = &l->field_2;
        l->field_1a = 0xffff;
    } while (l < &g_script_pos.field_0);
    g_43be2c = 0xffffffff;
    g_chr_pal_slot = 0xffffffff;
    return;
}
