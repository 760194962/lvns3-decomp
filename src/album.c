/* Memories Album & LVNS3.ALB persistence (0x410630-0x411F10).
 *
 * Hand-cleaned from src/auto/. Behaviour notes: docs/extras-and-endings.md.
 * LVNS3.ALB layout (0x2100 = 8448 bytes):
 *   +0x000..+0x0E2  227-byte random XOR/add key
 *   +0x0E4          u32 entry count (0..256)
 *   +0x0E8          u8  date_hide flag (0 = draw red camera stamp, 1 = hide)
 *   +0x0EC..+0x20EB 256 x 32-byte AlbumEntry records
 *   +0x20F4         u32 plaintext byte-sum checksum
 */
#include "lvns3.h"

typedef struct AlbumEntry {
    BYTE bg;            /* +0x00: background id (0xFF none) */
    BYTE cg_v;          /* +0x01: V-CG id (0xFF none) */
    BYTE cg_h;          /* +0x02: H-CG id (0xFF none) */
    BYTE weather;       /* +0x03: weather mode */
    BYTE filter;        /* +0x04: colour filter */
    BYTE day;           /* +0x05: var 0xAB (day of Mar/Apr/May, 0xFF none) */
    BYTE weekday;       /* +0x06: var 0xAD (0..6) */
    BYTE mark;          /* +0x07: scratch flag during sort/dedup */
    WORD chr_id[6];     /* +0x08..+0x13: character sprite IDs */
    WORD chr_order[6];  /* +0x14..+0x1F: character draw Z-order */
} AlbumEntry;

/* Album buffer shortcuts inside g_album_buf (0x43DCB0, 0x2100 bytes) */
extern DWORD       g_album_count;             /* 0x43DD94 g_album_buf[+0xE4] */
extern BYTE        g_album_date_hide;         /* 0x43DD98 g_album_buf[+0xE8] */
extern AlbumEntry  g_album_entries[ALBUM_MAX];/* 0x43DD9C g_album_buf[+0xEC] */
extern DWORD       g_album_checksum;          /* 0x43FDA4 g_album_buf[+0x20F4] */

/* Album tables & strings */
extern const BYTE  g_album_menu_en[6];        /* 0x427840 */
extern int         g_album_ghost_idx;         /* 0x42784C 0..9 -> C1701..C170A */
extern const BYTE *g_album_v_lists[9];        /* 0x4278C0 0xFF-terminated V-CG tables */
extern const BYTE *g_album_h_lists[9];        /* 0x427938 0xFF-terminated H-CG tables */
extern const BYTE  g_str_alb_title[];         /* 0x429028 思い出のアルバム */
extern const BYTE  g_str_alb_init_q[];        /* 0x429310 */
extern const BYTE  g_str_alb_init_done[];     /* 0x429330 */
extern const BYTE  g_str_confirm_ask[];       /* 0x429370 よろしいですか？ */
extern const BYTE *g_confirm_items[2];        /* 0x4293A0 はい / いいえ */
extern const BYTE  g_str_alb_sort_title[];    /* 0x4294E0 */
extern const BYTE *g_alb_main_items[6];       /* 0x429548 */
extern const BYTE *g_alb_viewer_items[6];     /* 0x4295D0 */
extern const BYTE *g_alb_sort_items[3];       /* 0x429620 */
extern const BYTE  g_str_alb_info_title[];    /* 0x429630 */
extern const BYTE  g_str_alb_slash[];         /* 0x429640 */
extern const BYTE  g_str_alb_unit[];          /* 0x429650 */
extern const BYTE  g_str_alb_dedup_q[];       /* 0x429658 */
extern const BYTE  g_str_alb_date_q[];        /* 0x429678 */
extern const BYTE  g_str_alb_del_q[];         /* 0x429690 */
extern const BYTE  g_str_alb_del_done[];      /* 0x4296B0 */
extern const BYTE  g_str_alb_sort_done[];     /* 0x4296D0 */
extern const BYTE  g_glyph_slash[2];          /* 0x4296EC..0x4296ED '/' */
extern const BYTE  g_str_alb_lbl_date[];      /* 0x4296F0 */
extern const BYTE  g_str_alb_lbl_type[];      /* 0x429700 */
extern const BYTE  g_str_alb_lbl_char[];      /* 0x429710 */
extern const BYTE  g_str_alb_type_bg[];       /* 0x429720 */
extern const BYTE  g_str_alb_type_v[];        /* 0x429730 */
extern const BYTE  g_str_alb_type_h[];        /* 0x429740 */
extern const BYTE  g_str_alb_other[];         /* 0x429750 その他 */
extern const BYTE  g_str_alb_view_btn[];      /* 0x429760 見る (at 0x42975B+5) */
extern const BYTE  g_glyph_month[2];          /* 0x429BB2..0x429BB3 */
extern const BYTE  g_glyph_day[2];            /* 0x429BB4..0x429BB5 */
extern const BYTE *g_aff_names[8];            /* 0x429CB0 */
extern const BYTE *g_weekday_names[7];        /* 0x429D80 */
extern const BYTE  g_str_rate_total[];        /* 0x429DA0 */
extern const BYTE  g_str_rate_pct[];          /* 0x429DB0 '%' */

extern BYTE        g_cg_v;                    /* 0x434D4C */
extern BYTE        g_cg_h;                    /* 0x434D4D */
extern WORD        g_msg_x;                   /* 0x434E34 */
extern WORD        g_msg_y;                   /* 0x434E36 */
extern WORD        g_weather_draw_only;       /* 0x43CA08 */

/* Cross-module prototypes */
void    cd_play(BYTE n, int loop);                                        /* 0x401230 */
void    cd_fade_out(void);                                                /* 0x401520 */
void    buf_copy(HGLOBAL dst, HGLOBAL src);                               /* 0x403D00 */
void    blit_back_to_front(RECT *dirty);                                  /* 0x404190 */
void    bg_load(BYTE id);                                                 /* 0x405930 */
void    pal_apply_filter(BYTE filter, BYTE fade);                         /* 0x406160 */
void    trans_out(short fx);                                              /* 0x408EE0 */
HGLOBAL file_load(const char *name, DWORD *out_size);                     /* 0x40C110 */
int     file_save(const char *name, const void *buf, DWORD size);         /* 0x40C210 */
void    pal_dim(void);                                                    /* 0x40ED00 */
void    pal_undim(void);                                                  /* 0x40EFA0 */
void    cg_load_h(BYTE id);                                               /* 0x40FF70 */
void    cg_load_v(BYTE id);                                               /* 0x410090 */
int     confirm_dialog(const BYTE *question);                             /* 0x410240 */
void    msg_run(WORD x, WORD y, const BYTE *msg, WORD col, WORD sh, int a, int b); /* 0x4121A0 */
WORD    menu_run(const BYTE **items, WORD count, const BYTE *enabled,
                 WORD init_cur, WORD allow_cancel, WORD in_choice, WORD auto_move); /* 0x4157D0 */
void    weather_set(BYTE mode);                                           /* 0x415F70 */
void    weather_stop(void);                                               /* 0x416570 */
void    weather_redraw(void);                                             /* 0x4165D0 */
void    text_clear(void);                                                 /* 0x416690 */
void    show_back(void);                                                  /* 0x418BB0 */
void    trans_in(short fx);                                               /* 0x41A180 */
void    str_format(char *dst, const char *fmt, ...);                      /* 0x41DD20 */
void    chr_load(int slot, WORD id);                                      /* 0x421560 */

int     album_save(void);
int     album_viewer(void);
int     album_sort(void);
int     album_init(void);
int     album_date_setting(void);
void    album_rate(void);
int     album_info(int *idx_io);

/* 0x410630: encrypt g_album_buf in place with a 227-byte random key and checksum at +0x20F4. */
int album_encode(void)
{
    int i;
    DWORD sum = 0;

    random_byte(1);
    for (i = 0; i < ALBUM_KEY_LEN; i++)
        g_album_buf[i] = (BYTE)random_byte(2);
    random_byte(1);
    for (i = 0; i < 3; i++)
        g_album_buf[0xE9 + i] = (BYTE)random_byte(2);
    random_byte(1);
    for (i = 0; i < 5; i++)
        g_album_buf[0x20EC + i] = (BYTE)random_byte(2);
    random_byte(1);
    for (i = 0; i < 6; i++)
        g_album_buf[0x20F8 + i] = (BYTE)random_byte(2);

    g_album_checksum = 0;
    for (i = 0; i < ALBUM_SIZE; i++)
        sum += g_album_buf[i];
    for (i = ALBUM_KEY_LEN; i < ALBUM_SIZE; i++)
        g_album_buf[i] = (BYTE)(g_album_buf[i] + g_album_buf[i % ALBUM_KEY_LEN] + (BYTE)i);
    g_album_checksum = sum;
    return 1;
}

/* 0x410710: decrypt g_album_buf in place and verify byte-sum checksum at +0x20F4. */
int album_decode(void)
{
    DWORD expected = g_album_checksum;
    DWORD sum = 0;
    int i;

    for (i = ALBUM_KEY_LEN; i < ALBUM_SIZE; i++)
        g_album_buf[i] = (BYTE)(g_album_buf[i] - (g_album_buf[i % ALBUM_KEY_LEN] + (BYTE)i));
    g_album_checksum = 0;
    for (i = 0; i < ALBUM_SIZE; i++)
        sum += g_album_buf[i];
    return (sum == expected) ? 1 : 0;
}

/* 0x410880: read and decrypt LVNS3.ALB into g_album_buf. */
int album_load(void)
{
    DWORD size = 0;
    int ok = 0;
    HGLOBAL h = file_load("LVNS3.ALB", &size);

    if (size == ALBUM_SIZE) {
        const BYTE *src = (const BYTE *)mem_lock(h);
        memcpy(g_album_buf, src, ALBUM_SIZE);
        ok = album_decode();
    }
    if (!ok)
        g_album_count = 0;
    handle_free(&h);
    return ok;
}

/* 0x4108F0: encrypt and write LVNS3.ALB, then decrypt back for live use. */
int album_save(void)
{
    if (album_encode()) {
        file_save("LVNS3.ALB", g_album_buf, ALBUM_SIZE);
        album_decode();
    } else {
        g_album_count = 0;
    }
    return 1;
}

/* 0x4114D0: copy one 32-byte album entry. */
int album_copy_entry(AlbumEntry *dst, const AlbumEntry *src)
{
    memcpy(dst, src, sizeof(AlbumEntry));
    return 1;
}

/* 0x410930: add current scene/CG to g_album_entries (returns 1 if added, 0 if dup/full). */
int album_add(int check_date)
{
    int i, s;

    for (i = 0; i < (int)g_album_count; i++) {
        const AlbumEntry *e = &g_album_entries[i];
        int same = (e->bg == g_bg_shown && e->cg_v == g_cg_v && e->cg_h == g_cg_h);
        if (same) {
            for (s = 0; s < 6; s++) {
                if (e->chr_order[s] != g_chr_order[s] || e->chr_id[s] != g_chr_id[s]) {
                    same = 0;
                    break;
                }
            }
        }
        if (check_date && same) {
            if (e->day != g_vars[0xAB] || e->weekday != g_vars[0xAD])
                same = 0;
        }
        if (same)
            return 0;
    }

    if ((int)g_album_count >= ALBUM_MAX)
        return 0;

    {
        AlbumEntry *dst = &g_album_entries[g_album_count];
        dst->bg = g_bg_shown;
        dst->cg_v = g_cg_v;
        dst->cg_h = g_cg_h;
        dst->weather = g_weather;
        dst->filter = g_color_filter;
        dst->day = g_vars[0xAB];
        dst->weekday = g_vars[0xAD];
        dst->mark = 0;
        for (s = 0; s < 6; s++) {
            dst->chr_id[s] = g_chr_id[s];
            dst->chr_order[s] = g_chr_order[s];
        }
        g_album_count++;
    }
    return 1;
}

/* 0x411080: classify album entry into heroine 0..7, or 8 (その他). */
int album_char_id(const AlbumEntry *e)
{
    int id = 8;

    if (e->bg != 0xFF) {
        int s;
        for (s = 0; s < 6; s++) {
            int hi = e->chr_id[s] >> 8;
            if (hi == 18 || hi == 26 || hi == 29) hi = 1;
            if (hi == 19) hi = 2;
            if (hi == 22) hi = 6;
            if (hi == 10 || hi == 17) hi = 8;
            if (hi > 0 && hi <= 8)
                return hi - 1;
            if (hi == 0)
                return 0;
        }
    } else if (e->cg_h != 0xFF) {
        id = (e->cg_h >> 4) - 1;
    } else {
        id = (e->cg_v >> 4) - 1;
    }
    return ((DWORD)id <= 8) ? id : 8;
}

/* 0x4111B0: draw red camera date stamp MM/DD + weekday at (400, 450) / (528, 450). */
int album_draw_stamp(const AlbumEntry *e)
{
    char buf[80];
    int d = (int)e->day - 1;
    int mon = 0, day = 0xFF;

    if (d < 31)          { mon = 3; day = d + 1; }
    else if (d - 31 < 30){ mon = 4; day = d - 30; }
    else if (d - 61 <= 30){ mon = 5; day = d - 60; }

    if (day == 0xFF) {
        str_format(buf, "%c%c%!02d%c%c%!02d%c",
                   182, 0, 999, g_glyph_slash[0], g_glyph_slash[1], 999, 175);
        msg_run(400, 450, (const BYTE *)buf, PAL_TEXT_CURSOR, PAL_TEXT_BLACK, 0, 0);
        str_format(buf, "%c%c%!03d%c", 182, 0, 9999, 175);
        msg_run(528, 450, (const BYTE *)buf, PAL_TEXT_CURSOR, PAL_TEXT_BLACK, 0, 0);
    } else {
        int wd = (e->weekday < 7) ? e->weekday : 0;
        str_format(buf, "%c%c%!02d%c%c%!02d%c",
                   182, 0, mon, g_glyph_slash[0], g_glyph_slash[1], day, 175);
        msg_run(400, 450, (const BYTE *)buf, PAL_TEXT_CURSOR, PAL_TEXT_BLACK, 0, 0);
        msg_run(528, 450, g_weekday_names[wd], PAL_TEXT_CURSOR, PAL_TEXT_BLACK, 0, 0);
    }
    return 1;
}

/* 0x411350: render an album entry into g_back_buffer, including the 50% ghost photo
 * Easter egg (C1701..C170A) when bg % 50 == 39, filter, date stamp, and weather. */
int album_render(const AlbumEntry *e)
{
    if (e->bg != 0xFF) {
        int z, s;
        bg_load(e->bg);
        if ((e->bg % 50) == 39 && ((random_byte(2) * 2) >> 8) == 0) {
            g_album_ghost_idx = (g_album_ghost_idx + 1) % 10;
            chr_load(0, (WORD)(0x1701 + g_album_ghost_idx));
        }
        random_byte(1);
        for (z = 0; z < 6; z++) {
            for (s = 0; s < 6; s++) {
                if (e->chr_order[s] == (WORD)z && e->chr_id[s] != 0xFFFF)
                    chr_load(s, e->chr_id[s]);
            }
        }
    } else if (e->cg_v != 0xFF) {
        cg_load_v(e->cg_v);
    } else if (e->cg_h != 0xFF) {
        cg_load_h(e->cg_h);
    }

    if (e->filter)
        pal_apply_filter(e->filter, 0);
    if (!g_album_date_hide) {
        buf_copy(g_front_buffer, g_back_buffer);
        album_draw_stamp(e);
        buf_copy(g_back_buffer, g_front_buffer);
    }
    if (e->bg != 0xFF)
        weather_set(e->weather);
    return 1;
}

/* 0x410770: アルバムの初期化 — confirm and wipe all album entries. */
int album_init(void)
{
    static const BYTE yn_en[2] = { 1, 1 };

    show_back();
    msg_run(184, 180, g_str_alb_init_q, PAL_TEXT_WHITE, PAL_TEXT_BLACK, 0, 0);
    msg_run(224, 212, g_str_confirm_ask, PAL_TEXT_WHITE, PAL_TEXT_BLACK, 0, 0);
    blit_back_to_front(&g_dirty_rect);
    g_msg_x = 288;
    g_msg_y = (WORD)(g_msg_y + 8);
    if (menu_run(g_confirm_items, 2, yn_en, 0xFFFF, 1, 0, 1) == 0) {
        g_album_count = 0;
        g_album_date_hide = 0;
        album_save();
        text_clear();
        msg_run(184, 180, g_str_alb_init_done, PAL_TEXT_WHITE, PAL_TEXT_BLACK, 0, 0);
        if (!g_weather || !g_weather_enable)
            blit_back_to_front(&g_dirty_rect);
        wait_confirm();
        text_clear();
    }
    show_back();
    return 1;
}

/* 0x411110: 日付の表示設定 — toggle red camera date stamp. */
int album_date_setting(void)
{
    static const BYTE yn_en[2] = { 1, 1 };
    WORD res;

    show_back();
    msg_run(208, 180, g_str_alb_date_q, PAL_TEXT_WHITE, PAL_TEXT_BLACK, 0, 0);
    blit_back_to_front(&g_dirty_rect);
    g_msg_x = 288;
    g_msg_y = (WORD)(g_msg_y + 8);
    res = menu_run(g_confirm_items, 2, yn_en, g_album_date_hide, 1, 0, 1);
    if (res != 0xFFFF) {
        g_album_date_hide = (BYTE)res;
        album_save();
    }
    show_back();
    return 1;
}

/* 0x410BC0: アルバムの整理 — sort by date (0), character (1), or type (2), with optional dedup. */
int album_sort(void)
{
    static const BYTE en3[3] = { 1, 1, 1 };
    WORD mode, dedup = 0xFFFF;
    int sorted = 0;

    do {
        show_back();
        msg_run(232, 128, g_str_alb_sort_title, PAL_TEXT_WHITE, PAL_TEXT_BLACK, 0, 0);
        blit_back_to_front(&g_dirty_rect);
        g_msg_x = 240;
        g_msg_y = 180;
        mode = menu_run(g_alb_sort_items, 3, en3, 0xFFFF, 1, 0, 1);
        if (mode == 0xFFFF)
            break;
        show_back();
        msg_run(200, 180, g_str_alb_dedup_q, PAL_TEXT_WHITE, PAL_TEXT_BLACK, 0, 0);
        blit_back_to_front(&g_dirty_rect);
        g_msg_x = 288;
        g_msg_y = 220;
        dedup = menu_run(g_confirm_items, 2, en3, 0xFFFF, 1, 0, 1);
    } while (dedup == 0xFFFF);

    if (mode != 0xFFFF && dedup != 0xFFFF) {
        AlbumEntry tmp[ALBUM_MAX];
        int orig_n = (int)g_album_count;
        int i, j, k;

        memcpy(tmp, g_album_entries, sizeof tmp);
        for (i = 0; i < orig_n; i++)
            tmp[i].mark = 1;

        if (dedup == 0) { /* はい: remove duplicates ignoring date */
            for (i = 0; i < orig_n; i++) {
                if (!tmp[i].mark) continue;
                for (j = i + 1; j < orig_n; j++) {
                    int same = (tmp[i].bg == tmp[j].bg &&
                                tmp[i].cg_v == tmp[j].cg_v &&
                                tmp[i].cg_h == tmp[j].cg_h);
                    for (k = 0; same && k < 6; k++) {
                        if (tmp[i].chr_order[k] != tmp[j].chr_order[k] ||
                            tmp[i].chr_id[k] != tmp[j].chr_id[k])
                            same = 0;
                    }
                    if (same)
                        tmp[j].mark = 0;
                }
            }
        }

        g_album_count = 0;
        if (mode == 0) { /* By date (days 0..69, then 0xFF) */
            for (k = 0; k < 70 && (int)g_album_count < orig_n; k++) {
                for (i = 0; i < orig_n && (int)g_album_count < orig_n; i++) {
                    if (tmp[i].mark && tmp[i].day == (BYTE)k) {
                        tmp[i].mark = 0;
                        album_copy_entry(&g_album_entries[g_album_count++], &tmp[i]);
                    }
                }
            }
            for (i = 0; i < orig_n && (int)g_album_count < orig_n; i++) {
                if (tmp[i].mark && tmp[i].day == 0xFF) {
                    tmp[i].mark = 0;
                    album_copy_entry(&g_album_entries[g_album_count++], &tmp[i]);
                }
            }
        } else if (mode == 1) { /* By heroine 0..8 */
            for (k = 0; k < 9 && (int)g_album_count < orig_n; k++) {
                for (i = 0; i < orig_n && (int)g_album_count < orig_n; i++) {
                    if (tmp[i].mark && album_char_id(&tmp[i]) == k) {
                        tmp[i].mark = 0;
                        album_copy_entry(&g_album_entries[g_album_count++], &tmp[i]);
                    }
                }
            }
        } else { /* By type: BG scenes, then V-CG, then H-CG */
            for (i = 0; i < orig_n && (int)g_album_count < orig_n; i++) {
                if (tmp[i].mark && tmp[i].bg != 0xFF) {
                    tmp[i].mark = 0;
                    album_copy_entry(&g_album_entries[g_album_count++], &tmp[i]);
                }
            }
            for (i = 0; i < orig_n && (int)g_album_count < orig_n; i++) {
                if (tmp[i].mark && tmp[i].cg_v != 0xFF) {
                    tmp[i].mark = 0;
                    album_copy_entry(&g_album_entries[g_album_count++], &tmp[i]);
                }
            }
            for (i = 0; i < orig_n && (int)g_album_count < orig_n; i++) {
                if (tmp[i].mark && tmp[i].cg_h != 0xFF) {
                    tmp[i].mark = 0;
                    album_copy_entry(&g_album_entries[g_album_count++], &tmp[i]);
                }
            }
        }

        album_save();
        show_back();
        msg_run(200, 200, g_str_alb_sort_done, PAL_TEXT_WHITE, PAL_TEXT_BLACK, 0, 0);
        blit_back_to_front(&g_dirty_rect);
        wait_confirm();
        sorted = 1;
    }

    show_back();
    return sorted;
}

/* 0x4117D0: photo info & jump dialog (index, date, character, type, ◀10 / ◀ / 見る / ▶ / 10▶). */
int album_info(int *idx_io)
{
    static const BYTE en5[5] = { 1, 1, 1, 1, 1 };
    char b0[20], b1[20], b2[20], b3[20], b4[20], tmp[80];
    const BYTE *btns[5];
    int orig = *idx_io;
    int cur = 2, dirty = 1, jump = 0;
    int i;

    if (*idx_io >= (int)g_album_count)
        *idx_io = (int)g_album_count - 1;

    /* Build the 5 positioned button strings at y = 320 (0x0140) */
    str_format(b0, "%c%c%c%c%c%c%c%c%c%!d%c", 185, 20, 186, 64, 1, 182, 0, 0, 249, 10, 175);
    str_format(b1, "%c%c%c%c%c%c%c%c%c%c",    185, 31, 186, 64, 1, 182, 0, 0, 249, 175);
    b2[0] = (char)185; b2[1] = 36; b2[2] = (char)186; b2[3] = 64; b2[4] = 1;
    for (i = 0; i < 14; i++) {
        b2[5 + i] = (char)g_str_alb_view_btn[i];
        if (g_str_alb_view_btn[i] == 0xAF) { b2[6 + i] = 0; break; }
    }
    str_format(b3, "%c%c%c%c%c%c%c%c%c%c",    185, 44, 186, 64, 1, 182, 0, 0, 250, 175);
    str_format(b4, "%c%c%c%c%c%c%c%!d%c%c%c", 185, 49, 186, 64, 1, 182, 0, 10, 0, 250, 175);
    btns[0] = (const BYTE *)b0;
    btns[1] = (const BYTE *)b1;
    btns[2] = (const BYTE *)b2;
    btns[3] = (const BYTE *)b3;
    btns[4] = (const BYTE *)b4;

    for (;;) {
        if (dirty) {
            const AlbumEntry *e = &g_album_entries[*idx_io];
            BYTE saved_w = g_weather;
            int cid;

            g_in_transition = 1;
            buf_copy(g_front_buffer, g_back_buffer);
            msg_run(272, 80, g_str_alb_info_title, PAL_TEXT_WHITE, PAL_TEXT_BLACK, 0, 0);

            str_format(tmp, "%c%c%!3d%c", 182, 0, *idx_io + 1, 175);
            msg_run(192, 120, (const BYTE *)tmp, PAL_TEXT_WHITE, PAL_TEXT_BLACK, 0, 0);
            msg_run(g_msg_x, g_msg_y, g_str_alb_slash, PAL_TEXT_WHITE, PAL_TEXT_BLACK, 0, 0);
            str_format(tmp, "%c%c%!d%c", 182, 0, g_album_count, 175);
            msg_run(g_msg_x, g_msg_y, (const BYTE *)tmp, PAL_TEXT_WHITE, PAL_TEXT_BLACK, 0, 0);
            msg_run(g_msg_x, g_msg_y, g_str_alb_unit, PAL_TEXT_WHITE, PAL_TEXT_BLACK, 0, 0);

            msg_run(192, 170, g_str_alb_lbl_date, PAL_TEXT_WHITE, PAL_TEXT_BLACK, 0, 0);
            if (e->day != 0xFF) {
                int d = (int)e->day - 1, mon = 5, day = 1;
                int wd = (e->weekday < 7) ? e->weekday : 0;
                if (d < 31)          { mon = 3; day = d + 1; }
                else if (d - 31 < 30){ mon = 4; day = d - 30; }
                else                 { mon = 5; day = (d - 61 <= 30) ? d - 60 : 1; }
                str_format(tmp, "%c%c%!d%c%c%c", 182, 0, mon, g_glyph_month[0], g_glyph_month[1], 175);
                msg_run(g_msg_x, g_msg_y, (const BYTE *)tmp, PAL_TEXT_WHITE, PAL_TEXT_BLACK, 0, 0);
                g_msg_x = (WORD)(g_msg_x + 8);
                str_format(tmp, "%c%c%!d%c%c%c", 182, 0, day, g_glyph_day[0], g_glyph_day[1], 175);
                msg_run(g_msg_x, g_msg_y, (const BYTE *)tmp, PAL_TEXT_WHITE, PAL_TEXT_BLACK, 0, 0);
                g_msg_x = (WORD)(g_msg_x + 8);
                msg_run(g_msg_x, g_msg_y, g_weekday_names[wd], PAL_TEXT_WHITE, PAL_TEXT_BLACK, 0, 0);
            } else {
                str_format(tmp, "%c%c%!2d%c%c%c", 182, 0, 999, g_glyph_month[0], g_glyph_month[1], 175);
                msg_run(g_msg_x, g_msg_y, (const BYTE *)tmp, PAL_TEXT_WHITE, PAL_TEXT_BLACK, 0, 0);
                g_msg_x = (WORD)(g_msg_x + 8);
                str_format(tmp, "%c%c%!2d%c%c%c", 182, 0, 999, g_glyph_day[0], g_glyph_day[1], 175);
                msg_run(g_msg_x, g_msg_y, (const BYTE *)tmp, PAL_TEXT_WHITE, PAL_TEXT_BLACK, 0, 0);
            }

            msg_run(192, 210, g_str_alb_lbl_char, PAL_TEXT_WHITE, PAL_TEXT_BLACK, 0, 0);
            cid = album_char_id(e);
            msg_run(g_msg_x, g_msg_y, (cid < 8) ? g_aff_names[cid] : g_str_alb_other,
                    PAL_TEXT_WHITE, PAL_TEXT_BLACK, 0, 0);

            msg_run(192, 250, g_str_alb_lbl_type, PAL_TEXT_WHITE, PAL_TEXT_BLACK, 0, 0);
            msg_run(g_msg_x, g_msg_y,
                    (e->cg_v != 0xFF) ? g_str_alb_type_v :
                    (e->cg_h != 0xFF && e->cg_h) ? g_str_alb_type_h : g_str_alb_type_bg,
                    PAL_TEXT_WHITE, PAL_TEXT_BLACK, 0, 0);

            if (saved_w) {
                g_weather_draw_only = 1;
                g_weather = saved_w;
                weather_redraw();
            }
            blit_back_to_front(NULL);
            g_in_transition = 0;
            dirty = 0;
        }

        {
            WORD sel = menu_run(btns, 5, en5, (WORD)cur, 1, 0, 1);
            if (sel == 0xFFFF)
                break;
            cur = sel;
            if (sel == 0) {
                if (*idx_io == 0) continue;
                *idx_io = (*idx_io > 10) ? (*idx_io - 10) : 0;
                dirty = 1;
            } else if (sel == 1) {
                if (*idx_io <= 0) continue;
                (*idx_io)--;
                dirty = 1;
            } else if (sel == 2) {
                jump = 1;
                break;
            } else if (sel == 3) {
                if (*idx_io >= (int)g_album_count - 1) continue;
                (*idx_io)++;
                dirty = 1;
            } else if (sel == 4) {
                int last = (int)g_album_count - 1;
                if (*idx_io >= last) continue;
                *idx_io = (*idx_io + 10 < last) ? (*idx_io + 10) : last;
                dirty = 1;
            }
        }
    }

    show_back();
    if (!jump)
        *idx_io = orig;
    return jump;
}

/* 0x4114F0: アルバムを見る — full-screen photo browser + right-click viewer menu. */
int album_viewer(void)
{
    int idx = 0, menu_cur = 0;
    int active = 1, shown = 0, open_menu = 0;

    while (active && g_album_count > 0) {
        if (idx >= (int)g_album_count)
            idx = (int)g_album_count - 1;
        if (!shown) {
            trans_out(0);
            weather_stop();
            shown = 1;
            album_render(&g_album_entries[idx]);
            trans_in(0);
        }

        input_clear();
        while (active) {
            if (g_input_flags & INP_OK) {
                if (idx + 1 < (int)g_album_count) {
                    idx++;
                    shown = 0;
                    break;
                }
                open_menu = 1;
            }
            if ((g_input_flags & INP_CANCEL) || open_menu) {
                int stay_menu = 1;
                open_menu = 0;
                pal_dim();
                while (active && stay_menu) {
                    BYTE en[6] = { 1, 1, 1, 1, 1, 1 };
                    WORD sel;
                    en[0] = (idx > 0) ? 1 : 0;
                    en[1] = (idx < (int)g_album_count - 1) ? 1 : 0;
                    en[4] = (g_album_count > 0) ? 1 : 0;
                    g_msg_x = 240;
                    g_msg_y = 140;
                    sel = menu_run(g_alb_viewer_items, 6, en, (WORD)menu_cur, 1, 0, 1);
                    if (sel == 0xFFFF) {
                        show_back();
                        break;
                    }
                    menu_cur = sel;
                    switch (sel) {
                    case 0: idx--; shown = 0; stay_menu = 0; show_back(); break;
                    case 1: idx++; shown = 0; stay_menu = 0; show_back(); break;
                    case 2:
                        if (album_info(&idx)) { shown = 0; stay_menu = 0; show_back(); }
                        break;
                    case 3:
                        album_date_setting();
                        break;
                    case 4:
                        if (confirm_dialog(g_str_alb_del_q)) {
                            int k;
                            for (k = idx; k < (int)g_album_count - 1; k++)
                                album_copy_entry(&g_album_entries[k], &g_album_entries[k + 1]);
                            g_album_count--;
                            album_save();
                            msg_run(192, 200, g_str_alb_del_done, PAL_TEXT_WHITE, PAL_TEXT_BLACK, 0, 0);
                            blit_back_to_front(&g_dirty_rect);
                            wait_confirm();
                            show_back();
                            shown = 0;
                            stay_menu = 0;
                        }
                        break;
                    case 5:
                        shown = 0;
                        show_back();
                        active = 0;
                        break;
                    }
                }
                if (shown) {
                    pal_undim();
                    break;
                }
                break;
            }
            pump_messages();
        }
    }

    trans_out(0);
    weather_stop();
    return 1;
}

/* 0x411F10: CG達成率 — compute and display total + 9-category CG completion rates. */
void album_rate(void)
{
    int total_cg = 0, total_got = 0;
    int cat_total[9], cat_got[9], cat_pct[9];
    char buf[80];
    int c, i, pct_all;
    WORD y = 120;

    show_back();
    for (c = 0; c < 9; c++) {
        const BYTE *p;
        cat_total[c] = 0;
        cat_got[c] = 0;
        for (p = g_album_v_lists[c]; *p != 0xFF; p++) {
            cat_total[c]++;
            for (i = 0; i < (int)g_album_count; i++) {
                if (g_album_entries[i].cg_v == *p) { cat_got[c]++; break; }
            }
        }
        for (p = g_album_h_lists[c]; *p != 0xFF; p++) {
            cat_total[c]++;
            for (i = 0; i < (int)g_album_count; i++) {
                if (g_album_entries[i].cg_h == *p) { cat_got[c]++; break; }
            }
        }
        total_got += cat_got[c];
        total_cg  += cat_total[c];
    }

    pct_all = total_got * 100 / total_cg;
    if (pct_all < 0) pct_all = 0;
    if (pct_all > 100) pct_all = 100;
    for (c = 0; c < 9; c++) {
        int pct = cat_got[c] * 100 / cat_total[c];
        if (pct < 0) pct = 0;
        if (pct > 100) pct = 100;
        cat_pct[c] = pct;
    }

    msg_run(216, 60, g_str_rate_total, PAL_TEXT_WHITE, PAL_TEXT_BLACK, 0, 0);
    str_format(buf, "%c%c%!3d%c", 182, 0, pct_all, 175);
    msg_run(g_msg_x, g_msg_y, (const BYTE *)buf, PAL_TEXT_WHITE, PAL_TEXT_BLACK, 0, 0);
    msg_run(g_msg_x, g_msg_y, g_str_rate_pct, PAL_TEXT_WHITE, PAL_TEXT_BLACK, 0, 0);

    for (c = 0; c < 9; c++, y = (WORD)(y + 36)) {
        msg_run(200, y, (c < 8) ? g_aff_names[c] : g_str_alb_other,
                PAL_TEXT_WHITE, PAL_TEXT_BLACK, 0, 0);
        str_format(buf, "%c%c%!3d%c", 182, 0, cat_pct[c], 175);
        msg_run(352, y, (const BYTE *)buf, PAL_TEXT_WHITE, PAL_TEXT_BLACK, 0, 0);
        msg_run(g_msg_x, y, g_str_rate_pct, PAL_TEXT_WHITE, PAL_TEXT_BLACK, 0, 0);
    }

    blit_back_to_front(&g_dirty_rect);
    wait_click();
    show_back();
}

/* 0x410A90: 思い出のアルバム main menu (BGM 29, BG 49, 6 items). */
int album_menu(void)
{
    WORD cur = 0;
    int bg_ready = 0;

    cd_play(29, 1);
    for (;;) {
        if (!bg_ready) {
            bg_ready = 1;
            bg_load(49);
            trans_in(0);
            wait_ticks_or_click(30);
            pal_dim();
        }
        msg_run(232, 128, g_str_alb_title, PAL_TEXT_WHITE, PAL_TEXT_BLACK, 0, 0);
        blit_back_to_front(&g_dirty_rect);
        g_msg_x = 240;
        g_msg_y = 180;
        cur = menu_run(g_alb_main_items, 6, g_album_menu_en, cur, 1, 0, 1);
        if (cur == 5 || cur == 0xFFFF)
            break;
        switch (cur) {
        case 0: bg_ready = 0; album_viewer(); break;
        case 1: album_sort(); break;
        case 2: album_init(); break;
        case 3: album_date_setting(); break;
        case 4: album_rate(); break;
        }
    }

    trans_out(0);
    cd_fade_out();
    return 1;
}
