/* The game's outer loop: CD check, opening, title menu */
#include "match.h"

extern BYTE g_ninomae;
extern WORD g_can_skip;
extern char g_str_no_cd_msg[];
extern WORD g_unk_43C258;
extern WORD g_script_num;
extern HWND g_hwnd;
extern char g_str_no_cd_title[];
extern WORD g_script_stop;
extern char g_cd_check_file[];
extern int g_cd_drive_idx;
extern WORD g_game_mode;
// SYMBOL 0x427718 g_cd_check_file
// SYMBOL 0x427724 g_str_no_cd_msg
// SYMBOL 0x427764 g_str_no_cd_title
// SYMBOL 0x43238C g_cd_drive_idx
// SYMBOL 0x43C258 g_unk_43C258

void    font_scan(void);
void    font_next(void);
void    fill_buffer(HGLOBAL h);
void    pal_set_black(void);
int     str_format(char *buf, char *fmt, ...);
void    game_exit(char *msg);
void    leaf_logo(void);
int     opening(void);
void    bg_load(BYTE id);
void    bg_free(void);
void    title_logo(void);
void    buf_copy(HGLOBAL dst, HGLOBAL src);
void    buf_clear_show(HGLOBAL h);
void    blit_back_to_front(RECT *r);
void    weather_set(BYTE mode);
void    weather_stop(void);
void    trans_in(short n);
void    trans_out(short n);
void    wait_click(void);
void    pal_dim(void);
short   title_menu(short cur);
BYTE    check_ninomae(void);
void    cd_stop(void);
void    cd_mark_finish(void);
void    cd_fade_out(void);
void    se_stop(void);
void    se_unload(void);
int     game_start_menu(void);
void    script_unload(BYTE which);
void    show_back(void);
void    bookmark_clear(void);
void    album_menu(void);
void    music_room(void);

CTX(8, 5, game_main)


// FUNCTION 0x40DD80
void game_main(void)
{
    short cur;
    char path[80];
    WORD found;
    WORD ready;
    int i;
    HFILE f;
    OFSTRUCT of;
    int r;

    g_game_mode = 3;
    found = 0;
    g_skip = 0;
    font_scan();
    g_unk_43C258 = 4;
    g_script_num = 0xFF;
    fill_buffer(g_front_buffer);
    fill_buffer(g_back_buffer);
    pal_set_black();
    g_cd_check_file[0] += 125;
    g_cd_check_file[1] -= 29;
    g_cd_check_file[2] -= 63;
    g_cd_check_file[3] -= 66;
    g_cd_check_file[4] -= 89;
    g_cd_check_file[5] -= 94;
    g_cd_check_file[6] -= 9;
    g_cd_check_file[7] += 9;
    while (1) {
        for (i = 0; i < 26; i++) {
            str_format(path, "%c:\\", 'A' + i);
            if ((WORD)GetDriveType(path) == DRIVE_CDROM) {
                str_format(path, "%c:\\%s", 'A' + i, g_cd_check_file);
                f = OpenFile(path, &of, OF_READ);
                if (f != HFILE_ERROR) {
                    found = 1;
                    g_cd_drive_idx = i;
                    _lclose(f);
                } else {
                    _lclose(f);
                }
            }
            if (found == 1)
                break;
        }
        if (found == 1)
            break;
        ShowCursor(TRUE);
        r = MessageBox(g_hwnd, g_str_no_cd_msg, g_str_no_cd_title, MB_OKCANCEL | MB_ICONHAND);
        ShowCursor(FALSE);
        if (r == IDCANCEL)
            game_exit(NULL);
    }
    cur = 0;
    leaf_logo();
    ready = opening();
    g_game_mode = 0;
    g_skip = 0;
    while (1) {
        g_unk_43C258 = 4;
        if (!ready) {
            ready = 1;
            pal_set_black();
            fill_buffer(g_back_buffer);
            bg_load(17);
            title_logo();
            buf_copy(g_front_buffer, g_back_buffer);
            blit_back_to_front(NULL);
            weather_set(4);
            trans_in(0);
            wait_click();
            pal_dim();
        }
        cur = title_menu(cur);
        g_ninomae = check_ninomae();
        if (cur == 4) {
            trans_out(5);
            weather_stop();
            cd_stop();
            buf_clear_show(g_front_buffer);
            game_exit(NULL);
        }
        switch (cur) {
        case -1:
            g_game_mode = 3;
            trans_out(0);
            weather_stop();
            cd_stop();
            se_stop();
            ready = opening();
            if (!ready) {
                ready = 1;
                pal_set_black();
                fill_buffer(g_back_buffer);
                bg_load(17);
                title_logo();
                buf_copy(g_front_buffer, g_back_buffer);
                blit_back_to_front(NULL);
                weather_set(4);
                trans_in(0);
                pal_dim();
            }
            g_game_mode = 0;
            break;
        case 0:
            cd_stop();
            g_game_mode = 1;
            g_skip = 0;
            g_script_stop = 0;
            ready = game_start_menu();
            g_game_mode = 0;
            g_skip = 0;
            g_can_skip = 0;
            script_unload(0xFF);
            if (!ready) {
                bg_free();
                se_stop();
                se_unload();
                cd_mark_finish();
                cd_fade_out();
                buf_clear_show(g_front_buffer);
                fill_buffer(g_back_buffer);
            } else {
                show_back();
            }
            break;
        case 1:
            bookmark_clear();
            break;
        case 2:
            trans_out(5);
            ready = 0;
            weather_stop();
            cd_stop();
            g_game_mode = 9;
            album_menu();
            g_game_mode = 0;
            break;
        case 3:
            font_next();
            show_back();
            break;
        case 5:
            ready = 0;
            trans_out(5);
            weather_stop();
            music_room();
            break;
        }
    }
}
