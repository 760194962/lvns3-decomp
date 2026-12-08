/* sys_save_merge @ 0x405630 -- merge current cleared vars, 512-byte flags, max 0x1B9 into LVNS3_99.SAV */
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

extern unsigned int g_gs_now;
extern unsigned int g_gs_prev;
extern st_405630_1 *g_gs_save;
extern char g_have_prev;

void sys_save_merge(void)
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

    v3 = g_have_prev;
    v4 = mem_alloc(9028, "save99 nowp", v0, v1, v2);
    v5 = mem_alloc(9028, "save99 prep");
    v6 = mem_alloc(9028, "save99 savp");
    v8 = mem_lock(v4);
    v9 = mem_lock(v5);
    v10 = mem_lock(v6);
    i = 0;
    do
    {
        i += 1;
        *(&v8[i] - 1) = *(char *)(g_gs_now + i - 1);
        *(&v9->padding_0[i] - 1) = *(char *)(g_gs_prev + i - 1);
        *(&v10->padding_0[i] - 1) = *(&g_gs_save->padding_0[i] - 1);
    } while (i < 9028);
    if (save_read_slot(99) == 1)
    {
        j = 80;
        do
        {
            g_gs_save->padding_0[288 + j] = g_gs_save->padding_0[288 + j] | v10->padding_0[288 + j];
            j += 1;
        } while (j < 140);
        k = 0;
        do
        {
            g_gs_save[1].padding_0[67 + k] = g_gs_save[1].padding_0[67 + k] | v10[1].padding_0[0x44 + k];
            k += 1;
        } while (k < 0x200);
        g_gs_save->field_1af = 1;
        g_gs_save->field_1ba = 1;
        v14 = v8[441];
        if (v8[441] < v9->field_1b9)
            v14 = v9->field_1b9;
        if (v14 < v10->field_1b9)
            v14 = v10->field_1b9;
        if (v14 < g_gs_save->field_1b9)
            v14 = g_gs_save->field_1b9;
        v8[441] = v14;
        v9->field_1b9 = v14;
        v10->field_1b9 = v14;
        g_gs_save->field_1b9 = v14;
        save_write_slot(99);
    }
    l = 0;
    do
    {
        v16 = l + 1;
        *(char *)(g_gs_now + v16 - 1) = v8[l];
        *(char *)(g_gs_prev + v16 - 1) = *(&v9->padding_0[v16] - 1);
        *(&g_gs_save->padding_0[v16] - 1) = *(&v10->padding_0[v16] - 1);
        l = v16;
    } while (l < 9028);
    g_have_prev = v3;
    handle_free(&v4);
    handle_free(&v5);
    handle_free(&v6);
    return;
}
