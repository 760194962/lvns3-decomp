/* The message backlog */
#include "match.h"
#include "state.h"
extern WORD g_window_mode;
extern HWND g_hwnd;
extern WORD g_auto_cursor;
extern WORD g_mouse_y;
extern WORD g_mouse_x;
extern WORD g_client_h;
extern WORD g_fb_width;
extern WORD g_fb_height;
extern WORD g_backlog_scn;
extern BYTE g_kinsoku[37][2];
extern WORD g_client_w;
extern HGLOBAL g_backlog_mes;

// SYMBOL 0x434C40 g_state
// SYMBOL 0x43BA30 g_window_mode

void    text_draw_glyph(short x, short y, short g, short fg, short shadow);
void    text_clear(void);
void    show_back(void);
void    backlog_load_scn(WORD scn);
void   *mem_wire(HGLOBAL h);
void    mem_unwire(HGLOBAL h);
void    mem_free(HGLOBAL h);
void    cursor_set_pos(WORD x, WORD y);
void    wait_ticks(short n);
void    blit_back_to_front(RECT *r);
void    input_clear(void);
void    backlog_draw_msg(WORD left, WORD top, BYTE *p, WORD fg, WORD shadow);

CTX(3, 0, backlog_run)

CTX(2, 0, backlog_run)

CTX(13, 2, backlog_run)


// FUNCTION 0x40E170
void backlog_run(void)
{
    WORD last;
    BYTE down;
    WORD tx;
    BYTE *mes;
    WORD ty;
    WORD th;
    BYTE last_down;
    WORD mx;
    WORD my;
    WORD pos;
    WORD c;
    int i;

    text_clear();
    if (g_state.hist_count < 2)
        return;
    ShowCursor(TRUE);
    last = 0xFFFF;
    last_down = 1;
    g_backlog_mes = NULL;
    down = 0;
    pos = g_state.hist_count - 2;
    g_backlog_scn = 0xFFFF;
    while (1) {
        if (pos != last) {
            show_back();
            backlog_load_scn(g_state.hist[pos].script);
            mes = (BYTE *)mem_wire(g_backlog_mes);
            mes += ((WORD *)mes)[g_state.hist[pos].msg + 1];
            backlog_draw_msg(16, 10, mes, 229, 228);
            if (last == 0xFFFF && g_auto_cursor && GetFocus() == g_hwnd) {
                mx = g_mouse_x;
                my = g_mouse_y;
                th = g_window_mode == 40000 ? 24 : 16;
                for (i = 0; i < 16; i++) {
                    if (mx != g_mouse_x || my != g_mouse_y)
                        break;
                    tx = g_client_w * 620 / g_fb_width;
                    ty = g_client_h * th / g_fb_height;
                    if (abs(g_mouse_x - tx) <= 1 && abs(g_mouse_y - ty) <= 1)
                        break;
                    mx = (g_mouse_x + tx) / 2;
                    my = (g_mouse_y + ty) / 2;
                    cursor_set_pos(mx, my);
                    wait_ticks(1);
                }
                if (i >= 16) {
                    tx = g_client_w * 620 / g_fb_width;
                    ty = g_client_h * th / g_fb_height;
                    cursor_set_pos(tx, ty);
                }
            }
            last = pos;
            last_down = 0xFF;
        }
        if (last_down != down) {
            c = down == 0 ? 229 : 230;
            if (pos == 0)
                c = 228;
            text_draw_glyph(608, 4, 251, c, 228);
            c = down == 0 ? 230 : 229;
            if (pos >= g_state.hist_count - 2)
                c = 228;
            text_draw_glyph(608, 452, 252, c, 228);
            last_down = down;
            blit_back_to_front(&g_dirty_rect);
        }
        wait_ticks(2);
        down = g_mouse_y < g_client_h / 2 ? 0 : 1;
        if (g_input_flags & 0x50)
            break;
        if (g_input_flags & 1) {
            if (pos != 0) {
                cursor_set_pos(620, 16);
                down = 0;
                g_input_flags |= 0x20;
            }
            g_input_flags &= ~1;
        } else if (g_input_flags & 4) {
            if (pos < g_state.hist_count - 2) {
                cursor_set_pos(620, 464);
                down = 1;
                g_input_flags |= 0x20;
            }
            g_input_flags &= ~4;
        }
        if (g_input_flags & 0x20) {
            if (down == 0) {
                if (pos != 0)
                    pos--;
            } else {
                if (pos < g_state.hist_count - 2)
                    pos++;
            }
            input_clear();
        }
        pump_messages();
    }
    if (g_backlog_mes) {
        mem_unwire(g_backlog_mes);
        mem_free(g_backlog_mes);
        g_backlog_mes = NULL;
    }
    ShowCursor(FALSE);
    text_clear();
}

CTX(3, 2, backlog_draw_msg)

CTX(9, 0, backlog_draw_msg)


// FUNCTION 0x413E00
void backlog_draw_msg(WORD left, WORD top, BYTE *p, WORD fg, WORD shadow)
{
    WORD draw;
    WORD hang;
    WORD wrapped;
    WORD w;
    int i;
    WORD c;
    WORD x;
    WORD y;

    x = left;
    y = top;
    c = *p++;
    while (c != 0xAF) {
        if (c >= 0x20) {
            draw = 0;
            switch ((BYTE)c) {
            case 0x3C:
            case 0x3D:
            case 0x3F:
            case 0x40:
            case 0x41:
            case 0x42:
            case 0x46:
            case 0x47:
            case 0x48:
                p++;
                break;
            case 0x43:
                p += 3;
                break;
            case 0x44:
                p += 2;
                break;
            case 0x45:
                p++;
                break;
            case 0x61:
            case 0x62:
                p += 2;
                break;
            case 0x71:
                i = 0;
                break;
            case 0x72:
            case 0x73:
            case 0x77:
            case 0x78:
            case 0x7B:
            case 0x7C:
                p++;
                break;
            case 0x75:
                i = 0;
                break;
            case 0x7A:
                i = 0;
                break;
            case 0x80:
            case 0x83:
            case 0x84:
            case 0x87:
                p++;
                break;
            case 0x82:
                i = 0;
                break;
            case 0x86:
                i = 0;
                break;
            case 0xA0:
            case 0xA4:
            case 0xA5:
                p++;
                break;
            case 0xA2:
            case 0xA7:
                p += 2;
                break;
            case 0xB0:
                if (!wrapped) {
                    x = left;
                    y += 30;
                }
                break;
            case 0xB1:
                x = 0;
                if (!wrapped)
                    y += 30;
                break;
            case 0xB3:
                i = 0;
                break;
            case 0xB4:
                c = *p++;
                if (c < 8)
                    c += 228;
                else
                    c = 229;
                fg = c;
                break;
            case 0xB5:
                c = *p++;
                if (c < 8)
                    c += 228;
                else
                    c = 229;
                shadow = c;
                break;
            case 0xB6:
                c = *p++;
                break;
            case 0xB7:
                c = *p++;
                break;
            case 0xB9:
            case 0xBA:
                w = *p;
                p++;
                if (c == 0xB9) {
                    x = left = w << 3;
                } else {
                    w += (WORD)(*p << 8);
                    p++;
                    y = w;
                }
                break;
            case 0xBC:
            case 0xCF:
            case 0xF3:
            case 0xF5:
            case 0xF6:
            case 0xF7:
            case 0xF8:
                p++;
                break;
            case 0xBD:
            case 0xBE:
            case 0xBF:
            case 0xC0:
                p += 3;
                break;
            case 0xC1:
            case 0xC2:
            case 0xC3:
                p += 3;
                break;
            case 0xC4:
                p += 6;
                break;
            case 0xC5:
            case 0xC6:
                p += 9;
                break;
            case 0xC8:
            case 0xCC:
            case 0xCE:
                p += 2;
                break;
            case 0xCA:
                i = 0;
                break;
            case 0xD1:
            case 0xD2:
            case 0xD3:
            case 0xD4:
            case 0xD5:
            case 0xD6:
                c = g_state.names[0][c - 0xD1];
                if (c != 0xFFFF)
                    draw = 1;
                break;
            case 0xD8:
            case 0xD9:
            case 0xDA:
            case 0xDB:
            case 0xDC:
            case 0xDD:
                c = g_state.names[1][c - 0xD8];
                if (c != 0xFFFF)
                    draw = 1;
                break;
            case 0xDF:
            case 0xE0:
            case 0xE1:
            case 0xE2:
            case 0xE3:
            case 0xE4:
                c = g_state.names[2][c - 0xDF];
                if (c != 0xFFFF)
                    draw = 1;
                break;
            case 0xE6:
            case 0xE7:
            case 0xE8:
            case 0xE9:
            case 0xEA:
            case 0xEB:
                c = g_state.names[3][c - 0xE6];
                if (c != 0xFFFF)
                    draw = 1;
                break;
            case 0xED:
            case 0xEE:
            case 0xEF:
            case 0xF0:
            case 0xF1:
            case 0xF2:
                c = g_state.names[4][c - 0xED];
                if (c != 0xFFFF)
                    draw = 1;
                break;
            }
        } else {
            c = (c << 8) + *p++;
            draw = 1;
        }
        if (draw) {
            wrapped = 0;
            if (x >= 592) {
                hang = 0;
                if (x < 616) {
                    for (i = 0; i < 37; i++) {
                        if ((g_kinsoku[i][0] << 8) + g_kinsoku[i][1] == c)
                            hang = 1;
                    }
                }
                if (!hang) {
                    wrapped = 1;
                    x = left;
                    y += 30;
                }
            }
            if (c) {
                if (c == 0x1FFF)
                    c = 0;
                text_draw_glyph(x, y, c, fg, shadow);
            }
            x += 24;
            if (x >= 616) {
                wrapped = 1;
                x = left;
                y += 30;
            }
        }
        c = *p++;
    }
    InvalidateRect(g_hwnd, NULL, FALSE);
}
