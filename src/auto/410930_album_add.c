/* album_add @ 0x410930 -- add current scene/CG to album (arg 1: also check date for dedup) */
typedef struct st_410930_1 {
    char field_0;
    char field_1;
    char field_2;
    char padding_3[2];
    char field_5;
    char field_6;
    char padding_7[1];
    unsigned short field_8;
    char padding_a[10];
    unsigned short field_14;
} st_410930_1;

typedef struct st_410930_0 {
    unsigned short field_0;
    char field_2;
    char padding_3[25];
    unsigned short field_1c;
} st_410930_0;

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

extern char g_weather;
extern ustruct_7 g_chr_order;
extern ustruct_7 g_script_pos;
extern char g_bg_shown;
extern char g_434d4c;
extern char g_434d4d;
extern char g_color_filter;
extern char g_434e0b;
extern char g_434e0d;
extern int g_43dd94;
extern char g_43dd9c[];

unsigned int album_add(unsigned int a0)
{
    int v1;  // esi
    st_410930_1 *v2;  // edx
    unsigned int v3;  // ecx
    st_410930_0 *v4;  // edi
    unsigned short *v5;  // ebx
    unsigned short *v6;  // edx
    unsigned short *iter;  // edx
    st_410930_0 *i;  // ecx
    st_410930_0 *v9;  // ecx
    unsigned int v0;  // [bp-0x4]

    v0 = 0;
    v1 = 0;
    if (g_43dd94 > 0)
    {
        v2 = &g_43dd9c[0];
        do
        {
            v3 = 1;
            if (v2->field_0 != g_bg_shown || v2->field_1 != g_434d4c || v2->field_2 != g_434d4d)
                v3 = 0;
            if (v3)
            {
                v4 = &g_chr_order.field_0;
                v5 = &v2->field_14;
                do
                {
                    if (*v5 != v4->field_0 || v4->field_1c != *(short *)((char *)v5 - 12))
                    {
                        v3 = 0;
                        break;
                    }
                    v4 = &v4->field_2;
                    v5 += 1;
                } while (v4 < &g_script_pos.field_0);
            }
            if (a0)
            {
                if (!v3)
                    continue;
                if (v2->field_5 != g_434e0b || v2->field_6 != g_434e0d)
                    v3 = 0;
            }
            if (v3)
            {
                v0 = 1;
                break;
            }
        } while ((v2 = v2[1].padding_a, v1 += 1, v1 < g_43dd94));
    }
    if (v0)
    {
        return 0;
    }
    else if (g_43dd94 < 0x100)
    {
        v6 = &g_43dd9c[32 * g_43dd94];
        *(char *)v6 = g_bg_shown;
        *((char *)v6 + 1) = g_434d4c;
        *(char *)&v6[1] = g_434d4d;
        *((char *)&v6[1] + 1) = g_weather;
        *(char *)&v6[2] = g_color_filter;
        iter = v6 + 10;
        *((char *)iter - 15) = g_434e0b;
        *((char *)iter - 14) = g_434e0d;
        i = &g_chr_order.field_0;
        *((char *)iter - 13) = 0;
        do
        {
            v9 = &i->field_2;
            *iter = i->field_0;
            iter += 1;
            *(short *)((char *)iter - 14) = *(short *)&v9->padding_3[23];
            i = v9;
        } while (i < &g_script_pos.field_0);
        g_43dd94 = g_43dd94 + 1;
        return 1;
    }
    else
    {
        return 0;
    }
}
