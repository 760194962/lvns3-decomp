#include "match.h"

// SYMBOL 0x434E34 g_msg_x
// SYMBOL 0x434E36 g_msg_y
// SYMBOL 0x43DCB0 g_album
// SYMBOL 0x4293A0 g_confirm_items
// SYMBOL 0x429678 g_str_alb_date_q
// SYMBOL 0x4296EC g_glyph_slash
// SYMBOL 0x429D80 g_weekday_names
// SYMBOL 0x42784C g_album_ghost_idx
// SYMBOL 0x4278C0 g_album_v_lists
// SYMBOL 0x427938 g_album_h_lists
// SYMBOL 0x429CB0 g_aff_names
// SYMBOL 0x429750 g_str_alb_other
// SYMBOL 0x429DA0 g_str_rate_total
// SYMBOL 0x429DB0 g_str_rate_pct
// SYMBOL 0x41DD20 str_format
// SYMBOL 0x415F70 weather_set
// SYMBOL 0x421560 chr_load
// SYMBOL 0x410090 cg_load_v
// SYMBOL 0x40FF70 cg_load_h
// SYMBOL 0x405930 bg_load
// SYMBOL 0x406160 pal_apply_filter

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
extern WORD  g_msg_x, g_msg_y;
extern BYTE *g_confirm_items[];
extern BYTE  g_str_alb_date_q[], g_str_alb_other[], g_str_rate_total[], g_str_rate_pct[];
extern BYTE  g_glyph_slash[];
extern BYTE *g_weekday_names[], *g_aff_names[];
extern BYTE *g_album_v_lists[], *g_album_h_lists[];
extern int   g_album_ghost_idx;

int   album_save(void);
void  show_back(void);
int   str_format(char *buf, char *fmt, ...);
void *msg_run(WORD x, WORD y, void *src, WORD col, WORD shadow, DWORD a5, int a6);
short menu_run(BYTE **items, WORD n, BYTE *en, int def, int a, int b, int c);
void  blit_back_to_front(RECT *r);
void  buf_copy(HGLOBAL dst, HGLOBAL src);
void  bg_load(BYTE id);
void  cg_load_v(WORD id);
void  cg_load_h(WORD id);
void  chr_load(int slot, WORD id);
WORD  random_byte(WORD n);
void  pal_apply_filter(BYTE filter, BYTE fade);
void  weather_set(int mode);
void  wait_click(void);

// FUNCTION 0x411080
int album_char_id(AlbumEntry *e)
{
    int i, c;

    if (e->bg != 0xFF) {
        for (i = 0; i < 6; i++) {
            c = (WORD)(e->chr_id[i] >> 8);
            if (c == 0x12 || c == 0x1A || c == 0x1D)
                c = 1;
            if (c == 0x13)
                c = 2;
            if (c == 0x16)
                c = 6;
            if (c == 0x0A || c == 0x11)
                c = 8;
            if (c != 0)
                c--;
            if (c >= 0 && c < 8)
                break;
        }
    } else if (e->cg_h != 0xFF) {
        c = (e->cg_h >> 4) - 1;
    } else {
        c = (e->cg_v >> 4) - 1;
    }
    if ((DWORD)c > 8)
        c = 8;
    return c;
}

// FUNCTION 0x411110
int album_date_setting(void)
{
    BYTE en[2];
    int  cur, r;

    memset(en, 1, 2);
    show_back();
    msg_run(208, 180, g_str_alb_date_q, 0xE5, 0xE4, 0, 0);
    blit_back_to_front(&g_dirty_rect);
    g_msg_x = 288;
    g_msg_y += 8;
    cur = g_album.date_hide;
    r = menu_run(g_confirm_items, 2, en, cur, 1, 0, 1);
    if (r != -1) {
        g_album.date_hide = (BYTE)r;
        album_save();
    }
    show_back();
    return 1;
}

// FUNCTION 0x4111B0
int album_draw_stamp(AlbumEntry *e)
{
    char buf[80];
    int  month, day, wd;

    day = e->day - 1;
    if (day < 31) {
        month = 3;
        day++;
    } else {
        day -= 31;
        if (day < 30) {
            month = 4;
            day++;
        } else {
            day -= 30;
            if (day <= 30) {
                month = 5;
                day++;
            } else {
                day = 0xFF;     /* month stays unset, as in the original */
            }
        }
    }
    if (day != 0xFF) {
        wd = e->weekday;
        if (wd >= 7)
            wd = 0;
        str_format(buf, "%c%c%!02d%c%c%!02d%c", 0xB6, 0, month, g_glyph_slash[0], g_glyph_slash[1], day, 0xAF);
        msg_run(400, 450, buf, 0xE8, 0xE4, 0, 0);
        msg_run(528, 450, g_weekday_names[wd], 0xE8, 0xE4, 0, 0);
    } else {
        str_format(buf, "%c%c%!02d%c%c%!02d%c", 0xB6, 0, 999, g_glyph_slash[0], g_glyph_slash[1], 999, 0xAF);
        msg_run(400, 450, buf, 0xE8, 0xE4, 0, 0);
        str_format(buf, "%c%c%!03d%c", 0xB6, 0, 9999, 0xAF);
        msg_run(528, 450, buf, 0xE8, 0xE4, 0, 0);
    }
    return 1;
}

extern int ctx_album_render_0;
extern int ctx_album_render_1;
extern int ctx_album_render_2;
extern int ctx_album_render_3;
extern int ctx_album_render_4;
extern int ctx_album_render_5;
extern int ctx_album_render_6;
extern int ctx_album_render_7;
extern int ctx_album_render_8;
extern int ctx_album_render_9;
extern int ctx_album_render_10;
extern int ctx_album_render_11;
extern int ctx_album_render_12;

// FUNCTION 0x411350
int album_render(AlbumEntry *e)
{
    int k, i;

    if (e->bg != 0xFF) {
        bg_load(e->bg);
        if (e->bg % 50 == 39 && random_byte(2) * 2 / 256 == 0) {
            if (++g_album_ghost_idx >= 10)
                g_album_ghost_idx = 0;
            chr_load(0, (WORD)(g_album_ghost_idx + 0x1701));
        }
        random_byte(1);
        for (k = 0; k < 6; k++)
            for (i = 0; i < 6; i++)
                if (e->chr_order[i] == (BYTE)k && e->chr_id[i] != 0xFFFF)
                    chr_load(i, e->chr_id[i]);
    } else if (e->cg_v != 0xFF) {
        cg_load_v(e->cg_v);
    } else if (e->cg_h != 0xFF) {
        cg_load_h(e->cg_h);
    }
    if (e->filter)
        pal_apply_filter(e->filter, 0);
    if (!g_album.date_hide) {
        buf_copy(g_front_buffer, g_back_buffer);
        album_draw_stamp(e);
        buf_copy(g_back_buffer, g_front_buffer);
    }
    if (e->bg != 0xFF)
        weather_set(e->weather);
    return 1;
}

// FUNCTION 0x4114D0
int album_copy_entry(BYTE *dst, BYTE *src)
{
    int i;

    for (i = 0; i < 32; i++)
        *dst++ = *src++;
    return 1;
}

// FUNCTION 0x411F10
void album_rate(void)
{
    int  all_got, all_total;
    int  total[9], got[9];
    char buf[80];
    int  c, i, n, pct;
    BYTE id;
    short y;

    show_back();
    all_total = 0;
    all_got = 0;
    for (c = 0; c < 9; c++) {
        total[c] = 0;
        got[c] = 0;
        for (i = 0;; i++) {
            id = g_album_v_lists[c][i];
            if (id == 0xFF)
                break;
            total[c]++;
            for (n = 0; n < g_album.count; n++) {
                if (g_album.entries[n].cg_v == id) {
                    got[c]++;
                    break;
                }
            }
        }
        for (i = 0;; i++) {
            id = g_album_h_lists[c][i];
            if (id == 0xFF)
                break;
            total[c]++;
            for (n = 0; n < g_album.count; n++) {
                if (g_album.entries[n].cg_h == id) {
                    got[c]++;
                    break;
                }
            }
        }
        all_got += got[c];
        all_total += total[c];
    }
    pct = all_got * 100 / all_total;
    if (pct < 0)
        pct = 0;
    if (pct > 100)
        pct = 100;
    for (c = 0; c < 9; c++) {
        got[c] = got[c] * 100 / total[c];
        if (got[c] < 0)
            got[c] = 0;
        if (got[c] > 100)
            got[c] = 100;
    }
    msg_run(216, 60, g_str_rate_total, 0xE5, 0xE4, 0, 0);
    str_format(buf, "%c%c%!3d%c", 0xB6, 0, pct, 0xAF);
    msg_run(g_msg_x, g_msg_y, buf, 0xE5, 0xE4, 0, 0);
    msg_run(g_msg_x, g_msg_y, g_str_rate_pct, 0xE5, 0xE4, 0, 0);
    y = 120;
    for (c = 0; c < 9; c++) {
        if (c < 8)
            msg_run(200, y, g_aff_names[c], 0xE5, 0xE4, 0, 0);
        else
            msg_run(200, y, g_str_alb_other, 0xE5, 0xE4, 0, 0);
        str_format(buf, "%c%c%!3d%c", 0xB6, 0, got[c], 0xAF);
        msg_run(352, y, buf, 0xE5, 0xE4, 0, 0);
        msg_run(g_msg_x, y, g_str_rate_pct, 0xE5, 0xE4, 0, 0);
        y += 36;
    }
    blit_back_to_front(&g_dirty_rect);
    wait_click();
    show_back();
}
