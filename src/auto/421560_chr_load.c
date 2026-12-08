/* chr_load @ 0x421560 -- character sprite C%04X.LF2 */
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

extern unsigned short g_42e554[];
extern unsigned int g_434890;
extern char g_434a80;
extern ustruct_7 *g_434d32;
extern unsigned short g_434d4e[];
extern char g_434d5a;
extern char g_434d61;
extern int g_43b630;
extern unsigned int g_43b638;
extern unsigned int g_43b63c;
extern unsigned int g_43b680;
extern unsigned int g_43be28;
extern unsigned int g_43be2c;

void chr_load(char a0, unsigned short a1)
{
    unsigned int v7;  // edx
    unsigned short v8;  // cx
    unsigned int index;  // eax
    unsigned int idx;  // esi
    unsigned int v9;  // eax
    unsigned int v10;  // esi
    unsigned int v11;  // eax
    unsigned int v12;  // eax
    unsigned int v13;  // eax
    unsigned short v15;  // dx
    unsigned int v16;  // edi
    unsigned int v0;  // [bp-0x130]
    int v1;  // [bp-0x120]
    unsigned int v2;  // [bp-0x11c]
    char v3;  // [bp-0x118]
    unsigned int v4;  // [bp-0x110]
    unsigned int v5;  // [bp-0x10c]
    unsigned int v6;  // [bp-0x100]

    if ((char)a1 == 0xff)
        return;
    v7 = 0;
    v8 = a1 & 0xff00;
    if (g_43be28 != 0xffffffff && !(v9 = v8, g_43be28 != v9))
    {
        v10 = 0;
        v7 = 1;
        g_43be28 = v9;
    }
    else
    {
        v10 = v6;
    }
    if (!v7)
    {
        if (g_43be2c != 0xffffffff)
        {
            v11 = v8;
            if (g_43be2c == v11)
            {
                v10 = 48;
                v7 = 1;
                g_43be2c = v11;
            }
        }
        if (v7)
            goto LABEL_42161c;
        v12 = v8;
        if (v12 == g_43b638 && g_43be28 == 0xffffffff)
        {
            v10 = 0;
            v7 = 1;
            g_43be28 = v12;
        }
    }
    if (v7)
        goto LABEL_421641;
    v13 = v8;
    if (v13 == g_43b63c && g_43be2c == 0xffffffff)
    {
        v10 = 48;
        v7 = 1;
        g_43be2c = v13;
    }
LABEL_42161c:
    if (v7)
        goto LABEL_421669;
    if (g_43b638 == 0xffffffff && g_43be28 == 0xffffffff)
    {
        v10 = 0;
        v7 = 1;
        g_43be28 = v8;
    }
LABEL_421641:
    if (v7)
        goto LABEL_421685;
    if (g_43b63c == 0xffffffff && g_43be2c == 0xffffffff)
    {
        v10 = 48;
        v7 = 1;
        g_43be2c = v8;
    }
LABEL_421669:
    if (v7)
        goto LABEL_4216a4;
    if (g_43be28 == 0xffffffff)
    {
        v10 = 0;
        v7 = 1;
        g_43be28 = v8;
    }
LABEL_421685:
    if (v7)
        goto LABEL_4216ac;
    if (g_43be2c == 0xffffffff)
    {
        v10 = 48;
        v7 = 1;
        g_43be2c = v8;
    }
LABEL_4216a4:
    if (!v7)
        return;
LABEL_4216ac:
    v0 = (!(g_434d61 & 1) ? a1 & 0xff7f : a1 | 128);
    sub_41dd20(&v6, "C%04x.LF2");
    v1 = sub_40c6b0(&v6, &v2, 0);
    sub_40bc90(v1, &v3);
    v15 = g_42e554[(char)(a0 % 3)];
    if ((int)(g_42e554[(char)(a0 % 3)] + (v4 & 0xffff) + (v5 & 0xffff)) > 640)
        v15 = 640 - (unsigned short)v4 - (unsigned short)v5;
    v16 = v10 + 124;
    sub_40bcc0(g_43b630, v1, v15, 0, v16);
    sub_403500(&v1);
    chr_palette(&(&g_434a80)[4 * v10], a1 >> 8);
    sub_403a20(&g_43b680, &g_434890, v16, 48);
    if (g_434d5a)
        sub_406160(g_434d5a, 0);
    index = a0;
    g_434d4e[index] = a1;
    idx = index * 2;
    *(unsigned short *)(idx + (char *)&g_434d32) = 0xffff;
    sub_421800();
    *(unsigned short *)(idx + (char *)&g_434d32) = 5;
    return;
}
