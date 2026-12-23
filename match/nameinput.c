/* Name entry: typing one name with the mouse */
#include "match.h"

extern volatile WORD g_client_h;
extern volatile WORD g_client_w;
extern BYTE *g_name_tabs[4];
extern WORD g_mouse_x;
extern short g_name_lower_grid[60];
extern WORD g_auto_cursor;
extern BYTE *g_name_buttons[4];
extern WORD g_fb_width;
extern short g_name_grid[8 * 21];
extern WORD g_fb_height;
extern BYTE g_key_state;
extern BYTE *g_name_prompts[4];
extern BYTE *g_default_names[4];
extern HWND g_hwnd;
extern WORD g_mouse_y;
// SYMBOL 0x42ABF8 g_name_prompts
// SYMBOL 0x42AC48 g_name_buttons
// SYMBOL 0x42AC98 g_name_tabs
// SYMBOL 0x42F5C0 g_name_grid
// SYMBOL 0x42F540 g_name_lower_grid

void    rect_set(RECT *r, int left, int top, int right, int bottom);
void    rect_copy(RECT *dst, RECT *src);
void    buf_copy_rect(HGLOBAL dst, HGLOBAL src, RECT *r);
void    buf_fill_rect(HGLOBAL h, short x0, short y0, short x1, short y1, WORD colour);
void    text_draw_glyph(short x, short y, short g, short fg, short shadow);
int     str_format(char *buf, char *fmt, ...);
BYTE   *msg_run(WORD x, WORD y, BYTE *p, WORD fg, WORD shadow, int a, int b);
void    blit_back_to_front(RECT *r);
void    input_clear(void);
void    cursor_set_pos(short x, short y);
void    wait_ticks(short n);
void    name_draw(short *name, int cur);
void    name_lower(int mode, int sel, int page);
void    name_kana_page(int page);
void    name_reading_page(int sel, int page);
void    name_stroke_page(int sel, int page);

CTX(13, 9, name_input)

CTX(2, 4, name_input)

CTX(8, 9, name_input)

CTX(8, 1, name_input)


// FUNCTION 0x41FC60
int name_input(WORD *name, int which, int kana_only)
{
    int low;
    int button;
    int page;
    int click;
    int tab;
    char text[20];
    short n;
    short buf[6];
    int i;
    int cell;
    int sel;
    RECT button_rc[4];
    int cur;
    RECT tab_rc[4];
    int mode;
    short y;
    RECT grid_rc;
    RECT name_rc;
    int c;
    short x;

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
        short tx, ty, mx, my, dx, dy;

        mx = g_mouse_x;
        my = g_mouse_y;
        tx = tab_rc[3].left + 8;
        ty = (tab_rc[3].top + tab_rc[3].bottom) / 2;
        for (i = 0; i < 16; i++) {
            if (mx != g_mouse_x || my != g_mouse_y)
                break;
            dx = tx * g_client_w / g_fb_width;
            dy = ty * g_client_h / g_fb_height;
            if (abs(g_mouse_x - dx) <= 1 && abs(g_mouse_y - dy) <= 1)
                break;
            mx = (dx + g_mouse_x) / 2;
            my = (dy + g_mouse_y) / 2;
            cursor_set_pos(mx, my);
            wait_ticks(1);
        }
        if (i >= 16)
        {
            dx = tx * g_client_w / g_fb_width;
            dy = ty * g_client_h / g_fb_height;
            cursor_set_pos(dx, dy);
        }
    }
    {
        DWORD t0;
        short mx, my;

        t0 = GetTickCount();
        while (1) {
            pump_messages();
            if (abs(GetTickCount() - t0) > 10) {
                t0 = GetTickCount();
                mx = g_mouse_x;
                my = g_mouse_y;
                if (g_key_state & 1) {
                    if (my > 8)
                        my -= 8;
                    else
                        my = 0;
                }
                if (g_key_state & 2) {
                    mx += 8;
                    if (mx >= 640)
                        mx = 639;
                }
                if (g_key_state & 4) {
                    my += 8;
                    if (my >= 480)
                        my = 479;
                }
                if (g_key_state & 8) {
                    if (mx > 8)
                        mx -= 8;
                    else
                        mx = 0;
                }
                if (g_mouse_x != (WORD)mx || g_mouse_y != (WORD)my)
                    cursor_set_pos(mx, my);
            }
            click = 0;
            if (g_input_flags & 0x20) {
                input_clear();
                click = 1;
            }
            if (g_input_flags & 0x10)
                break;
            n = -1;
            for (i = 0; i < 4; i++) {
                if (g_client_w * button_rc[i].left / g_fb_width <= g_mouse_x &&
                    g_client_w * button_rc[i].right / g_fb_width >= g_mouse_x &&
                    g_client_h * button_rc[i].top / g_fb_height <= g_mouse_y &&
                    g_client_h * button_rc[i].bottom / g_fb_height >= g_mouse_y) {
                    n = i;
                    break;
                }
            }
            if (button != n) {
                rect_set(&g_dirty_rect, 640, 480, 0, 0);
                if (button != -1) {
                    msg_run(0, 0, g_name_buttons[button], 229, 228, 0, 0);
                    button = -1;
                }
                if (n != -1) {
                    button = n;
                    msg_run(0, 0, g_name_buttons[button], 232, 228, 0, 0);
                }
                blit_back_to_front(&g_dirty_rect);
            }
            if (n != -1 && click == 1) {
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
                    for (i = 0; i < 6; i++)
                        buf[i] = (g_default_names[which][i * 2] << 8) + g_default_names[which][i * 2 + 1];
                    rect_set(&g_dirty_rect, 640, 480, 0, 0);
                    name_draw(buf, cur);
                    blit_back_to_front(&g_dirty_rect);
                    break;
                }
            }
            n = -1;
            for (i = 0; i < 4; i++) {
                if (!kana_only || i == 0 || i == 3) {
                if (g_client_w * tab_rc[i].left / g_fb_width <= g_mouse_x &&
                    g_client_w * tab_rc[i].right / g_fb_width >= g_mouse_x &&
                    g_client_h * tab_rc[i].top / g_fb_height <= g_mouse_y &&
                    g_client_h * tab_rc[i].bottom / g_fb_height >= g_mouse_y) {
                    n = i;
                    break;
                }
                }
            }
            if (tab != n) {
                rect_set(&g_dirty_rect, 640, 480, 0, 0);
                if (tab != -1) {
                    msg_run(0, 0, g_name_tabs[tab], 229, 228, 0, 0);
                    tab = -1;
                }
                if (n != -1) {
                    tab = n;
                    msg_run(0, 0, g_name_tabs[tab], 232, 228, 0, 0);
                }
                blit_back_to_front(&g_dirty_rect);
            }
            if (n != -1 && click == 1) {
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
                n = -1;
                if (g_client_w * 32 / g_fb_width <= g_mouse_x && g_client_w * 592 / g_fb_width > g_mouse_x &&
                    g_client_h * 326 / g_fb_height <= g_mouse_y && g_client_h * 410 / g_fb_height > g_mouse_y) {
                    x = g_fb_width * g_mouse_x / g_client_w - 32;
                    y = g_fb_height * g_mouse_y / g_client_h - 326;
                    if (x % 28 < 24 && y % 28 < 24)
                        n = y / 28 * 20 + x / 28;
                }
                if (low != n) {
                    rect_set(&g_dirty_rect, 640, 480, 0, 0);
                    if (low != -1) {
                        x = low % 20 * 28 + 32;
                        y = low / 20 * 28 + 326;
                        text_draw_glyph(x, y, g_name_lower_grid[low], 229, 228);
                        low = -1;
                    }
                    if (n != -1) {
                        low = n;
                        x = low % 20 * 28 + 32;
                        y = low / 20 * 28 + 326;
                        text_draw_glyph(x, y, g_name_lower_grid[low], 232, 228);
                    }
                    blit_back_to_front(&g_dirty_rect);
                }
                if (n != -1 && click == 1 && g_name_lower_grid[low] != 0 && sel != low) {
                    sel = low;
                    page = 0;
                    name_reading_page(sel, 0);
                    blit_back_to_front(&g_dirty_rect);
                }
            } else if (mode == 2) {
                n = -1;
                if (g_client_w * 32 / g_fb_width <= g_mouse_x && g_client_w * 608 / g_fb_width > g_mouse_x &&
                    g_client_h * 326 / g_fb_height <= g_mouse_y && g_client_h * 410 / g_fb_height > g_mouse_y) {
                    x = g_fb_width * g_mouse_x / g_client_w - 32;
                    y = g_fb_height * g_mouse_y / g_client_h - 326;
                    if (x % 72 < 48 && y % 28 < 24)
                        n = y / 28 * 8 + x / 72;
                }
                if (low != n) {
                    rect_set(&g_dirty_rect, 640, 480, 0, 0);
                    if (low != -1) {
                        x = low % 8 * 72 + 32;
                        y = low / 8 * 28 + 326;
                        str_format(text, "%c%c%!2d%c", 0xB6, 0, low + 1, 0xAF);
                        msg_run(x, y, (BYTE *)text, 229, 228, 0, 0);
                        low = -1;
                    }
                    if (n != -1) {
                        low = n;
                        x = low % 8 * 72 + 32;
                        y = low / 8 * 28 + 326;
                        str_format(text, "%c%c%!2d%c", 0xB6, 0, low + 1, 0xAF);
                        msg_run(x, y, (BYTE *)text, 232, 228, 0, 0);
                    }
                    blit_back_to_front(&g_dirty_rect);
                }
                if (n != -1 && click == 1 && sel != low) {
                    sel = low;
                    page = 0;
                    name_stroke_page(sel, 0);
                    blit_back_to_front(&g_dirty_rect);
                }
            }
            n = -1;
            if (g_client_w * 32 / g_fb_width <= g_mouse_x && g_client_w * 620 / g_fb_width > g_mouse_x &&
                g_client_h * 76 / g_fb_height <= g_mouse_y && g_client_h * 300 / g_fb_height > g_mouse_y) {
                x = g_fb_width * g_mouse_x / g_client_w - 32;
                y = g_fb_height * g_mouse_y / g_client_h - 76;
                if (x % 28 < 24 && y % 28 < 24)
                    n = y / 28 * 21 + x / 28;
            }
            if (cell != n) {
                rect_set(&g_dirty_rect, 640, 480, 0, 0);
                if (cell != -1) {
                    x = cell % 21 * 28 + 32;
                    y = cell / 21 * 28 + 76;
                    text_draw_glyph(x, y, g_name_grid[cell], 229, 228);
                    cell = -1;
                }
                if (n != -1) {
                    cell = n;
                    x = cell % 21 * 28 + 32;
                    y = cell / 21 * 28 + 76;
                    text_draw_glyph(x, y, g_name_grid[cell], 232, 228);
                }
                blit_back_to_front(&g_dirty_rect);
            }
            if (n != -1 && click == 1) {
                if (g_name_grid[n] == 251) {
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
                } else if (g_name_grid[n] == 252) {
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
                } else if (g_name_grid[n] != 0) {
                    buf[cur] = g_name_grid[n];
                    if (cur < 5)
                        cur++;
                    buf_copy_rect(g_front_buffer, g_back_buffer, &name_rc);
                    name_draw(buf, cur);
                    blit_back_to_front(&g_dirty_rect);
                }
            }
        }
    }
    if (click) {
        for (i = 0; i < 6; i++) {
            c = buf[i];
            if (c == 0x102)
                c = 0xFFFF;
            name[i] = c;
        }
    }
    return click;
}
