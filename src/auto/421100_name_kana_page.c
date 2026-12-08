/* name_kana_page @ 0x421100 -- kana grid 0x42AD10 (360), 20 per row, arrows 251/252 */
extern char g_42ad10;
extern char g_42afe0;
extern void g_42f5c0;
extern unsigned short g_42f5e8;
extern unsigned short g_42f70e;
extern void g_42f710;
extern int g_front_buffer;
extern int g_back_buffer;
extern unsigned int g_dirty_rect;

void name_kana_page(int a0)
{
    void* iter;  // edi
    unsigned int v4;  // ecx
    unsigned int v5;  // ebx
    int v6;  // esi
    char *v7;  // ebp
    void* node;  // edi
    short v9;  // ax
    unsigned int v0;  // [bp-0xc]
    unsigned int v1;  // [bp-0x8]
    void* v2;  // [bp-0x4]

    rect_set(&g_dirty_rect, 0, 76, 639, 304);
    iter = &g_42f5c0;
    buf_copy_rect(g_front_buffer, g_back_buffer, &g_dirty_rect);
    for (v4 = 84; v4; iter += 4)
    {
        v4 -= 1;
        *(unsigned int *)iter = 0;
    }
    *(unsigned short *)&v1 = 76;
    v2 = &g_42f5c0;
    v0 = a0 * 20;
    do
    {
        *(unsigned short *)&v5 = 32;
        v6 = 0;
        v7 = &(&g_42ad10)[2 * v0];
        node = v2;
        do
        {
            v7 += 2;
            v9 = *(v7 - 2) * 0x100 + *(v7 - 1);
            *(short *)node = v9;
            text_draw_glyph(v5, v1, v9, 229, 228);
            v0 += 1;
            if (v7 >= &g_42afe0)
                break;
            node += 2;
            v6 += 1;
            v5 = _INSERT((short)v5, 0, (unsigned short)v5 + 28);
        } while (v6 < 20);
        if ((int)v0 >= 360)
            break;
        v2 += 42;
        *(unsigned short *)&v1 = (unsigned short)v1 + 28;
    } while (v2 < &g_42f710);
    if (a0 > 0)
    {
        text_draw_glyph(592, 76, 251, 229, 228);
        g_42f5e8 = 251;
    }
    if ((int)v0 < 360)
    {
        text_draw_glyph(592, 272, 252, 229, 228);
        g_42f70e = 252;
    }
    return;
}
