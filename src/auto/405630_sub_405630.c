/* sub_405630 @ 0x405630 */
typedef struct st_405630_0 {
    char padding_0[441];
    char field_1b9;
} st_405630_0;

typedef struct st_405630_1 {
    char padding_0[431];
    char field_1af;
    char padding_1b0[9];
    char field_1b9;
    char field_1ba;
} st_405630_1;

extern unsigned int g_428564;
extern unsigned int g_428568;
extern st_405630_1 *g_428570;
extern char g_436f86;

void sub_405630(void)
{
    char *v8;  // edi
    st_405630_0 *v9;  // ebx
    st_405630_0 *v10;  // esi
    unsigned int i;  // ecx
    int j;  // ecx
    int k;  // ecx
    char v14;  // al
    unsigned int l;  // ecx
    unsigned int v16;  // ecx
    int v0;  // [bp-0x1c]
    int v1;  // [bp-0x18]
    int v2;  // [bp-0x14]
    char v3;  // [bp-0xd]
    int v4;  // [bp-0xc]
    int v5;  // [bp-0x8]
    int v6;  // [bp-0x4]

    v3 = g_436f86;
    v4 = sub_41cbc0(9028, "save99 nowp", v0, v1, v2);
    v5 = sub_41cbc0(9028, "save99 prep");
    v6 = sub_41cbc0(9028, "save99 savp");
    v8 = sub_41cdb0(v4);
    v9 = sub_41cdb0(v5);
    v10 = sub_41cdb0(v6);
    i = 0;
    do
    {
        i += 1;
        *(&v8[i] - 1) = *(char *)(g_428564 + i - 1);
        *(&v9->padding_0[i] - 1) = *(char *)(g_428568 + i - 1);
        *(&v10->padding_0[i] - 1) = *(&g_428570->padding_0[i] - 1);
    } while (i < 9028);
    if (sub_405060(99) == 1)
    {
        j = 80;
        do
        {
            g_428570->padding_0[288 + j] = g_428570->padding_0[288 + j] | v10->padding_0[288 + j];
            j += 1;
        } while (j < 140);
        k = 0;
        do
        {
            g_428570[1].padding_0[67 + k] = g_428570[1].padding_0[67 + k] | v10[1].padding_0[0x44 + k];
            k += 1;
        } while (k < 0x200);
        g_428570->field_1af = 1;
        g_428570->field_1ba = 1;
        v14 = v8[441];
        if (v8[441] < v9->field_1b9)
            v14 = v9->field_1b9;
        if (v14 < v10->field_1b9)
            v14 = v10->field_1b9;
        if (v14 < g_428570->field_1b9)
            v14 = g_428570->field_1b9;
        v8[441] = v14;
        v9->field_1b9 = v14;
        v10->field_1b9 = v14;
        g_428570->field_1b9 = v14;
        sub_405220(99);
    }
    l = 0;
    do
    {
        v16 = l + 1;
        *(char *)(g_428564 + v16 - 1) = v8[l];
        *(char *)(g_428568 + v16 - 1) = *(&v9->padding_0[v16] - 1);
        *(&g_428570->padding_0[v16] - 1) = *(&v10->padding_0[v16] - 1);
        l = v16;
    } while (l < 9028);
    g_436f86 = v3;
    sub_403500(&v4);
    sub_403500(&v5);
    sub_403500(&v6);
    return;
}
