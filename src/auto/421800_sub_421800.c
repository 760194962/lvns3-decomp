/* sub_421800 @ 0x421800 */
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

extern ustruct_7 *g_434d32;
extern ustruct_7 *g_434d3e;

void sub_421800(void)
{
    unsigned short *v1;  // eax
    unsigned int v2;  // esi
    unsigned int v3;  // edx
    unsigned int v4;  // ecx
    unsigned short *v5;  // eax
    unsigned short *iter;  // eax
    unsigned short v7;  // cx

    v1 = &g_434d32;
    v2 = 0;
    do
    {
        if (*v1 != 0xffff)
            v2 += 1;
        v1 += 1;
    } while (v1 < &g_434d3e);
    if (!v2)
        return;
    v3 = 0;
    if (v2 <= 0)
        return;
    while (1)
    {
        v4 = 0;
        v5 = &g_434d32;
        do
        {
            if (*v5 == (unsigned short)v3)
                v4 += 1;
            v5 += 1;
        } while (v5 < &g_434d3e);
        if (!v4)
        {
            iter = &g_434d32;
            do
            {
                v7 = *iter;
                if (v7 > (unsigned short)v3 && v7 != 0xffff)
                    *iter = v7 - 1;
                iter += 1;
            } while (iter < &g_434d3e);
        }
        else
        {
            v3 += 1;
            if (v2 <= v3)
                break;
        }
    }
    return;
}
