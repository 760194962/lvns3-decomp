/* Name entry: typing one name with the mouse */
#include "match.h"

CTX(0, 6, g)

// SYMBOL 0x42ABF8 g_name_prompts
// SYMBOL 0x42AC48 g_name_buttons
// SYMBOL 0x42AC98 g_name_tabs
// SYMBOL 0x42F5C0 g_name_grid
// SYMBOL 0x42F540 g_name_lower_grid

void    buf_copy_rect(HGLOBAL dst, HGLOBAL src, RECT *r);
void    input_clear(void);
extern BYTE g_key_state;
extern BYTE *g_name_buttons[4];
extern WORD g_auto_cursor;
void    name_lower(int mode, int sel, int page);
CTX(1, 8, g0)
extern volatile WORD g_client_h;
CTX(1, 4, g1)
extern WORD g_mouse_x;
extern HWND g_hwnd;
extern WORD g_fb_width;
extern WORD g_fb_height;
CTX(1, 8, g2)
extern WORD g_mouse_y;
CTX(1, 4, g3)
void    rect_set(RECT *r, int left, int top, int right, int bottom);
void    name_stroke_page(int sel, int page);
void    name_draw(short *name, int cur);

void    rect_copy(RECT *dst, RECT *src);
extern BYTE *g_default_names[4];
extern short g_name_lower_grid[60];
extern BYTE *g_name_tabs[4];
void    text_draw_glyph(short x, short y, short g, short fg, short shadow);
extern short g_name_grid[8 * 21];
extern BYTE *g_name_prompts[4];
void    wait_ticks(short n);
void    cursor_set_pos(short x, short y);
void    name_reading_page(int sel, int page);
void    blit_back_to_front(RECT *r);
CTX(2, 5, g4)
extern volatile WORD g_client_w;
CTX(0, 7, g5)
void    buf_fill_rect(HGLOBAL h, short x0, short y0, short x1, short y1, WORD colour);
BYTE   *msg_run(WORD x, WORD y, BYTE *p, WORD fg, WORD shadow, int a, int b);
int     str_format(char *buf, char *fmt, ...);
void    name_kana_page(int page);

CTX(6, 7, name_input)
// FUNCTION 0x41FC60
int name_input(WORD *name, int which, int kana_only)
{
    /* The CTX counts give each variable the number it needs: the compiler
     * breaks ties between registers by that number modulo 32. */
    CTX(2, 3, v0)
    int tab;
    RECT button_rc[4];
    CTX(3, 1, v1)
    int mode;
    CTX(2, 3, v2)
    short key_y;
    CTX(2, 0, v3)
    int j;
    CTX(1, 5, v4)
    int cur;
    RECT tab_rc[4];
    CTX(2, 8, v5)
    int sel;
    CTX(1, 6, v6)
    int c;
    CTX(2, 3, v7)
    short y;
    short buf[6];
    int unused_1;               /* only their size counts */
    int unused_0;
    RECT name_rc;
    CTX(0, 1, v8)
    int click;
    CTX(2, 4, v9)
    short key_x;
    CTX(2, 3, v10)
    int i;
    CTX(0, 8, v11)
    short x;
    CTX(2, 1, v12)
    short over;
    CTX(2, 6, v13)
    int page;
    CTX(0, 1, v14)
    int m;
    RECT grid_rc;
    CTX(2, 0, v15)
    int low;
    char text[20];
    CTX(1, 6, v16)
    int cell;
    CTX(2, 4, v17)
    short over_button;
    CTX(1, 3, v18)
    int button;

    for (i = 0; i < 6; i++) {
        c = name[i];
        if (c == 0xFFFF)
            c = 0x102;
        buf[i] = c;
    }
    cur = 0;
    msg_run(0, 0, g_name_prompts[which], 229, 228, 0, 0);
    rect_set(&g_dirty_rect, 640, 480, 0, 0);
    name_draw(buf, 0);
    rect_copy(&name_rc, &g_dirty_rect);
    buf_fill_rect(g_front_buffer, 18, 58, 625, 61, 228);
    buf_fill_rect(g_front_buffer, 16, 56, 623, 59, 229);
    buf_fill_rect(g_front_buffer, 18, 310, 625, 313, 228);
    buf_fill_rect(g_front_buffer, 16, 308, 623, 311, 229);
    buf_fill_rect(g_front_buffer, 18, 422, 625, 425, 228);
    buf_fill_rect(g_front_buffer, 16, 420, 623, 423, 229);
    mode = 0;
    cell = low = tab = button = -1;
    for (i = 0; i < 4; i++) {
        rect_set(&g_dirty_rect, 640, 480, 0, 0);
        msg_run(0, 0, g_name_buttons[i], 229, 228, 0, 0);
        rect_copy(&button_rc[i], &g_dirty_rect);
    }
    for (i = 0; i < 4; i++) {
        if (!kana_only || i == 0 || i == 3) {
            rect_set(&g_dirty_rect, 640, 480, 0, 0);
            msg_run(0, 0, g_name_tabs[i], 229, 228, 0, 0);
            rect_copy(&tab_rc[i], &g_dirty_rect);
            if (i == 0)
                text_draw_glyph(tab_rc[i].left - 24, tab_rc[i].top, 250, 229, 228);
        }
    }
    sel = 0;
    page = 0;
    name_lower(0, 0, 0);
    blit_back_to_front(NULL);
    rect_set(&grid_rc, 0, 76, 639, 304);
    if (g_auto_cursor && GetFocus() == g_hwnd) {
        CTX(1, 1, v19)
        short ty;
        CTX(0, 1, v20)
        short dy;
        CTX(3, 0, v21)
        short tx;
        CTX(0, 5, v22)
        short dx;
        CTX(0, 7, v23)
        int k;

        x = g_mouse_x;
        y = g_mouse_y;
        tx = tab_rc[3].left + 8;
        ty = (tab_rc[3].top + tab_rc[3].bottom) / 2;
        for (k = 0; k < 16; k++) {
            if (x != g_mouse_x || y != g_mouse_y)
                break;
            dx = tx * g_client_w / g_fb_width;
            dy = ty * g_client_h / g_fb_height;
            if (abs(g_mouse_x - dx) <= 1 && abs(g_mouse_y - dy) <= 1)
                break;
            x = (dx + g_mouse_x) / 2;
            y = (dy + g_mouse_y) / 2;
            cursor_set_pos(x, y);
            wait_ticks(1);
        }
        if (k >= 16)
        {
            dx = tx * g_client_w / g_fb_width;
            dy = ty * g_client_h / g_fb_height;
            cursor_set_pos(dx, dy);
        }
    }
    {
        CTX(2, 4, v24)
        unsigned last_tick;

        last_tick = GetTickCount();
        while (1) {
            pump_messages();
            if (abs(GetTickCount() - last_tick) > 10) {
                last_tick = GetTickCount();
                key_x = g_mouse_x;
                key_y = g_mouse_y;
                if (g_key_state & 1) {
                    if (key_y > 8)
                        key_y = key_y - 8;
                    else
                        key_y = 0;
                }
                if (g_key_state & 2) {
                    key_x = key_x + 8;
                    if (key_x >= 640)
                        key_x = 639;
                }
                if (g_key_state & 4) {
                    key_y = key_y + 8;
                    if (key_y >= 480)
                        key_y = 479;
                }
                if (g_key_state & 8) {
                    if (key_x > 8)
                        key_x = key_x - 8;
                    else
                        key_x = 0;
                }
                if (g_mouse_x != (WORD)key_x || g_mouse_y != (WORD)key_y)
                    cursor_set_pos(key_x, key_y);
            }
            click = 0;
            if (g_input_flags & 0x20) {
                input_clear();
                click = 1;
            }
            if (g_input_flags & 0x10)
                break;
            over_button = -1;
            for (i = 0; i < 4; i++) {
                if (g_client_w * button_rc[i].left / g_fb_width <= g_mouse_x &&
                    g_client_w * button_rc[i].right / g_fb_width >= g_mouse_x &&
                    g_client_h * button_rc[i].top / g_fb_height <= g_mouse_y &&
                    g_client_h * button_rc[i].bottom / g_fb_height >= g_mouse_y) {
                    over_button = i;
                    break;
                }
            }
            if (over_button != button) {
                rect_set(&g_dirty_rect, 640, 480, 0, 0);
                if (button != -1) {
                    msg_run(0, 0, g_name_buttons[button], 229, 228, 0, 0);
                    button = -1;
                }
                if (over_button != -1) {
                    button = over_button;
                    msg_run(0, 0, g_name_buttons[button], 232, 228, 0, 0);
                }
                blit_back_to_front(&g_dirty_rect);
            }
            if (over_button != -1 && click == 1) {
                switch (button) {
                case 0:
                    if (cur > 0) {
                        rect_set(&g_dirty_rect, 640, 480, 0, 0);
                        cur--;
                        name_draw(buf, cur);
                        blit_back_to_front(&g_dirty_rect);
                    }
                    break;
                case 1:
                    if (cur < 5 && buf[cur] != 0x102) {
                        rect_set(&g_dirty_rect, 640, 480, 0, 0);
                        cur++;
                        name_draw(buf, cur);
                        blit_back_to_front(&g_dirty_rect);
                    }
                    break;
                case 2:
                    if (buf[cur] != 0x102) {
                        buf_copy_rect(g_front_buffer, g_back_buffer, &name_rc);
                        for (i = cur; i < 5; i++)
                            buf[i] = buf[i + 1];
                        buf[i] = 0x102;
                        rect_set(&g_dirty_rect, 640, 480, 0, 0);
                        name_draw(buf, cur);
                        blit_back_to_front(&g_dirty_rect);
                    }
                    break;
                case 3:
                    buf_copy_rect(g_front_buffer, g_back_buffer, &name_rc);
                    cur = 0;
                    for (j = 0; j < 6; j++)
                        buf[j] = (g_default_names[which][j * 2] << 8) + g_default_names[which][j * 2 + 1];
                    rect_set(&g_dirty_rect, 640, 480, 0, 0);
                    name_draw(buf, cur);
                    blit_back_to_front(&g_dirty_rect);
                    break;
                }
            }
            over = -1;
            for (j = 0; j < 4; j++) {
                /* tested as a pointer: same instruction, but the compiler sets up
                 * one more temporary, which the register choice further on needs */
                if ((void *)kana_only == NULL || j == 0 || j == 3) {
                    if (g_client_w * tab_rc[j].left / g_fb_width <= g_mouse_x &&
                        g_client_w * tab_rc[j].right / g_fb_width >= g_mouse_x &&
                        tab_rc[j].top * g_client_h / g_fb_height <= g_mouse_y &&
                        g_client_h * tab_rc[j].bottom / g_fb_height >= g_mouse_y) {
                        over = j;
                        break;
                    }
                }
            }
            if (tab != over) {
                rect_set(&g_dirty_rect, 640, 480, 0, 0);
                if (tab != -1) {
                    msg_run(0, 0, g_name_tabs[tab], 229, 228, 0, 0);
                    tab = -1;
                }
                if (over != -1) {
                    tab = over;
                    msg_run(0, 0, g_name_tabs[tab], 232, 228, 0, 0);
                }
                blit_back_to_front(&g_dirty_rect);
            }
            if (over != -1 && click == 1) {
                if (tab == 3) {
                    if (buf[0] != 0x102)
                        break;
                } else {
                    rect_set(&g_dirty_rect, tab_rc[mode].left - 24, tab_rc[mode].top, tab_rc[mode].left - 1, tab_rc[mode].bottom);
                    buf_copy_rect(g_front_buffer, g_back_buffer, &g_dirty_rect);
                    mode = tab;
                    text_draw_glyph(tab_rc[mode].left - 24, tab_rc[mode].top, 250, 229, 228);
                    blit_back_to_front(&g_dirty_rect);
                    page = 0;
                    sel = 0;
                    name_lower(tab, 0, 0);
                    blit_back_to_front(NULL);
                }
            }
            if (mode == 1) {
                CTX(2, 2, v25)
                short over_low;
                over_low = -1;
                if (g_client_w * 32 / g_fb_width <= g_mouse_x && g_client_w * 592 / g_fb_width > g_mouse_x &&
                    g_client_h * 326 / g_fb_height <= g_mouse_y && g_client_h * 410 / g_fb_height > g_mouse_y) {
                    x = g_fb_width * g_mouse_x / g_client_w - 32;
                    y = g_fb_height * g_mouse_y / g_client_h - 326;
                    if (x % 28 < 24 && y % 28 < 24)
                        over_low = x / 28 + y / 28 * 20;
                }
                if (low != over_low) {
                    rect_set(&g_dirty_rect, 640, 480, 0, 0);
                    if (low != -1) {
                        x = low % 20 * 28 + 32;
                        y = low / 20 * 28 + 326;
                        text_draw_glyph(x, y, g_name_lower_grid[low], 229, 228);
                        low = -1;
                    }
                    if (over_low != -1) {
                        low = over_low;
                        x = low % 20 * 28 + 32;
                        y = low / 20 * 28 + 326;
                        text_draw_glyph(x, y, g_name_lower_grid[low], 232, 228);
                    }
                    blit_back_to_front(&g_dirty_rect);
                }
                if (over_low != -1 && click == 1 && g_name_lower_grid[low] != 0 && sel != low) {
                    page = 0;
                    sel = low;
                    name_reading_page(sel, 0);
                    blit_back_to_front(&g_dirty_rect);
                }
            } else if (mode == 2) {
                over = -1;
                if (g_client_w * 32 / g_fb_width <= g_mouse_x && g_client_w * 608 / g_fb_width > g_mouse_x &&
                    g_client_h * 326 / g_fb_height <= g_mouse_y && g_client_h * 410 / g_fb_height > g_mouse_y) {
                    x = g_fb_width * g_mouse_x / g_client_w - 32;
                    y = g_fb_height * g_mouse_y / g_client_h - 326;
                    if (x % 72 < 48 && y % 28 < 24)
                        over = y / 28 * 8 + x / 72;
                }
                if (low != over) {
                    rect_set(&g_dirty_rect, 640, 480, 0, 0);
                    if (low != -1) {
                        x = low % 8 * 72 + 32;
                        y = low / 8 * 28 + 326;
                        str_format(text, "%c%c%!2d%c", 0xB6, 0, low + 1, 0xAF);
                        msg_run(x, y, (BYTE *)text, 229, 228, 0, 0);
                        low = -1;
                    }
                    if (over != -1) {
                        low = over;
                        x = low % 8 * 72 + 32;
                        y = low / 8 * 28 + 326;
                        str_format(text, "%c%c%!2d%c", 0xB6, 0, low + 1, 0xAF);
                        msg_run(x, y, (BYTE *)text, 232, 228, 0, 0);
                    }
                    blit_back_to_front(&g_dirty_rect);
                }
                if (over != -1 && click == 1 && sel != low) {
                    sel = low;
                    page = 0;
                    name_stroke_page(sel, 0);
                    blit_back_to_front(&g_dirty_rect);
                }
            }
            {
                CTX(1, 7, v26)
                int glyph;

                over = -1;
                if (g_client_w * 32 / g_fb_width <= g_mouse_x && g_client_w * 620 / g_fb_width > g_mouse_x &&
                    g_client_h * 76 / g_fb_height <= g_mouse_y && g_client_h * 300 / g_fb_height > g_mouse_y) {
                    x = g_fb_width * g_mouse_x / g_client_w - 32;
                    y = g_fb_height * g_mouse_y / g_client_h - 76;
                    if (x % 28 < 24 && y % 28 < 24)
                        over = y / 28 * 21 + x / 28;
                }
                if (cell != over) {
                    rect_set(&g_dirty_rect, 640, 480, 0, 0);
                    if (cell != -1) {
                        x = cell % 21 * 28 + 32;
                        y = cell / 21 * 28 + 76;
                        text_draw_glyph(x, y, g_name_grid[cell], 229, 228);
                        cell = -1;
                    }
                    if (over != -1) {
                        cell = over;
                        x = cell % 21 * 28 + 32;
                        y = cell / 21 * 28 + 76;
                        text_draw_glyph(x, y, g_name_grid[cell], 232, 228);
                    }
                    blit_back_to_front(&g_dirty_rect);
                }
                if (over != -1 && click == 1) {
                    glyph = g_name_grid[over];
                    if (glyph == 251) {
                        buf_copy_rect(g_front_buffer, g_back_buffer, &grid_rc);
                        page--;
                        switch (mode) {
                        case 0:
                            name_kana_page(page);
                            break;
                        case 1:
                            name_reading_page(sel, page);
                            break;
                        case 2:
                            name_stroke_page(sel, page);
                            break;
                        }
                        blit_back_to_front(&g_dirty_rect);
                        cell = -1;
                    } else if (glyph == 252) {
                        buf_copy_rect(g_front_buffer, g_back_buffer, &grid_rc);
                        page++;
                        switch (mode) {
                        case 0:
                            name_kana_page(page);
                            break;
                        case 1:
                            name_reading_page(sel, page);
                            break;
                        case 2:
                            name_stroke_page(sel, page);
                            break;
                        }
                        blit_back_to_front(&g_dirty_rect);
                        cell = -1;
                    } else if (glyph != 0) {
                        buf[cur] = glyph;
                        if (cur < 5)
                            cur++;
                        buf_copy_rect(g_front_buffer, g_back_buffer, &name_rc);
                        name_draw(buf, cur);
                        blit_back_to_front(&g_dirty_rect);
                    }
                }
            }
        }
    }
    if (click) {
        for (m = 0; m < 6; m++) {
            c = buf[m];
            if (c == 0x102)
                c = 0xFFFF;
            name[m] = c;
        }
    }
    return click;
}
