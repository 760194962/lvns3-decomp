/* _except_handler3 @ 0x4229BC -- MSVC 4.2 CRT SEH (exsup3.asm): frame-based SEH dispatcher */
typedef struct st_4229bc_0 {
    char padding_0[12];
    void* field_c;
} st_4229bc_0;

unsigned int _except_handler3(void)
{
    char *v9;  // esi
    char v10;  // dh
    unsigned int v19;  // 4101
    unsigned int *v20;  // edi
    unsigned int idx;  // ecx
    char *v11;  // eax
    unsigned int v12;  // ebp
    unsigned int v13;  // ebx
    void* v14;  // ebx
    unsigned int index;  // esi
    unsigned int *v16;  // edi
    unsigned int v17;  // ecx
    unsigned int v18;  // eax
    st_4229bc_0 *v0;  // [bp-0x24]
    char *v1;  // [bp-0x20], Other Possible Types: unsigned int
    char *v2;  // [bp-0x14]
    unsigned int v3;  // [bp-0x10]
    unsigned int v4;  // [bp-0xc]
    unsigned int v5;  // [bp-0x8]
    char *v6;  // [bp-0x4], Other Possible Types: uint128_t
    unsigned int v8;  // [bp+0xc]

    v6 = v9;
    *v6 = *v6 ^ v10 ^ *v11;
    v6 = _INSERT(CONCAT(v6, 0), 0, v12);
    v3 = v13 + 2;
    v2 = v9;
    v14 = *(unsigned int *)((void*)&v6 + 12);
    if (*(int *)(*(unsigned int *)((void*)&v6 + 8) + 4) & 6)
    {
        v1 = &v6;
        _local_unwind2(v14, 0xffffffff);
        return 1;
    }
    v4 = *(unsigned int *)((void*)&v6 + 8);
    v5 = v8;
    *(unsigned int **)((char *)v14 - 4) = &v4;
    index = (int)v14[12];
    for (v16 = (int)v14[8]; index != 0xffffffff; index = v16[3 * index])
    {
        v17 = index * 3;
        if (v16[1 + v17])
        {
            v1 = index;
            v18 = v16[1 + v17](v0, v1);
            index = v1;
            v14 = v0->field_c;
            if (v18)
            {
                v19 = _ccall(8, 15, v18, 0, 0);
                if (v19 & 1)
                    return 0;
                v20 = (int)v14[8];
                _global_unwind2(v14);
                _local_unwind2(v14, index);
                _NLG_Notify(1);
                *(unsigned int *)&v14[12] = v20[idx];
                v20[2 + idx](&v6);
            }
        }
        v16 = (int)v14[8];
    }
    return 1;
}
