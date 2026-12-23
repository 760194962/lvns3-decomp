/* Name entry: the pages of characters by kana, reading and stroke count */
#include "match.h"

extern WORD g_name_grid[8][21];
extern WORD g_name_lower_grid[60];
extern BYTE g_kana_table[720];
extern int g_stroke_lens[];
extern BYTE g_reading_headers[120];
extern BYTE *g_stroke_ptrs[];
extern BYTE *g_reading_ptrs[];
extern int g_reading_lens[];
// SYMBOL 0x42F5C0 g_name_grid
// SYMBOL 0x42F540 g_name_lower_grid
// SYMBOL 0x42AD10 g_kana_table
// SYMBOL 0x42AFE0 g_reading_headers
// SYMBOL 0x42CE80 g_reading_ptrs
// SYMBOL 0x42CDB8 g_reading_lens
// SYMBOL 0x42E4E8 g_stroke_ptrs
// SYMBOL 0x42E488 g_stroke_lens

void    rect_set(RECT *r, int left, int top, int right, int bottom);
void    buf_copy_rect(HGLOBAL dst, HGLOBAL src, RECT *r);
void    buf_fill_rect(HGLOBAL h, short x0, short y0, short x1, short y1, WORD colour);
void    text_draw_glyph(short x, short y, short g, short fg, short shadow);
int     str_format(char *buf, char *fmt, ...);
BYTE   *msg_run(WORD x, WORD y, BYTE *p, WORD fg, WORD shadow, int a, int b);

void    name_kana_page(int page);
void    name_reading_page(int sel, int page);
void    name_stroke_page(int sel, int page);

CTX(12, 8, name_lower)

CTX(0, 5, name_lower)

CTX(1, 0, name_lower)

CTX(5, 6, name_lower)

CTX(1, 2, name_lower)


// FUNCTION 0x420F20
void name_lower(int mode, int sel, int page)
{
    int col;
    int r;
    int row;
    WORD g;
    short n;
    int i;
    char buf[20];
    int c;

    rect_set(&g_dirty_rect, 0, 326, 639, 428);
    buf_copy_rect(g_front_buffer, g_back_buffer, &g_dirty_rect);
    if (mode) {
        buf_fill_rect(g_front_buffer, 18, 422, 625, 425, 228);
        buf_fill_rect(g_front_buffer, 16, 420, 623, 423, 229);
    }
    if (mode == 0) {
        name_kana_page(page);
    } else if (mode == 1) {
        i = 0;
        for (r = 0; r < 3; r++) {
            for (c = 0; c < 20; c++) {
                g = (g_reading_headers[i] << 8) + g_reading_headers[i + 1];
                text_draw_glyph(32 + c * 28, 326 + r * 28, g, 229, 228);
                g_name_lower_grid[i / 2] = g;
                i += 2;
            }
        }
        name_reading_page(sel, page);
    } else if (mode == 2) {
        n = 1;
        for (row = 0; row < 3; row++) {
            for (col = 0; col < 8; col++) {
                str_format(buf, "%c%c%!2d%c", 182, 0, n, 175);
                n++;
                msg_run(32 + col * 72, 326 + row * 28, buf, 229, 228, 0, 0);
            }
        }
        name_stroke_page(sel, page);
    }
}

CTX(3, 2, name_kana_page)

CTX(6, 3, name_kana_page)

CTX(8, 0, name_kana_page)

CTX(5, 1, name_kana_page)


// FUNCTION 0x421100
void name_kana_page(int page)
{
    int i;
    WORD g;
    int r;
    int c;

    rect_set(&g_dirty_rect, 0, 76, 639, 304);
    buf_copy_rect(g_front_buffer, g_back_buffer, &g_dirty_rect);
    memset(g_name_grid, 0, sizeof(g_name_grid));
    i = page * 20;
    for (r = 0; r < 8; r++) {
        for (c = 0; c < 20; c++) {
            g = (g_kana_table[i * 2] << 8) + g_kana_table[i * 2 + 1];
            g_name_grid[r][c] = g;
            text_draw_glyph(32 + c * 28, 76 + r * 28, g, 229, 228);
            i++;
            if (i >= 360)
                break;
        }
        if (i >= 360)
            break;
    }
    if (page > 0) {
        text_draw_glyph(592, 76, 251, 229, 228);
        g_name_grid[0][20] = 251;
    }
    if (i < 360) {
        text_draw_glyph(592, 272, 252, 229, 228);
        g_name_grid[7][20] = 252;
    }
}

CTX(9, 6, name_reading_page)

CTX(9, 3, name_reading_page)

CTX(9, 8, name_reading_page)

CTX(4, 9, name_reading_page)

CTX(10, 2, name_reading_page)

CTX(9, 2, name_reading_page)


// FUNCTION 0x421260
void name_reading_page(int sel, int page)
{
    int i;
    WORD g;
    int n;
    BYTE *p;
    int r;
    int c;

    rect_set(&g_dirty_rect, 0, 76, 639, 304);
    buf_copy_rect(g_front_buffer, g_back_buffer, &g_dirty_rect);
    memset(g_name_grid, 0, sizeof(g_name_grid));
    p = g_reading_ptrs[sel];
    n = g_reading_lens[sel] / 2;
    i = page * 20;
    for (r = 0; r < 8; r++) {
        for (c = 0; c < 20; c++) {
            g = (p[i * 2] << 8) + p[i * 2 + 1];
            g_name_grid[r][c] = g;
            text_draw_glyph(32 + c * 28, 76 + r * 28, g, 229, 228);
            i++;
            if (n <= i)
                break;
        }
        if (n <= i)
            break;
    }
    if (page > 0) {
        text_draw_glyph(592, 76, 251, 229, 228);
        g_name_grid[0][20] = 251;
    }
    if (n > i) {
        text_draw_glyph(592, 272, 252, 229, 228);
        g_name_grid[7][20] = 252;
    }
}

CTX(9, 4, name_stroke_page)

CTX(13, 4, name_stroke_page)

CTX(10, 8, name_stroke_page)

CTX(9, 9, name_stroke_page)

CTX(10, 4, name_stroke_page)

CTX(9, 6, name_stroke_page)


// FUNCTION 0x4213E0
void name_stroke_page(int sel, int page)
{
    int n;
    BYTE *p;
    int r;
    int i;
    int c;
    WORD g;

    rect_set(&g_dirty_rect, 0, 76, 639, 304);
    buf_copy_rect(g_front_buffer, g_back_buffer, &g_dirty_rect);
    memset(g_name_grid, 0, sizeof(g_name_grid));
    p = g_stroke_ptrs[sel];
    n = g_stroke_lens[sel] / 2;
    i = page * 20;
    for (r = 0; r < 8; r++) {
        for (c = 0; c < 20; c++) {
            g = (p[i * 2] << 8) + p[i * 2 + 1];
            g_name_grid[r][c] = g;
            text_draw_glyph(32 + c * 28, 76 + r * 28, g, 229, 228);
            i++;
            if (i >= n)
                break;
        }
        if (i >= n)
            break;
    }
    if (page > 0) {
        text_draw_glyph(592, 76, 251, 229, 228);
        g_name_grid[0][20] = 251;
    }
    if (i < n) {
        text_draw_glyph(592, 272, 252, 229, 228);
        g_name_grid[7][20] = 252;
    }
}
