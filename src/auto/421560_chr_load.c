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

extern unsigned short g_chr_pos_x[];
extern unsigned int g_pal_cur;
extern char g_434a80;
extern ustruct_7 *g_chr_order;
extern unsigned short g_chr_id[];
extern char g_color_filter;
extern char g_434d61;
extern int g_back_buffer;
extern unsigned int g_chr_pal_locked;
extern unsigned int g_43b63c;
extern unsigned int g_pal_base;
extern unsigned int g_chr_pal_slot;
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
    if (g_chr_pal_slot != 0xffffffff && !(v9 = v8, g_chr_pal_slot != v9))
    {
        v10 = 0;
        v7 = 1;
        g_chr_pal_slot = v9;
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
        if (v12 == g_chr_pal_locked && g_chr_pal_slot == 0xffffffff)
        {
            v10 = 0;
            v7 = 1;
            g_chr_pal_slot = v12;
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
    if (g_chr_pal_locked == 0xffffffff && g_chr_pal_slot == 0xffffffff)
    {
        v10 = 0;
        v7 = 1;
        g_chr_pal_slot = v8;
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
    if (g_chr_pal_slot == 0xffffffff)
    {
        v10 = 0;
        v7 = 1;
        g_chr_pal_slot = v8;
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
    str_format(&v6, "C%04x.LF2");
    v1 = pak_load(&v6, &v2, 0);
    lf2_read_header(v1, &v3);
    v15 = g_chr_pos_x[(char)(a0 % 3)];
    if ((int)(g_chr_pos_x[(char)(a0 % 3)] + (v4 & 0xffff) + (v5 & 0xffff)) > 640)
        v15 = 640 - (unsigned short)v4 - (unsigned short)v5;
    v16 = v10 + 124;
    lf2_draw(g_back_buffer, v1, v15, 0, v16);
    handle_free(&v1);
    chr_palette(&(&g_434a80)[4 * v10], a1 >> 8);
    pal_copy_range(&g_pal_base, &g_pal_cur, v16, 48);
    if (g_color_filter)
        pal_apply_filter(g_color_filter, 0);
    index = a0;
    g_chr_id[index] = a1;
    idx = index * 2;
    *(unsigned short *)(idx + (char *)&g_chr_order) = 0xffff;
    chr_compact_order();
    *(unsigned short *)(idx + (char *)&g_chr_order) = 5;
    return;
}
