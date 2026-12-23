/* Save slot panel and album sorting */
#include "match.h"

typedef struct {
    WORD name[6];
    WORD year;
    BYTE month, day, hour, minute, second;
    BYTE font;
    BYTE valid;
} SaveInfo;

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
extern BYTE g_msg_slot_empty[];
extern BYTE * g_slot_names[];
extern BYTE g_msg_sorted[];
extern BYTE * g_confirm_items[];
extern BYTE g_msg_dedup[];
#include "state.h"
extern BYTE g_glyph_end[];
extern BYTE g_glyph_date[];
extern Album g_album;
extern BYTE g_msg_sort_title[];
extern HGLOBAL g_front_buffer;
extern BYTE * g_sort_items[];

// SYMBOL 0x434C40 g_state
// SYMBOL 0x4290D8 g_slot_names
// SYMBOL 0x429BC0 g_msg_slot_empty
// SYMBOL 0x429BB0 g_glyph_date
// SYMBOL 0x429BD8 g_glyph_end
// SYMBOL 0x4294E0 g_msg_sort_title
// SYMBOL 0x429620 g_sort_items
// SYMBOL 0x429658 g_msg_dedup
// SYMBOL 0x4293A0 g_confirm_items
// SYMBOL 0x4296D0 g_msg_sorted
// SYMBOL 0x43DCB0 g_album


#define MSG_X (*(WORD *)&g_state.vars[212])
#define MSG_Y (*(WORD *)&g_state.vars[214])

void    buf_fill_rect(HGLOBAL h, WORD x0, WORD y0, WORD x1, WORD y1, WORD c);
void    msg_run(short x, short y, BYTE *msg, WORD fg, short shadow, int a, int b);
short   menu_run(BYTE **items, WORD n, BYTE *enable, short def, int a, int b, int c);
void    text_draw_glyph(short x, short y, WORD code, WORD fg, WORD shadow);
int     str_format(char *buf, char *fmt, ...);
void    show_back(void);
void    blit_back_to_front(RECT *r);
int     album_copy_entry(AlbumEntry *dst, AlbumEntry *src);
int     album_char_id(AlbumEntry *e);
void    album_save(void);
void    wait_confirm(void);

CTX(2, 4, album_sort)

// FUNCTION 0x410BC0
int album_sort(void)
{
    int n;
    short dedup;
    int same;
    int ret;
    int j;
    int i;
    int day;
    short mode;
    int k;
    AlbumEntry *q;
    AlbumEntry *p;
    Album tmp;
    AlbumEntry *a;
    BYTE en[3];

    ret = 0;
    memset(en, 1, 3);
    do {
        show_back();
        msg_run(232, 128, g_msg_sort_title, 0xE5, 0xE4, 0, 0);
        blit_back_to_front(&g_dirty_rect);
        MSG_X = 240;
        MSG_Y = 180;
        mode = menu_run(g_sort_items, 3, en, -1, 1, 0, 1);
        if (mode == -1)
            break;
        show_back();
        msg_run(200, 180, g_msg_dedup, 0xE5, 0xE4, 0, 0);
        blit_back_to_front(&g_dirty_rect);
        MSG_X = 288;
        MSG_Y = 220;
        dedup = menu_run(g_confirm_items, 2, en, -1, 1, 0, 1);
    } while (dedup == -1);
    if (mode != -1 && dedup != -1) {
        n = g_album.count;
        tmp = g_album;
        for (i = 0; i < g_album.count; i++)
            tmp.entries[i].mark = 1;
        if (dedup == 0) {
            day = 0;
            if (day < g_album.count) {
                do {
                    if (tmp.entries[day].mark) {
                        q = &tmp.entries[day];
                        for (j = day + 1; j < n; j++) {
                            same = 1;
                            if (q->bg != tmp.entries[j].bg || q->cg_v != tmp.entries[j].cg_v || q->cg_h != tmp.entries[j].cg_h)
                                same = 0;
                            if (same) {
                                for (k = 0; k < 6; k++) {
                                    if (tmp.entries[j].chr_order[k] != q->chr_order[k] || tmp.entries[j].chr_id[k] != q->chr_id[k]) {
                                        same = 0;
                                        break;
                                    }
                                }
                                if (same)
                                    tmp.entries[j].mark = 0;
                            }
                        }
                    }
                    day++;
                } while (day < n);
            }
        }
        g_album.count = 0;
        p = g_album.entries;
        if (mode == 0) {
        for (day = 0; day < 70; day++) {
            if (g_album.count >= n)
                break;
            for (i = 0; i < n; i++) {
                if (g_album.count >= n)
                    break;
                a = &tmp.entries[i];
                if (a->mark && a->day == day) {
                    a->mark = 0;
                    album_copy_entry(p, a);
                    g_album.count++;
                    p = &g_album.entries[g_album.count];
                }
            }
        }
        for (i = 0; i < n; i++) {
            if (g_album.count >= n)
                break;
            a = &tmp.entries[i];
                if (a->mark && a->day == 0xFF) {
                a->mark = 0;
                album_copy_entry(p, a);
                g_album.count++;
                p = &g_album.entries[g_album.count];
            }
        }
        } else if (mode == 1) {
        for (day = 0; day < 9; day++) {
            if (g_album.count >= n)
                break;
            for (i = 0; i < n; i++) {
                if (g_album.count >= n)
                    break;
                a = &tmp.entries[i];
                if (a->mark && album_char_id(a) == day) {
                    a->mark = 0;
                    album_copy_entry(p, a);
                    g_album.count++;
                    p = &g_album.entries[g_album.count];
                }
            }
        }
        } else {
        for (i = 0; i < n; i++) {
            if (g_album.count >= n)
                break;
            a = &tmp.entries[i];
                if (a->mark && a->bg != 0xFF) {
                a->mark = 0;
                album_copy_entry(p, a);
                g_album.count++;
                p = &g_album.entries[g_album.count];
            }
        }
        for (i = 0; i < n; i++) {
            if (g_album.count >= n)
                break;
            a = &tmp.entries[i];
                if (a->mark && a->cg_v != 0xFF) {
                a->mark = 0;
                album_copy_entry(p, a);
                g_album.count++;
                p = &g_album.entries[g_album.count];
            }
        }
        for (i = 0; i < n; i++) {
            if (g_album.count >= n)
                break;
            a = &tmp.entries[i];
                if (a->mark && a->cg_h != 0xFF) {
                a->mark = 0;
                album_copy_entry(p, a);
                g_album.count++;
                p = &g_album.entries[g_album.count];
            }
        }
        }
        album_save();
        show_back();
        msg_run(200, 200, g_msg_sorted, 0xE5, 0xE4, 0, 0);
        blit_back_to_front(&g_dirty_rect);
        wait_confirm();
        ret = 1;
    }
    show_back();
    return ret;
}

CTX(2, 9, save_slot_draw)

// FUNCTION 0x414980
void save_slot_draw(short slot, SaveInfo *info, WORD color, short shadow)
{
    int y;
    WORD a;
    int n;
    char buf[80];
    short c;
    WORD d;
    short x;
    WORD b;
    int ty;
    int i;

    (short)y = slot * 86;
    a = y + 40;
    b = a + 3;
    if (shadow != -1)
        buf_fill_rect(g_front_buffer, 66, a + 2, 577, b + 2, shadow);
    buf_fill_rect(g_front_buffer, 64, a, 575, b, color);
    b = y + 44;
    a = b + 77;
    if (shadow != -1)
        buf_fill_rect(g_front_buffer, 66, b + 2, 69, a + 2, shadow);
    buf_fill_rect(g_front_buffer, 64, b, 67, a, color);
    if (shadow != -1)
        buf_fill_rect(g_front_buffer, 574, b + 2, 577, a + 2, shadow);
    buf_fill_rect(g_front_buffer, 572, b, 575, a, color);
    c = y + 118;
    d = c + 3;
    if (shadow != -1)
        buf_fill_rect(g_front_buffer, 66, c + 2, 577, d + 2, shadow);
    buf_fill_rect(g_front_buffer, 64, c, 575, d, color);
    (short)ty = y + 56;
    msg_run(96, ty, g_slot_names[slot], color, shadow, 0, 0);
    if (!info->valid) {
        msg_run(272, (slot + 1) * 86, g_msg_slot_empty, color, shadow, 0, 0);
        return;
    }
    for (i = 0; i < 6; i++) {
        n = info->name[i];
        x = 272 + i * 24;
        if (n != 0xFFFF)
            text_draw_glyph(x, ty, n, color, shadow);
    }
    str_format(buf, "%c%c%!2d%c%c%!2d%c%c%!2d%c%c%!2d%c%c%c", 0xB6, 0, info->month, g_glyph_date[2], g_glyph_date[3], info->day, g_glyph_date[4], g_glyph_date[5], info->hour, g_glyph_date[8], g_glyph_date[9], info->minute, g_glyph_date[10], g_glyph_date[11], g_glyph_end[0]);
    msg_run(272, (slot + 1) * 86, (BYTE *)buf, color, shadow, 0, 0);
}
