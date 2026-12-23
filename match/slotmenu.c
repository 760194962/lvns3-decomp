/* Save slot menu */
#include "match.h"

typedef struct {
    WORD name[6];
    WORD year;
    BYTE month, day, hour, minute, second;
    BYTE font;
    BYTE valid;
} SaveInfo;
extern volatile WORD g_client_h;
extern volatile WORD g_client_w;
extern WORD g_mouse_x;
extern BYTE g_save_slot;
extern WORD g_mouse_y;
#include "state.h"
extern BYTE g_disp_state;
extern WORD g_fb_height;
extern WORD g_auto_cursor;
extern HWND g_hwnd;
extern WORD g_fb_width;
extern BYTE * g_slot_titles[];

// SYMBOL 0x434C40 g_state
// SYMBOL 0x4294B8 g_slot_titles


void    msg_run(short x, short y, BYTE *msg, WORD fg, WORD shadow, int a, int b);
void    save_read_info(short slot, SaveInfo *out);
void    save_slot_draw(short slot, SaveInfo *info, short color, short shadow);
void    rect_set(RECT *r, int x0, int y0, int x1, int y1);
void    blit_back_to_front(RECT *r);
void    cursor_set_pos(WORD x, WORD y);
void    wait_ticks(int n);
void    pal_fade_black_to_dim(int n);
void    input_clear(void);

#define SCALE_X(v) ((v) * g_client_w / g_fb_width)
#define SCALE_Y(v) ((v) * g_client_h / g_fb_height)

CTX(7, 7, save_slot_menu)

CTX(0, 1, save_slot_menu)

CTX(12, 4, save_slot_menu)

CTX(11, 9, save_slot_menu)


// FUNCTION 0x414C30
short save_slot_menu(short saving)
{
    WORD y;
    short sel;
    RECT rc[5];
    short prev;
    WORD x;
    short i;
    SaveInfo info[5];

    ShowCursor(TRUE);
    msg_run(64, 8, g_slot_titles[saving], 0xE5, 0xE4, 0, 0);
    if (g_save_slot < 5)
        sel = g_save_slot;
    else
        sel = 0;
    for (i = 0; i < 5; i++) {
        save_read_info(i, &info[i]);
        save_slot_draw(i, &info[i], i == sel ? 0xE5 : 0xE6, 0xE4);
        rect_set(&rc[i], 64, i * 86 + 40, 576, i * 86 + 126);
    }
    blit_back_to_front(NULL);
    if (g_auto_cursor && GetFocus() == g_hwnd) {
        WORD mx, my, tx, ty, cx, cy;
        short n;

        mx = g_mouse_x;
        my = g_mouse_y;
        if (sel == -1)
            ty = tx = 32;
        else {
            tx = rc[sel].right - 16;
            ty = rc[sel].top + 32;
        }
        for (n = 0; n < 16; n++) {
            if (mx != g_mouse_x || my != g_mouse_y)
                break;
            cx = tx * g_client_w / g_fb_width;
            cy = ty * g_client_h / g_fb_height;
            if (abs(g_mouse_x - cx) <= 1 && abs(g_mouse_y - cy) <= 1)
                break;
            mx = (cx + g_mouse_x) / 2;
            my = (cy + g_mouse_y) / 2;
            cursor_set_pos(mx, my);
            wait_ticks(1);
        }
        if (n >= 16)
            {
                mx = tx * g_client_w / g_fb_width;
                my = ty * g_client_h / g_fb_height;
                cursor_set_pos(mx, my);
            }
    }
    if (g_disp_state == 0)
        pal_fade_black_to_dim(1);
    prev = sel;
    for (;;) {
        if (prev != sel) {
            if (prev != -1)
                save_slot_draw(prev, &info[prev], 0xE6, -1);
            if (sel != -1)
                save_slot_draw(sel, &info[sel], 0xE5, -1);
            blit_back_to_front(NULL);
        }
        prev = sel;
        sel = -1;
        for (i = 0; i < 5; i++) {
            if (SCALE_X(rc[i].left) <= g_mouse_x && SCALE_X(rc[i].right) >= g_mouse_x && SCALE_Y(rc[i].top) <= g_mouse_y && SCALE_Y(rc[i].bottom) >= g_mouse_y) {
                sel = i;
                break;
            }
        }
        if (g_input_flags & 0x10) {
            sel = -1;
            input_clear();
            break;
        }
        if (g_input_flags & 0x20) {
            input_clear();
            if (sel != -1)
                break;
        } else if (g_input_flags & 1) {
            sel = sel > 0 ? prev - 1 : 4;
            x = SCALE_X((WORD)(rc[sel].right - 16));
            y = SCALE_Y((WORD)(rc[sel].top + 32));
            cursor_set_pos(x, y);
        } else if (g_input_flags & 4) {
            sel = sel < 4 ? prev + 1 : 0;
            x = SCALE_X((WORD)(rc[sel].right - 16));
            y = SCALE_Y((WORD)(rc[sel].top + 32));
            cursor_set_pos(x, y);
        }
        pump_messages();
    }
    if (sel != -1)
        g_save_slot = (BYTE)sel;
    ShowCursor(FALSE);
    return sel;
}
