/* buf_copy_rect @ 0x403D70 -- copy inclusive RECT *a2 from bottom-up 640x480 DIB buffer a1 to DIB buffer a0 */
void buf_copy_rect(int a0, int a1, unsigned int *a2)
{
    unsigned int v16;  // esi
    unsigned int v26;  // edx
    unsigned int i;  // ebx
    unsigned int v28;  // ebx
    unsigned int v29;  // ecx
    unsigned int v30;  // ecx
    unsigned int v31;  // 4120
    unsigned int v32;  // ecx
    unsigned int v33;  // 4119
    void* v18;  // eax
    unsigned int v19;  // 4131
    unsigned int v20;  // id
    unsigned int v21;  // ac
    unsigned int v22;  // ecx
    unsigned int v23;  // edx
    void* iter;  // edi
    void* node;  // esi
    unsigned int *v0;  // [bp-0x44]
    unsigned int v1;  // [bp-0x40]
    char *v2;  // [bp-0x3c]
    char *v3;  // [bp-0x38]
    unsigned int v4;  // [bp-0x30]
    unsigned int v5;  // [bp-0x2c]
    void* v6;  // [bp-0x28]
    unsigned int v7;  // [bp-0x24]
    int v8;  // [bp-0x20]
    int v9;  // [bp-0x1c]
    int v10;  // [bp-0x18]
    void* v11;  // [bp-0x14]
    void* v12;  // [bp-0x10]
    unsigned int v13;  // [bp-0xc]
    unsigned int v14;  // [bp-0x8]
    char v15;  // [bp-0x4]

    v16 = (479 - a2[1]) * 640 + *a2;
    v14 = a2[2] - *a2 + 1;
    v13 = a2[3] - a2[1] + 1;
    v11 = mem_lock(a0, v8, v9, v10) + v16 + 1064;
    v18 = mem_lock(a1) + v16;
    v12 = v18 + 1064;
    v19 = _ccall(3, v18, 1064, 0);
    v7 = v19 | 0x202 | v20 * 0x200000 & 0x200000 | v21 * 0x40000 & 0x40000;
    v6 = v12;
    v5 = v22;
    v4 = v23;
    v3 = &v7;
    v2 = &v15;
    v1 = v16;
    v0 = a2;
    iter = v11;
    node = v12;
    v26 = v14 + 640;
    i = v13;
    do
    {
        v28 = i;
        v29 = v14;
        v30 = v29 >> 1;
        v31 = _ccall(2, 27, v29 >> 1, v29, 0);
        if (v31 & 1)
        {
            *(char *)iter = *(char *)node;
            iter += 1;
            node += 1;
        }
        v32 = v30 >> 1;
        v33 = _ccall(2, 27, v30 >> 1, v30, 0);
        if (v33 & 1)
        {
            *(short *)iter = *(short *)node;
            iter += 2;
            node += 2;
        }
        for (; v32; node += 4)
        {
            v32 -= 1;
            *(int *)iter = *(int *)node;
            iter += 4;
        }
        iter -= v26;
        node -= v26;
        i = v28 - 1;
    } while (i);
    mem_unlock(a0);
    mem_unlock(a1);
    return;
}
