/* sub_408280 @ 0x408280 */
typedef struct ustruct_3 {
    int field_0;
    unsigned int field_4;
    int field_8;
    unsigned int field_c;
} ustruct_3;

extern short g_425f88;
extern short g_425f90;
extern short g_425fc8;
extern short g_425fe8;
extern short g_425ff8;
extern unsigned int *g_4324fc;
extern int g_43487c;
extern char g_434d30;
extern char g_434d43;
extern char g_434d44;
extern unsigned short g_43b62e;
extern unsigned short g_43b652;
extern unsigned short g_43be70;
extern unsigned int g_43c62c;
extern unsigned short g_43ca08;

void sub_408280(int a0)
{
    unsigned int v23;  // 4119
    unsigned int *iter;  // edi
    unsigned int v33;  // ebx
    unsigned int v34;  // edi
    unsigned int v35;  // 4097
    unsigned int v36;  // d
    unsigned int v37;  // id
    unsigned int v38;  // ac
    short *v39;  // esi
    unsigned int v40;  // edx
    char v41;  // cl
    unsigned int v24;  // id
    unsigned int v42;  // eax
    short *v43;  // eax
    unsigned int v44;  // ecx
    unsigned int v45;  // edx
    unsigned int v46;  // eax
    unsigned int v47;  // 4212
    unsigned int *node;  // edi
    unsigned int v49;  // eax
    unsigned int *j;  // esi
    unsigned int v51;  // ecx
    unsigned int v25;  // ac
    unsigned int v52;  // eax
    unsigned int *v53;  // edi
    unsigned int k;  // ecx
    unsigned int v55;  // ecx
    unsigned int *v56;  // edi
    unsigned int *v57;  // edi
    unsigned int *v58;  // edi
    unsigned int *iter1;  // edi
    unsigned int v61;  // ecx
    unsigned int v26;  // ecx
    unsigned int v62;  // 4097
    unsigned int v63;  // 4109
    unsigned int v27;  // edx
    unsigned int v28;  // ebx
    unsigned int v29;  // edi
    unsigned int v30;  // ecx
    unsigned int *i;  // esi
    unsigned int v0;  // [bp-0x58]
    short *v1;  // [bp-0x54]
    unsigned int v2;  // [bp-0x50]
    char *v3;  // [bp-0x4c]
    unsigned int v4;  // [bp-0x48]
    unsigned int v5;  // [bp-0x44]
    unsigned int v6;  // [bp-0x40]
    unsigned int *v7;  // [bp-0x3c], Other Possible Types: unsigned int
    unsigned int v8;  // [bp-0x38]
    int v9;  // [bp-0x34]
    int v10;  // [bp-0x30]
    int v11;  // [bp-0x2c]
    unsigned int v12;  // [bp-0x28]
    unsigned int v13;  // [bp-0x24]
    unsigned int *v14;  // [bp-0x20]
    unsigned int v15;  // [bp-0x1c]
    unsigned int v16;  // [bp-0x18]
    short *v17;  // [bp-0x14]
    unsigned int v18;  // [bp-0x10]
    unsigned int v19;  // [bp-0xc]
    uint40_t v20;  // [bp-0x5]
    char v21;  // [bp+0x0]

    *(char **)((char *)&v20 + 1) = &v21;
    g_43b62e = 1;
    v19 = g_434d30;
    if (g_434d30)
    {
        g_43b652 = 1;
        sub_4165d0(v9, v10, v11);
    }
    g_43c62c = sub_41cdb0(g_43487c);
    g_4324fc = g_43c62c + 1064;
    v18 = sub_41cbc0(0x4b000, "quake buf");
    v8 = v18;
    v14 = sub_41cdb0(v8);
    v23 = _ccall(3, &v8, 4, 0);
    v8 = v23 | 0x202 | v24 * 0x200000 & 0x200000 | v25 * 0x40000 & 0x40000;
    v7 = v14;
    v6 = v26;
    v5 = v27;
    v4 = v28;
    v3 = &v8;
    v2 = (char *)&v20 + 1;
    v0 = v29;
    v30 = 0x12c00;
    i = g_4324fc;
    for (iter = v14; v30; i += 1)
    {
        v30 -= 1;
        *iter = *i;
        iter += 1;
    }
    v33 = v4;
    v34 = v0;
    v35 = v8;
    v36 = (v35 >> 10 & 1 ? 0xffffffff : 1);
    v37 = v35 >> 21 & 1;
    v38 = v35 >> 18 & 1;
    if (g_43be70 == 1)
    {
        v39 = &g_425f88;
    }
    else
    {
        v40 = a0 % 10;
        if (!v40)
        {
            v39 = &g_425f90;
        }
        else if (v40 == 1)
        {
            v39 = &g_425fc8;
        }
        else if (v40 == 2)
        {
            v39 = &g_425fe8;
        }
        else
        {
            v39 = &g_425ff8;
            if (v40 != 3)
                v39 = &g_425f88;
        }
    }
    if (g_43be70 == 1)
    {
        v41 = 0xff;
    }
    else
    {
        v42 = a0 / 10;
        if (!v42)
        {
            v41 = 0xff;
        }
        else if (v42 == 1)
        {
            v41 = 18;
        }
        else if (v42 == 2)
        {
            v41 = 31;
        }
        else if (v42 == 3)
        {
            v41 = 3;
        }
        else
        {
            v41 = 2;
            if (v42 != 4)
                v41 = (v42 - 5 < 1 ? 1 : 39);
        }
    }
    *(char *)&v20 = 0xff;
    if (!g_434d44 && v41 != 0xff)
    {
        *(char *)&v20 = g_434d43;
        se_load(v41);
        se_play(1, 0);
    }
    v17 = v39;
    while (1)
    {
        v13 = sub_403ff0();
        v43 = v17;
        v44 = *v43;
        v15 = v44;
        v45 = v43[1];
        v16 = v45;
        v46 = v45 * 640;
        v12 = v46 + v44;
        v47 = _ccall(3, v46, v44, 0);
        v8 = v47 | 0x202 | v36 & 0x400 | v37 * 0x200000 & 0x200000 | v38 * 0x40000 & 0x40000;
        v7 = v12;
        v6 = v44;
        v5 = v45;
        v4 = v33;
        v3 = &v8;
        v2 = (char *)&v20 + 1;
        v1 = v39;
        v0 = v34;
        node = g_4324fc;
        v49 = v12;
        if ((int)v49 >= 0)
        {
            j = (char *)v14 + v49;
            v51 = 0x12c00 - (v49 >> 2);
        }
        else
        {
            v52 = -v49;
            node = (char *)g_4324fc + v52;
            v51 = 0x12c00 - (v52 >> 2);
            j = v14;
        }
        for (; v51; j += 1)
        {
            v51 -= 1;
            *node = *j;
            node += 1;
        }
        v53 = g_4324fc;
        k = 480;
        if (v15)
        {
            if ((int)v15 >= 0)
                v53 = g_4324fc + 156;
            do
            {
                v55 = k;
                *v53 = 0xe4e4e4e4;
                v56 = v53 + 1;
                *v56 = 0xe4e4e4e4;
                v57 = v56 + 1;
                *v57 = 0xe4e4e4e4;
                v58 = v57 + 1;
                *v58 = 0xe4e4e4e4;
                v53 = v58 + 157;
                k = v55 - 1;
            } while (k);
        }
        iter1 = g_4324fc;
        v61 = 0xa00;
        if (v16)
        {
            if ((int)v16 >= 0)
                iter1 = g_4324fc + 0x12200;
            for (; v61; iter1 += 1)
            {
                v61 -= 1;
                *iter1 = 0xe4e4e4e4;
            }
        }
        v33 = v4;
        v39 = v1;
        v34 = v0;
        v62 = v8;
        v36 = (v62 >> 10 & 1 ? 0xffffffff : 1);
        v37 = v62 >> 21 & 1;
        v38 = v62 >> 18 & 1;
        if (v19)
        {
            g_43ca08 = 1;
            g_434d30 = v19;
            sub_4165d0();
        }
        blit_back_to_front(NULL);
        if (v19)
        {
            g_43b652 = 1;
            g_434d30 = v19;
            sub_4165d0();
        }
        if (!v15 && !v16)
            break;
        wait_since(v13, 4);
        v17 += 2;
    }
    sub_41cdd0(g_43487c);
    sub_41cdd0(v18);
    sub_41ccb0(v18);
    if (v19)
    {
        g_43ca08 = 1;
        g_434d30 = v19;
        sub_4165d0();
    }
    v63 = g_434d43;
    g_43b62e = 0;
    if ((char)v63 != 0xff)
    {
        sub_401af0();
        sub_401a90();
    }
    if (*(char *)&v20 != 0xff)
        se_load(*(char *)&v20);
    return;
}
