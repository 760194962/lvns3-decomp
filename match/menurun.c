/* Menu engine used by every selection screen */
#include "match.h"
void    cursor_set_pos(WORD x, WORD y);
void    input_clear(void);
void    pal_undim(void);
extern HGLOBAL g_back_buffer;
extern WORD g_script_stop;
extern WORD g_mouse_y;
void    wait_ticks(int n);
extern WORD g_game_mode;
extern volatile WORD g_client_w;
extern WORD g_fb_width;
extern HWND g_hwnd;
#include "state.h"
void    rect_union(RECT *dst, RECT *src);
extern WORD g_fb_height;

// SYMBOL 0x434C40 g_state


#define MSG_X (*(WORD *)&g_state.vars[212])
#define MSG_Y (*(WORD *)&g_state.vars[214])
#define SCALE_X(v) ((v) * g_client_w / g_fb_width)
#define SCALE_Y(v) ((v) * g_client_h / g_fb_height)

extern WORD g_mouse_x;
void    pal_fade_black_to_dim(int n);
void    rect_copy(RECT *dst, RECT *src);
void    msg_run(short x, short y, BYTE *msg, WORD fg, WORD shadow, int a, int b);
extern volatile WORD g_client_h;
extern HGLOBAL g_front_buffer;
void    pal_dim(void);
extern BYTE g_disp_state;
void    buf_copy(HGLOBAL dst, HGLOBAL src);
void    rect_set(RECT *r, int x0, int y0, int x1, int y1);
extern WORD g_auto_cursor;
void    wait_confirm(void);
void    blit_back_to_front(RECT *r);
void    rclick_menu(void);
void    msg_redraw(BYTE *msg);

CTX(0, 1, menu_run)

// FUNCTION 0x4157D0
short menu_run(BYTE **items, short n, BYTE *enable, short def, short cancel, short game, short jump)
{
    short pos[12][2];
    BYTE *p;
    char first;
    short i;
    short y;
    short cur;
    WORD color;
    WORD x;
    RECT rc[12];
    WORD tx, mx, my, ty;

    ShowCursor(TRUE);
    g_skip = 0;
    first = 1;
    if (n > 12)
        n = 12;
    if (def >= n)
        def = -1;
    cur = def;
    for (;;) {
        if (first) {
            for (i = 0; i < n; i++) {
                rect_set(&g_dirty_rect, 640, 480, 0, 0);
                if (enable[i])
                    color = cur == i ? 0xE5 : 0xE6;
                else
                    color = 0xE6;
                p = items[i];
                for (;;) {
                    if (*p == 0xB9) {
                        p++;
                        MSG_X = *p * 8;
                        p++;
                    } else if (*p == 0xBA) {
                        p++;
                        MSG_Y = *p;
                        p++;
                        MSG_Y += (*p << 8);
                        p++;
                    } else
                        break;
                }
                pos[i][0] = *(short *)&g_state.vars[212];
                pos[i][1] = *(short *)&g_state.vars[214];
                g_skip = 0;
                msg_run(MSG_X, MSG_Y, p, color, 0xE4, 0, 0);
                rect_copy(&rc[i], &g_dirty_rect);
                MSG_Y += 4;
            }
            first = 0;
            for (i = 0; i < n; i++)
                rect_union(&g_dirty_rect, &rc[i]);
            blit_back_to_front(&g_dirty_rect);
            if (g_auto_cursor && jump && GetFocus() == g_hwnd) {
                WORD cx, cy;
                short k;

                mx = g_mouse_x;
                my = g_mouse_y;
                if (cur == -1) {
                    tx = rc[0].left - 16;
                    ty = (rc[0].bottom + rc[0].top) / 2;
                } else {
                    tx = 8 + rc[cur].left;
                    ty = (rc[cur].top + rc[cur].bottom) / 2;
                }
                for (k = 0; 16 > k; k++) {
                    if (mx != g_mouse_x || g_mouse_y != my)
                        break;
                    cx = tx * g_client_w / g_fb_width;
                    cy = ty * g_client_h / g_fb_height;
                    if (abs(g_mouse_x - cx) <= 1 && abs(g_mouse_y - cy) <= 1)
                        break;
                    mx = (g_mouse_x + cx) / 2;
                    my = (g_mouse_y + cy) / 2;
                    cursor_set_pos(mx, my);
                    wait_ticks(1);
                }
                if (k >= 16) {
                    mx = tx * g_client_w / g_fb_width;
                    my = ty * g_client_h / g_fb_height;
                    cursor_set_pos(mx, my);
                }
            }
            if (0 == g_disp_state)
                pal_fade_black_to_dim(1);
            input_clear();
        }
        if (cur != def) {
            rect_set(&g_dirty_rect, 640, 480, 0, 0);
            if (0 <= def) {
                g_skip = 0;
                msg_run(pos[def][0], pos[def][1], items[def], 0xE6, 0xE4, 0, 0);
            }
            if (cur >= 0) {
                color = enable[cur] ? 0xE5 : 0xE6;
                g_skip = 0;
                msg_run(pos[cur][0], pos[cur][1], items[cur], color, 0xE4, 0, 0);
            }
            blit_back_to_front(&g_dirty_rect);
        }
        def = cur;
        cur = -1;
        for (i = 0; i < n; i++) {
            if (SCALE_X(rc[i].left) <= g_mouse_x && SCALE_X(rc[i].right) >= g_mouse_x && SCALE_Y(rc[i].top) <= g_mouse_y && SCALE_Y(rc[i].bottom) >= g_mouse_y) {
                cur = i;
                break;
            }
        }
        if (g_input_flags & 9) {
            if (cur == -1)
                cur = n - 1;
            else {
                cur += n - 1;
                if (cur >= n)
                    cur = cur - n;
            }
            x = SCALE_X((WORD)(8 + rc[cur].left));
            y = SCALE_Y((WORD)((rc[cur].bottom + rc[cur].top) / 2));
            cursor_set_pos(x, y);
        } else if (6 & g_input_flags) {
            if (cur == -1)
                cur = 0;
            else {
                cur++;
                if (cur >= n)
                    cur -= n;
            }
            x = SCALE_X((WORD)(rc[cur].left + 8));
            y = SCALE_Y((WORD)((rc[cur].bottom + rc[cur].top) / 2));
            cursor_set_pos(x, y);
        }
        if (g_input_flags & 0x10) {
            input_clear();
            if (game && g_game_mode == 4) {
                rclick_menu();
                g_skip = 0;
                if (g_script_stop) {
                    cur = -1;
                    break;
                }
                msg_redraw(items[0]);
                MSG_Y += 12;
                blit_back_to_front(&g_dirty_rect);
                first = 1;
            }
            if (cancel) {
                cur = -1;
                break;
            }
        } else if (g_input_flags & 0x20) {
            input_clear();
            if (cur != -1 && enable[cur]) {
                g_skip = 0;
                msg_run(pos[cur][0], pos[cur][1], items[cur], 0xE5, 0xE4, 0, 0);
                blit_back_to_front(&g_dirty_rect);
                break;
            }
        } else if (g_input_flags & 0x40) {
            input_clear();
            if (game && g_game_mode == 4) {
                buf_copy(g_front_buffer, g_back_buffer);
                if (!g_state.weather)
                    blit_back_to_front(NULL);
                pal_undim();
                wait_confirm();
                pal_dim();
                msg_redraw(items[0]);
                MSG_Y += 12;
                blit_back_to_front(&g_dirty_rect);
                first = 1;
            }
        }
        pump_messages();
    }
    g_skip = 0;
    ShowCursor(FALSE);
    return cur;
}
