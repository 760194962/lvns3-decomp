/* Album viewer */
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
    BYTE       pad[3];
    AlbumEntry entries[256];
    DWORD      checksum;
} Album;

extern Album g_album;
extern WORD g_msg_x;
extern BYTE g_msg_deleted[];
extern BYTE g_msg_delete_q[];
extern BYTE *g_viewer_items[6];
extern WORD g_msg_y;
// SYMBOL 0x43DCB0 g_album
// SYMBOL 0x434E34 g_msg_x
// SYMBOL 0x434E36 g_msg_y
// SYMBOL 0x4295D0 g_viewer_items
// SYMBOL 0x429690 g_msg_delete_q
// SYMBOL 0x4296B0 g_msg_deleted

void    trans_in(short n);
void    trans_out(short n);
void    weather_stop(void);
void    album_render(AlbumEntry *e);
void    album_copy_entry(AlbumEntry *dst, AlbumEntry *src);
void    album_save(void);
int     album_info(int *idx);
int     album_date_setting(void);
void    input_clear(void);
void    pal_dim(void);
void    pal_undim(void);
void    show_back(void);
BYTE    confirm_dialog(BYTE *msg);
void    wait_confirm(void);
void    blit_back_to_front(RECT *r);
short   menu_run(BYTE **items, WORD n, BYTE *en, int def, int a, int b, int c);
BYTE   *msg_run(WORD x, WORD y, BYTE *p, WORD fg, WORD shadow, int a, int b);

CTX(7, 6, album_viewer)

CTX(10, 3, album_viewer)

CTX(11, 1, album_viewer)

CTX(9, 0, album_viewer)


// FUNCTION 0x4114F0
int album_viewer(void)
{
    int stay;
    int shown;
    int was;
    int active;
    int cur;
    int idx;
    int open;
    int r;
    BYTE en[6];
    int n;

    open = 0;
    active = 1;
    memset(en, 1, sizeof(en));
    idx = 0;
    shown = 0;
    cur = 0;
    while (active) {
        if (g_album.count == 0)
            break;
        if (idx >= (int)g_album.count)
            idx = g_album.count - 1;
        if (!shown) {
            trans_out(0);
            weather_stop();
            album_render(&g_album.entries[idx]);
            shown = 1;
            trans_in(0);
        }
        stay = 1;
        input_clear();
        while (active) {
            if (g_input_flags & 0x20) {
                idx++;
                if (idx < (int)g_album.count) {
                    shown = 0;
                    break;
                }
                open = 1;
                idx = g_album.count - 1;
            }
            if ((g_input_flags & 0x10) || open) {
                open = 0;
                pal_dim();
                while (active && stay) {
                    en[0] = idx != 0;
                    en[1] = (int)g_album.count - 1 > idx;
                    en[4] = (int)g_album.count > 0;
                    g_msg_x = 240;
                    g_msg_y = 140;
                    r = menu_run(g_viewer_items, 6, en, cur, 1, 0, 1);
                    if (r == -1) {
                        show_back();
                        break;
                    }
                    cur = r;
                    switch (cur) {
                    case 0:
                        shown = 0;
                        stay = 0;
                        idx--;
                        show_back();
                        break;
                    case 1:
                        shown = 0;
                        stay = 0;
                        idx++;
                        show_back();
                        break;
                    case 2:
                        if (album_info(&idx)) {
                            shown = 0;
                            show_back();
                            stay = 0;
                        }
                        break;
                    case 3:
                        was = g_album.date_hide;
                        album_date_setting();
                        if (was != g_album.date_hide) {
                            shown = 0;
                            stay = 0;
                        }
                        break;
                    case 4:
                        if (confirm_dialog(g_msg_delete_q)) {
                            for (n = idx; n < (int)g_album.count - 1; n++)
                                album_copy_entry(&g_album.entries[n], &g_album.entries[n + 1]);
                            g_album.count--;
                            album_save();
                            msg_run(192, 200, g_msg_deleted, 229, 228, 0, 0);
                            blit_back_to_front(&g_dirty_rect);
                            shown = 0;
                            stay = 0;
                            wait_confirm();
                            show_back();
                        }
                        break;
                    case 5:
                        shown = 0;
                        show_back();
                        active = 0;
                        break;
                    }
                }
                if (shown)
                    pal_undim();
                break;
            }
            pump_messages();
        }
    }
    trans_out(0);
    weather_stop();
    return 1;
}
