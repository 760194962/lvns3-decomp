/* sub_409690 @ 0x409690 */
typedef struct ustruct_3 {
    int field_0;
    unsigned int field_4;
    int field_8;
    unsigned int field_c;
} ustruct_3;

typedef struct st_409690_0 {
    unsigned short field_0;
    char field_2;
    char padding_3[23];
    unsigned short field_1a;
} st_409690_0;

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

extern unsigned short g_43235c;
extern int g_43487c;
extern char g_434d30;
extern ustruct_5 g_434d32;
extern ustruct_5 g_434d3e;
extern unsigned short g_43b62e;
extern unsigned int g_43b630;
extern unsigned short g_43b652;
extern unsigned int g_43be28;
extern unsigned int g_43be2c;
extern unsigned short g_43ca08;
extern unsigned int g_43ca40;

void sub_409690(void)
{
    unsigned int v22;  // d
    unsigned int *node;  // edi
    unsigned int v28;  // ac
    unsigned short v29;  // ax
    unsigned int v30;  // esi
    unsigned short v31;  // ax
    short v32;  // ax
    unsigned int v33;  // edi
    int v34;  // edx
    unsigned int v35;  // ecx
    unsigned int v36;  // edx
    unsigned int v37;  // eax
    unsigned int v24;  // ecx
    unsigned int v38;  // 4190
    unsigned int *v39;  // edi
    unsigned int l;  // ecx
    unsigned int v41;  // ecx
    unsigned int *v42;  // edi
    unsigned int *v43;  // edi
    unsigned int *v44;  // edi
    unsigned int v46;  // 4097
    st_409690_0 *iter;  // eax
    unsigned int v25;  // ebx
    unsigned int v26;  // esi
    unsigned int v27;  // id
    unsigned int v0;  // [bp-0x500]
    unsigned int v1;  // [bp-0x4fc]
    char *v2;  // [bp-0x4f8]
    char *v3;  // [bp-0x4f4]
    unsigned int v4;  // [bp-0x4f0]
    unsigned int v5;  // [bp-0x4ec]
    unsigned int v6;  // [bp-0x4e8]
    unsigned int v7;  // [bp-0x4e4]
    unsigned int v8;  // [bp-0x4e0]
    int v9;  // [bp-0x4dc]
    int v10;  // [bp-0x4d8]
    int v11;  // [bp-0x4d4]
    char v12;  // [bp-0x4d0]
    unsigned int v13;  // [bp-0x20]
    unsigned int v14;  // [bp-0x1c]
    unsigned int v15;  // [bp-0x18]
    unsigned int v16;  // [bp-0x14]
    unsigned int v17;  // [bp-0x10]
    int j;  // [bp-0xc]
    unsigned int v19;  // [bp-0x8]
    char v20;  // [bp-0x4]

    v22 = 1;
    g_43b62e = 1;
    v19 = g_434d30;
    if (g_434d30)
    {
        g_43b652 = 1;
        sub_4165d0(v9, v10, v11);
    }
    node = &v12;
    v13 = sub_41cdb0(g_43487c) + 1064;
    sub_403860(1);
    for (v24 = 300; v24; node += 1)
    {
        v24 -= 1;
        *node = 0;
    }
    v17 = sub_403ff0();
    sub_403a70(&g_43ca40, 640, 480, 0, 0);
    j = 0;
    g_43235c = 1;
    do
    {
        sub_403860(2);
        v29 = sub_403860(2);
        v30 = _INSERT(v26, 0, (int)(v29 * 40 + ((int)(v29 * 40) >> 31 & 0xff)) >> 8);
        v31 = sub_403860(2);
        v32 = (int)(v31 * 30 + ((int)(v31 * 30) >> 31 & 0xff)) >> 8;
        v33 = _INSERT(CONCAT(v32 * 40, 0), 0, v32 * 40 + (unsigned short)v30);
        if ((&v12)[(unsigned short)v33])
        {
            v34 = 0;
            do
            {
                *(unsigned short *)&v33 = (unsigned short)v33 + 1;
                if ((short)v33 >= 1200)
                    *(unsigned short *)&v33 = 0;
                v25 = (short)v33;
                if (!(&v12)[v25])
                {
                    *(short *)&v30 = (short)v33 % 40;
                    v32 = (short)v33 / 40;
                    break;
                }
                v34 += 1;
            } while (v34 < 1200);
        }
        v35 = (short)v33;
        v36 = (short)v30;
        v15 = v32;
        v16 = v36;
        (&v12)[v35] = 1;
        v37 = -(v15 * 640) + v36 + 19160;
        v14 = v37 * 16;
        v38 = _ccall(24, v37 * 16, v37 * 8, 0);
        v8 = v38 | 0x202 | v22 & 0x400 | v27 * 0x200000 & 0x200000 | v28 * 0x40000 & 0x40000;
        v7 = v14;
        v6 = v35;
        v5 = v36;
        v4 = v25;
        v3 = &v8;
        v2 = &v20;
        v1 = v30;
        v0 = v33;
        v39 = v13 + v14;
        l = 16;
        do
        {
            v41 = l;
            *v39 = 0xe4e4e4e4;
            v42 = v39 + 1;
            *v42 = 0xe4e4e4e4;
            v43 = v42 + 1;
            *v43 = 0xe4e4e4e4;
            v44 = v43 + 1;
            *v44 = 0xe4e4e4e4;
            v39 = (char *)v44 - 652;
            l = v41 - 1;
        } while (l);
        v26 = v1;
        v46 = v8;
        v22 = (v46 >> 10 & 1 ? 0xffffffff : 1);
        v27 = v46 >> 21 & 1;
        v28 = v46 >> 18 & 1;
        sub_403a90(&g_43ca40, v16 * 16, v15 * 16, (v16 + 1) * 16, (v15 + 1) * 16);
        if (!((char)j & 31))
        {
            if (v19)
            {
                *(char *)&v25 = v19;
                v26 = 1;
                g_43ca08 = 1;
                g_434d30 = v19;
                sub_4165d0();
                blit_back_to_front(NULL);
                g_43b652 = 1;
                g_434d30 = v25;
                sub_4165d0();
                v8 = 1;
            }
            else
            {
                blit_back_to_front(&g_43ca40);
                v8 = 1;
            }
            wait_since(v17, v8);
            v17 = sub_403ff0();
        }
        j += 1;
    } while (j < 1200);
    blit_back_to_front(NULL);
    sub_41cdd0(g_43487c);
    sub_403cb0(g_43b630);
    if (v19)
    {
        g_43ca08 = 1;
        g_434d30 = v19;
        sub_4165d0();
    }
    iter = &g_434d32.field_0;
    g_43b62e = 0;
    do
    {
        iter->field_0 = 0xffff;
        iter = &iter->field_2;
        iter->field_1a = 0xffff;
    } while (iter < &g_434d3e.field_0);
    g_43be2c = 0xffffffff;
    g_43be28 = 0xffffffff;
    return;
}
