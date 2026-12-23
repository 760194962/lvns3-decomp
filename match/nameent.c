/* Name entry: the four names one after the other, then the check */
#include "match.h"

typedef struct {
    WORD c[6];
} Name;
extern WORD g_msg_y;
extern BYTE g_msg_reading[];
#include "state.h"
extern BYTE g_save_slot;
extern GameState g_state_c;
extern BYTE g_msg_family[];
extern WORD g_msg_x;
extern BYTE g_msg_given[];
extern BYTE g_msg_nick[];
extern BYTE *g_confirm_items[2];
extern GameState g_state_b;
extern BYTE g_msg_name_ok[];

// SYMBOL 0x434C40 g_state
// SYMBOL 0x436F90 g_state_b
// SYMBOL 0x4392E0 g_state_c
// SYMBOL 0x434E34 g_msg_x
// SYMBOL 0x434E36 g_msg_y
// SYMBOL 0x4293A0 g_confirm_items
// SYMBOL 0x429370 g_msg_name_ok
// SYMBOL 0x42AB9D g_msg_family
// SYMBOL 0x42ABB5 g_msg_given
// SYMBOL 0x42ABE5 g_msg_nick
// SYMBOL 0x42ABCD g_msg_reading

void    text_clear(void);
void    text_draw_glyph(short x, short y, short g, short fg, short shadow);
int     name_input(WORD *name, int which, int a);
BYTE   *msg_run(WORD x, WORD y, BYTE *p, WORD fg, WORD shadow, int a, int b);
short   menu_run(BYTE **items, WORD n, BYTE *en, int def, int a, int b, int c);
void    blit_back_to_front(RECT *r);
void    save_update_names(int slot);

CTX(9, 7, name_entry)

// FUNCTION 0x41F840
void name_entry(void)
{
    int i;
    Name reading;
    Name family;
    BYTE en[2];
    int c;
    Name given;
    int r;
    Name nick;
    int done;

    en[0] = 1;
    en[1] = 1;
    ShowCursor(TRUE);
    do {
        nick = *(Name *)g_state.names[3];
        reading = *(Name *)g_state.names[2];
        given = *(Name *)g_state.names[1];
        family = *(Name *)g_state.names[0];
        done = 0;
        while (!done) {
            text_clear();
            if (name_input(family.c, 0, 0) != 1)
                break;
            while (!done) {
                text_clear();
                if (name_input(given.c, 1, 0) != 1)
                    break;
                while (!done) {
                    text_clear();
                    if (name_input(nick.c, 3, 1) != 1)
                        break;
                    text_clear();
                    if (name_input(reading.c, 2, 0) == 1)
                        done = 1;
                }
            }
        }
        text_clear();
        if (!done)
            break;
        {
            msg_run(176, 90, g_msg_family, 229, 228, 0, 0);
            msg_run(176, 130, g_msg_given, 229, 228, 0, 0);
            msg_run(176, 170, g_msg_nick, 229, 228, 0, 0);
            msg_run(176, 210, g_msg_reading, 229, 228, 0, 0);
            for (i = 0; i < 6; i++) {
                c = family.c[i];
                if (c != 0xFFFF)
                    text_draw_glyph(320 + i * 24, 90, c, 229, 228);
                c = given.c[i];
                if (c != 0xFFFF)
                    text_draw_glyph(320 + i * 24, 130, c, 229, 228);
                c = nick.c[i];
                if (c != 0xFFFF)
                    text_draw_glyph(320 + i * 24, 170, c, 229, 228);
                c = reading.c[i];
                if (c != 0xFFFF)
                    text_draw_glyph(320 + i * 24, 210, c, 229, 228);
            }
            msg_run(224, 280, g_msg_name_ok, 229, 228, 0, 0);
            blit_back_to_front(&g_dirty_rect);
            (*(WORD *)&g_state.vars[212]) = 272;
            (*(WORD *)&g_state.vars[214]) += 8;
            r = menu_run(g_confirm_items, 2, en, 1, 0, 0, 1);
        }
    } while (r != 0);
    if (done) {
        for (i = 0; i < 6; i++) {
            g_state_b.names[0][i] = g_state_c.names[0][i] = g_state.names[0][i] = family.c[i];
            g_state_b.names[1][i] = g_state_c.names[1][i] = g_state.names[1][i] = given.c[i];
            g_state_b.names[2][i] = g_state_c.names[2][i] = g_state.names[2][i] = reading.c[i];
            g_state_b.names[3][i] = g_state_c.names[3][i] = g_state.names[3][i] = nick.c[i];
            c = nick.c[i];
            if (c >= 0x40 && c <= 0x8F)
                c += 0x51;
            else if (c >= 0x91 && c <= 0xE0)
                c -= 0x51;
            g_state_b.names[4][i] = g_state_c.names[4][i] = g_state.names[4][i] = c;
        }
    }
    text_clear();
    ShowCursor(FALSE);
    if (g_save_slot < 5)
        save_update_names(g_save_slot);
}
