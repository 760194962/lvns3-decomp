/* Generic mouse menu, confirmation dialog, right-click menu, affection check,
 * and font cycling (0x406ED0, 0x410240, 0x4148F0, 0x415110, 0x4157D0).
 *
 * Hand-cleaned from src/auto/.
 */
#include "lvns3.h"

extern WORD  g_rclick_cursor;        /* 0x427A68 remembered right-click index */
extern BYTE  g_rclick_enabled[10];   /* 0x427A70 item enable mask (index 8 = 0x427A78) */
extern const BYTE g_confirm_enabled[2]; /* 0x42783C {1, 1} */

extern const BYTE *g_rclick_items[10];  /* 0x429218 right-click menu strings */
extern const BYTE  g_str_load_q[];      /* 0x429240 */
extern const BYTE  g_str_save_q[];      /* 0x429250 */
extern const BYTE  g_str_prev_q[];      /* 0x429260 */
extern const BYTE  g_str_quit_q[];      /* 0x429280 */
extern const BYTE  g_str_saved[];       /* 0x429298 */
extern const BYTE  g_str_alb_add_q[];   /* 0x4292B0 */
extern const BYTE  g_str_alb_added[];   /* 0x4292D0 */
extern const BYTE  g_str_alb_full[];    /* 0x4292F0 */
extern const BYTE  g_str_alb_dup[];     /* 0x429350 */
extern const BYTE  g_str_confirm_ask[]; /* 0x429370 よろしいですか？ */
extern const BYTE *g_confirm_items[2];  /* 0x4293A0 はい / いいえ */
extern const BYTE  g_str_alb_slash[];   /* 0x429640 */
extern const BYTE  g_str_alb_unit[];    /* 0x429650 */
extern const BYTE  g_str_aff_title[];   /* 0x429200 好感度チェック */
extern const BYTE *g_aff_names[8];      /* 0x429CB0..0x429CCF 8 heroine names */
extern const BYTE *g_weekday_names[7];  /* 0x429D80 */
extern const BYTE  g_glyph_month[2];    /* 0x429BB2..0x429BB3 月 */
extern const BYTE  g_glyph_day[2];      /* 0x429BB4..0x429BB5 日 */
extern const BYTE  g_glyph_end;         /* 0x429BD8 0xAF */

/* Cross-module prototypes */
void    buf_copy(HGLOBAL dst, HGLOBAL src);                               /* 0x403D00 */
void    blit_back_to_front(RECT *dirty);                                  /* 0x404190 */
void    rect_set(RECT *r, int l, int t, int ri, int b);                   /* 0x403A70 */
void    rect_copy(RECT *dst, const RECT *src);                            /* 0x403B40 */
void    rect_union(RECT *dst, const RECT *src);                           /* 0x403B00 */
void    str_format(char *dst, const char *fmt, ...);                      /* 0x41DD20 */
const BYTE *msg_run(WORD x, WORD y, const BYTE *msg, WORD col, WORD sh, int a, int b); /* 0x4121A0 */
void    msg_redraw(const BYTE *end);                                      /* 0x413920 */
void    text_clear(void);                                                 /* 0x416690 */
void    show_back(void);                                                  /* 0x418BB0 */
void    pal_dim(void);                                                    /* 0x40ED00 */
void    pal_undim(void);                                                  /* 0x40EFA0 */
void    pal_fade_black_to_dim(int units);                                 /* 0x40EB40 */
void    trans_out(short fx);                                              /* 0x408EE0 */
void    weather_stop(void);                                               /* 0x416570 */
void    cd_stop(void);                                                    /* 0x401490 */
void    se_stop(void);                                                    /* 0x401930 */
void    se_unload(void);                                                  /* 0x401A90 */
void    script_load(WORD id, int reset_pos);                              /* 0x402C70 */
WORD    save_read_slot(short slot);                                       /* 0x405060 */
void    save_write_slot(short slot);                                      /* 0x405220 */
void    save_inherit_flags(void);                                         /* 0x4053F0 */
void    sys_load_merge(void);                                             /* 0x405430 */
void    sys_save_merge(void);                                             /* 0x405630 */
void    game_load(int from_prev);                                         /* 0x40FD10 */
WORD    save_slot_menu(int for_save);                                     /* 0x414C30 */
void    backlog_run(void);                                                /* 0x40E170 */
void    name_entry(void);                                                 /* 0x41F840 */
void    font_select(void);                                                /* 0x4147F0 */
int     album_add(int check_date);                                        /* 0x410930 */
int     album_save(void);                                                 /* 0x4108F0 */

void    rclick_menu(void);
WORD    menu_run(const BYTE **items, WORD count, const BYTE *enabled,
                 WORD init_cur, WORD allow_cancel, WORD in_choice, WORD auto_move);

/* 0x4148F0: cycle to the next installed MKFONT font (or back to 0 = KNJ_ALL). */
void font_next(void)
{
    DWORD next = g_font_choice;

    do {
        next++;
        if (next > 7) {
            next = 0;
            break;
        }
    } while (g_font_present[next - 1] != 1);

    if (next == g_font_choice)
        return;
    g_font_choice = next;
    font_select();
}

/* 0x406ED0: 好感度チェック — display the 8 heroines' affection variables (vars 0x14..0x1B). */
void affection_check(void)
{
    char buf[80];
    int i;
    WORD y = 120;

    msg_run(232, 60, g_str_aff_title, PAL_TEXT_WHITE, PAL_TEXT_BLACK, 0, 0);
    for (i = 0; i < 8; i++) {
        msg_run(208, y, g_aff_names[i], PAL_TEXT_WHITE, PAL_TEXT_BLACK, 0, 0);
        str_format(buf, "%c%c%!3d%c", 182, 0, g_vars[0x14 + i], 175);
        msg_run(352, y, (const BYTE *)buf, PAL_TEXT_WHITE, PAL_TEXT_BLACK, 0, 0);
        y = (WORD)(y + 36);
    }
    blit_back_to_front(&g_dirty_rect);
    wait_click();
}

/* 0x410240: show question string + 「よろしいですか？」 + はい/いいえ.
 * Returns 1 if はい (item 0) was chosen, 0 otherwise. */
int confirm_dialog(const BYTE *question)
{
    WORD res;

    buf_copy(g_front_buffer, g_back_buffer);
    blit_back_to_front(NULL);
    g_msg_x = 224;
    g_msg_y = 144;
    msg_run(224, 144, question, PAL_TEXT_WHITE, PAL_TEXT_BLACK, 0, 0);
    g_msg_x = 224;
    msg_run(224, g_msg_y, g_str_confirm_ask, PAL_TEXT_WHITE, PAL_TEXT_BLACK, 0, 0);
    blit_back_to_front(&g_dirty_rect);

    g_msg_x = 272;
    g_msg_y = (WORD)(g_msg_y + 8);
    res = menu_run(g_confirm_items, 2, g_confirm_enabled, 1, 1, 0, 1);

    buf_copy(g_front_buffer, g_back_buffer);
    blit_back_to_front(NULL);
    return (res == 0) ? 1 : 0;
}

/* 0x4157D0: generic mouse/keyboard menu runner (up to 12 items).
 * Parses leading 0xB9 (x = arg*8) and 0xBA (y = u16) positioning codes,
 * records each item's dirty bounding box for hit-testing, glides the mouse
 * cursor when g_auto_cursor && auto_move, and returns 0..count-1 or 0xFFFF. */
#ifdef PORT_EXTRAS
/* Item to highlight when a menu has no default. Yes/no prompts start on いいえ, so
 * pressing A twice never confirms something like wiping the album. */
static int port_default_item(const BYTE **items, WORD count, const BYTE *enabled)
{
    int t = 0;
    if (items == g_confirm_items)
        return 1;
    while (t < (short)count - 1 && !enabled[t])
        t++;
    return t;
}
#endif

WORD menu_run(const BYTE **items, WORD count, const BYTE *enabled,
              WORD init_cur, WORD allow_cancel, WORD in_choice, WORD auto_move)
{
    WORD item_x[12], item_y[12];
    RECT item_rc[12];
    WORD cur, prev_cur, hover;
    int redraw = 1;
    int i;

    ShowCursor(TRUE);
    g_skip = 0;
    if ((short)count > 12)
        count = 12;
    if (init_cur >= count)
        init_cur = 0xFFFF;
    cur = init_cur;
    prev_cur = init_cur;

    for (;;) {
        if (redraw) {
            for (i = 0; i < (short)count; i++) {
                const BYTE *p = items[i];
                WORD col = PAL_TEXT_GREY;

                rect_set(&g_dirty_rect, LVNS3_WIDTH, LVNS3_HEIGHT, 0, 0);
                if (enabled[i])
                    col = (cur == (WORD)i) ? PAL_TEXT_WHITE : PAL_TEXT_GREY;
                for (;;) {
                    while (*p == 0xB9) {
                        g_msg_x = (WORD)(p[1] * 8);
                        p += 2;
                    }
                    if (*p != 0xBA)
                        break;
                    g_msg_y = (WORD)(p[1] | (p[2] << 8));
                    p += 3;
                }
                item_x[i] = g_msg_x;
                item_y[i] = g_msg_y;
                g_skip = 0;
                msg_run(g_msg_x, g_msg_y, p, col, PAL_TEXT_BLACK, 0, 0);
                rect_copy(&item_rc[i], &g_dirty_rect);
                g_msg_y = (WORD)(g_msg_y + 4);
            }
            redraw = 0;
            for (i = 0; i < (short)count; i++)
                rect_union(&g_dirty_rect, &item_rc[i]);
            blit_back_to_front(&g_dirty_rect);

#ifdef PORT_EXTRAS
            /* Always end on the default item. Story choices keep the original spot left of the first item. */
            if (g_auto_cursor && auto_move) {
                int t = (short)cur, dx = 8;
                if (t < 0) {
                    if (in_choice) {
                        t = 0;
                        dx = -16;
                    } else {
                        t = port_default_item(items, count, enabled);
                    }
                }
                port_cursor_glide((int)((item_rc[t].left + dx) * g_client_w) / g_fb_width,
                                  (int)(((item_rc[t].top + item_rc[t].bottom) / 2) * g_client_h) / g_fb_height);
            }
#else
            if (g_auto_cursor && auto_move && GetFocus() == g_hwnd) {
                WORD tx, ty, sx = g_mouse_x, sy = g_mouse_y;
                int step;
                if (cur == 0xFFFF) {
                    tx = (WORD)(item_rc[0].left - 16);
                    ty = (WORD)((item_rc[0].top + item_rc[0].bottom) / 2);
                } else {
                    tx = (WORD)(item_rc[cur].left + 8);
                    ty = (WORD)((item_rc[cur].top + item_rc[cur].bottom) / 2);
                }
                for (step = 0; step < 16; step++) {
                    int dst_x = (int)(tx * g_client_w) / g_fb_width;
                    int dst_y = (int)(ty * g_client_h) / g_fb_height;
                    int dx = (int)g_mouse_x - dst_x;
                    int dy = (int)g_mouse_y - dst_y;
                    if (sx != g_mouse_x || sy != g_mouse_y)
                        break;
                    if (dx >= -1 && dx <= 1 && dy >= -1 && dy <= 1)
                        break;
                    sx = (WORD)((dst_x + (int)g_mouse_x) / 2);
                    sy = (WORD)((dst_y + (int)g_mouse_y) / 2);
                    cursor_set_pos(sx, sy);
                    wait_ticks(1);
                }
                if (step >= 16)
                    cursor_set_pos((int)(tx * g_client_w) / g_fb_width,
                                   (int)(ty * g_client_h) / g_fb_height);
            }
#endif
            if (!g_disp_state)
                pal_fade_black_to_dim(1);
            input_clear();
#ifdef PORT_EXTRAS
            if (in_choice && g_game_mode == 4)
                g_input_flags |= (WORD)port_skip_then_take();
#endif
        }

        if (cur != prev_cur) {
            rect_set(&g_dirty_rect, LVNS3_WIDTH, LVNS3_HEIGHT, 0, 0);
            if ((short)prev_cur >= 0) {
                g_skip = 0;
                msg_run(item_x[prev_cur], item_y[prev_cur], items[prev_cur],
                        PAL_TEXT_GREY, PAL_TEXT_BLACK, 0, 0);
            }
            if ((short)cur >= 0) {
                g_skip = 0;
                msg_run(item_x[cur], item_y[cur], items[cur],
                        enabled[cur] ? PAL_TEXT_WHITE : PAL_TEXT_GREY,
                        PAL_TEXT_BLACK, 0, 0);
            }
            blit_back_to_front(&g_dirty_rect);
        }

        hover = 0xFFFF;
        prev_cur = cur;
        for (i = 0; i < (short)count; i++) {
            int l = (int)(g_client_w * item_rc[i].left) / g_fb_width;
            int r = (int)(g_client_w * item_rc[i].right) / g_fb_width;
            int t = (int)(g_client_h * item_rc[i].top) / g_fb_height;
            int b = (int)(g_client_h * item_rc[i].bottom) / g_fb_height;
            if ((int)g_mouse_x >= l && (int)g_mouse_x <= r &&
                (int)g_mouse_y >= t && (int)g_mouse_y <= b) {
                hover = (WORD)i;
                break;
            }
        }

        if (g_input_flags & (INP_UP | INP_LEFT)) {
            hover = (hover == 0xFFFF) ? (WORD)(count - 1) : (WORD)((hover + count - 1) % count);
            cursor_set_pos((int)(g_client_w * (item_rc[hover].left + 8)) / g_fb_width,
                           (int)(g_client_h * ((item_rc[hover].top + item_rc[hover].bottom) / 2)) / g_fb_height);
        } else if (g_input_flags & (INP_RIGHT | INP_DOWN)) {
            hover = (hover == 0xFFFF) ? 0 : (WORD)((hover + 1) % count);
            cursor_set_pos((int)(g_client_w * (item_rc[hover].left + 8)) / g_fb_width,
                           (int)(g_client_h * ((item_rc[hover].top + item_rc[hover].bottom) / 2)) / g_fb_height);
        }
        cur = hover;

        if (g_input_flags & INP_CANCEL) {
            input_clear();
            if (in_choice && g_game_mode == 4) {
#ifdef PORT_EXTRAS
                g_port_in_dialogue = 0;
#endif
                rclick_menu();
                g_skip = 0;
                if (!g_script_stop) {
                    msg_redraw(items[0]);
                    g_msg_y = (WORD)(g_msg_y + 12);
                    blit_back_to_front(&g_dirty_rect);
                    redraw = 1;
                } else {
                    cur = 0xFFFF;
                    break;
                }
            }
            if (allow_cancel) {
                cur = 0xFFFF;
                break;
            }
        } else if (g_input_flags & INP_OK) {
            input_clear();
#ifdef PORT_EXTRAS
            /* A with nothing highlighted only moves there; a second press confirms */
            if (cur == 0xFFFF && g_port_ok_from_pad) {
                int t = port_default_item(items, count, enabled);
                cursor_set_pos((int)(g_client_w * (item_rc[t].left + 8)) / g_fb_width,
                               (int)(g_client_h * ((item_rc[t].top + item_rc[t].bottom) / 2)) / g_fb_height);
            }
#endif
            if (cur != 0xFFFF && enabled[cur]) {
                g_skip = 0;
                msg_run(item_x[cur], item_y[cur], items[cur],
                        PAL_TEXT_WHITE, PAL_TEXT_BLACK, 0, 0);
                blit_back_to_front(&g_dirty_rect);
                break;
            }
        } else if (g_input_flags & INP_SPACE) {
            input_clear();
            if (in_choice && g_game_mode == 4) {
                buf_copy(g_front_buffer, g_back_buffer);
                if (!g_weather)
                    blit_back_to_front(NULL);
                pal_undim();
                wait_confirm();
                pal_dim();
                msg_redraw(items[0]);
                g_msg_y = (WORD)(g_msg_y + 12);
                blit_back_to_front(&g_dirty_rect);
                redraw = 1;
            }
#ifdef PORT_EXTRAS
        } else if (g_input_flags & INP_BACKLOG) {
            input_clear();
            if (in_choice && g_game_mode == 4 && g_hist_count >= 2) {
                g_port_in_dialogue = 0;
                backlog_run();
                input_clear();
                g_msg_x = 16;
                g_msg_y = 10;
                msg_redraw(items[0]);
                g_msg_y = (WORD)(g_msg_y + 12);
                blit_back_to_front(&g_dirty_rect);
                redraw = 1;
            }
#endif
        }
#ifdef PORT_EXTRAS
        g_port_in_dialogue = (in_choice && g_game_mode == 4) ? 1 : 0;
#endif
        pump_messages();
    }

#ifdef PORT_EXTRAS
    g_port_in_dialogue = 0;
#endif
    g_skip = 0;
    ShowCursor(FALSE);
    return cur;
}

/* 0x415110: in-game right-click menu.
 * Shows date/weekday header (March/April/May from var 0xAB, weekday var 0xAD),
 * then 8 items (or 10 when g_ninomae != 0: adds previous choice & affection check). */
void rclick_menu(void)
{
    WORD count;
    int keep_open = 1;
    char date_buf[80];
    char num_buf[80];

    g_skip = 0;
    g_rclick_enabled[8] = (g_have_prev >= 1) ? 1 : 0;
    text_clear();

    count = (g_ninomae < 1) ? 8 : 10;
    if (g_rclick_cursor >= count)
        g_rclick_cursor = 0;

    while (keep_open) {
        int has_date = 0;
        int d = (int)g_vars[0xAB] - 1;
        int mon = 0, day = 0;

        if (d < 31) {
            mon = 3; day = d + 1;
        } else if (d - 31 < 30) {
            mon = 4; day = d - 30;
        } else if (d - 61 <= 30) {
            mon = 5; day = d - 60;
        } else {
            d = 0xFF;
        }

        if (d != 0xFF) {
            WORD dy = (g_ninomae < 1) ? 80 : 48;
            has_date = 1;
            str_format(date_buf, "%c%c%!1d%c%c%!2d%c%c%c",
                       182, 0, mon, g_glyph_month[0], g_glyph_month[1],
                       day, g_glyph_day[0], g_glyph_day[1], g_glyph_end);
            msg_run(208, dy, (const BYTE *)date_buf, PAL_TEXT_WHITE, PAL_TEXT_BLACK, 0, 0);
            msg_run(336, dy, g_weekday_names[g_vars[0xAD]], PAL_TEXT_WHITE, PAL_TEXT_BLACK, 0, 0);
            blit_back_to_front(&g_dirty_rect);
        }

        g_msg_x = 240;
        g_msg_y = (WORD)((has_date ? 140 : 100) - (g_ninomae ? 32 : 0));

        {
            WORD sel = menu_run(g_rclick_items, count, g_rclick_enabled,
                                g_rclick_cursor, 1, 0, 1);
            if (sel == 0xFFFF) {
                text_clear();
                break;
            }
            g_rclick_cursor = sel;
            switch (sel) {
            case 0: /* 文字を消す */
                text_clear();
                pal_undim();
                wait_confirm();
                pal_dim();
                keep_open = 0;
                break;
            case 1: /* ロード */
                show_back();
                if (save_slot_menu(0) != 0xFFFF) {
                    show_back();
                    if (confirm_dialog(g_str_load_q)) {
                        WORD ok;
                        trans_out(6);
                        weather_stop();
                        ok = save_read_slot(g_save_slot);
                        sys_load_merge();
                        if (ok == 1 && !g_gs_prev_empty) {
                            game_load(0);
                        } else {
                            cd_stop();
                            se_stop();
                            se_unload();
                            if (ok == 1) {
                                save_inherit_flags();
                                g_hist_count = 0xFF;
                            } else {
                                g_hist_count = 0;
                            }
                            g_script_num = 0xFF;
                            script_load(0, 1);
                            {
                                const WORD *ev = (const WORD *)mem_lock(g_event_data);
                                g_script_pos = ev[2];
                                mem_unlock(g_event_data);
                            }
                        }
                        g_script_stop = 2;
                        keep_open = 0;
                        show_back();
                        break;
                    }
                }
                show_back();
                break;
            case 2: /* セーブ */
                show_back();
                if (save_slot_menu(1) != 0xFFFF) {
                    show_back();
                    if (confirm_dialog(g_str_save_q)) {
                        g_gs_save_empty = 0;
                        save_write_slot(g_save_slot);
                        sys_save_merge();
                        text_clear();
                        g_msg_x = 216;
                        g_msg_y = 160;
                        msg_run(216, 160, g_str_saved, PAL_TEXT_WHITE, PAL_TEXT_BLACK, 0, 0);
                        if (!g_weather || !g_weather_enable)
                            blit_back_to_front(&g_dirty_rect);
                        wait_confirm();
                        text_clear();
                    }
                }
                show_back();
                break;
            case 3: /* シナリオ回想 */
                backlog_run();
                break;
            case 4: /* 名前変更 */
                name_entry();
                break;
            case 5: /* フォント変更 */
                font_next();
                text_clear();
                break;
            case 6: /* アルバムに追加 */
                if (g_album_count == ALBUM_MAX) {
                    msg_run(192, 160, g_str_alb_full, PAL_TEXT_WHITE, PAL_TEXT_BLACK, 0, 0);
                    if (!g_weather || !g_weather_enable)
                        blit_back_to_front(&g_dirty_rect);
                    wait_confirm();
                    text_clear();
                    break;
                }
                if (confirm_dialog(g_str_alb_add_q)) {
                    if (album_add(1)) {
                        album_save();
                        text_clear();
                        msg_run(192, 160, g_str_alb_added, PAL_TEXT_WHITE, PAL_TEXT_BLACK, 0, 0);
                        str_format(num_buf, "%c%c%!3d%c", 182, 0, g_album_count, 175);
                        msg_run(192, 200, (const BYTE *)num_buf, PAL_TEXT_WHITE, PAL_TEXT_BLACK, 0, 0);
                        msg_run(g_msg_x, g_msg_y, g_str_alb_slash, PAL_TEXT_WHITE, PAL_TEXT_BLACK, 0, 0);
                        str_format(num_buf, "%c%c%!d%c", 182, 0, g_album_count, 175);
                        msg_run(g_msg_x, g_msg_y, (const BYTE *)num_buf, PAL_TEXT_WHITE, PAL_TEXT_BLACK, 0, 0);
                        msg_run(g_msg_x, g_msg_y, g_str_alb_unit, PAL_TEXT_WHITE, PAL_TEXT_BLACK, 0, 0);
                    } else {
                        msg_run(192, 160, g_str_alb_dup, PAL_TEXT_WHITE, PAL_TEXT_BLACK, 0, 0);
                    }
                    if (!g_weather || !g_weather_enable)
                        blit_back_to_front(&g_dirty_rect);
                    wait_confirm();
                    text_clear();
                }
                break;
            case 7: /* ゲーム終了 */
                if (confirm_dialog(g_str_quit_q)) {
                    g_skip = 0;
                    g_can_skip = 0;
                    trans_out(6);
                    keep_open = 0;
                    g_script_stop = 1;
                }
                break;
            case 8: /* １つ前の選択肢に戻る */
                if (confirm_dialog(g_str_prev_q)) {
                    cd_stop();
                    se_stop();
                    se_unload();
                    sys_load_merge();
                    game_load(1);
                    keep_open = 0;
                    g_script_stop = 2;
                }
                break;
            case 9: /* 好感度チェック */
                show_back();
                affection_check();
                show_back();
                break;
            }
        }
    }

    g_msg_x = 16;
    g_msg_y = 10;
}
