/* trans_in_10 @ 0x41B730 -- in 10: x mod 16 columns */
typedef struct ustruct_3 {
    int field_0;
    unsigned int field_4;
    int field_8;
    unsigned int field_c;
} ustruct_3;

extern int g_43487c;
extern char g_434d30;
extern unsigned short g_43b628;
extern unsigned short g_43b62e;
extern int g_43b630;
extern unsigned short g_43b652;
extern unsigned short g_43ca08;

void trans_in_10(void)
{
    unsigned int v16;  // d
    unsigned int v21;  // ac
    unsigned int v23;  // cc_op
    unsigned int v24;  // cc_dep1
    unsigned int v25;  // cc_dep2
    unsigned int v26;  // cc_ndep
    unsigned int v27;  // 4124
    unsigned int v28;  // ecx
    unsigned int v29;  // edx
    char *iter;  // edi
    unsigned int v17;  // ebx
    char *v31;  // esi
    unsigned int i;  // ecx
    unsigned int v33;  // ecx
    unsigned int v35;  // 4097
    unsigned int v18;  // esi
    unsigned int v19;  // edi
    unsigned int v20;  // id
    unsigned int v0;  // [bp-0x48]
    unsigned int v1;  // [bp-0x44]
    char *v2;  // [bp-0x40]
    char *v3;  // [bp-0x3c]
    unsigned int v4;  // [bp-0x38]
    unsigned int v5;  // [bp-0x34]
    unsigned int v6;  // [bp-0x30]
    unsigned int v7;  // [bp-0x2c]
    unsigned int v8;  // [bp-0x28]
    unsigned int v9;  // [bp-0x18]
    unsigned int v10;  // [bp-0x14]
    unsigned int v11;  // [bp-0x10]
    unsigned int v12;  // [bp-0xc]
    int v13;  // [bp-0x8]
    char v14;  // [bp-0x4]

    v16 = 1;
    g_43b62e = 1;
    v12 = g_434d30;
    if (g_434d30)
    {
        g_43b652 = 1;
        sub_4165d0();
    }
    pal_restore();
    v9 = sub_41cdb0(g_43487c) + 1064;
    v13 = 0;
    v10 = sub_41cdb0(g_43b630) + 1064;
    do
    {
        v11 = sub_403ff0();
        v27 = _ccall(v23, v24, v25, v26);
        v8 = v27 | 0x202 | v16 & 0x400 | v20 * 0x200000 & 0x200000 | v21 * 0x40000 & 0x40000;
        v7 = v11;
        v6 = v28;
        v5 = v29;
        v4 = v17;
        v3 = &v8;
        v2 = &v14;
        v1 = v18;
        v0 = v19;
        iter = v9 + v13;
        v31 = v10 + v13;
        i = 0x4b00;
        do
        {
            v33 = i;
            *iter = *v31;
            iter += 16;
            v31 += 16;
            i = v33 - 1;
        } while (i);
        v17 = v4;
        v18 = v1;
        v19 = v0;
        v35 = v8;
        v16 = (v35 >> 10 & 1 ? 0xffffffff : 1);
        v20 = v35 >> 21 & 1;
        v21 = v35 >> 18 & 1;
        if (v12)
        {
            g_43ca08 = 1;
            *(char *)&v17 = v12;
            g_434d30 = v12;
            sub_4165d0();
            if (g_43b628 <= 8 || (char)v13 & 1)
                blit_back_to_front(NULL);
            g_43b652 = 1;
            g_434d30 = v17;
            sub_4165d0();
            if (g_43b628 > 8 && !((char)v13 & 1))
                continue;
        }
        else
        {
            if (g_43b628 > 8 && !((char)v13 & 1))
                continue;
            blit_back_to_front(NULL);
        }
        wait_since(v11, 4);
    } while ((v13 += 1, v13 < 16));
    sub_41cdd0(g_43487c);
    sub_41cdd0(g_43b630);
    if (v12)
    {
        g_43ca08 = 1;
        g_434d30 = v12;
        sub_4165d0();
    }
    g_43b62e = 0;
    return;
}
