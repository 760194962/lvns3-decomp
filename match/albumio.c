/* Album file: load, save, scramble, clear, add an entry */
#include "match.h"

// SYMBOL 0x434C40 g_state
// SYMBOL 0x43DCB0 g_album
// SYMBOL 0x428DF8 g_album_name
// SYMBOL 0x4293A0 g_confirm_items
// SYMBOL 0x429310 g_msg_album_clear
// SYMBOL 0x429370 g_msg_yes_no
// SYMBOL 0x429330 g_msg_album_cleared
// SYMBOL 0x416690 text_clear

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
extern BYTE *g_confirm_items[];
extern Album g_album;
extern WORD g_weather_enable;
extern BYTE g_msg_album_cleared[];
extern BYTE g_msg_album_clear[];
extern char g_album_name[];
#include "state.h"
extern BYTE g_msg_yes_no[];


WORD    random_byte(int n);
HGLOBAL file_load(char *name, DWORD *size);
int     file_save(char *name, void *data, DWORD size);
void    handle_free(HGLOBAL *h);
void    show_back(void);
void    text_clear(void);
void    msg_run(short x, short y, BYTE *msg, WORD fg, WORD shadow, int a, int b);
short   menu_run(BYTE **items, WORD n, BYTE *enable, int def, int a, int b, int c);
void    blit_back_to_front(RECT *r);
void    wait_confirm(void);
int     album_save(void);

CTX(1, 2, album_encode)

CTX(2, 7, album_encode)


// FUNCTION 0x410630
int album_encode(void)
{
    int   i;
    DWORD sum;

    random_byte(1);
    for (i = 0; i < 227; i++)
        g_album.key[i] = random_byte(2);
    random_byte(1);
    for (i = 0; i < 3; i++)
        g_album.pad1[i] = random_byte(2);
    random_byte(1);
    for (i = 0; i < 5; i++)
        g_album.pad2[i] = random_byte(2);
    random_byte(1);
    for (i = 0; i < 6; i++)
        g_album.pad3[i] = random_byte(2);
    sum = 0;
    g_album.checksum = 0;
    for (i = 0; i < sizeof(Album); i++)
        sum += ((BYTE *)&g_album)[i];
    for (i = 0xE3; i < sizeof(Album); i++)
        ((BYTE *)&g_album)[i] += ((BYTE *)&g_album)[i % 0xE3] + i;
    g_album.checksum = sum;
    return 1;
}

CTX(0, 4, album_decode)

CTX(2, 8, album_decode)


// FUNCTION 0x410710
int album_decode(void)
{
    int i;
    DWORD sum;
    DWORD saved;
    int ok;

    saved = g_album.checksum;
    ok = 0;
    for (i = 0xE3; i < sizeof(Album); i++)
        ((BYTE *)&g_album)[i] -= ((BYTE *)&g_album)[i % 0xE3] + i;
    sum = 0;
    g_album.checksum = 0;
    for (i = 0; i < sizeof(Album); i++)
        sum += ((BYTE *)&g_album)[i];
    if (saved == sum)
        ok = 1;
    return ok;
}

CTX(5, 9, album_init)

CTX(5, 7, album_init)

CTX(2, 1, album_init)


// FUNCTION 0x410770
int album_init(void)
{
    int r;
    BYTE en[2];

    memset(en, 1, 2);
    show_back();
    msg_run(184, 180, g_msg_album_clear, 0xE5, 0xE4, 0, 0);
    msg_run(224, 212, g_msg_yes_no, 0xE5, 0xE4, 0, 0);
    blit_back_to_front(&g_dirty_rect);
    *(WORD *)&g_state.vars[212] = 288;
    *(WORD *)&g_state.vars[214] += 8;
    r = menu_run(g_confirm_items, 2, en, -1, 1, 0, 1);
    if (r == 0) {
        g_album.count = 0;
        g_album.date_hide = 0;
        album_save();
        text_clear();
        msg_run(184, 180, g_msg_album_cleared, 0xE5, 0xE4, 0, 0);
        if (g_state.weather == 0 || g_weather_enable == 0)
            blit_back_to_front(&g_dirty_rect);
        wait_confirm();
        text_clear();
    }
    show_back();
    return 1;
}

CTX(1, 0, album_load)

CTX(1, 5, album_load)


// FUNCTION 0x410880
int album_load(void)
{
    int     len;
    HGLOBAL h;
    BYTE   *p;
    int     i, ok;

    ok = 0;
    h = file_load(g_album_name, (DWORD *)&len);
    if (len == sizeof(Album)) {
        p = mem_lock(h);
        for (i = 0; i < len; i++)
            ((BYTE *)&g_album)[i] = p[i];
        ok = album_decode();
    }
    if (!ok)
        g_album.count = 0;
    handle_free(&h);
    return ok;
}


// FUNCTION 0x4108F0
int album_save(void)
{
    if (album_encode()) {
        file_save(g_album_name, &g_album, sizeof(Album));
        album_decode();
    } else {
        g_album.count = 0;
    }
    return 1;
}

CTX(9, 8, album_add)

CTX(12, 4, album_add)

CTX(5, 1, album_add)

// FUNCTION 0x410930
int album_add(int with_date)
{
    WORD unused;
    int r;
    int same;
    AlbumEntry *e;
    int i;
    DWORD found;
    int j;

    found = 0;
    r = 0;
    for (i = 0; i < g_album.count; i++) {
        same = 1;
        if (g_album.entries[i].bg != g_state.bg_shown || g_album.entries[i].cg_v != g_state.cg_v ||
            g_album.entries[i].cg_h != g_state.cg_h)
            same = 0;
        if (same) {
            for (j = 0; j < 6; j++) {
                if (g_album.entries[i].chr_order[j] != g_state.chr_order[j] ||
                    g_album.entries[i].chr_id[j] != g_state.chr_id[j]) {
                    same = 0;
                    break;
                }
            }
        }
        if (with_date) {
            if (same && (g_album.entries[i].day != g_state.vars[171] || g_album.entries[i].weekday != g_state.vars[173]))
                same = 0;
        }
        if (same) {
            found = 1;
            break;
        }
    }
    if (!found && g_album.count < 256) {
        e = &g_album.entries[g_album.count];
        e->bg = g_state.bg_shown;
        e->cg_v = g_state.cg_v;
        e->cg_h = g_state.cg_h;
        e->weather = g_state.weather;
        e->filter = g_state.color_filter;
        e->day = g_state.vars[171];
        e->weekday = g_state.vars[173];
        e->mark = 0;
        for (j = 0; j < 6; j++) {
            e->chr_order[j] = g_state.chr_order[j];
            e->chr_id[j] = g_state.chr_id[j];
        }
        g_album.count++;
        r = 1;
    }
    return r;
}
