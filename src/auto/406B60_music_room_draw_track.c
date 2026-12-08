/* music_room_draw_track @ 0x406B60 -- draw NO.xx, title (0x429AF8), composer (0x429808[0x425BA8[n]]) */
extern short g_425ba8[];
extern int g_429778;
extern char g_429781;
extern char g_429783;
extern int g_429808[];
extern int g_429af8[];
extern char g_429b81;
extern int g_front_buffer;
extern int g_back_buffer;
extern char g_dirty_rect;

void music_room_draw_track(unsigned short a0, unsigned short a1)
{
    int v0;  // esi
    unsigned int v1;  // edi
    int v2;  // esi

    g_429781 = g_429b81 + (char)(a0 / 10);
    v0 = _INSERT(CONCAT(10, 0), 0, a1);
    g_429783 = g_429b81 + (char)(a0 % 10);
    rect_set(&g_dirty_rect, 240, (unsigned short)v0, 602, (unsigned short)v0 + 55);
    buf_copy_rect(g_front_buffer, g_back_buffer, &g_dirty_rect);
    v1 = a0;
    msg_run(240, v0, &g_429778, 229, 228, 0, 0);
    msg_run(384, v0, g_429af8[v1], 229, 228, 0, 0);
    v2 = _INSERT(v0, 0, (unsigned short)v0 + 30);
    msg_run(240, v2, g_429808[g_425ba8[v1]], 229, 228, 0, 0);
    blit_back_to_front(&g_dirty_rect);
    return;
}
