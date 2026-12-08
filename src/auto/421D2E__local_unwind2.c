/* _local_unwind2 @ 0x421D2E -- MSVC 4.2 CRT SEH (exsup.asm): runs __finally termination handlers in scope table down to target trylevel */
typedef struct st_421d2e_0 {
    char padding_0[8];
    struct st_421d2e_1 *field_8;
    unsigned int field_c;
} st_421d2e_0;

typedef struct st_421d2e_1 {
    unsigned int field_0;
} st_421d2e_1;

void _local_unwind2(unsigned int a0, unsigned int a1)
{
    unsigned int v10;  // ebx
    unsigned int v11;  // esi
    unsigned int v12;  // edi
    st_421d2e_0 *v13;  // eax
    unsigned int *v14;  // ebx
    unsigned int v15;  // esi
    unsigned int idx;  // esi
    int v0;  // [bp-0x24]
    unsigned int v1;  // [bp-0x20]
    unsigned int v2;  // [bp-0x1c]
    unsigned int v3;  // [bp-0x18]
    unsigned int v4;  // [bp-0x14]
    unsigned int v5;  // [bp-0x10]
    unsigned int v6;  // [bp-0xc]
    unsigned int v7;  // [bp-0x8]
    unsigned int v8;  // [bp-0x4]
    st_421d2e_0 *v9;  // [bp+0x0]

    v8 = v10;
    v7 = v11;
    v6 = v12;
    v5 = a0;
    v4 = 0xfffffffe;
    v3 = _unwind_handler;
    v2 = NtGetCurrentTeb()->Reserved1[0];
    NtGetCurrentTeb()->Reserved1[0] = &v2;
    while (1)
    {
        v13 = v9;
        v14 = v13->field_8;
        v15 = v13->field_c;
        if (v15 == 0xffffffff || v15 == a0)
            break;
        idx = v15 * 3;
        v3 = v14[idx];
        v13->field_c = v14[idx];
        if (!v14[1 + idx])
        {
            v0 = 0x101;
            _NLG_Notify(v0);
            v14[2 + idx](v0);
        }
    }
    NtGetCurrentTeb()->Reserved1[0] = v1;
    return;
}
