/* Hero name entry UI (0x41F840-0x4213E0).
 *
 * Hand-cleaned from src/auto/.
 * Edits four hero name forms in order (family=0, given=1, kana nickname=3,
 * friend-call=2) and derives form 4 (katakana nickname) by shifting hiragana
 * glyphs 64..143 <-> katakana 145..224 by +-81.
 */
#include "lvns3.h"

/* Name entry strings & kanji lookup tables */
extern const BYTE  g_str_confirm_ask[];       /* 0x429370 よろしいですか？ */
extern const BYTE *g_confirm_items[2];        /* 0x4293A0 はい / いいえ */
extern const BYTE  g_str_name_lbl_0[];        /* 0x42AB9D 姓 */
extern const BYTE  g_str_name_lbl_1[];        /* 0x42ABB5 名 */
extern const BYTE  g_str_name_lbl_2[];        /* 0x42ABCD あだ名 */
extern const BYTE  g_str_name_lbl_3[];        /* 0x42ABE5 読み */
extern const BYTE *g_name_prompts[4];         /* 0x42ABF8 prompt per name index */
extern const BYTE *g_name_buttons[4];         /* 0x42AC48 ← / → / 削除 / 元に戻す */
extern const BYTE *g_name_tabs[4];            /* 0x42AC98 かな / 読み / 画数 / 決定 */
extern const BYTE *g_default_names[5];        /* 0x42ACF8 default 6-glyph BE strings */
extern const BYTE  g_kana_table[720];         /* 0x42AD10 360 big-endian kana glyphs */
extern const BYTE  g_reading_headers[120];    /* 0x42AFE0 60 big-endian reading headers */
extern const DWORD g_reading_lens[60];        /* 0x42CDB8 byte lengths per reading */
extern const BYTE *g_reading_ptrs[60];        /* 0x42CE80 kanji lists per reading */
extern const DWORD g_stroke_lens[24];         /* 0x42E488 byte lengths per stroke count */
extern const BYTE *g_stroke_ptrs[24];         /* 0x42E4E8 kanji lists per stroke count */

/* Working grids */
extern WORD        g_name_lower_grid[60];     /* 0x42F540 lower reading grid (3x20) */
extern WORD        g_name_char_grid[8 * 21];  /* 0x42F5C0 main 20x8 grid + arrow col 20 */
extern WORD        g_msg_x;                   /* 0x434E34 */
extern WORD        g_msg_y;                   /* 0x434E36 */

/* Cross-module prototypes */
void    rect_set(RECT *r, int l, int t, int ri, int b);                   /* 0x403A70 */
void    rect_copy(RECT *dst, const RECT *src);                            /* 0x403B40 */
void    buf_fill_rect(HGLOBAL h, int x0, int y0, int x1, int y1, WORD c); /* 0x403B60 */
void    buf_copy_rect(HGLOBAL dst, HGLOBAL src, const RECT *r);           /* 0x403D70 */
void    blit_back_to_front(RECT *dirty);                                  /* 0x404190 */
void    save_update_names(short slot);                                    /* 0x405820 */
void    msg_run(WORD x, WORD y, const BYTE *msg, WORD col, WORD sh, int a, int b); /* 0x4121A0 */
void    text_draw_glyph(WORD x, WORD y, short g, WORD col, WORD sh);      /* 0x414540 */
WORD    menu_run(const BYTE **items, WORD count, const BYTE *enabled,
                 WORD init_cur, WORD allow_cancel, WORD in_choice, WORD auto_move); /* 0x4157D0 */
void    text_clear(void);                                                 /* 0x416690 */
void    str_format(char *dst, const char *fmt, ...);                      /* 0x41DD20 */

/* 0x41FC10: decode 6 big-endian glyph codes from g_default_names[idx] (258 -> 0xFFFF). */
void name_load_default(WORD *dst, int idx)
{
    const BYTE *src = g_default_names[idx];
    int i;

    for (i = 0; i < 6; i++) {
        WORD v = (WORD)((src[i * 2] << 8) | src[i * 2 + 1]);
        dst[i] = (v == 258) ? 0xFFFF : v;
    }
}

/* 0x420ED0: draw the 6 edited glyphs at (176, 24), highlighting index <= cur in 0xE8. */
void name_draw(const WORD *buf, int cur)
{
    int i;
    WORD x = 176;

    for (i = 0; i < 6; i++, x = (WORD)(x + 24)) {
        WORD col = (i <= cur) ? PAL_TEXT_CURSOR : PAL_TEXT_WHITE;
        text_draw_glyph(x, 24, (short)buf[i], col, PAL_TEXT_BLACK);
    }
}

/* 0x421100: draw one 20x8 page of the 360-entry kana grid at (32, 76) with arrows 251/252. */
void name_kana_page(int page)
{
    int idx = page * 20;
    int r, c;

    rect_set(&g_dirty_rect, 0, 76, 639, 304);
    buf_copy_rect(g_front_buffer, g_back_buffer, &g_dirty_rect);
    memset(g_name_char_grid, 0, sizeof g_name_char_grid);

    for (r = 0; r < 8 && idx < 360; r++) {
        for (c = 0; c < 20 && idx < 360; c++, idx++) {
            WORD g = (WORD)((g_kana_table[idx * 2] << 8) | g_kana_table[idx * 2 + 1]);
            g_name_char_grid[r * 21 + c] = g;
            text_draw_glyph((WORD)(32 + c * 28), (WORD)(76 + r * 28),
                            (short)g, PAL_TEXT_WHITE, PAL_TEXT_BLACK);
        }
    }
    if (page > 0) {
        text_draw_glyph(592, 76, 251, PAL_TEXT_WHITE, PAL_TEXT_BLACK);
        g_name_char_grid[20] = 251;
    }
    if (idx < 360) {
        text_draw_glyph(592, 272, 252, PAL_TEXT_WHITE, PAL_TEXT_BLACK);
        g_name_char_grid[7 * 21 + 20] = 252;
    }
}

/* 0x421260: draw one 20x8 page of kanji for reading group `sel`. */
void name_reading_page(int sel, int page)
{
    const BYTE *src = g_reading_ptrs[sel];
    int total = (int)(g_reading_lens[sel] / 2);
    int idx = page * 20;
    int r, c;

    rect_set(&g_dirty_rect, 0, 76, 639, 304);
    buf_copy_rect(g_front_buffer, g_back_buffer, &g_dirty_rect);
    memset(g_name_char_grid, 0, sizeof g_name_char_grid);

    for (r = 0; r < 8 && idx < total; r++) {
        for (c = 0; c < 20 && idx < total; c++, idx++) {
            WORD g = (WORD)((src[idx * 2] << 8) | src[idx * 2 + 1]);
            g_name_char_grid[r * 21 + c] = g;
            text_draw_glyph((WORD)(32 + c * 28), (WORD)(76 + r * 28),
                            (short)g, PAL_TEXT_WHITE, PAL_TEXT_BLACK);
        }
    }
    if (page > 0) {
        text_draw_glyph(592, 76, 251, PAL_TEXT_WHITE, PAL_TEXT_BLACK);
        g_name_char_grid[20] = 251;
    }
    if (idx < total) {
        text_draw_glyph(592, 272, 252, PAL_TEXT_WHITE, PAL_TEXT_BLACK);
        g_name_char_grid[7 * 21 + 20] = 252;
    }
}

/* 0x4213E0: draw one 20x8 page of kanji for stroke-count group `sel` (0..23 -> 1..24 strokes). */
void name_stroke_page(int sel, int page)
{
    const BYTE *src = g_stroke_ptrs[sel];
    int total = (int)(g_stroke_lens[sel] / 2);
    int idx = page * 20;
    int r, c;

    rect_set(&g_dirty_rect, 0, 76, 639, 304);
    buf_copy_rect(g_front_buffer, g_back_buffer, &g_dirty_rect);
    memset(g_name_char_grid, 0, sizeof g_name_char_grid);

    for (r = 0; r < 8 && idx < total; r++) {
        for (c = 0; c < 20 && idx < total; c++, idx++) {
            WORD g = (WORD)((src[idx * 2] << 8) | src[idx * 2 + 1]);
            g_name_char_grid[r * 21 + c] = g;
            text_draw_glyph((WORD)(32 + c * 28), (WORD)(76 + r * 28),
                            (short)g, PAL_TEXT_WHITE, PAL_TEXT_BLACK);
        }
    }
    if (page > 0) {
        text_draw_glyph(592, 76, 251, PAL_TEXT_WHITE, PAL_TEXT_BLACK);
        g_name_char_grid[20] = 251;
    }
    if (idx < total) {
        text_draw_glyph(592, 272, 252, PAL_TEXT_WHITE, PAL_TEXT_BLACK);
        g_name_char_grid[7 * 21 + 20] = 252;
    }
}

/* 0x420F20: draw the lower selector strip at y=326 (mode 0 = kana, 1 = reading, 2 = strokes)
 * and fill the main character grid. */
void name_lower(int mode, int sel, int page)
{
    int r, c;

    rect_set(&g_dirty_rect, 0, 326, 639, 428);
    buf_copy_rect(g_front_buffer, g_back_buffer, &g_dirty_rect);

    if (mode == 0) {
        name_kana_page(page);
        return;
    }

    buf_fill_rect(g_front_buffer, 18, 422, 625, 425, PAL_TEXT_BLACK);
    buf_fill_rect(g_front_buffer, 16, 420, 623, 423, PAL_TEXT_WHITE);

    if (mode == 1) {
        int idx = 0;
        for (r = 0; r < 3; r++) {
            for (c = 0; c < 20; c++, idx++) {
                WORD g = (WORD)((g_reading_headers[idx * 2] << 8) | g_reading_headers[idx * 2 + 1]);
                g_name_lower_grid[idx] = g;
                text_draw_glyph((WORD)(32 + c * 28), (WORD)(326 + r * 28),
                                (short)g, PAL_TEXT_WHITE, PAL_TEXT_BLACK);
            }
        }
        name_reading_page(sel, page);
    } else if (mode == 2) {
        int num = 1;
        char buf[20];
        for (r = 0; r < 3; r++) {
            for (c = 0; c < 8; c++, num++) {
                str_format(buf, "%c%c%!2d%c", 182, 0, num, 175);
                msg_run((WORD)(32 + c * 72), (WORD)(326 + r * 28),
                        (const BYTE *)buf, PAL_TEXT_WHITE, PAL_TEXT_BLACK, 0, 0);
            }
        }
        name_stroke_page(sel, page);
    }
}

/* Helper: hit-test mouse (g_mouse_x, g_mouse_y) against a logical 640x480 RECT. */
static int hit_rect(const RECT *rc)
{
    int l = (int)(rc->left   * g_client_w) / g_fb_width;
    int r = (int)(rc->right  * g_client_w) / g_fb_width;
    int t = (int)(rc->top    * g_client_h) / g_fb_height;
    int b = (int)(rc->bottom * g_client_h) / g_fb_height;
    return (int)g_mouse_x >= l && (int)g_mouse_x <= r &&
           (int)g_mouse_y >= t && (int)g_mouse_y <= b;
}

/* 0x41FC60: interactive editor for a single 6-character name.
 * `kana_only` hides the 読み/画数 tabs. Returns 1 if 決定 was clicked, 0 on right-click. */
int name_input(WORD *name_io, int name_idx, int kana_only)
{
    WORD buf[6];
    RECT name_rc, grid_rc, btn_rc[4], tab_rc[4];
    int cur = 0, mode = 0, sel = 0, page = 0;
    int hov_btn = -1, hov_tab = -1, hov_low = -1, hov_grid = -1;
    int confirmed = 0;
    DWORD last_key_tick;
    int i;

    for (i = 0; i < 6; i++)
        buf[i] = (name_io[i] == 0xFFFF) ? 258 : name_io[i];

    msg_run(0, 0, g_name_prompts[name_idx], PAL_TEXT_WHITE, PAL_TEXT_BLACK, 0, 0);
    rect_set(&g_dirty_rect, LVNS3_WIDTH, LVNS3_HEIGHT, 0, 0);
    name_draw(buf, 0);
    rect_copy(&name_rc, &g_dirty_rect);

    /* Horizontal divider bars with 2 px drop shadow */
    buf_fill_rect(g_front_buffer, 18,  58, 625,  61, PAL_TEXT_BLACK);
    buf_fill_rect(g_front_buffer, 16,  56, 623,  59, PAL_TEXT_WHITE);
    buf_fill_rect(g_front_buffer, 18, 310, 625, 313, PAL_TEXT_BLACK);
    buf_fill_rect(g_front_buffer, 16, 308, 623, 311, PAL_TEXT_WHITE);
    buf_fill_rect(g_front_buffer, 18, 422, 625, 425, PAL_TEXT_BLACK);
    buf_fill_rect(g_front_buffer, 16, 420, 623, 423, PAL_TEXT_WHITE);

    for (i = 0; i < 4; i++) {
        rect_set(&g_dirty_rect, LVNS3_WIDTH, LVNS3_HEIGHT, 0, 0);
        msg_run(0, 0, g_name_buttons[i], PAL_TEXT_WHITE, PAL_TEXT_BLACK, 0, 0);
        rect_copy(&btn_rc[i], &g_dirty_rect);
    }
    for (i = 0; i < 4; i++) {
        if (!kana_only || i == 0 || i == 3) {
            rect_set(&g_dirty_rect, LVNS3_WIDTH, LVNS3_HEIGHT, 0, 0);
            msg_run(0, 0, g_name_tabs[i], PAL_TEXT_WHITE, PAL_TEXT_BLACK, 0, 0);
            rect_copy(&tab_rc[i], &g_dirty_rect);
            if (i == 0)
                text_draw_glyph((WORD)(tab_rc[0].left - 24), (WORD)tab_rc[0].top,
                                250, PAL_TEXT_WHITE, PAL_TEXT_BLACK);
        }
    }

    name_lower(0, 0, 0);
    blit_back_to_front(NULL);
    rect_set(&grid_rc, 0, 76, 639, 304);

    /* Auto-glide cursor to 決定 tab (tab_rc[3]) */
    if (g_auto_cursor && GetFocus() == g_hwnd) {
        WORD tx = (WORD)(tab_rc[3].left + 8);
        WORD ty = (WORD)((tab_rc[3].top + tab_rc[3].bottom) / 2);
        WORD sx = g_mouse_x, sy = g_mouse_y;
        int step;
        for (step = 0; step < 16; step++) {
            int dx = (int)g_mouse_x - (int)(tx * g_client_w) / g_fb_width;
            int dy = (int)g_mouse_y - (int)(ty * g_client_h) / g_fb_height;
            if (sx != g_mouse_x || sy != g_mouse_y) break;
            if (dx >= -1 && dx <= 1 && dy >= -1 && dy <= 1) break;
            sx = (WORD)(((int)(tx * g_client_w) / g_fb_width + (int)g_mouse_x) / 2);
            sy = (WORD)(((int)(ty * g_client_h) / g_fb_height + (int)g_mouse_y) / 2);
            cursor_set_pos(sx, sy);
            wait_ticks(1);
        }
        if (step >= 16)
            cursor_set_pos((int)(tx * g_client_w) / g_fb_width,
                           (int)(ty * g_client_h) / g_fb_height);
    }

    last_key_tick = GetTickCount();
    for (;;) {
        int click = 0;
        int nb = -1, nt = -1, ng = -1;

        pump_messages();
        /* Keyboard arrow keys move the mouse cursor 8 px every 10 ms */
        if ((int)(GetTickCount() - last_key_tick) > 10) {
            int nx = g_mouse_x, ny = g_mouse_y;
            last_key_tick = GetTickCount();
            if (g_key_state & INP_UP)    ny = (ny <= 8) ? 0 : ny - 8;
            if (g_key_state & INP_RIGHT) nx = (nx + 8 >= 640) ? 639 : nx + 8;
            if (g_key_state & INP_DOWN)  ny = (ny + 8 >= 480) ? 479 : ny + 8;
            if (g_key_state & INP_LEFT)  nx = (nx <= 8) ? 0 : nx - 8;
            if (nx != (int)g_mouse_x || ny != (int)g_mouse_y)
                cursor_set_pos(nx, ny);
        }

        if (g_input_flags & INP_OK) { input_clear(); click = 1; }
        if (g_input_flags & INP_CANCEL) { confirmed = 0; break; }

        /* 1. Edit buttons (← → 削除 元に戻す) */
        for (i = 0; i < 4; i++) if (hit_rect(&btn_rc[i])) { nb = i; break; }
        if (hov_btn != nb) {
            rect_set(&g_dirty_rect, LVNS3_WIDTH, LVNS3_HEIGHT, 0, 0);
            if (hov_btn >= 0) msg_run(0, 0, g_name_buttons[hov_btn], PAL_TEXT_WHITE, PAL_TEXT_BLACK, 0, 0);
            hov_btn = nb;
            if (hov_btn >= 0) msg_run(0, 0, g_name_buttons[hov_btn], PAL_TEXT_CURSOR, PAL_TEXT_BLACK, 0, 0);
            blit_back_to_front(&g_dirty_rect);
        }
        if (nb >= 0 && click) {
            int dirty = 0;
            if (nb == 0 && cur > 0) { cur--; dirty = 1; }
            else if (nb == 1 && cur < 5 && buf[cur] != 258) { cur++; dirty = 1; }
            else if (nb == 2 && buf[cur] != 258) {
                buf_copy_rect(g_front_buffer, g_back_buffer, &name_rc);
                for (i = cur; i < 5; i++) buf[i] = buf[i + 1];
                buf[5] = 258;
                dirty = 1;
            } else if (nb == 3) {
                const BYTE *def = g_default_names[name_idx];
                buf_copy_rect(g_front_buffer, g_back_buffer, &name_rc);
                for (i = 0; i < 6; i++) buf[i] = (WORD)((def[i * 2] << 8) | def[i * 2 + 1]);
                cur = 0;
                dirty = 1;
            }
            if (dirty) {
                rect_set(&g_dirty_rect, LVNS3_WIDTH, LVNS3_HEIGHT, 0, 0);
                name_draw(buf, cur);
                blit_back_to_front(&g_dirty_rect);
            }
        }

        /* 2. Mode tabs (かな / 読み / 画数 / 決定) */
        for (i = 0; i < 4; i++) {
            if ((!kana_only || i == 0 || i == 3) && hit_rect(&tab_rc[i])) { nt = i; break; }
        }
        if (hov_tab != nt) {
            rect_set(&g_dirty_rect, LVNS3_WIDTH, LVNS3_HEIGHT, 0, 0);
            if (hov_tab >= 0) msg_run(0, 0, g_name_tabs[hov_tab], PAL_TEXT_WHITE, PAL_TEXT_BLACK, 0, 0);
            hov_tab = nt;
            if (hov_tab >= 0) msg_run(0, 0, g_name_tabs[hov_tab], PAL_TEXT_CURSOR, PAL_TEXT_BLACK, 0, 0);
            blit_back_to_front(&g_dirty_rect);
        }
        if (nt >= 0 && click) {
            if (nt == 3) {
                if (buf[0] != 258) { confirmed = 1; break; }
            } else {
                rect_set(&g_dirty_rect, tab_rc[mode].left - 24, tab_rc[mode].top,
                         tab_rc[mode].left - 1, tab_rc[mode].bottom);
                buf_copy_rect(g_front_buffer, g_back_buffer, &g_dirty_rect);
                mode = nt;
                text_draw_glyph((WORD)(tab_rc[mode].left - 24), (WORD)tab_rc[mode].top,
                                250, PAL_TEXT_WHITE, PAL_TEXT_BLACK);
                blit_back_to_front(&g_dirty_rect);
                page = 0; sel = 0; hov_low = -1;
                name_lower(mode, 0, 0);
                blit_back_to_front(NULL);
            }
        }

        /* 3. Lower reading / stroke selector strip */
        if (mode == 1) {
            int nl = -1;
            int mx = (int)(g_mouse_x * g_fb_width) / g_client_w;
            int my = (int)(g_mouse_y * g_fb_height) / g_client_h;
            if (mx >= 32 && mx < 592 && my >= 326 && my < 410 &&
                (mx - 32) % 28 < 24 && (my - 326) % 28 < 24)
                nl = ((my - 326) / 28) * 20 + (mx - 32) / 28;
            if (hov_low != nl) {
                rect_set(&g_dirty_rect, LVNS3_WIDTH, LVNS3_HEIGHT, 0, 0);
                if (hov_low >= 0)
                    text_draw_glyph((WORD)(32 + (hov_low % 20) * 28), (WORD)(326 + (hov_low / 20) * 28),
                                    (short)g_name_lower_grid[hov_low], PAL_TEXT_WHITE, PAL_TEXT_BLACK);
                hov_low = nl;
                if (hov_low >= 0)
                    text_draw_glyph((WORD)(32 + (hov_low % 20) * 28), (WORD)(326 + (hov_low / 20) * 28),
                                    (short)g_name_lower_grid[hov_low], PAL_TEXT_CURSOR, PAL_TEXT_BLACK);
                blit_back_to_front(&g_dirty_rect);
            }
            if (nl >= 0 && click && g_name_lower_grid[nl] && sel != nl) {
                sel = nl; page = 0;
                name_reading_page(sel, 0);
                blit_back_to_front(&g_dirty_rect);
            }
        } else if (mode == 2) {
            int nl = -1;
            int mx = (int)(g_mouse_x * g_fb_width) / g_client_w;
            int my = (int)(g_mouse_y * g_fb_height) / g_client_h;
            if (mx >= 32 && mx < 608 && my >= 326 && my < 410 &&
                (mx - 32) % 72 < 48 && (my - 326) % 28 < 24)
                nl = ((my - 326) / 28) * 8 + (mx - 32) / 72;
            if (hov_low != nl) {
                char sbuf[20];
                rect_set(&g_dirty_rect, LVNS3_WIDTH, LVNS3_HEIGHT, 0, 0);
                if (hov_low >= 0) {
                    str_format(sbuf, "%c%c%!2d%c", 182, 0, hov_low + 1, 175);
                    msg_run((WORD)(32 + (hov_low & 7) * 72), (WORD)(326 + (hov_low >> 3) * 28),
                            (const BYTE *)sbuf, PAL_TEXT_WHITE, PAL_TEXT_BLACK, 0, 0);
                }
                hov_low = nl;
                if (hov_low >= 0) {
                    str_format(sbuf, "%c%c%!2d%c", 182, 0, hov_low + 1, 175);
                    msg_run((WORD)(32 + (hov_low & 7) * 72), (WORD)(326 + (hov_low >> 3) * 28),
                            (const BYTE *)sbuf, PAL_TEXT_CURSOR, PAL_TEXT_BLACK, 0, 0);
                }
                blit_back_to_front(&g_dirty_rect);
            }
            if (nl >= 0 && click && sel != nl) {
                sel = nl; page = 0;
                name_stroke_page(sel, 0);
                blit_back_to_front(&g_dirty_rect);
            }
        }

        /* 4. Main 21x8 character grid (col 20 holds page arrows 251/252) */
        {
            int mx = (int)(g_mouse_x * g_fb_width) / g_client_w;
            int my = (int)(g_mouse_y * g_fb_height) / g_client_h;
            if (mx >= 32 && mx < 620 && my >= 76 && my < 300 &&
                (mx - 32) % 28 < 24 && (my - 76) % 28 < 24)
                ng = ((my - 76) / 28) * 21 + (mx - 32) / 28;
        }
        if (hov_grid != ng) {
            rect_set(&g_dirty_rect, LVNS3_WIDTH, LVNS3_HEIGHT, 0, 0);
            if (hov_grid >= 0)
                text_draw_glyph((WORD)(32 + (hov_grid % 21) * 28), (WORD)(76 + (hov_grid / 21) * 28),
                                (short)g_name_char_grid[hov_grid], PAL_TEXT_WHITE, PAL_TEXT_BLACK);
            hov_grid = ng;
            if (hov_grid >= 0)
                text_draw_glyph((WORD)(32 + (hov_grid % 21) * 28), (WORD)(76 + (hov_grid / 21) * 28),
                                (short)g_name_char_grid[hov_grid], PAL_TEXT_CURSOR, PAL_TEXT_BLACK);
            blit_back_to_front(&g_dirty_rect);
        }
        if (ng >= 0 && click) {
            WORD v = g_name_char_grid[ng];
            if (v == 251 || v == 252) {
                buf_copy_rect(g_front_buffer, g_back_buffer, &grid_rc);
                page += (v == 251) ? -1 : 1;
                if (mode == 0)      name_kana_page(page);
                else if (mode == 1) name_reading_page(sel, page);
                else if (mode == 2) name_stroke_page(sel, page);
                blit_back_to_front(&g_dirty_rect);
                hov_grid = -1;
            } else if (v) {
                buf[cur] = v;
                if (cur < 5) cur++;
                buf_copy_rect(g_front_buffer, g_back_buffer, &name_rc);
                name_draw(buf, cur);
                blit_back_to_front(&g_dirty_rect);
            }
        }
    }

    if (confirmed) {
        for (i = 0; i < 6; i++)
            name_io[i] = (buf[i] == 258) ? 0xFFFF : buf[i];
    }
    return confirmed;
}

/* 0x41F840: top-level hero name entry (4 steps -> summary + はい/いいえ -> save). */
void name_entry(void)
{
    static const BYTE yn_en[2] = { 1, 1 };
    WORD work[4][6];
    int i, done;

    ShowCursor(TRUE);
    for (;;) {
        memcpy(work[0], g_hero_names[0], 12);
        memcpy(work[1], g_hero_names[1], 12);
        memcpy(work[2], g_hero_names[2], 12);
        memcpy(work[3], g_hero_names[3], 12);
        done = 0;

        while (!done) {
            text_clear();
            if (!name_input(work[0], 0, 0)) break;
            while (!done) {
                text_clear();
                if (!name_input(work[1], 1, 0)) break;
                while (!done) {
                    text_clear();
                    if (!name_input(work[3], 3, 1)) break;
                    text_clear();
                    if (name_input(work[2], 2, 0)) done = 1;
                }
            }
        }

        text_clear();
        if (!done)
            break;

        msg_run(176,  90, g_str_name_lbl_0, PAL_TEXT_WHITE, PAL_TEXT_BLACK, 0, 0);
        msg_run(176, 130, g_str_name_lbl_1, PAL_TEXT_WHITE, PAL_TEXT_BLACK, 0, 0);
        msg_run(176, 170, g_str_name_lbl_3, PAL_TEXT_WHITE, PAL_TEXT_BLACK, 0, 0);
        msg_run(176, 210, g_str_name_lbl_2, PAL_TEXT_WHITE, PAL_TEXT_BLACK, 0, 0);
        for (i = 0; i < 6; i++) {
            WORD x = (WORD)(320 + i * 24);
            if (work[0][i] != 0xFFFF) text_draw_glyph(x,  90, (short)work[0][i], PAL_TEXT_WHITE, PAL_TEXT_BLACK);
            if (work[1][i] != 0xFFFF) text_draw_glyph(x, 130, (short)work[1][i], PAL_TEXT_WHITE, PAL_TEXT_BLACK);
            if (work[3][i] != 0xFFFF) text_draw_glyph(x, 170, (short)work[3][i], PAL_TEXT_WHITE, PAL_TEXT_BLACK);
            if (work[2][i] != 0xFFFF) text_draw_glyph(x, 210, (short)work[2][i], PAL_TEXT_WHITE, PAL_TEXT_BLACK);
        }
        msg_run(224, 280, g_str_confirm_ask, PAL_TEXT_WHITE, PAL_TEXT_BLACK, 0, 0);
        blit_back_to_front(&g_dirty_rect);

        g_msg_x = 272;
        g_msg_y = (WORD)(g_msg_y + 8);
        if (menu_run(g_confirm_items, 2, yn_en, 1, 0, 0, 1) == 0) {
            WORD *prev_names = (WORD *)(g_gs_prev + 0xB4);
            WORD *save_names = (WORD *)(g_gs_save + 0xB4);
            for (i = 0; i < 6; i++) {
                WORD k = work[3][i];
                if (k >= 64 && k <= 143)       k = (WORD)(k + 81);
                else if (k >= 145 && k <= 224) k = (WORD)(k - 81);

                g_hero_names[0][i] = prev_names[ 0 + i] = save_names[ 0 + i] = work[0][i];
                g_hero_names[1][i] = prev_names[ 6 + i] = save_names[ 6 + i] = work[1][i];
                g_hero_names[2][i] = prev_names[12 + i] = save_names[12 + i] = work[2][i];
                g_hero_names[3][i] = prev_names[18 + i] = save_names[18 + i] = work[3][i];
                g_hero_names[4][i] = prev_names[24 + i] = save_names[24 + i] = k;
            }
            break;
        }
    }

    text_clear();
    ShowCursor(FALSE);
    if (g_save_slot < 5)
        save_update_names(g_save_slot);
}
