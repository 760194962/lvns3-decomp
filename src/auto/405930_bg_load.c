/* bg_load @ 0x405930 -- background S%02d%c.LF2 */
typedef struct st_405930_0 {
    unsigned short field_0;
    char field_2;
    char padding_3[23];
    unsigned short field_1a;
} st_405930_0;

extern char g_425b60;
extern char g_434890;
extern char g_434891;
extern char g_434892;
extern struct_g_434d32 g_434d32;
extern struct_g_434d3e g_434d3e;
extern char g_434d4a;
extern char g_434d4b;
extern char g_434d4c;
extern char g_434d4d;
extern char g_434d5a;
extern char g_434dee;
extern char g_434e0b;
extern char g_434e29;
extern unsigned int g_43b630;
extern unsigned int g_43b680;
extern unsigned int g_43be28;
extern unsigned int g_43be2c;
extern int g_43be74;
extern unsigned short g_43be84;
extern char g_43bea0;
extern char g_43c270;

void bg_load(char a0)
{
    st_405930_0 *iter;  // eax
    unsigned int v4;  // ebx
    int v5;  // ebx
    int v6;  // 4102
    short v8;  // dx
    unsigned int v9;  // eax
    int v10;  // eax
    int v0;  // [bp-0x28]
    char v1;  // [bp-0x24]
    char v2;  // [bp-0x20]

    sub_4039e0(&g_43c270, &g_434890);
    g_434d4c = 0xff;
    g_434d4d = 0xff;
    iter = &g_434d32.field_0;
    do
    {
        iter->field_0 = 0xffff;
        iter = &iter->field_2;
        iter->field_1a = 0xffff;
    } while (iter < &g_434d3e.field_0);
    v5 = _INSERT(v4, 0, a0);
    g_43be2c = 0xffffffff;
    g_43be28 = 0xffffffff;
    g_434d5a = 0;
    v6 = g_43be74;
    g_434d4b = a0;
    if (v6)
        sub_403500(&g_43be74);
    if (!(char)v5)
    {
        g_434892 = 0;
        g_434891 = 0;
        g_434890 = 0;
        screen_fill(0);
    }
    else if ((char)v5 == 254)
    {
        g_434892 = 0xff;
        g_434891 = 0xff;
        g_434890 = 0xff;
        screen_fill(0);
    }
    else if ((char)v5 == 253)
    {
        g_434890 = 0xff;
        g_434892 = 0;
        g_434891 = 0;
        screen_fill(0);
    }
    else if ((char)v5 == 252)
    {
        sub_4086a0(0);
    }
    else if ((char)v5 == 251)
    {
        g_434890 = 0xff;
        g_434891 = 120;
        g_434892 = 0;
        screen_fill(0);
    }
    else
    {
        v8 = (char)(_INSERT((char)v5, 1, 0) % 50);
        if (g_43be84 == 4)
        {
            if (v8 == 0x11 || v8 == 18 || v8 == 33 || v8 == 0x22)
            {
                if (g_434e0b <= 31)
                {
                    v8 = 0x22;
                    goto LABEL_405b2c;
                }
                if (g_434e0b <= 46)
                {
                    g_434e29 = 4;
                    v8 = 0x11;
                }
                else
                {
                    if (g_434e0b <= 58)
                    {
                        g_434e29 = 7;
                        v8 = 33;
                    }
                    else
                    {
                        v8 = 18;
                        goto LABEL_405b2c;
                    }
                }
            }
            else if (v8 == 20 || v8 == 32 || v8 == 35 || v8 == 36)
            {
                if (g_434e0b <= 31)
                {
                    v8 = 36;
                    goto LABEL_405b2c;
                }
                if (g_434e0b <= 46)
                {
                    g_434e29 = 4;
                    v8 = 32;
                }
                else if (g_434e0b <= 58)
                {
                    g_434e29 = 7;
                    v8 = 20;
                }
                else
                {
                    v8 = 35;
LABEL_405b2c:
                    g_434e29 = 0;
                }
            }
        }
        sub_41dd20(&v2, "S%02d%c.LF2", v8, *(char *)(unsigned short)&(&g_425b60)[(char)v5 / 50]);
        v0 = sub_40c6b0(&v2, &v1, 0);
        sub_403cb0(g_43b630);
        sub_40bcc0(g_43b630, v0, 0, 0, 0);
        sub_403500(&v0);
        sub_405f80(v5, &g_434890);
    }
    g_43be74 = sub_41cbc0(0x4b000, "BACK GRP");
    sub_405e40(g_43be74, g_43b630);
    g_434d4a = v5;
    g_434d4b = v5;
    sub_4039e0(&g_43bea0, &g_434890);
    v9 = sub_403a20(&g_43b680, &g_434890, 0, 124);
    if (g_434dee)
    {
        v10 = _INSERT(v9, 0, g_434dee);
        sub_406160(v10, 0);
        g_434dee = 0;
    }
    return;
}
