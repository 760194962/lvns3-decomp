/* lzss_decode @ 0x41DBD0 -- Leaf bit-inverted LZSS decompressor (u32 unpacked size header, 4096-byte ring buffer g_lzss_ring at 0xFEE) */
typedef struct st_41dbd0_0 {
    char field_0;
} st_41dbd0_0;

extern st_41dbd0_0 *g_42f3d4;
extern unsigned int g_42f3e4;
extern void* g_42f3e8;
extern int g_42f400;
extern void g_lzss_ring;

unsigned int lzss_decode(unsigned int a0, unsigned int *a1)
{
    unsigned int v15;  // ebx
    unsigned int v16;  // esi
    void* v25;  // esi
    int j;  // edx
    unsigned int idx;  // ebp
    void* v28;  // esi
    unsigned short v29;  // cx
    unsigned short v30;  // cx
    unsigned int v31;  // 4121
    char v32;  // 4108
    void* v33;  // esi
    int v34;  // edx
    unsigned int v17;  // edi
    unsigned short v35;  // ax
    unsigned int index;  // ebx
    unsigned int v37;  // eax
    char v38;  // 4116
    unsigned int v39;  // eax
    unsigned int v40;  // 4105
    unsigned int v41;  // 4112
    void* node;  // edi
    unsigned int v19;  // ecx
    unsigned int v20;  // 4120
    unsigned int v21;  // id
    unsigned int v22;  // ac
    unsigned int v23;  // edx
    char *iter;  // edi
    unsigned int v0;  // [bp-0x3c]
    char *v1;  // [bp-0x38]
    void* v2;  // [bp-0x34]
    unsigned int v3;  // [bp-0x30]
    char *v4;  // [bp-0x2c]
    char *v5;  // [bp-0x28]
    unsigned int v6;  // [bp-0x24]
    unsigned int v7;  // [bp-0x20]
    unsigned int v8;  // [bp-0x1c]
    unsigned int v9;  // [bp-0x18]
    unsigned int v10;  // [bp-0x14]
    unsigned int v11;  // [bp-0x10]
    unsigned int v12;  // [bp-0xc]
    unsigned int v13;  // [bp-0x8]
    char v14;  // [bp-0x4]

    g_42f3d4 = a0;
    v13 = v15;
    v12 = v16;
    v11 = v17;
    g_42f3e8 = a1;
    g_42f400 = *a1;
    g_42f3e8 = a1 + 1;
    if (g_42f400 <= 0)
        return 0;
    node = &g_lzss_ring;
    g_42f3e4 = 4078;
    for (v19 = 0x404; v19; node += 4)
    {
        v19 -= 1;
        *(unsigned int *)node = 0;
    }
    *(char *)node = 0;
    v20 = _ccall(15, g_42f400, 0, 0);
    v10 = v20 | 0x202 | v21 * 0x200000 & 0x200000 | v22 * 0x40000 & 0x40000;
    v9 = 0;
    v8 = 0;
    v7 = v23;
    v6 = v15;
    v5 = &v10;
    v4 = &v14;
    v3 = v16;
    v2 = node + 1;
    v1 = &v14;
    iter = g_42f3d4;
    v25 = g_42f3e8;
    j = g_42f400;
    idx = g_42f3e4;
    do
    {
        v28 = v25 + 1;
        v29 = CONCAT(*(char *)v25, 0xff);
        v25 = v28;
        do
        {
            v30 = v29 * 2;
            v31 = _ccall(2, 23, v29 * 2, v29, 0);
            if (!(v31 & 1))
            {
                v32 = *(char *)v25;
                v33 = v25 + 1;
                (&g_lzss_ring)[idx] = ~*(char *)v25;
                idx = idx + 1 & 0xfff;
                *iter = ~v32;
                iter += 1;
                v34 = j - 1;
                if (j == 1)
                    return 1;
            }
            else
            {
                v33 = v25 + 2;
                v35 = ~*(short *)v25;
                index = v35 >> 4;
                v37 = _INSERT(CONCAT(v35, 0), 0, ((char)v35 & 15) + 3);
                do
                {
                    v0 = v37;
                    v38 = (&g_lzss_ring)[index];
                    (&g_lzss_ring)[idx] = (&g_lzss_ring)[index];
                    index = index + 1 & 0xfff;
                    idx = idx + 1 & 0xfff;
                    *iter = v38;
                    iter += 1;
                    v34 = j - 1;
                    if (j == 1)
                        return 1;
                    v39 = v0;
                    v37 = _INSERT(v39, 0, (char)v39 - 1);
                    v40 = _ccall(21, j - 1, 0, 0);
                    v41 = _ccall(4, 19, (char)v39 - 1, 0, v40);
                    j = v34;
                } while (!(v41 & 1));
            }
            j = v34;
            v25 = v33;
            v29 = _INSERT(v30, 0, v30);
        } while ((char)v30);
    } while (j > 0);
    return 1;
}
