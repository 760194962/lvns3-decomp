/* sub_406490 @ 0x406490 */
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

extern int g_425b78;
extern int g_429150;
extern HWND g_432384;
extern unsigned int g_43487c;
extern ustruct_5 *g_434d3e;
extern unsigned short g_434d40;
extern char g_434db0;
extern char g_434db1;
extern char g_434def;
extern unsigned short g_434e34;
extern unsigned short g_434e36;
extern unsigned short g_43503e;
extern char g_436f87;
extern char g_43948f;
extern unsigned int g_43b630;
extern char g_43b670;
extern unsigned short g_43bdfc;
extern int g_43be30;
extern unsigned short g_43be70;
extern unsigned short g_43be84;
extern unsigned short g_43c64a;

unsigned short sub_406490(void)
{
    unsigned short i;  // di
    unsigned short v3;  // si
    unsigned short v4;  // bx
    unsigned short v5;  // ax
    unsigned int v6;  // eax
    unsigned int v7;  // 4110
    unsigned short v8;  // ebp
    unsigned short v9;  // si
    unsigned int v11;  // 4119
    int v0;  // [bp-0x14], Other Possible Types: unsigned int

    if (g_43be84 == 1)
    {
        i = 1;
        v3 = 0;
        v4 = 0;
        do
        {
            show_back();
            g_434e34 = 260;
            g_434e36 = 120;
            if ((unsigned short)sub_414c30(0) == 0xffff)
                return 1;
            show_back();
            v5 = sub_405060(g_43b670);
            v6 = (unsigned int)sub_405430();
            if (v5 == 1)
            {
                if (g_43948f == 1)
                {
                    sub_4053f0();
                }
                else
                {
                    g_434e34 = 236;
                    v7 = g_434db0;
                    g_434e36 = 280;
                    if ((char)v7 != 0xff || (v6 = _INSERT(CONCAT(g_434db1 & 3, 0), 0, 3), (g_434db1 & 3) != 3))
                        *(unsigned short *)&v6 = 2;
                    v8 = sub_4157d0(&g_429150, v6, &g_425b78, 0, 1, 0, 1);
                    if (v8 != 0xffff)
                    {
                        if (!v8 && !g_43948f)
                        {
                            v4 = 1;
                            i = 0;
                            goto LABEL_406592;
                        }
                        else
                        {
                            i = 0;
                            sub_4053f0();
                            if (v8 == 2)
                            {
                                v4 = 2;
                                goto LABEL_406592;
                            }
                        }
                    }
                }
            }
            i = 0;
            v3 = 1;
LABEL_406592:
        } while (i);
        trans_out(0);
        sub_416570();
        pal_restore();
        if (!v4)
        {
            g_434def = 0;
            g_43503e = 0;
            g_434d40 = 0xffff;
            v0 = 1;
            sub_402c70(0);
            *(short *)&g_434d3e = *(short *)(sub_41cdb0(g_43be30) + 4);
            sub_41cdd0(g_43be30);
            pal_fade_from_black(1);
            if (v3)
            {
                v0 = 1;
                cd_play(2);
                v9 = g_43bdfc;
                g_43bdfc = 0;
                bg_load(11);
                sub_415f70(4);
                trans_in(0);
                wait_ticks(30);
                pal_dim();
                sub_41f840();
                trans_out(0);
                sub_416570();
                sub_403cb0(g_43b630);
                sub_403c40(g_43487c);
                pal_restore();
                g_43bdfc = v9;
                cd_fade_out();
            }
        }
        else if (v4 == 1)
        {
            sub_40fd10(0);
        }
        else
        {
            v0 = 1;
            g_43503e = 0;
            g_434d40 = 0xffff;
            g_434def = 0;
            sub_402c70(114);
            *(short *)&g_434d3e = *(short *)(sub_41cdb0(g_43be30) + 4);
            sub_41cdd0(g_43be30);
            pal_fade_from_black(1);
        }
    }
    if (g_43c64a != 1)
    {
        do
        {
            g_43be84 = 4;
            g_43c64a = 0;
            script_run();
        } while (g_43c64a != 1);
    }
    sub_416570();
    EnableMenuItem(GetMenu(g_432384), 40030, 3);
    DrawMenuBar(g_432384);
    v0 = 1;
    g_43be70 = 0;
    v11 = g_436f87;
    g_43bdfc = 0;
    if ((char)v11 == 1)
        pal_fade_to_black(v0);
    else
        sub_40ec20(v0);
    return 0;
}
