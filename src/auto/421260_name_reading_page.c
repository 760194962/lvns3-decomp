/* name_reading_page @ 0x421260 -- kanji for a reading: 0x42CE80 pointers, 0x42CDB8 byte lengths */
extern unsigned int g_42ce80[];
extern void g_42f5c0;
extern unsigned short g_42f5e8;
extern unsigned short g_42f70e;
extern void g_42f710;
extern int g_front_buffer;
extern int g_back_buffer;
extern unsigned int g_dirty_rect;

void name_reading_page(unsigned int a0, int a1)
{
    void* iter;  // edi
    unsigned int v6;  // ecx
    unsigned int idx;  // ecx
    unsigned int v8;  // ebx
    int v9;  // esi
    char *v10;  // ebp
    void* node;  // edi
    short v12;  // ax
    unsigned int v0;  // [bp-0x14]
    unsigned int v1;  // [bp-0x10]
    void* v2;  // [bp-0xc]
    unsigned int v3;  // [bp-0x8]
    unsigned int v4;  // [bp-0x4]

    rect_set(&g_dirty_rect, 0, 76, 639, 304);
    iter = &g_42f5c0;
    buf_copy_rect(g_front_buffer, g_back_buffer, &g_dirty_rect);
    for (v6 = 84; v6; iter += 4)
    {
        v6 -= 1;
        *(unsigned int *)iter = 0;
    }
    idx = a0 * 4;
    v4 = *(int *)(idx + (char *)&g_42ce80[0]);
    *(unsigned short *)&v1 = 76;
    v3 = *(int *)(idx + 4378040) / 2;
    v2 = &g_42f5c0;
    v0 = a1 * 20;
    do
    {
        *(unsigned short *)&v8 = 32;
        v9 = 0;
        v10 = v4 + v0 * 2;
        node = v2;
        do
        {
            v10 += 2;
            v12 = *(v10 - 2) * 0x100 + *(v10 - 1);
            *(short *)node = v12;
            text_draw_glyph(v8, v1, v12, 229, 228);
            v0 += 1;
            if ((int)v3 <= (int)v0)
                break;
            node += 2;
            v9 += 1;
            v8 = _INSERT((short)v8, 0, (unsigned short)v8 + 28);
        } while (v9 < 20);
        if ((int)v3 <= (int)v0)
            break;
        v2 += 42;
        *(unsigned short *)&v1 = (unsigned short)v1 + 28;
    } while (v2 < &g_42f710);
    if (a1 > 0)
    {
        text_draw_glyph(592, 76, 251, 229, 228);
        g_42f5e8 = 251;
    }
    if ((int)v3 > (int)v0)
    {
        text_draw_glyph(592, 272, 252, 229, 228);
        g_42f70e = 252;
    }
    return;
}
