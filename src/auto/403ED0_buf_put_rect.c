/* buf_put_rect @ 0x403ED0 -- blit top-down raw buffer a1 (w=a4, h=a5) into bottom-up 640x480 DIB a0 at (a2,a3) and expand g_dirty_rect */
extern int g_dirty_rect;

void buf_put_rect(int a0, unsigned int a1, short a2, short a3, unsigned short a4, unsigned short a5)
{
    unsigned int v13;  // 4134
    unsigned int v22;  // ecx
    unsigned int v23;  // ecx
    unsigned int v24;  // 4120
    unsigned int v25;  // ecx
    unsigned int v26;  // 4119
    unsigned int v14;  // id
    unsigned int v15;  // ac
    unsigned int v16;  // ecx
    unsigned int v17;  // edx
    void* iter;  // edi
    void* node;  // esi
    unsigned int i;  // ebx
    unsigned int v21;  // ebx
    char *v0;  // [bp-0x3c]
    char *v1;  // [bp-0x38]
    unsigned int v2;  // [bp-0x30]
    unsigned int v3;  // [bp-0x2c]
    void* v4;  // [bp-0x28]
    unsigned int v5;  // [bp-0x24]
    int v6;  // [bp-0x20]
    int v7;  // [bp-0x1c]
    int v8;  // [bp-0x18]
    void* v9;  // [bp-0x14]
    void* v10;  // [bp-0x10]
    char v11;  // [bp-0x4]

    v5 = a1;
    v9 = mem_lock(a0, v6, v7, v8) - a3 * 640 + a2 + 307624;
    v10 = mem_lock(v5);
    v13 = _ccall(3, &v5, 4, 0);
    v5 = v13 | 0x202 | v14 * 0x200000 & 0x200000 | v15 * 0x40000 & 0x40000;
    v4 = v10;
    v3 = v16;
    v2 = v17;
    v1 = &v5;
    v0 = &v11;
    iter = v9;
    node = v10;
    i = a5;
    do
    {
        v21 = i;
        v22 = a4;
        v23 = v22 >> 1;
        v24 = _ccall(2, 27, v22 >> 1, v22, 0);
        if (v24 & 1)
        {
            *(char *)iter = *(char *)node;
            iter += 1;
            node += 1;
        }
        v25 = v23 >> 1;
        v26 = _ccall(2, 27, v23 >> 1, v23, 0);
        if (v26 & 1)
        {
            *(short *)iter = *(short *)node;
            iter += 2;
            node += 2;
        }
        for (; v25; node += 4)
        {
            v25 -= 1;
            *(int *)iter = *(int *)node;
            iter += 4;
        }
        iter -= a4 + 640;
        i = v21 - 1;
    } while (i);
    mem_unlock(a0);
    mem_unlock(a1);
    rect_expand(&g_dirty_rect, a2, a3, a4 + a2, a5 + a3);
    return;
}
