/* bg_restore_col @ 0x405F00 -- copy 320x480 vertical strip at x-offset a2 (0/160/320) from raw buffer a1 to DIB a0 (called by bg_erase cases 1-3) */
void bg_restore_col(int a0, unsigned int a1, short a2)
{
    unsigned int v13;  // esi
    unsigned int v23;  // ebx
    unsigned int v24;  // ecx
    unsigned int v15;  // 4124
    unsigned int v16;  // id
    unsigned int v17;  // ac
    unsigned int v18;  // ecx
    unsigned int v19;  // edx
    unsigned int *iter;  // edi
    unsigned int *node;  // esi
    unsigned int i;  // ebx
    unsigned int v0;  // [bp-0x38]
    char *v1;  // [bp-0x34]
    char *v2;  // [bp-0x30]
    unsigned int v3;  // [bp-0x28]
    unsigned int v4;  // [bp-0x24]
    unsigned int *v5;  // [bp-0x20]
    unsigned int v6;  // [bp-0x1c]
    int v7;  // [bp-0x18]
    int v8;  // [bp-0x14]
    int v9;  // [bp-0x10]
    unsigned int *v10;  // [bp-0xc]
    unsigned int *v11;  // [bp-0x8]
    char v12;  // [bp-0x4]

    v13 = a2;
    v6 = a1;
    v10 = mem_lock(a0, v7, v8, v9) + v13 + 1064;
    v11 = v13 + mem_lock(v6);
    v15 = _ccall(3, &v6, 4, 0);
    v6 = v15 | 0x202 | v16 * 0x200000 & 0x200000 | v17 * 0x40000 & 0x40000;
    v5 = v11;
    v4 = v18;
    v3 = v19;
    v2 = &v6;
    v1 = &v12;
    v0 = v13;
    iter = v10;
    node = v11;
    i = 480;
    do
    {
        v23 = i;
        for (v24 = 80; v24; node += 1)
        {
            v24 -= 1;
            *iter = *node;
            iter += 1;
        }
        iter += 80;
        node += 80;
        i = v23 - 1;
    } while (i);
    mem_unlock(a0);
    mem_unlock(a1);
    return;
}
