/* sys_load_merge @ 0x405430 -- merge LVNS3_99.SAV cleared vars (0x50..0x8B), 512-byte flags, max 0x1B9 */
typedef struct st_405430_0 {
    char padding_0[441];
    char field_1b9;
} st_405430_0;

extern unsigned int g_gs_now;
extern unsigned int g_gs_prev;
extern st_405430_0 *g_gs_save;

void sys_load_merge(void)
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

    v3 = mem_alloc(9028, "load99 nowp", v0, v1, v2);
    v4 = mem_alloc(9028, "load99 prep");
    v5 = mem_alloc(9028, "load99 savp");
    v7 = mem_lock(v3);
    v8 = mem_lock(v4);
    v9 = mem_lock(v5);
    i = 0;
    do
    {
        i += 1;
        *(&v7[i] - 1) = *(char *)(g_gs_now + i - 1);
        *(&v8->padding_0[i] - 1) = *(char *)(g_gs_prev + i - 1);
        *(&v9->padding_0[i] - 1) = *(&g_gs_save->padding_0[i] - 1);
    } while (i < 9028);
    if (save_read_slot(99) == 1)
    {
        j = 80;
        do
        {
            j += 1;
            v7[287 + j] = v7[287 + j] | g_gs_save->padding_0[287 + j];
            v8->padding_0[287 + j] = v8->padding_0[287 + j] | g_gs_save->padding_0[287 + j];
            v9->padding_0[287 + j] = v9->padding_0[287 + j] | g_gs_save->padding_0[287 + j];
        } while (j < 140);
        k = 0;
        do
        {
            k += 1;
            v7[509 + k] = v7[509 + k] | g_gs_save[1].padding_0[67 + k];
            v8[1].padding_0[67 + k] = v8[1].padding_0[67 + k] | g_gs_save[1].padding_0[67 + k];
            v9[1].padding_0[67 + k] = v9[1].padding_0[67 + k] | g_gs_save[1].padding_0[67 + k];
        } while (k < 0x200);
        v13 = v7[441];
        if (v7[441] < v8->field_1b9)
            v13 = v8->field_1b9;
        if (v13 < v9->field_1b9)
            v13 = v9->field_1b9;
        if (v13 < g_gs_save->field_1b9)
            v13 = g_gs_save->field_1b9;
        v7[441] = v13;
        v8->field_1b9 = v13;
        v9->field_1b9 = v13;
        g_gs_save->field_1b9 = v13;
    }
    l = 0;
    do
    {
        v15 = l + 1;
        *(char *)(g_gs_now + v15 - 1) = v7[l];
        *(char *)(g_gs_prev + v15 - 1) = *(&v8->padding_0[v15] - 1);
        *(&g_gs_save->padding_0[v15] - 1) = *(&v9->padding_0[v15] - 1);
        l = v15;
    } while (l < 9028);
    handle_free(&v3);
    handle_free(&v4);
    handle_free(&v5);
    return;
}
