/* buf_fill_rect @ 0x403B60 -- fill normalized/clamped rectangle (a1,a2)-(a3,a4) in bottom-up 640x480 DIB buffer a0 with palette index a5 */
void buf_fill_rect(int a0, unsigned short a1, unsigned short a2, unsigned short a3, unsigned short a4, unsigned short a5)
{
    unsigned short v16;  // si
    unsigned short v17;  // di
    unsigned int v26;  // esi
    unsigned int v27;  // edi
    unsigned int v29;  // eax
    unsigned int v30;  // 4158
    unsigned int v31;  // id
    unsigned int v32;  // ac
    unsigned int v33;  // ecx
    unsigned int v34;  // edx
    void* iter;  // edi
    unsigned short v18;  // si
    unsigned int i;  // edx
    unsigned int v37;  // edx
    unsigned int v38;  // ecx
    unsigned int v39;  // ecx
    unsigned int v40;  // 4127
    unsigned int v41;  // ecx
    unsigned int v42;  // 4119
    unsigned short v19;  // di
    unsigned short v20;  // si
    unsigned short v21;  // dx
    unsigned short v22;  // cx
    unsigned short v23;  // dx
    unsigned short v24;  // cx
    unsigned short v25;  // dx
    void* v0;  // [bp-0x48]
    unsigned int v1;  // [bp-0x44]
    unsigned int v2;  // [bp-0x40]
    char *v3;  // [bp-0x3c]
    char *v4;  // [bp-0x38]
    unsigned int v5;  // [bp-0x34]
    unsigned int v6;  // [bp-0x30]
    unsigned int v7;  // [bp-0x2c]
    unsigned int v8;  // [bp-0x28]
    unsigned int v9;  // [bp-0x24]
    unsigned int v10;  // [bp-0x14]
    unsigned int v11;  // [bp-0x10]
    unsigned int v12;  // [bp-0xc]
    unsigned int v13;  // [bp-0x8]
    void* v14;  // [bp-0x8]
    char v15;  // [bp-0x4]

    v16 = a1;
    v17 = a3;
    v18 = v16;
    v19 = v17;
    if (v19 < v18)
    {
        v18 = v17;
        v19 = v16;
    }
    v20 = v18;
    v21 = a4;
    v22 = a2;
    v23 = v21;
    v24 = v22;
    if (v23 < v24)
    {
        v23 = v22;
        v24 = v21;
    }
    v25 = v23;
    if ((short)v19 >= 640)
        v19 = 639;
    if ((short)v25 >= 480)
        v25 = 479;
    v26 = v20;
    v27 = v24;
    v10 = a5 * 0x101 * 65537;
    v12 = v19 - v26 + 1;
    v11 = v25 - v27 + 1;
    v13 = mem_lock(a0) + 1064;
    v29 = (479 - v27) * 640 + v26;
    v14 = v13 + v29;
    v30 = _ccall(3, v13, v29, 0);
    v9 = v30 | 0x202 | v31 * 0x200000 & 0x200000 | v32 * 0x40000 & 0x40000;
    v8 = v29;
    v7 = v33;
    v6 = v34;
    v5 = v10;
    v4 = &v9;
    v3 = &v15;
    v2 = v26;
    v1 = v27;
    iter = v14;
    i = v11;
    do
    {
        v37 = i;
        v0 = iter;
        v38 = v12;
        v39 = v38 >> 1;
        v40 = _ccall(2, 27, v38 >> 1, v38, 0);
        if (v40 & 1)
        {
            *(char *)iter = v10;
            iter += 1;
        }
        v41 = v39 >> 1;
        v42 = _ccall(2, 27, v39 >> 1, v39, 0);
        if (v42 & 1)
        {
            *(unsigned short *)iter = v10;
            iter += 2;
        }
        for (; v41; iter += 4)
        {
            v41 -= 1;
            *(unsigned int *)iter = v10;
        }
        iter = v0 - 640;
        i = v37 - 1;
    } while (i);
    mem_unlock(a0);
    return;
}
