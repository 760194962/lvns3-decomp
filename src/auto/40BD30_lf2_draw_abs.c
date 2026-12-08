/* lf2_draw_abs @ 0x40BD30 -- decode LF2 HGLOBAL into DIB buffer at exact (x, y), ignoring header offset */
extern int g_pal_cur;

unsigned int lf2_draw_abs(int a0, int a1, unsigned short a2, unsigned short a3, int a4)
{
    int v3;  // eax
    int v4;  // edx
    int v5;  // ecx
    unsigned int v6;  // eax
    int v0;  // [bp-0xc]
    int v1;  // [bp-0x8]
    int v2;  // [bp-0x4]

    v3 = mem_lock(a1, v0, v1, v2);
    *(unsigned short *)&v4 = a3;
    v5 = _INSERT(a4, 0, a2);
    v6 = lf2_decode(mem_lock(a0) + 1064, &g_pal_cur, v3, 640, 480, v5, v4, -0x1, a4, 0);
    mem_unlock(a0);
    mem_unlock(a1);
    return v6;
}
