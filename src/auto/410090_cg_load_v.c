/* cg_load_v @ 0x410090 -- event CG V%02x.LF2 */
extern char g_426d28;
extern unsigned int g_pal_cur;
extern char g_434bd8;
extern char g_434bf4;
extern char g_bg_shown;
extern char g_434d4c;
extern char g_434d4d;
extern char g_color_filter;
extern char g_434d61;
extern char g_434dee;
extern char g_434e29;
extern unsigned int g_back_buffer;
extern unsigned int g_pal_base;
extern unsigned int g_chr_pal_slot;
extern unsigned int g_43be2c;
extern unsigned short g_game_mode;

void cg_load_v(unsigned short a0)
{
    unsigned short v9;  // bx
    char *v10;  // esi
    char *v11;  // edi
    char *v12;  // edi
    char *v13;  // esi
    char v14;  // al
    char *v0;  // [bp-0x40]
    int v1;  // [bp-0x3c]
    int v2;  // [bp-0x38]
    int v3;  // [bp-0x34]
    int v4;  // [bp-0x30]
    int v5;  // [bp-0x2c]
    int v6;  // [bp-0x28]
    unsigned int v7;  // [bp-0x24]
    char v8;  // [bp-0x20]

    chr_pal_lock(0, v3, v4, v5);
    g_43be2c = 0xffffffff;
    g_chr_pal_slot = 0xffffffff;
    g_434e29 = 0;
    g_bg_shown = 0xff;
    bg_free();
    g_434d4d = 0xff;
    v9 = a0;
    if (g_434d4c == (char)v9)
        return;
    g_434d4c = v9;
    g_color_filter = 0;
    fill_buffer(g_back_buffer);
    if (v9)
    {
        if (v9 >= 128 && v9 <= 134)
        {
            v2 = 128;
            v1 = "V%02x.LF2";
            v0 = &v8;
        }
        else
        {
            if (g_game_mode == 4 && (v9 == 0x11 || v9 == 18))
                v9 = (unsigned short)-((g_434d61 & 1) < 1) + 18;
            v2 = v9;
            v1 = "V%02x.LF2";
            v0 = &v8;
        }
        str_format(v0, v1, v2);
        v6 = pak_load(&v8, &v7, 0);
        lf2_draw(g_back_buffer, v6, 0, 0, 0);
        handle_free(&v6);
        if (v9 >= 128 && v9 <= 134)
        {
            v10 = &g_434bd8;
            v11 = &(&g_426d28)[21 * v9];
            do
            {
                v12 = v11 + 3;
                v13 = v10 + 4;
                pal_set_entry(v10, v11[2], v11[1], v14);
                v10 = v13;
                v11 = v12;
            } while (v10 < &g_434bf4);
        }
        if (g_game_mode == 4)
        {
            album_add(0);
            album_save();
        }
    }
    pal_copy_range(&g_pal_base, &g_pal_cur, 0, 220);
    if (!g_434dee)
        return;
    pal_apply_filter(g_434dee, 0);
    g_434dee = 0;
    return;
}
