/* Drawing the message again after a menu */
#include "match.h"
#include "state.h"
extern HWND g_hwnd;
extern HGLOBAL g_msg_data;
extern BYTE g_kinsoku[37][2];
extern WORD g_msg_pos;
extern WORD g_msg_x;
extern WORD g_msg_y;
extern WORD g_msg_fg;
extern WORD g_msg_shadow;
extern WORD g_msg_pos0;
extern WORD g_msg_x0;
extern WORD g_msg_y0;
extern WORD g_msg_fg0;
extern WORD g_msg_shadow0;

// SYMBOL 0x434C40 g_state
// SYMBOL 0x434E32 g_msg_pos
// SYMBOL 0x434E34 g_msg_x
// SYMBOL 0x434E36 g_msg_y
// SYMBOL 0x434E38 g_msg_fg
// SYMBOL 0x434E3A g_msg_shadow
// SYMBOL 0x4394D2 g_msg_pos0
// SYMBOL 0x4394D4 g_msg_x0
// SYMBOL 0x4394D6 g_msg_y0
// SYMBOL 0x4394D8 g_msg_fg0
// SYMBOL 0x4394DA g_msg_shadow0

void    text_draw_glyph(short x, short y, short g, short fg, short shadow);


// FUNCTION 0x413920
void msg_redraw(BYTE *end)
{
    BYTE *p;
    WORD c, draw, wrapped, hang, w;
    int  i;

    p = (BYTE *)mem_lock(g_msg_data) + g_msg_pos0;
    mem_unlock(g_msg_data);
    g_msg_pos = g_msg_pos0;
    g_msg_x = g_msg_x0;
    g_msg_y = g_msg_y0;
    g_msg_fg = g_msg_fg0;
    g_msg_shadow = g_msg_shadow0;
    while (p != end) {
        c = *p++;
        if (c == 0xAF)
            break;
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
                    g_msg_y += 30;
                    g_msg_x = g_msg_x0;
                }
                break;
            case 0xB1:
                g_msg_x = 0;
                if (!wrapped)
                    g_msg_y += 30;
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
                g_msg_fg = c;
                break;
            case 0xB5:
                c = *p++;
                if (c < 8)
                    c += 228;
                else
                    c = 229;
                g_msg_shadow = c;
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
                    g_msg_x = w << 3;
                } else {
                    w += (WORD)(*p << 8);
                    p++;
                    g_msg_y = w;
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
            if (g_msg_x >= 592) {
                hang = 0;
                if (g_msg_x < 616) {
                    for (i = 0; i < 37; i++) {
                        if ((g_kinsoku[i][0] << 8) + g_kinsoku[i][1] == c)
                            hang = 1;
                    }
                }
                if (!hang) {
                    g_msg_y += 30;
                    wrapped = 1;
                    g_msg_x = g_msg_x0;
                }
            }
            if (c) {
                if (c == 0x1FFF)
                    c = 0;
                text_draw_glyph(g_msg_x, g_msg_y, c, g_msg_fg, g_msg_shadow);
            }
            g_msg_x += 24;
            if (g_msg_x >= 616) {
                g_msg_y += 30;
                wrapped = 1;
                g_msg_x = g_msg_x0;
            }
        }
    }
    InvalidateRect(g_hwnd, NULL, FALSE);
}
