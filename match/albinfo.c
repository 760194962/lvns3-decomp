/* Album: details of one entry */
#include "match.h"

typedef struct {
    BYTE bg, cg_v, cg_h, weather, filter, day, weekday, mark;
    WORD chr_id[6];
    WORD chr_order[6];
} AlbumEntry;

typedef struct {
    BYTE       key[0xE4];
    int        count;
    BYTE       date_hide;
    BYTE       pad1[3];
    AlbumEntry entries[256];
    BYTE       pad2[8];
    DWORD      checksum;
    BYTE       pad3[8];
} Album;
extern BYTE g_msg_type_bg[];
extern Album g_album;
extern BYTE g_msg_album_of[];
extern BYTE g_msg_info_title[];
extern BYTE g_msg_info_type[];
extern BYTE g_msg_type_h[];
extern BYTE g_glyph_date[];
extern WORD g_weather_draw_only;
#include "state.h"
extern BYTE g_btn_view[];
extern BYTE g_msg_other[];
extern BYTE * g_aff_names[];
extern BYTE g_msg_album_unit[];
extern BYTE g_msg_info_date[];
extern HGLOBAL g_back_buffer;
extern BYTE g_msg_info_char[];
extern BYTE g_msg_type_v[];
extern WORD g_in_transition;
extern BYTE * g_weekday_names[];
extern HGLOBAL g_front_buffer;

// SYMBOL 0x434C40 g_state
// SYMBOL 0x43DCB0 g_album
// SYMBOL 0x429760 g_btn_view
// SYMBOL 0x429630 g_msg_info_title
// SYMBOL 0x429640 g_msg_album_of
// SYMBOL 0x429650 g_msg_album_unit
// SYMBOL 0x4296F0 g_msg_info_date
// SYMBOL 0x429710 g_msg_info_char
// SYMBOL 0x429700 g_msg_info_type
// SYMBOL 0x429730 g_msg_type_v
// SYMBOL 0x429740 g_msg_type_h
// SYMBOL 0x429720 g_msg_type_bg
// SYMBOL 0x429750 g_msg_other
// SYMBOL 0x429BB0 g_glyph_date
// SYMBOL 0x429D80 g_weekday_names
// SYMBOL 0x429CB0 g_aff_names


#define MSG_X (*(WORD *)&g_state.vars[212])
#define MSG_Y (*(WORD *)&g_state.vars[214])

void    msg_run(short x, short y, BYTE *msg, WORD fg, WORD shadow, int a, int b);
short   menu_run(BYTE **items, WORD n, BYTE *enable, short def, int a, int b, int c);
int     str_format(char *buf, char *fmt, ...);
void    show_back(void);
void    buf_copy(HGLOBAL dst, HGLOBAL src);
void    blit_back_to_front(RECT *r);
void    weather_redraw(void);
int     album_char_id(AlbumEntry *e);

CTX(12, 1, album_info)

CTX(0, 1, album_info)

CTX(6, 1, album_info)


// FUNCTION 0x4117D0
int album_info(int *idx)
{
    int last, next, pos;
    char b4[20];
    BYTE en[5];
    int month;
    int day;
    int run;
    int dirty;
    int cur;
    char tmp[80];
    int weather;
    DWORD id;
    AlbumEntry *e;
    char b2[20];
    char b1[20];
    int i;
    int jump;
    int wday;
    char b3[20];
    int old;
    BYTE c;
    BYTE *btn[5];
    char b0[20];

    old = *idx;
    jump = 0;
    memset(en, 1, 5);
    if (*idx >= g_album.count)
        *idx = g_album.count - 1;
    btn[0] = (BYTE *)b0;
    btn[1] = (BYTE *)b1;
    btn[2] = (BYTE *)b2;
    btn[3] = (BYTE *)b3;
    btn[4] = (BYTE *)b4;
    str_format(b0, "%c%c%c%c%c%c%c%c%c%!d%c", 0xB9, 20, 0xBA, 64, 1, 0xB6, 0, 0, 0xF9, 10, 0xAF);
    str_format(b1, "%c%c%c%c%c%c%c%c%c%c", 0xB9, 31, 0xBA, 64, 1, 0xB6, 0, 0, 0xF9, 0xAF);
    b2[0] = (char)0xB9;
    b2[1] = 36;
    b2[2] = (char)0xBA;
    b2[3] = 64;
    b2[4] = 1;
    for (i = 5; i < 19; i++) {
        c = g_btn_view[i - 5];
        b2[i] = c;
        if (c == 0xAF) {
            b2[i + 1] = 0;
            break;
        }
    }
    str_format(b3, "%c%c%c%c%c%c%c%c%c%c", 0xB9, 44, 0xBA, 64, 1, 0xB6, 0, 0, 0xFA, 0xAF);
    str_format(b4, "%c%c%c%c%c%c%c%!d%c%c%c", 0xB9, 49, 0xBA, 64, 1, 0xB6, 0, 10, 0, 0xFA, 0xAF);
    run = 1;
    dirty = 1;
    cur = 2;
    do {
        if (dirty) {
            weather = g_state.weather;
            g_in_transition = 1;
            buf_copy(g_front_buffer, g_back_buffer);
            e = &g_album.entries[*idx];
            msg_run(272, 80, g_msg_info_title, 0xE5, 0xE4, 0, 0);
            str_format(tmp, "%c%c%!3d%c", 0xB6, 0, *idx + 1, 0xAF);
            msg_run(192, 120, (BYTE *)tmp, 0xE5, 0xE4, 0, 0);
            msg_run(MSG_X, MSG_Y, g_msg_album_of, 0xE5, 0xE4, 0, 0);
            str_format(tmp, "%c%c%!d%c", 0xB6, 0, g_album.count, 0xAF);
            msg_run(MSG_X, MSG_Y, (BYTE *)tmp, 0xE5, 0xE4, 0, 0);
            msg_run(MSG_X, MSG_Y, g_msg_album_unit, 0xE5, 0xE4, 0, 0);
            day = e->day;
            day--;
            if (day < 31)
                month = 3;
            else {
                day -= 31;
                if (day < 30)
                    month = 4;
                else {
                    day -= 30;
                    if (day > 30)
                        day = 0;
                    month = 5;
                }
            }
            day++;
            wday = e->weekday;
            if (wday >= 7)
                wday = 0;
            if (e->day != 0xFF) {
                msg_run(192, 170, g_msg_info_date, 0xE5, 0xE4, 0, 0);
                str_format(tmp, "%c%c%!d%c%c%c", 0xB6, 0, month, g_glyph_date[2], g_glyph_date[3], 0xAF);
                msg_run(MSG_X, MSG_Y, (BYTE *)tmp, 0xE5, 0xE4, 0, 0);
                MSG_X += 8;
                str_format(tmp, "%c%c%!d%c%c%c", 0xB6, 0, day, g_glyph_date[4], g_glyph_date[5], 0xAF);
                msg_run(MSG_X, MSG_Y, (BYTE *)tmp, 0xE5, 0xE4, 0, 0);
                MSG_X += 8;
                msg_run(MSG_X, MSG_Y, g_weekday_names[wday], 0xE5, 0xE4, 0, 0);
            } else {
                msg_run(192, 170, g_msg_info_date, 0xE5, 0xE4, 0, 0);
                str_format(tmp, "%c%c%!2d%c%c%c", 0xB6, 0, 999, g_glyph_date[2], g_glyph_date[3], 0xAF);
                msg_run(MSG_X, MSG_Y, (BYTE *)tmp, 0xE5, 0xE4, 0, 0);
                MSG_X += 8;
                str_format(tmp, "%c%c%!2d%c%c%c", 0xB6, 0, 999, g_glyph_date[4], g_glyph_date[5], 0xAF);
                msg_run(MSG_X, MSG_Y, (BYTE *)tmp, 0xE5, 0xE4, 0, 0);
            }
            msg_run(192, 210, g_msg_info_char, 0xE5, 0xE4, 0, 0);
            id = album_char_id(e);
            if (id < 8)
                msg_run(MSG_X, MSG_Y, g_aff_names[id], 0xE5, 0xE4, 0, 0);
            else
                msg_run(MSG_X, MSG_Y, g_msg_other, 0xE5, 0xE4, 0, 0);
            msg_run(192, 250, g_msg_info_type, 0xE5, 0xE4, 0, 0);
            if (e->cg_v != 0xFF)
                msg_run(MSG_X, MSG_Y, g_msg_type_v, 0xE5, 0xE4, 0, 0);
            else if (e->cg_h != 0xFF && e->cg_h)
                msg_run(MSG_X, MSG_Y, g_msg_type_h, 0xE5, 0xE4, 0, 0);
            else
                msg_run(MSG_X, MSG_Y, g_msg_type_bg, 0xE5, 0xE4, 0, 0);
            if (weather) {
                g_weather_draw_only = 1;
                g_state.weather = weather;
                weather_redraw();
            }
            blit_back_to_front(NULL);
            g_in_transition = 0;
            dirty = 0;
        }
        cur = menu_run(btn, 5, en, cur, 1, 0, 1);
        if (cur == -1)
            break;
        switch (cur) {
        case 0:
            if (*idx > 10) {
                *idx -= 10;
                dirty = 1;
            } else if (*idx) {
                *idx = 0;
                dirty = 1;
            }
            break;
        case 1:
            if (*idx > 0) {
                (*idx)--;
                dirty = 1;
            }
            break;
        case 2:
            run = 0;
            jump = 1;
            break;
        case 3:
            if (*idx < g_album.count - 1) {
                (*idx)++;
                dirty = 1;
            }
            break;
        case 4:
            pos = *idx;
            last = g_album.count - 1;
            if (pos + 10 < last) {
                *idx = pos + 10;
                dirty = 1;
            } else if (g_album.count - pos != 1) {
                *idx = last;
                dirty = 1;
            }
            break;
        }
    } while (run);
    show_back();
    if (!jump)
        *idx = old;
    return jump;
}
