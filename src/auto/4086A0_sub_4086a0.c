/* sub_4086a0 @ 0x4086A0 */
typedef struct ustruct_3 {
    int field_0;
    unsigned int field_4;
    int field_8;
    unsigned int field_c;
} ustruct_3;

typedef struct st_4086a0_0 {
    unsigned short field_0;
    char field_2;
    char padding_3[23];
    unsigned short field_1a;
} st_4086a0_0;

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
extern char g_434890;
extern ustruct_5 g_434d32;
extern ustruct_5 g_434d3e;
extern char g_434d4a;
extern char g_434d4b;
extern char g_434d4c;
extern char g_434d4d;
extern char g_434d5a;
extern unsigned int g_43b630;
extern unsigned int g_43b680;
extern unsigned int g_43be28;
extern unsigned int g_43be2c;
extern int g_43be74;
extern char g_43bea0;
extern struct_g_43ca40 g_43ca40;

void sub_4086a0(unsigned int a0)
{
    st_4086a0_0 *iter;  // eax
    int v8;  // ebx
    int v9;  // edi
    int v10;  // edi
    int j;  // ebp
    int v12;  // ebp
    unsigned short v13;  // ax
    unsigned short v14;  // ax
    unsigned short v15;  // ax
    unsigned short v16;  // ax
    int v0;  // [bp-0x1c]
    int v1;  // [bp-0x18]
    int v2;  // [bp-0x14]
    int v3;  // [bp-0x10]
    int v4;  // [bp-0xc]
    unsigned int v5;  // [bp-0x8]
    unsigned int v6;  // [bp-0x4]

    if (a0 == 1)
    {
        show_back(v0, v1, v2, v3);
        sub_40ec20(1);
        sub_405db0();
        g_434d4c = 0xff;
        g_434d4d = 0xff;
        iter = &g_434d32.field_0;
        do
        {
            iter->field_0 = 0xffff;
            iter = &iter->field_2;
            iter->field_1a = 0xffff;
        } while (iter < &g_434d3e.field_0);
        g_434d5a = 0;
        g_43be2c = 0xffffffff;
        g_43be28 = 0xffffffff;
    }
    sub_403c40(g_43487c);
    sub_40e770(&g_434890, 0xff, 0, 0);
    pal_restore();
    v8 = 100;
    v9 = 480;
    v6 = sub_41cdb0(g_43487c) + 1064;
    v4 = 64000;
    v5 = sub_403ff0();
    do
    {
        v10 = v9;
        j = (int)(v8 / 25) + 1;
        if (j > 0)
        {
            do
            {
                v12 = j;
                v13 = sub_403860(2);
                v14 = sub_403860(2);
                v15 = sub_41ca40((int)(v14 * 360 + ((int)(v14 * 360) >> 31 & 0xff)) >> 8);
                v16 = sub_403860(2);
                sub_408550((int)(v8 * ((short)((unsigned short)sub_41c9e0((int)(v16 * 360 + ((int)(v16 * 360) >> 31 & 0xff)) >> 8)) >> 8) / 100) + (int)(v4 / 100), (int)(v8 * ((short)(v15) >> 8) / 100) + v10, v6, (int)(v13 * 3 + ((int)(v13 * 3) >> 31 & 0xff)) >> 8);
                j = v12 - 1;
            } while (j);
        }
        v4 -= 0x1900;
        v8 -= 10;
        if (a0 == 1)
        {
            wait_since(v5, 1);
            blit_back_to_front(&g_43ca40.field_0);
            v5 = sub_403ff0();
        }
        v9 = v10 - 48;
    } while (v10 - 48 >= 0);
    sub_41cdd0(g_43487c);
    sub_403d00(g_43b630, g_43487c);
    if (a0 == 1)
    {
        g_43be74 = sub_41cbc0(0x4b000, "BACK GRP");
        sub_405e40(g_43be74, g_43b630);
        g_434d4a = 252;
        g_434d4b = 252;
        sub_4039e0(&g_43bea0, &g_434890);
        sub_403a20(&g_43b680, &g_434890, 0, 124);
        wait_ticks(30);
        pal_dim();
    }
    return;
}
