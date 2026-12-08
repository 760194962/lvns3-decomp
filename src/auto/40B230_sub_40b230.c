/* sub_40b230 @ 0x40B230 */
typedef struct ustruct_3 {
    int field_0;
    unsigned int field_4;
    int field_8;
    unsigned int field_c;
} ustruct_3;

typedef struct st_40b230_0 {
    unsigned short field_0;
    char field_2;
    char padding_3[23];
    unsigned short field_1a;
} st_40b230_0;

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

extern int g_427560;
extern int g_4275ac;
extern int g_4275b0;
extern unsigned int g_43487c;
extern int g_434890;
extern int g_434c00;
extern char g_434d30;
extern ustruct_5 g_434d32;
extern ustruct_5 g_434d3e;
extern char g_434d4a;
extern char g_434d4c;
extern char g_434d4d;
extern unsigned short g_43b62e;
extern unsigned int g_43b630;
extern unsigned short g_43b652;
extern unsigned int g_43be28;
extern unsigned int g_43be2c;
extern unsigned short g_43ca08;
extern char g_43ca40;

void sub_40b230(unsigned int a0)
{
    unsigned int v35;  // d
    void* iter;  // edi
    unsigned int m;  // esi
    unsigned int v44;  // esi
    unsigned short v45;  // ax
    unsigned short *iter1;  // esi
    int n;  // edx
    short *v48;  // ecx
    unsigned int v49;  // ebx
    unsigned short v50;  // ax
    unsigned int v51;  // esi
    unsigned short *iter2;  // ecx
    unsigned int v37;  // ecx
    short *v53;  // ecx
    unsigned int v54;  // edx
    unsigned int v55;  // esi
    unsigned int v56;  // ecx
    int *v57;  // eax
    unsigned int v58;  // eax
    unsigned int v59;  // 4201
    char *v60;  // edi
    unsigned int i3;  // ecx
    unsigned int v62;  // ecx
    void* node;  // edi
    unsigned int v64;  // 4097
    st_40b230_0 *l;  // ecx
    unsigned int v39;  // ecx
    void* v40;  // edi
    unsigned int v41;  // id
    unsigned int v42;  // ac
    void* v0;  // [bp-0xfc]
    unsigned int v1;  // [bp-0xf8]
    char *v2;  // [bp-0xf4]
    char *v3;  // [bp-0xf0]
    unsigned int v4;  // [bp-0xec]
    unsigned int v5;  // [bp-0xe8]
    int v6;  // [bp-0xe4]
    unsigned int v7;  // [bp-0xe0]
    unsigned int v8;  // [bp-0xdc]
    int v9;  // [bp-0xd8]
    int v10;  // [bp-0xd4]
    int v11;  // [bp-0xd0]
    char v12;  // [bp-0xcc]
    short v13;  // [bp-0xca]
    char v14;  // [bp-0x8a]
    char v15;  // [bp-0x88]
    char v16;  // [bp-0x64]
    unsigned int v18;  // [bp-0x40]
    unsigned int v19;  // [bp-0x3c]
    unsigned int v20;  // [bp-0x38]
    int *v21;  // [bp-0x34]
    unsigned int v22;  // [bp-0x30]
    unsigned int v23;  // [bp-0x2c]
    unsigned int v24;  // [bp-0x28]
    unsigned int k;  // [bp-0x24]
    int *i2;  // [bp-0x20]
    int i1;  // [bp-0x1c]
    unsigned int v28;  // [bp-0x18]
    short *v29;  // [bp-0x14]
    unsigned int v30;  // [bp-0x10]
    unsigned int v31;  // [bp-0xc]
    int v32;  // [bp-0x8], Other Possible Types: unsigned int
    int v33;  // [bp-0x8]
    char v34;  // [bp-0x4]

    v35 = 1;
    g_43b62e = 1;
    v31 = g_434d30;
    if (g_434d30)
    {
        g_43b652 = 1;
        sub_4165d0(v9, v10, v11);
    }
    sub_40e770(&g_434c00, 0xff, 0, 0);
    pal_restore();
    iter = &v15;
    v37 = 8;
    for (v19 = sub_41cdb0(g_43487c) + 1064; v37; iter += 4)
    {
        v37 -= 1;
        *(unsigned int *)iter = 65537;
    }
    *(unsigned short *)iter = 1;
    node = &v16;
    for (v39 = 8; v39; node += 4)
    {
        v39 -= 1;
        *(unsigned int *)node = 0;
    }
    *(unsigned short *)node = 0;
    v40 = node + 2;
    do
    {
        v24 = sub_403ff0();
        m = 4;
        sub_403860(1);
        k = 0;
        v28 = 0;
        v30 = 480;
        do
        {
            v44 = m;
            v45 = sub_403860(2);
            *(unsigned short *)&(&v15)[2 * ((int)(v45 * 0x11 + ((int)(v45 * 0x11) >> 31 & 0xff)) >> 8)] = *(short *)&(&v15)[2 * ((int)(v45 * 0x11 + ((int)(v45 * 0x11) >> 31 & 0xff)) >> 8)] + 1;
            m = v44 - 1;
        } while (m);
        iter1 = &v12;
        n = 0;
        do
        {
            v48 = &(&v16)[n];
            v32 = *v48;
            if ((int)v32 < (int)v30)
                v30 = v32;
            v49 = v28;
            v32 += *(short *)&(&v15)[n];
            if ((int)v32 > (int)v49)
                v28 = v32;
            v50 = v32;
            iter1 += 2;
            *(unsigned short *)((char *)iter1 - 4) = v50;
            n += 2;
            *v48 = v50;
        } while (n < 0x22);
        v51 = &v16 + 2;
        iter2 = &v13;
        do
        {
            iter2 += 2;
            v51 += 2;
            *(unsigned short *)((char *)iter2 - 4) = (*(short *)(v51 - 4) + *(short *)(v51 - 2)) / 2;
        } while (iter2 < &v14);
        v23 = 0;
        v29 = &v13;
        i1 = 0;
        do
        {
            v22 = 0;
            v21 = &g_4275ac;
            i2 = &g_427560;
            v18 = v23 & 1;
            do
            {
                v53 = v29;
                v54 = i1 + v22;
                if (v18)
                {
                    v55 = *(short *)((char *)v53 - 2);
                    v56 = *v53 - v55;
                    v57 = i2;
                }
                else
                {
                    v55 = *v53;
                    v56 = *(short *)((char *)v53 - 2) - v55;
                    v57 = v21;
                }
                v33 = ((int)(*v57 * v56) >> 16) + v55;
                if (v33 < 480)
                {
                    k = 1;
                    v32 = v33;
                }
                else
                {
                    v32 = 479;
                }
                v58 = (479 - v30) * 640;
                v20 = v58 + v54;
                v59 = _ccall(3, v58, v54, 0);
                v8 = v59 | 0x202 | v35 & 0x400 | v41 * 0x200000 & 0x200000 | v42 * 0x40000 & 0x40000;
                v7 = v20;
                v6 = v33;
                v5 = v54;
                v4 = v49;
                v3 = &v8;
                v2 = &v34;
                v1 = v55;
                v0 = v40;
                v60 = v19 + v20;
                i3 = v32 - v30 + 1;
                do
                {
                    v62 = i3;
                    *v60 = 220;
                    v60 -= 640;
                    i3 = v62 - 1;
                } while (i3);
                v40 = v0;
                v64 = v8;
                v35 = (v64 >> 10 & 1 ? 0xffffffff : 1);
                v41 = v64 >> 21 & 1;
                v42 = v64 >> 18 & 1;
                v21 = (char *)v21 - 4;
                i2 += 1;
                v22 += 1;
            } while (i2 < &g_4275b0);
            v29 += 1;
            i1 += 20;
            v23 += 1;
        } while (i1 < 640);
        if (v31)
        {
            g_43ca08 = 1;
            g_434d30 = v31;
            sub_4165d0();
            blit_back_to_front(NULL);
            g_43b652 = 1;
            g_434d30 = v31;
            sub_4165d0();
            v8 = 2;
            v7 = v24;
        }
        else
        {
            sub_403a70(&g_43ca40, 0, v30, 639, v28);
            blit_back_to_front(&g_43ca40);
            v8 = 2;
            v7 = v24;
        }
        wait_since(v7, v8);
    } while (k);
    sub_41cdd0(g_43487c);
    if (v31)
    {
        g_43ca08 = 1;
        g_434d30 = v31;
        sub_4165d0();
    }
    g_43b62e = 0;
    if (!a0)
    {
        sub_403cb0(g_43b630);
        pal_fade_to_black(1);
        sub_403c40(g_43487c);
    }
    else
    {
        sub_40e770(&g_434890, 0xff, 0, 0);
        pal_restore();
        screen_fill(0);
        sub_403d00(g_43b630, g_43487c);
        g_434d4c = 0xff;
        g_434d4a = 253;
        g_434d4d = 0xff;
    }
    l = &g_434d32.field_0;
    do
    {
        l->field_0 = 0xffff;
        l = &l->field_2;
        l->field_1a = 0xffff;
    } while (l < &g_434d3e.field_0);
    g_43be2c = 0xffffffff;
    g_43be28 = 0xffffffff;
    return;
}
