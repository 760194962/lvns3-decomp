/* buf_clear_hi_bit @ 0x402B50 -- clear bit 7 (&= 0x7F7F7F7F) across all 640x480 pixels of DIB buffer a0 to erase wave-message text overlay */
void buf_clear_hi_bit(unsigned int a0)
{
    unsigned int v12;  // 4121
    unsigned int v13;  // id
    unsigned int v14;  // ac
    unsigned int v15;  // ecx
    unsigned int v16;  // edx
    unsigned int i;  // ecx
    unsigned int v18;  // ecx
    char *v0;  // [bp-0x30]
    char *v1;  // [bp-0x2c]
    unsigned int v2;  // [bp-0x24]
    unsigned int v3;  // [bp-0x20]
    unsigned int *v4;  // [bp-0x1c]
    unsigned int v5;  // [bp-0x18]
    int v6;  // [bp-0x14]
    int v7;  // [bp-0x10]
    int v8;  // [bp-0xc]
    unsigned int *iter;  // [bp-0x8]
    char v10;  // [bp-0x4]

    v5 = a0;
    iter = mem_lock(v5, v6, v7, v8) + 1064;
    v12 = _ccall(3, &v5, 4, 0);
    v5 = v12 | 0x202 | v13 * 0x200000 & 0x200000 | v14 * 0x40000 & 0x40000;
    v4 = iter;
    v3 = v15;
    v2 = v16;
    v1 = &v5;
    v0 = &v10;
    i = 0x12c00;
    do
    {
        v18 = i;
        *iter = *iter & 0x7f7f7f7f;
        iter += 1;
        i = v18 - 1;
    } while (i);
    mem_unlock(a0);
    return;
}
