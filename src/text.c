/* Text drawing and fonts (0x4147F0, 0x414920, 0x414540).
 *
 * Fonts are 24x24, 1 bpp, 72 bytes a glyph, MSB first. The Leaf font
 * KNJ_ALL.KNJ is in LVNS3DAT.PAK; MKFONT.EXE (run by the installer) makes
 * LVNS3_01..07.KNJ from Windows fonts in the install folder: 1 教科書, 2 明朝,
 * 3 隷書, 4 瑞筆行書, 5 ゴシック, 6 丸ゴシック, 7 ポップ (MKFONT.TXT). The choice
 * is the DWORD under HKCU\Software\Leaf\ToHeart (name at 0x428D8C); 0 or a
 * missing file means KNJ_ALL.
 */
#include "lvns3.h"

extern const char s_font_value[]; /* 0x428D8C registry value name for font choice */

int     file_exists(const char *name);                                    /* 0x40C2B0 */
HGLOBAL file_load(const char *name, DWORD *out_size);                     /* 0x40C110 */
HGLOBAL pak_load(const char *name, DWORD *out_size, int which);           /* 0x40C6B0 */
void    rect_expand(RECT *r, int x0, int y0, int x1, int y1);             /* 0x403A90 */

/* 0x414920: which MKFONT fonts are there (for the font menu) */
void font_scan(void)
{
    char name[32];
    int i;
    for (i = 0; i < 7; i++) {
        wsprintfA(name, "LVNS3_%02d.KNJ", i + 1);
        g_font_present[i] = (BYTE)file_exists(name);
    }
}

/* 0x4147F0: load the chosen font, falling back to KNJ_ALL, and remember the choice */
void font_select(void)
{
    char name[32];
    DWORD n = g_font_choice;
    HKEY key;
    DWORD len = 0;

    if (n) {
        wsprintfA(name, "LVNS3_%02d.KNJ", n);
        if (n > 7 || !file_exists(name))
            n = 0;
    }
    handle_free(&g_font);
    if (n) {
        wsprintfA(name, "LVNS3_%02d.KNJ", n);
        g_font = file_load(name, &len);
    } else {
        g_font = pak_load("KNJ_ALL.KNJ", &len, 0);
    }
    g_font_choice = n;
    if (RegCreateKeyA(HKEY_CURRENT_USER, "Software\\Leaf\\ToHeart", &key) == ERROR_SUCCESS) {
        RegSetValueExA(key, s_font_value, 0, REG_DWORD, (BYTE *)&g_font_choice, 4);
        RegCloseKey(key);
    }
}

/* 0x414540: glyph g (1-based; 0 = just mark the 26x26 box dirty) at (x, y),
 * straight into the FRONT buffer. For every set pixel the shadow goes to
 * (x+2, y+2) and then the pixel itself, scanning rows top to bottom, so the
 * text always ends up over its own shadow. colour / shadow 0xFFFF = none.
 * Off-screen positions (x > 614 or y > 454) are ignored. */
void text_draw_glyph(WORD x, WORD y, short g, WORD colour, WORD shadow)
{
    const BYTE *bits;
    BYTE *pix, *row;
    int r, c;

    if (x > 614 || y > 454)
        return;
    if (g == 0) {
        rect_expand(&g_dirty_rect, (short)x, (short)y, x + 26, y + 26);
        return;
    }
    bits = (const BYTE *)mem_lock(g_font) + (g - 1) * 72;
    pix = (BYTE *)mem_lock(g_front_buffer) + LVNS3_DIB_PIXELS;
    g_front_pixels = pix;
    row = pix + (g_fb_height - (short)y - 1) * g_fb_width + (short)x;   /* bottom-up */
    for (r = 0; r < 24; r++, row -= g_fb_width) {
        for (c = 0; c < 24; c++) {
            if (!(bits[r * 3 + c / 8] & (0x80 >> (c % 8))))
                continue;
            if (shadow != 0xFFFF)
                row[c - 2 * g_fb_width + 2] = (BYTE)shadow;
            if (colour != 0xFFFF)
                row[c] = (BYTE)colour;
        }
    }
    rect_expand(&g_dirty_rect, (short)x, (short)y, x + 26, y + 26);
    mem_unlock(g_front_buffer);
    mem_unlock(g_font);
}
