/* sub_40a670 @ 0x40A670 */
typedef struct ustruct_3 {
    int field_0;
    unsigned int field_4;
    int field_8;
    unsigned int field_c;
} ustruct_3;

typedef struct st_40a670_0 {
    unsigned short field_0;
    char field_2;
    char padding_3[23];
    unsigned short field_1a;
} st_40a670_0;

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

extern unsigned int g_43487c;
extern char g_434d30;
extern ustruct_5 g_434d32;
extern ustruct_5 g_434d3e;
extern unsigned short g_43b62e;
extern unsigned int g_43b630;
extern unsigned short g_43b652;
extern unsigned int g_43be28;
extern unsigned int g_43be2c;
extern unsigned short g_43ca08;
extern char g_43ca40;

void sub_40a670(void)
{
    unsigned int v15;  // eax
    unsigned int v16;  // esi
    st_40a670_0 *iter;  // ecx
    unsigned int v17;  // ebp
    int j;  // ebx
    unsigned int v19;  // edi
    unsigned short v20;  // ax
    unsigned int v21;  // ecx
    unsigned int v22;  // eax
    unsigned short v23;  // si
    unsigned short v24;  // ebp
    int v0;  // [bp-0x38]
    int v1;  // [bp-0x34]
    int v2;  // [bp-0x30]
    int v3;  // [bp-0x2c]
    unsigned int v4;  // [bp-0x28]
    unsigned int v5;  // [bp-0x24]
    unsigned int v6;  // [bp-0x20]
    unsigned int v7;  // [bp-0x1c]
    unsigned int v8;  // [bp-0x18]
    unsigned int v9;  // [bp-0x14]
    unsigned int v10;  // [bp-0x10]
    unsigned int v11;  // [bp-0xc]
    unsigned int v12;  // [bp-0x8]
    unsigned int count;  // [bp-0x4]

    g_43b62e = 1;
    v6 = g_434d30;
    if (g_434d30)
    {
        g_43b652 = 1;
        sub_4165d0(v0, v1, v2, v3);
    }
    sub_41cdb0(g_43487c);
    sub_403a70(&g_43ca40, 0, 0, 639, 479);
    v8 = 384;
    count = GetTickCount();
    while (1)
    {
        v15 = GetTickCount() - count;
        if (v15 >= 700)
            break;
        v4 = 384 - (unsigned int)(v15 * 384 / 700);
        if (v8 != v4)
        {
            v8 = v4;
            v16 = v4 * (short)sub_41caa0(0) >> 15;
            if (v16 >= 320)
                v16 = 320;
            v17 = v4 * (short)sub_41cb00(0) >> 15;
            v7 = v17;
            if (v17 >= 240)
                v17 = 240;
            j = 1;
            v9 = 1;
            do
            {
                v19 = v4 * (short)sub_41cb00(j) >> 15;
                if (v19 > 240)
                    v19 = 240;
                v20 = sub_41caa0(j);
                v21 = g_43487c;
                v5 = v4 * v20 >> 15;
                if (v5 > 320)
                    v5 = 320;
                if (v19 == v17)
                    v16 = v5;
                v22 = 0;
                if (v19 < v17 && v5 > v16 && v16 && v17 || j == 180 && v19 < v17 && v16 && v17)
                    v22 = 1;
                if (v22)
                {
                    if (v9 == 1)
                    {
                        if (v17 <= 239)
                        {
                            sub_403b60(g_43487c, 0, 0, 639, 240 - (unsigned short)v17, 228);
                            sub_403b60(g_43487c, 0, v17 + 239, 639, 479, 228);
                            v21 = g_43487c;
                        }
                        v9 = 0;
                    }
                    if (v16 <= 320)
                    {
                        v23 = (unsigned short)v16 + 319;
                        *(unsigned short *)&v11 = 240 - (unsigned short)v19;
                        *(unsigned short *)&v10 = 320 - (unsigned short)v16;
                        v24 = (unsigned short)v17 + 239;
                        *(unsigned short *)&v12 = 240 - (unsigned short)v17;
                        sub_403b60(v21, 0, v12, v10, v11, 228);
                        sub_403b60(g_43487c, 0, (unsigned short)v19 + 239, v10, v24, 228);
                        sub_403b60(g_43487c, v23, v12, 639, v11, 228);
                        sub_403b60(g_43487c, v23, (unsigned short)v19 + 240, 639, v24, 228);
                    }
                    v16 = v5;
                    v17 = v19;
                }
                j += 1;
            } while (j < 181);
            if (v6)
            {
                g_43ca08 = 1;
                g_434d30 = v6;
                sub_4165d0();
                blit_back_to_front(NULL);
                g_43b652 = 1;
                g_434d30 = v6;
                sub_4165d0();
            }
            else
            {
                blit_back_to_front(&g_43ca40);
                sub_403a70(&g_43ca40, 320 - v7, 240 - v7, v7 + 320, v7 + 240);
            }
        }
    }
    sub_41cdd0(g_43487c);
    sub_403c40(g_43487c);
    sub_403cb0(g_43b630);
    if (v6)
    {
        g_43ca08 = 1;
        g_434d30 = v6;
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
