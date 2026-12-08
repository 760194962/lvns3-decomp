/* sub_415110 @ 0x415110 */
typedef struct ustruct_3 {
    int field_0;
    unsigned int field_4;
    int field_8;
    unsigned int field_c;
} ustruct_3;

typedef struct ustruct_7 {
    unsigned short field_0;
    char field_2;
    char padding_3[3];
    char field_6;
    char padding_7[15];
    unsigned short field_16;
    char padding_18[2];
    unsigned short field_1a;
    unsigned short field_1c;
} ustruct_7;

extern unsigned short g_427a68;
extern int g_427a70;
extern char g_427a78;
extern int g_429218;
extern int g_429240;
extern int g_429250;
extern int g_429260;
extern int g_429280;
extern char g_429298;
extern int g_4292b0;
extern char g_4292d0;
extern char g_4292f0;
extern char g_429350;
extern char g_429640;
extern char g_429650;
extern char g_429bb2;
extern char g_429bb3;
extern char g_429bb4;
extern char g_429bb5;
extern char g_429bd8;
extern char *g_429d80[];
extern char g_432368;
extern char g_434d30;
extern ustruct_7 *g_434d3e;
extern unsigned short g_434d40;
extern char g_434e0b;
extern char g_434e0d;
extern unsigned short g_434e34;
extern unsigned short g_434e36;
extern unsigned short g_43503e;
extern char g_436f86;
extern char g_43714a;
extern char g_43948f;
extern unsigned short g_43b668;
extern char g_43b670;
extern unsigned short g_43bdfc;
extern int g_43be30;
extern unsigned short g_43be70;
extern unsigned short g_43c64a;
extern struct_g_43ca40 g_43ca40;
extern int g_43dd94;

void sub_415110(void)
{
    int v11;  // 4158
    unsigned short v12;  // ax
    unsigned short v21;  // ax
    char v13;  // ebp
    char v14;  // esi
    unsigned int iter;  // eax
    unsigned short v16;  // di
    unsigned int v17;  // eax
    unsigned int v18;  // 4139
    int v19;  // eax
    unsigned short v20;  // ax
    int v0;  // [bp-0xbc], Other Possible Types: unsigned int
    int v1;  // [bp-0xb8]
    int v2;  // [bp-0xb4]
    int v3;  // [bp-0xb0]
    int v4;  // [bp-0xac], Other Possible Types: unsigned int
    unsigned int v5;  // [bp-0xa8]
    unsigned short v6;  // [bp-0xa6]
    unsigned int v7;  // [bp-0xa4]
    char v8;  // [bp-0xa0]
    char v9[80];  // [bp-0x50]

    v11 = (int)(g_436f86 < 1);
    g_43be70 = 0;
    g_427a78 = -(char)v11 + 1;
    sub_416690(v0, v1, v2, v3);
    v12 = (g_432368 < 1 ? 8 : 10);
    *(unsigned short *)&v4 = v12;
    if (g_427a68 >= v12)
        g_427a68 = 0;
    v13 = v8;
    v14 = v8;
    *(unsigned short *)((char *)&v4 + 2) = 1;
    while (1)
    {
        v7 = 0;
        iter = g_434e0b - 1;
        if ((int)iter < 31)
        {
            v13 = 3;
            v14 = iter + 1;
        }
        else
        {
            iter -= 31;
            if ((int)iter < 30)
            {
                v13 = 4;
                v14 = iter + 1;
            }
            else
            {
                iter -= 30;
                if ((int)iter <= 30)
                {
                    v13 = 5;
                    v14 = iter + 1;
                }
                else
                {
                    iter = 0xff;
                }
            }
        }
        if (iter != 0xff)
        {
            v7 = 1;
            v5 = 0;
            *(char *)&v5 = g_434e0d;
            sub_41dd20(&v8, "%c%c%!1d%c%c%!2d%c%c%c", 182, 0, v13, g_429bb2, g_429bb3, v14, g_429bb4, g_429bb5, g_429bd8);
            v16 = (g_432368 < 1 ? 80 : 48);
            sub_4121a0(208, v16, &v8, 229, 228, 0, 0);
            sub_4121a0(336, v16, g_429d80[v5], 229, 228, 0, 0);
            blit_back_to_front(&g_43ca40.field_0);
        }
        g_434e34 = 240;
        v17 = (v7 < 1 ? 100 : 140);
        v18 = g_432368;
        g_434e36 = v17;
        if ((char)v18)
            g_434e36 = g_434e36 - 32;
        v19 = _INSERT(v17, 0, g_427a68);
        v20 = sub_4157d0(&g_429218, v4, &g_427a70, v19, 1, 0, 1);
        if (v20 != 0xffff)
        {
            g_427a68 = v20;
            switch (v20)
            {
            case 0:
                sub_416690();
                pal_undim();
                sub_404040();
                pal_dim();
                *(unsigned short *)((char *)&v4 + 2) = 0;
                continue;
            case 1:
                show_back();
                if (sub_414c30(0) == 0xffff || !(show_back(), script_test_flag(&g_429240)))
                    goto LABEL_415773;
                trans_out(6);
                sub_416570();
                v21 = sub_405060(g_43b670);
                sub_405430();
                if (v21 != 1)
                {
                    cd_stop();
                    sub_401930();
                    sub_401a90();
                    g_43503e = 0;
                }
                else if (!g_43948f)
                {
                    sub_40fd10(0);
                    goto LABEL_4153e5;
                }
                else
                {
                    cd_stop();
                    sub_401930();
                    sub_401a90();
                    sub_4053f0();
                    g_43503e = 0xff;
                }
                g_434d40 = 0xff;
                v0 = 1;
                sub_402c70(0);
                *(short *)&g_434d3e = *(short *)(sub_41cdb0(g_43be30) + 4);
                sub_41cdd0(g_43be30);
LABEL_4153e5:
                v6 = 0;
                g_43c64a = 2;
                goto LABEL_415773;
            case 2:
                show_back();
                if (sub_414c30(1) != 0xffff)
                {
                    show_back();
                    if (script_test_flag(&g_429250))
                    {
                        g_43714a = 0;
                        sub_405220(g_43b670);
                        sub_405630();
                        sub_416690();
                        g_434e34 = 216;
                        g_434e36 = 160;
                        sub_4121a0(216, 160, &g_429298, 229, 228, 0, 0);
                        if (!g_434d30 || !g_43b668)
                            blit_back_to_front(&g_43ca40.field_0);
                        sub_404040();
                        sub_416690();
                        goto LABEL_415773;
                    }
                }
                break;
            case 3:
                sub_40e170();
                continue;
            case 4:
                sub_41f840();
                continue;
            case 5:
                sub_4148f0();
                sub_416690();
                continue;
            case 6:
                if (g_43dd94 == 0x100)
                {
                    sub_4121a0(192, 160, &g_4292f0, 229, 228, 0, 0);
                    if (!g_434d30 || !g_43b668)
                        blit_back_to_front(&g_43ca40.field_0);
                    sub_404040();
                    sub_416690();
                    goto LABEL_415778;
                }
                else if (script_test_flag(&g_4292b0))
                {
                    if (sub_410930(1))
                    {
                        sub_4108f0();
                        sub_416690();
                        sub_4121a0(192, 160, &g_4292d0, 229, 228, 0, 0);
                        sub_41dd20(v9, "%c%c%!3d%c", 182, 0, g_43dd94, 175);
                        sub_4121a0(192, 200, v9, 229, 228, 0, 0);
                        sub_4121a0(g_434e34, g_434e36, &g_429640, 229, 228, 0, 0);
                        sub_41dd20(v9, "%c%c%!d%c", 182, 0, g_43dd94, 175);
                        sub_4121a0(g_434e34, g_434e36, v9, 229, 228, 0, 0);
                        sub_4121a0(g_434e34, g_434e36, &g_429650, 229, 228, 0, 0);
                        if (!g_434d30 || !g_43b668)
                            blit_back_to_front(&g_43ca40.field_0);
                        sub_404040();
                        sub_416690();
                        goto LABEL_415778;
                    }
                    else
                    {
                        sub_4121a0(192, 160, &g_429350, 229, 228, 0, 0);
                        if (!g_434d30 || !g_43b668)
                            blit_back_to_front(&g_43ca40.field_0);
                        sub_404040();
                        sub_416690();
                        goto LABEL_415778;
                    }
                }
            case 7:
                if (script_test_flag(&g_429280))
                {
                    g_43be70 = 0;
                    g_43bdfc = 0;
                    trans_out(6);
                    *(unsigned short *)((char *)&v4 + 2) = 0;
                    g_43c64a = 1;
                    goto LABEL_415778;
                }
                break;
            case 8:
                if (script_test_flag(&g_429260))
                {
                    cd_stop();
                    sub_401930();
                    sub_401a90();
                    sub_405430();
                    sub_40fd10(1);
                    *(unsigned short *)((char *)&v4 + 2) = 0;
                    g_43c64a = 2;
                    goto LABEL_415778;
                }
                break;
            case 9:
                show_back();
                sub_406ed0();
LABEL_415773:
                show_back();
            default:
LABEL_415778:
                if (!*(unsigned short *)((void*)&v4 + 2))
                    goto LABEL_41578a;
                else
                    break;
            }
        }
        else
        {
            sub_416690();
            break;
        }
    }
LABEL_41578a:
    g_434e34 = 16;
    g_434e36 = 10;
    return;
}
