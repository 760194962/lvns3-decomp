/* Right-click menu */
#include "match.h"
extern BYTE g_msg_album_added[];
extern BYTE g_msg_album_full[];
extern BYTE g_msg_album_dup[];
extern BYTE g_save_slot;
extern BYTE g_msg_quit_q[];
extern BYTE g_msg_album_unit[];
extern BYTE g_msg_album_q[];
extern WORD g_weather_enable;
extern WORD g_can_skip;
extern BYTE g_msg_saved[];
extern BYTE g_rclick_enabled[];
extern BYTE g_ninomae;
extern short g_rclick_cursor;
extern BYTE g_msg_prev_q[];
extern BYTE g_msg_save_q[];
#include "state.h"
extern BYTE g_have_prev;
extern BYTE g_save_empty;
extern int g_album_count;
extern BYTE g_msg_album_of[];
extern BYTE g_msg_load_q[];
extern BYTE g_prev_empty;
extern BYTE * g_rclick_items[];
extern BYTE * g_weekday_names[];
extern BYTE g_glyph_date[];
extern HGLOBAL g_event_data;
extern WORD g_script_stop;
extern BYTE g_glyph_end[];

// SYMBOL 0x434C40 g_state
// SYMBOL 0x43948F g_prev_empty
// SYMBOL 0x43714A g_save_empty
// SYMBOL 0x427A68 g_rclick_cursor
// SYMBOL 0x427A70 g_rclick_enabled
// SYMBOL 0x432368 g_ninomae
// SYMBOL 0x429218 g_rclick_items
// SYMBOL 0x429BB0 g_glyph_date
// SYMBOL 0x429BD8 g_glyph_end
// SYMBOL 0x429D80 g_weekday_names
// SYMBOL 0x43DD94 g_album_count
// SYMBOL 0x429240 g_msg_load_q
// SYMBOL 0x429250 g_msg_save_q
// SYMBOL 0x429260 g_msg_prev_q
// SYMBOL 0x429280 g_msg_quit_q
// SYMBOL 0x429298 g_msg_saved
// SYMBOL 0x4292F0 g_msg_album_full
// SYMBOL 0x4292B0 g_msg_album_q
// SYMBOL 0x4292D0 g_msg_album_added
// SYMBOL 0x429640 g_msg_album_of
// SYMBOL 0x429650 g_msg_album_unit
// SYMBOL 0x429350 g_msg_album_dup


#define MSG_X (*(WORD *)&g_state.vars[212])
#define MSG_Y (*(WORD *)&g_state.vars[214])
#define SHOW() if (!g_state.weather || !g_weather_enable) blit_back_to_front(&g_dirty_rect)

void    msg_run(short x, short y, BYTE *msg, WORD fg, WORD shadow, int a, int b);
short   menu_run(BYTE **items, WORD n, BYTE *enable, short def, int a, int b, int c);
int     str_format(char *buf, char *fmt, ...);
void    text_clear(void);
void    show_back(void);
void    blit_back_to_front(RECT *r);
void    wait_confirm(void);
void    pal_dim(void);
void    pal_undim(void);
char    confirm_dialog(BYTE *msg);
short   save_slot_menu(short saving);
void    trans_out(short n);
void    weather_stop(void);
short   save_read_slot(WORD slot);
void    save_write_slot(WORD slot);
void    save_inherit_flags(void);
void    sys_load_merge(void);
void    sys_save_merge(void);
void    game_load(int which);
void    cd_stop(void);
void    se_stop(void);
void    se_unload(void);
void    script_load(int n, int reset);
void    backlog_run(void);
void    name_entry(void);
void    font_next(void);
int     album_add(int n);
void    album_save(void);
void    affection_check(void);

CTX(11, 8, rclick_menu)


// FUNCTION 0x415110
void rclick_menu(void)
{
    int wday;
    char num[80];
    int d;
    char date[80];
    short run;
    short n;
    int month;
    int dated;
    short ok;
    short r;
    int day;

    g_rclick_enabled[8] = g_have_prev != 0;
    g_skip = 0;
    text_clear();
    n = g_ninomae ? 10 : 8;
    if (g_rclick_cursor >= n)
        g_rclick_cursor = 0;
    run = 1;
    while (run) {
        dated = 0;
        d = g_state.vars[171];
        d--;
        if (d < 31) {
            month = 3;
            day = d + 1;
        } else {
            d -= 31;
            if (d < 30) {
                month = 4;
                day = d + 1;
            } else {
                d -= 30;
                if (d <= 30) {
                    month = 5;
                    day = d + 1;
                } else
                    d = 0xFF;
            }
        }
        if (d != 0xFF) {
            short y;
            dated = 1;
            wday = g_state.vars[173];
            str_format(date, "%c%c%!1d%c%c%!2d%c%c%c", 0xB6, 0, month, g_glyph_date[2], g_glyph_date[3], day, g_glyph_date[4], g_glyph_date[5], g_glyph_end[0]);
            y = g_ninomae ? 48 : 80;
            msg_run(208, y, (BYTE *)date, 0xE5, 0xE4, 0, 0);
            msg_run(336, y, g_weekday_names[wday], 0xE5, 0xE4, 0, 0);
            blit_back_to_front(&g_dirty_rect);
        }
        MSG_X = 240;
        MSG_Y = dated ? 140 : 100;
        if (g_ninomae)
            MSG_Y -= 32;
        r = menu_run(g_rclick_items, n, g_rclick_enabled, g_rclick_cursor, 1, 0, 1);
        if (r == -1) {
            text_clear();
            break;
        }
        g_rclick_cursor = r;
        switch (r) {
        case 0:
            text_clear();
            pal_undim();
            wait_confirm();
            pal_dim();
            run = 0;
            break;
        case 1:
            show_back();
            if (save_slot_menu(0) != -1) {
                show_back();
                if (confirm_dialog(g_msg_load_q)) {
                    trans_out(6);
                    weather_stop();
                    ok = save_read_slot(g_save_slot);
                    sys_load_merge();
                    if (ok == 1) {
                        if (!g_prev_empty)
                            game_load(0);
                        else {
                            cd_stop();
                            se_stop();
                            se_unload();
                            save_inherit_flags();
                            g_state.hist_count = 0xFF;
                            g_state.script_num = 0xFF;
                            script_load(0, 1);
                            g_state.script_pos = ((WORD *)mem_lock(g_event_data))[2];
                            mem_unlock(g_event_data);
                        }
                    } else {
                        cd_stop();
                        se_stop();
                        se_unload();
                        g_state.hist_count = 0;
                        g_state.script_num = 0xFF;
                        script_load(0, 1);
                        g_state.script_pos = ((WORD *)mem_lock(g_event_data))[2];
                        mem_unlock(g_event_data);
                    }
                    run = 0;
                    g_script_stop = 2;
                }
            }
            show_back();
            break;
        case 2:
            show_back();
            if (save_slot_menu(1) != -1) {
                show_back();
                if (confirm_dialog(g_msg_save_q)) {
                    g_save_empty = 0;
                    save_write_slot(g_save_slot);
                    sys_save_merge();
                    text_clear();
                    MSG_X = 216;
                    MSG_Y = 160;
                    msg_run(216, 160, g_msg_saved, 0xE5, 0xE4, 0, 0);
                    SHOW();
                    wait_confirm();
                    text_clear();
                }
            }
            show_back();
            break;
        case 3:
            backlog_run();
            break;
        case 4:
            name_entry();
            break;
        case 5:
            font_next();
            text_clear();
            break;
        case 6:
            if (g_album_count == 256) {
                msg_run(192, 160, g_msg_album_full, 0xE5, 0xE4, 0, 0);
                SHOW();
                wait_confirm();
                text_clear();
            } else if (confirm_dialog(g_msg_album_q)) {
                if (album_add(1)) {
                    album_save();
                    text_clear();
                    msg_run(192, 160, g_msg_album_added, 0xE5, 0xE4, 0, 0);
                    str_format(num, "%c%c%!3d%c", 0xB6, 0, g_album_count, 0xAF);
                    msg_run(192, 200, (BYTE *)num, 0xE5, 0xE4, 0, 0);
                    msg_run(MSG_X, MSG_Y, g_msg_album_of, 0xE5, 0xE4, 0, 0);
                    str_format(num, "%c%c%!d%c", 0xB6, 0, g_album_count, 0xAF);
                    msg_run(MSG_X, MSG_Y, (BYTE *)num, 0xE5, 0xE4, 0, 0);
                    msg_run(MSG_X, MSG_Y, g_msg_album_unit, 0xE5, 0xE4, 0, 0);
                    SHOW();
                    wait_confirm();
                    text_clear();
                } else {
                    msg_run(192, 160, g_msg_album_dup, 0xE5, 0xE4, 0, 0);
                    SHOW();
                    wait_confirm();
                    text_clear();
                }
            }
            break;
        case 7:
            if (confirm_dialog(g_msg_quit_q)) {
                g_skip = 0;
                g_can_skip = 0;
                trans_out(6);
                run = 0;
                g_script_stop = 1;
            }
            break;
        case 8:
            if (confirm_dialog(g_msg_prev_q)) {
                cd_stop();
                se_stop();
                se_unload();
                sys_load_merge();
                game_load(1);
                run = 0;
                g_script_stop = 2;
            }
            break;
        case 9:
            show_back();
            affection_check();
            show_back();
            break;
        }
    }
    MSG_X = 16;
    MSG_Y = 10;
}
