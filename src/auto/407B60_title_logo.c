/* title_logo @ 0x407B60 -- TITLE.LF2 into the back buffer, colour key 0, palette at 124 */
extern int g_pal_cur;
extern int g_back_buffer;

void title_logo(void)
{
    int v4;  // eax
    int v0;  // [bp-0xc]
    int v1;  // [bp-0x8]
    char v2;  // [bp-0x4]

    v1 = pak_load("TITLE.LF2", &v2, 0, v0);
    v4 = mem_lock(v1);
    lf2_decode(mem_lock(g_back_buffer) + 1064, &g_pal_cur, v4, 640, 480, 0, 0, 0, 124, 1);
    mem_unlock(g_back_buffer);
    handle_free(&v1);
    return;
}
