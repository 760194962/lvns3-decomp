/* sub_405430 @ 0x405430 */
typedef struct st_405430_0 {
    char padding_0[441];
    char field_1b9;
} st_405430_0;

extern unsigned int g_428564;
extern unsigned int g_428568;
extern st_405430_0 *g_428570;

void sub_405430(void)
{
    char *v7;  // esi
    st_405430_0 *v8;  // edi
    st_405430_0 *v9;  // ebx
    unsigned int i;  // ecx
    int j;  // ecx
    int k;  // ecx
    char v13;  // al
    unsigned int l;  // ecx
    unsigned int v15;  // ecx
    int v0;  // [bp-0x18]
    int v1;  // [bp-0x14]
    int v2;  // [bp-0x10]
    int v3;  // [bp-0xc]
    int v4;  // [bp-0x8]
    int v5;  // [bp-0x4]

    v3 = sub_41cbc0(9028, "load99 nowp", v0, v1, v2);
    v4 = sub_41cbc0(9028, "load99 prep");
    v5 = sub_41cbc0(9028, "load99 savp");
    v7 = sub_41cdb0(v3);
    v8 = sub_41cdb0(v4);
    v9 = sub_41cdb0(v5);
    i = 0;
    do
    {
        i += 1;
        *(&v7[i] - 1) = *(char *)(g_428564 + i - 1);
        *(&v8->padding_0[i] - 1) = *(char *)(g_428568 + i - 1);
        *(&v9->padding_0[i] - 1) = *(&g_428570->padding_0[i] - 1);
    } while (i < 9028);
    if (sub_405060(99) == 1)
    {
        j = 80;
        do
        {
            j += 1;
            v7[287 + j] = v7[287 + j] | g_428570->padding_0[287 + j];
            v8->padding_0[287 + j] = v8->padding_0[287 + j] | g_428570->padding_0[287 + j];
            v9->padding_0[287 + j] = v9->padding_0[287 + j] | g_428570->padding_0[287 + j];
        } while (j < 140);
        k = 0;
        do
        {
            k += 1;
            v7[509 + k] = v7[509 + k] | g_428570[1].padding_0[67 + k];
            v8[1].padding_0[67 + k] = v8[1].padding_0[67 + k] | g_428570[1].padding_0[67 + k];
            v9[1].padding_0[67 + k] = v9[1].padding_0[67 + k] | g_428570[1].padding_0[67 + k];
        } while (k < 0x200);
        v13 = v7[441];
        if (v7[441] < v8->field_1b9)
            v13 = v8->field_1b9;
        if (v13 < v9->field_1b9)
            v13 = v9->field_1b9;
        if (v13 < g_428570->field_1b9)
            v13 = g_428570->field_1b9;
        v7[441] = v13;
        v8->field_1b9 = v13;
        v9->field_1b9 = v13;
        g_428570->field_1b9 = v13;
    }
    l = 0;
    do
    {
        v15 = l + 1;
        *(char *)(g_428564 + v15 - 1) = v7[l];
        *(char *)(g_428568 + v15 - 1) = *(&v8->padding_0[v15] - 1);
        *(&g_428570->padding_0[v15] - 1) = *(&v9->padding_0[v15] - 1);
        l = v15;
    } while (l < 9028);
    sub_403500(&v3);
    sub_403500(&v4);
    sub_403500(&v5);
    return;
}
