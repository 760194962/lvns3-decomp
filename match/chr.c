/* Character sprites, event pictures, title logo and the colour filters */
#include "match.h"

// SYMBOL 0x434C40 g_state
// SYMBOL 0x4277A8 g_v80_pal
// SYMBOL 0x428E18 g_name_cg_v
// SYMBOL 0x428E28 g_name_cg_h
// SYMBOL 0x428E58 g_name_chr
// SYMBOL 0x428EA8 g_name_title

typedef struct {
    BYTE magic[8];
    WORD x, y, width, height;
    WORD pad;
    WORD trans, base, colours;
} Lf2Header;
extern DWORD g_chr_pal_slot[2];
extern HGLOBAL g_chr_pal;
extern WORD g_game_mode;
extern DWORD g_chr_pal_locked[2];
#include "state.h"
extern BYTE g_v80_pal[7][21];
extern char g_name_title[];
extern char g_name_chr[];
extern char g_name_cg_h[];
extern PALETTEENTRY g_pal_base[236];
extern PALETTEENTRY g_pal_cur[236];
extern PALETTEENTRY g_pal_bg[236];
extern short g_chr_pos_x[3];
extern char g_name_cg_v[];


void    pal_copy_all(PALETTEENTRY *dst, PALETTEENTRY *src);
void    pal_copy_range(PALETTEENTRY *dst, PALETTEENTRY *src, int start, int count);
void    pal_crossfade(PALETTEENTRY *from, PALETTEENTRY *to, int step);
void    pal_set_entry(PALETTEENTRY *p, BYTE r, BYTE g, BYTE b);
void    chr_pal_lock(int mode);
void    bg_free(void);
void    fill_buffer(HGLOBAL h);
void    str_format(char *out, char *fmt, ...);
HGLOBAL pak_load(char *name, DWORD *size, int which);
void    handle_free(HGLOBAL *h);
DWORD   mem_size(HGLOBAL h);
void    lf2_read_header(HGLOBAL h, Lf2Header *out);
int     lf2_draw(HGLOBAL buf, HGLOBAL img, short x, short y, int base);
int     lf2_decode(BYTE *dst, PALETTEENTRY *pal, BYTE *img, short dst_w, short dst_h,
                   short x, short y, int trans, int base, int use_offset);
void    album_add(int kind);
void    album_save(void);
void    pal_apply_filter(BYTE filter, BYTE show);
void    chr_palette(PALETTEENTRY *dst, int group);
void    chr_compact_order(void);

CTX(2, 9, pal_apply_filter)

CTX(0, 2, pal_apply_filter)

CTX(1, 4, pal_apply_filter)

// FUNCTION 0x406160
void pal_apply_filter(BYTE filter, BYTE show)
{
    DWORD unused;
    short i;
    short v;
    PALETTEENTRY pal[236];

    pal_copy_all(pal, g_pal_base);
    if (filter == 0) {
        if (show)
            pal_crossfade(g_pal_cur, pal, 1);
        pal_copy_range(g_pal_cur, pal, 0, 228);
        pal_copy_range(g_pal_bg, pal, 0, 228);
    } else if (filter == 1) {
        for (i = 0; i < 228; i++) {
            v = pal[i].peRed * 30 + pal[i].peGreen * 59 + pal[i].peBlue * 11;
            v = (v + 50) / 100;
            pal[i].peRed = v * 255 / 255;
            pal[i].peGreen = v * 230 / 255;
            pal[i].peBlue = v * 150 / 255;
        }
        if (show)
            pal_crossfade(g_pal_cur, pal, 1);
        pal_copy_range(g_pal_cur, pal, 0, 228);
        pal_copy_range(g_pal_bg, pal, 0, 228);
    } else if (filter == 2) {
        for (i = 0; i < 228; i++) {
            v = pal[i].peRed * 30 + pal[i].peGreen * 59 + pal[i].peBlue * 11;
            v = (v + 50) / 100;
            pal[i].peRed = v;
            pal[i].peBlue = 0;
            pal[i].peGreen = 0;
        }
        if (show)
            pal_crossfade(g_pal_cur, pal, 1);
        pal_copy_range(g_pal_cur, pal, 0, 228);
        pal_copy_range(g_pal_bg, pal, 0, 228);
    } else if (filter == 3) {
        for (i = 0; i < 228; i++) {
            v = pal[i].peRed * 30 + pal[i].peGreen * 59 + pal[i].peBlue * 11;
            v = (v + 50) / 100;
            pal[i].peGreen = v;
            pal[i].peBlue = 0;
            pal[i].peRed = 0;
        }
        if (show)
            pal_crossfade(g_pal_cur, pal, 1);
        pal_copy_range(g_pal_cur, pal, 0, 228);
        pal_copy_range(g_pal_bg, pal, 0, 228);
    } else if (filter == 4) {
        for (i = 0; i < 228; i++) {
            v = pal[i].peRed * 30 + pal[i].peGreen * 59 + pal[i].peBlue * 11;
            v = (v + 50) / 100;
            pal[i].peBlue = v;
            pal[i].peGreen = 0;
            pal[i].peRed = 0;
        }
        if (show)
            pal_crossfade(g_pal_cur, pal, 1);
        pal_copy_range(g_pal_cur, pal, 0, 228);
        pal_copy_range(g_pal_bg, pal, 0, 228);
    } else if (filter == 5) {
        for (i = 0; i < 228; i++) {
            pal[i].peRed = 255 - pal[i].peRed;
            pal[i].peGreen = 255 - pal[i].peGreen;
            pal[i].peBlue = 255 - pal[i].peBlue;
        }
        if (show)
            pal_crossfade(g_pal_cur, pal, 1);
        pal_copy_range(g_pal_cur, pal, 0, 228);
        pal_copy_range(g_pal_bg, pal, 0, 228);
    } else if (filter == 6) {
        for (i = 0; i < 228; i++) {
            pal[i].peRed = pal[i].peRed * 10 / 15;
            pal[i].peGreen = pal[i].peGreen * 10 / 15;
            pal[i].peBlue = pal[i].peBlue * 10 / 15;
        }
        if (show)
            pal_crossfade(g_pal_cur, pal, 1);
        pal_copy_range(g_pal_cur, pal, 0, 228);
        pal_copy_range(g_pal_bg, pal, 0, 228);
    }
    g_state.color_filter = filter;
}


// FUNCTION 0x407B60
void title_logo(void)
{
    DWORD   len;
    HGLOBAL h;
    BYTE   *img, *dst;

    h = pak_load(g_name_title, &len, 0);
    img = mem_lock(h);
    dst = (BYTE *)mem_lock(g_back_buffer) + 0x428;
    lf2_decode(dst, g_pal_cur, img, 640, 480, 0, 0, 0, 124, 1);
    mem_unlock(g_back_buffer);
    handle_free(&h);
}

CTX(3, 4, cg_load_h)


// FUNCTION 0x40FF70
void cg_load_h(WORD id)
{
    DWORD   len;
    HGLOBAL h;
    char    name[32];

    chr_pal_lock(0);
    g_chr_pal_slot[0] = g_chr_pal_slot[1] = -1;
    g_state.vars[201] = 0;
    g_state.bg_shown = 0xFF;
    bg_free();
    g_state.cg_v = 0xFF;
    if (g_state.cg_h == (BYTE)id)
        return;
    g_state.cg_h = (BYTE)id;
    g_state.color_filter = 0;
    fill_buffer(g_back_buffer);
    if (id) {
        str_format(name, g_name_cg_h, id);
        h = pak_load(name, &len, 0);
        lf2_draw(g_back_buffer, h, 0, 0, 0);
        handle_free(&h);
    }
    pal_copy_range(g_pal_base, g_pal_cur, 0, 220);
    if (g_state.vars[142]) {
        pal_apply_filter(g_state.vars[142], 0);
        g_state.vars[142] = 0;
    }
    if (g_game_mode == 4) {
        album_add(0);
        album_save();
    }
}


// FUNCTION 0x410090
void cg_load_v(WORD id)
{
    DWORD   len;
    HGLOBAL h;
    char    name[32];
    int     i;

    chr_pal_lock(0);
    g_chr_pal_slot[0] = g_chr_pal_slot[1] = -1;
    g_state.vars[201] = 0;
    g_state.bg_shown = 0xFF;
    bg_free();
    g_state.cg_h = 0xFF;
    if (g_state.cg_v == (BYTE)id)
        return;
    g_state.cg_v = (BYTE)id;
    g_state.color_filter = 0;
    fill_buffer(g_back_buffer);
    if (id) {
        if (id >= 0x80 && id <= 0x86) {
            str_format(name, g_name_cg_v, 0x80);
        } else {
            if (g_game_mode == 4 && (id == 0x11 || id == 0x12))
                id = (g_state.vars[1] & 1) ? 0x12 : 0x11;
            str_format(name, g_name_cg_v, id);
        }
        h = pak_load(name, &len, 0);
        lf2_draw(g_back_buffer, h, 0, 0, 0);
        handle_free(&h);
        if (id >= 0x80 && id <= 0x86) {
            for (i = 0; i < 7; i++)
                pal_set_entry(&g_pal_cur[210 + i], g_v80_pal[id - 0x80][i * 3 + 2],
                              g_v80_pal[id - 0x80][i * 3 + 1], g_v80_pal[id - 0x80][i * 3]);
        }
        if (g_game_mode == 4) {
            album_add(0);
            album_save();
        }
    }
    pal_copy_range(g_pal_base, g_pal_cur, 0, 220);
    if (g_state.vars[142]) {
        pal_apply_filter(g_state.vars[142], 0);
        g_state.vars[142] = 0;
    }
}


// FUNCTION 0x421560
void chr_load(BYTE slot, WORD id)
{
    HGLOBAL h;
    DWORD   len;
    Lf2Header info;
    char    name[256];
    int     base, found;
    WORD    group, n;
    short   x;

    if ((BYTE)id == 0xFF)
        return;
    group = id & 0xFF00;
    found = 0;
    if (g_chr_pal_slot[0] != -1 && g_chr_pal_slot[0] == group) {
        base = 0;
        found = 1;
        g_chr_pal_slot[0] = group;
    }
    if (!found && g_chr_pal_slot[1] != -1 && g_chr_pal_slot[1] == group) {
        base = 48;
        found = 1;
        g_chr_pal_slot[1] = group;
    }
    if (!found && group == g_chr_pal_locked[0] && g_chr_pal_slot[0] == -1) {
        base = 0;
        found = 1;
        g_chr_pal_slot[0] = group;
    }
    if (!found && group == g_chr_pal_locked[1] && g_chr_pal_slot[1] == -1) {
        base = 48;
        found = 1;
        g_chr_pal_slot[1] = group;
    }
    if (!found && g_chr_pal_locked[0] == -1 && g_chr_pal_slot[0] == -1) {
        base = 0;
        found = 1;
        g_chr_pal_slot[0] = group;
    }
    if (!found && g_chr_pal_locked[1] == -1 && g_chr_pal_slot[1] == -1) {
        base = 48;
        found = 1;
        g_chr_pal_slot[1] = group;
    }
    if (!found && g_chr_pal_slot[0] == -1) {
        base = 0;
        found = 1;
        g_chr_pal_slot[0] = group;
    }
    if (!found && g_chr_pal_slot[1] == -1) {
        base = 48;
        found = 1;
        g_chr_pal_slot[1] = group;
    }
    if (!found)
        return;
    n = id;
    if (group == 0) {
        if (g_state.vars[1] & 1)
            n |= 0x80;
        else
            n &= ~0x80;
        n |= 0x100;
    }
    str_format(name, g_name_chr, n);
    h = pak_load(name, &len, 0);
    lf2_read_header(h, &info);
    x = g_chr_pos_x[slot % 3];
    if ((WORD)x + info.x + info.width > 640)
        x = 640 - info.x - info.width;
    lf2_draw(g_back_buffer, h, x, 0, base + 124);
    handle_free(&h);
    chr_palette(&g_pal_cur[base + 124], id >> 8);
    pal_copy_range(g_pal_base, g_pal_cur, base + 124, 48);
    if (g_state.color_filter)
        pal_apply_filter(g_state.color_filter, 0);
    g_state.chr_id[slot] = id;
    g_state.chr_order[slot] = 0xFFFF;
    chr_compact_order();
    g_state.chr_order[slot] = 5;
}

CTX(6, 1, chr_compact_order)


// FUNCTION 0x421800
void chr_compact_order(void)
{
    DWORD i;
    DWORD j;
    DWORD n;
    DWORD k;

    n = 0;
    for (j = 0; j < 6; j++) {
        if (g_state.chr_order[j] != 0xFFFF)
            n++;
    }
    if (n == 0)
        return;
    for (i = 0; i < n; i++) {
        for (;;) {
            k = 0;
            for (j = 0; j < 6; j++) {
                if (g_state.chr_order[j] == (WORD)i)
                    k++;
            }
            if (k)
                break;
            for (j = 0; j < 6; j++) {
                if (g_state.chr_order[j] > (WORD)i && g_state.chr_order[j] != 0xFFFF)
                    g_state.chr_order[j]--;
            }
        }
    }
}


// FUNCTION 0x421870
void chr_pal_gc(void)
{
    int i, j, used;

    for (i = 0; i < 2; i++) {
        if (g_chr_pal_slot[i] == -1)
            continue;
        used = 0;
        for (j = 0; j < 6; j++) {
            if ((g_state.chr_id[j] & 0xFF00) == g_chr_pal_slot[i]) {
                used = 1;
                break;
            }
        }
        if (!used)
            g_chr_pal_slot[i] = -1;
    }
}

CTX(12, 1, chr_palette)


// FUNCTION 0x4218F0
void chr_palette(PALETTEENTRY *dst, int group)
{
    int tone;
    int kind;
    int n;
    int at;
    BYTE *p;
    int i;

    tone = g_state.bg_shown / 50;
    kind = g_state.bg_shown % 50;
    if (kind == 25 || ((kind == 27 || kind == 37 || kind == 28) && tone == 3))
        tone = 0;
    if (group < 0)
        return;
    n = mem_size(g_chr_pal);
    at = (group * 5 + tone) * 144;
    if (n == 0 || at + 144 > n)
        return;
    p = (BYTE *)mem_lock(g_chr_pal) + at;
    for (i = 0; i < 48; i++) {
        dst[i].peBlue = *p++;
        dst[i].peGreen = *p++;
        dst[i].peRed = *p++;
    }
    mem_unlock(g_chr_pal);
}
