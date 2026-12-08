/* buf_clear_show @ 0x403C40 -- fill 640x480 DIB buffer a0 with 0xE4 (black) and immediately InvalidateRect + UpdateWindow */
typedef struct RECT {
    int left;
    int top;
    int right;
    int bottom;
} RECT;

typedef struct st_403c40_0 {
    char padding_0[1064];
    unsigned int field_428;
} st_403c40_0;

extern HWND g_hwnd;

void buf_clear_show(unsigned int a0)
{
    unsigned int v12;  // 4121
    unsigned int v13;  // id
    unsigned int v14;  // ac
    unsigned int v15;  // ecx
    unsigned int v16;  // edx
    unsigned int v17;  // ecx
    char *v0;  // [bp-0x30]
    char *v1;  // [bp-0x2c]
    unsigned int v2;  // [bp-0x24]
    unsigned int v3;  // [bp-0x20]
    st_403c40_0 *v4;  // [bp-0x1c]
    unsigned int v5;  // [bp-0x18]
    int v6;  // [bp-0x14]
    int v7;  // [bp-0x10]
    int v8;  // [bp-0xc]
    st_403c40_0 *iter;  // [bp-0x8]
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
    for (v17 = 0x12c00; v17; iter = &iter->padding_0[4])
    {
        v17 -= 1;
        *(unsigned int *)&iter->padding_0[0] = 0xe4e4e4e4;
    }
    mem_unlock(a0);
    InvalidateRect(g_hwnd, NULL, 0);
    UpdateWindow(g_hwnd);
    return;
}
