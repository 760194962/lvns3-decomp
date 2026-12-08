/* cg_load_h @ 0x40FF70 -- event CG H%02x.LF2 */
extern unsigned int g_pal_cur;
extern char g_bg_shown;
extern char g_434d4c;
extern char g_434d4d;
extern char g_color_filter;
extern char g_434dee;
extern char g_434e29;
extern unsigned int g_back_buffer;
extern unsigned int g_pal_base;
extern unsigned int g_chr_pal_slot;
extern unsigned int g_43be2c;
extern unsigned short g_game_mode;

void cg_load_h(unsigned short a0)
{
    int v0;  // [bp-0x2c]
    int v1;  // [bp-0x28]
    unsigned int v2;  // [bp-0x24]
    char v3;  // [bp-0x20]

    chr_pal_lock(0, v0);
    g_43be2c = 0xffffffff;
    g_chr_pal_slot = 0xffffffff;
    g_434e29 = 0;
    g_bg_shown = 0xff;
    bg_free();
    g_434d4c = 0xff;
    if (g_434d4d == (char)a0)
        return;
    g_434d4d = a0;
    g_color_filter = 0;
    fill_buffer(g_back_buffer);
    if (a0)
    {
        str_format(&v3, "H%02x.LF2", a0);
        v1 = pak_load(&v3, &v2, 0);
        lf2_draw(g_back_buffer, v1, 0, 0, 0);
        handle_free(&v1);
    }
    pal_copy_range(&g_pal_base, &g_pal_cur, 0, 220);
    if (g_434dee)
    {
        pal_apply_filter(g_434dee, 0);
        g_434dee = 0;
    }
    if (g_game_mode != 4)
        return;
    album_add(0);
    album_save();
    return;
}
