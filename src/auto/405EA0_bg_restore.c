/* bg_restore @ 0x405EA0 -- copy 640x480 pixels from raw buffer a1 (BACK GRP) back into DIB buffer a0 (+1064) (called by bg_erase case 0) */
void bg_restore(int a0, unsigned int a1)
{
    unsigned int v13;  // 4119
    unsigned int v14;  // id
    unsigned int v15;  // ac
    unsigned int v16;  // ecx
    unsigned int v17;  // edx
    unsigned int v18;  // ecx
    char *v0;  // [bp-0x34]
    char *v1;  // [bp-0x30]
    unsigned int v2;  // [bp-0x28]
    unsigned int v3;  // [bp-0x24]
    unsigned int *v4;  // [bp-0x20]
    unsigned int v5;  // [bp-0x1c]
    int v6;  // [bp-0x18]
    int v7;  // [bp-0x14]
    int v8;  // [bp-0x10]
    unsigned int *iter;  // [bp-0xc]
    unsigned int *i;  // [bp-0x8]
    char v11;  // [bp-0x4]

    iter = mem_lock(a0, v6, v7, v8) + 1064;
    v5 = a1;
    i = mem_lock(v5);
    v13 = _ccall(3, &v5, 4, 0);
    v5 = v13 | 0x202 | v14 * 0x200000 & 0x200000 | v15 * 0x40000 & 0x40000;
    v4 = i;
    v3 = v16;
    v2 = v17;
    v1 = &v5;
    v0 = &v11;
    for (v18 = 0x12c00; v18; i += 1)
    {
        v18 -= 1;
        *iter = *i;
        iter += 1;
    }
    mem_unlock(a0);
    mem_unlock(a1);
    return;
}
