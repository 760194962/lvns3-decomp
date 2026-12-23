/* Shows a message: letters, waits and all the commands inside the text */
#include "match.h"
extern WORD g_msg_x;
extern WORD g_msg_pos;
extern BYTE g_disp_state;
extern BYTE g_cd_queued;
extern WORD g_msg_x0;
extern WORD g_can_skip;
#include "state.h"
extern WORD g_msg_y0;
extern WORD g_msg_shadow0;
extern WORD g_msg_fg0;
extern WORD g_msg_fg;
extern PALETTEENTRY g_pal_cur[236];
extern WORD g_msg_y;
extern int g_cd_state;
extern HGLOBAL g_msg_data;
extern WORD g_force_fade;
extern int g_chr_pal_locked[2];
extern BYTE g_kinsoku[37][2];
extern WORD g_msg_pos0;
extern WORD g_script_stop;
extern WORD g_msg_shadow;
extern BYTE g_text_speed;
extern WORD g_auto_skip;

// SYMBOL 0x434C40 g_state
// SYMBOL 0x434E32 g_msg_pos
// SYMBOL 0x434E34 g_msg_x
// SYMBOL 0x434E36 g_msg_y
// SYMBOL 0x434E38 g_msg_fg
// SYMBOL 0x434E3A g_msg_shadow
// SYMBOL 0x4394D2 g_msg_pos0
// SYMBOL 0x4394D4 g_msg_x0
// SYMBOL 0x4394D6 g_msg_y0
// SYMBOL 0x4394D8 g_msg_fg0
// SYMBOL 0x4394DA g_msg_shadow0
// SYMBOL 0x434880 g_cd_state
// SYMBOL 0x434890 g_pal_cur

void    wait_confirm(void);
void    bg_load(BYTE id);
void    bg_erase(BYTE id);
void    bg_free(void);
void    screen_fill(WORD c);
void    trans_out(short n);
void    trans_in(short n);
void    trans_in_push(int dir, int units);
void    cg_load_h(short id);
void    cg_load_v(short id);
void    chr_load(BYTE slot, WORD id);
void    show_back(void);
void    show_back_col(BYTE col);
void    chr_wipe_all(void);
void    chr_wipe_col(BYTE col);
void    chr_fade_a(short n);
void    chr_fade_b(BYTE col, short n);
void    chr_blinds_all(void);
void    chr_blinds_col(BYTE col);
void    chr_pal_lock(int on);
void    blit_back_to_front(RECT *r);
void    pal_apply_filter(BYTE f, int now);
void    pal_restore(void);
void    pal_set_black(void);
void    pal_fade_to_black(short n);
void    pal_fade_from_black(short n);
void    pal_save(void);
void    pal_load_saved(void);
void    pal_fade_to_white(short n);
void    pal_fade_from_white(short n);
void    pal_undim(void);
void    pal_dim(void);
void    pal_fade_black_to_dim(short n);
void    pal_fade_dim_to_black(short n);
void    pal_copy_all(PALETTEENTRY *dst, PALETTEENTRY *src);
void    cd_mark_finish(void);
void    cd_fade_out(void);
void    cd_wait_end(void);
void    cd_stop(void);
void    cd_play(BYTE track, int loop);
void    se_load(BYTE id);
void    se_unload(void);
void    se_play(WORD loops, WORD param);
void    se_fade_in(WORD loops, WORD param);
void    se_fade_out(void);
void    se_stop(void);
void    se_nop_a4(BYTE a);
void    se_nop_a5(WORD a);
void    se_wait_end(void);
short   wait_icon_draw(WORD x, WORD y, WORD glyph, WORD col, WORD shadow, int allow);
void    msg_redraw(BYTE *end);
void    wait_ticks(short n);
void    screen_quake(int n);
void    weather_set(int n);
void    claw_effect(void);
void    blood_drip(int n);
void    blood_slash(int n);
void    date_set(int n);
void    time_set(int n);
void    zoom_punch(int n);
void    gs_save_bookmark(void);
void   *mem_lock_once(HGLOBAL h);
void    text_draw_glyph(short x, short y, short g, short fg, short shadow);

#define LOW(w) (*(BYTE *)&(w))

CTX(0, 1, msg_run)

// FUNCTION 0x4121A0
BYTE *msg_run(WORD left, WORD top, BYTE *p, WORD fg, WORD shadow, int type, int scenario)
{
    WORD v3;
    BYTE no_skip;
    short i;
    WORD v1;
    BYTE typing;
    WORD draw;
    WORD v2;
    WORD v4;
    WORD wrapped;
    WORD hang;
    int count;
    BYTE *mes;
    PALETTEENTRY save[236];
    WORD c;
    BYTE speed;

    count = 0;
    if (!g_skip)
        input_clear();
    if (scenario) {
        mes = (BYTE *)mem_lock_once(g_msg_data);
        g_msg_pos0 = g_msg_pos = p - mes;
        g_msg_x0 = left;
        g_msg_y0 = top;
        g_msg_fg0 = fg;
        g_msg_shadow0 = shadow;
        gs_save_bookmark();
    }
    speed = g_text_speed;
    g_msg_x = left;
    typing = 1;
    no_skip = 0;
    g_msg_y = top;
    g_msg_fg = fg;
    g_msg_shadow = shadow;
    while (1) {
        if (g_skip != 1) {
            if (!no_skip && speed && (g_input_flags & 0x30)) {
                typing = 0;
                input_clear();
            }
            if (g_force_fade == 1)
                typing = 0;
        }
        c = *p++;
        if (c == 0xAF)
            break;
        if (c >= 0x20) {
            draw = 0;
            switch (LOW(c)) {
            case 0x25:
                wait_confirm();
                break;
            case 0x3C:
                bg_load(*p++);
                break;
            case 0x3D:
                bg_erase(*p++);
                break;
            case 0x3E:
                bg_free();
                break;
            case 0x3F:
                screen_fill(*p++);
                if (!g_skip)
                    input_clear();
                typing = 1;
                break;
            case 0x40:
                trans_out(*p++);
                if (!g_skip)
                    input_clear();
                typing = 1;
                break;
            case 0x41:
                cg_load_h(*p++);
                if (!g_skip)
                    input_clear();
                typing = 1;
                break;
            case 0x42:
                cg_load_v(*p++);
                if (!g_skip)
                    input_clear();
                typing = 1;
                break;
            case 0x43: {
                WORD a, b;

                a = *p++;
                b = *p++ << 8;
                b += *p++;
                chr_load(a, b);
                if (!g_skip)
                    input_clear();
                typing = 1;
                break;
            }
            case 0x44: {
                WORD a, b;

                a = *p++;
                b = *p++;
                switch (a) {
                case 0:
                    if (b == 0)
                        show_back();
                    else
                        show_back_col(b - 1);
                    break;
                case 1:
                    if (b == 0)
                        chr_wipe_all();
                    else
                        chr_wipe_col(b - 1);
                    break;
                case 2:
                    if (b == 0)
                        chr_fade_a(4);
                    else
                        chr_fade_b(b - 1, 4);
                    break;
                case 3:
                    if (b == 0)
                        chr_blinds_all();
                    else
                        chr_blinds_col(b - 1);
                    break;
                }
                if (!g_skip)
                    input_clear();
                typing = 1;
                break;
            }
            case 0x45:
                trans_in(*p++);
                if (!g_skip)
                    input_clear();
                typing = 1;
                break;
            case 0x46:
                blit_back_to_front(&g_dirty_rect);
                pal_apply_filter(*p++, 1);
                if (!g_skip)
                    input_clear();
                typing = 1;
                break;
            case 0x47:
                g_state.vars[0x8E] = *p++;
                break;
            case 0x48:
                pal_apply_filter(*p++, 0);
                if (!g_skip)
                    input_clear();
                typing = 1;
                break;
            case 0x61:
                g_state.vars[p[0]] = p[1];
                p += 2;
                break;
            case 0x62:
                g_state.vars[p[0]] += p[1];
                p += 2;
                break;
            case 0x70:
                pal_restore();
                break;
            case 0x71:
                pal_set_black();
                break;
            case 0x72:
                pal_fade_to_black(*p++);
                if (!g_skip)
                    input_clear();
                typing = 1;
                break;
            case 0x73:
                pal_fade_from_black(*p++);
                if (!g_skip)
                    input_clear();
                typing = 1;
                break;
            case 0x74:
                pal_save();
                break;
            case 0x75:
                pal_load_saved();
                break;
            case 0x76:
                for (i = 0; i < 228; i++)
                    g_pal_cur[i].peRed = g_pal_cur[i].peGreen = g_pal_cur[i].peBlue = 255;
                pal_restore();
                g_disp_state = 2;
                break;
            case 0x77:
                pal_fade_to_white(*p++);
                if (!g_skip)
                    input_clear();
                typing = 1;
                break;
            case 0x78:
                pal_fade_from_white(*p++);
                if (!g_skip)
                    input_clear();
                typing = 1;
                break;
            case 0x79:
                pal_undim();
                if (!g_skip)
                    input_clear();
                typing = 1;
                break;
            case 0x7A:
                pal_dim();
                if (!g_skip)
                    input_clear();
                typing = 1;
                break;
            case 0x7B:
                pal_fade_black_to_dim(*p++);
                if (!g_skip)
                    input_clear();
                typing = 1;
                break;
            case 0x7C:
                pal_fade_dim_to_black(*p++);
                if (!g_skip)
                    input_clear();
                typing = 1;
                break;
            case 0x80:
                v3 = *p++;
                if (g_state.cd_current != v3) {
                    if (g_state.cd_current != 0xFF) {
                        cd_mark_finish();
                        cd_fade_out();
                        cd_stop();
                    }
                    cd_play(v3, 1);
                }
                break;
            case 0x81:
                cd_mark_finish();
                break;
            case 0x82:
                cd_stop();
                break;
            case 0x83:
                p++;
                break;
            case 0x84:
                p++;
                break;
            case 0x85:
                cd_fade_out();
                if (!g_skip)
                    input_clear();
                typing = 1;
                break;
            case 0x86:
                cd_wait_end();
                if (!g_skip)
                    input_clear();
                typing = 1;
                break;
            case 0x87:
                if (*p != g_state.cd_current) {
                    g_cd_queued = *p++;
                } else {
                    g_cd_queued = 0;
                    if (g_cd_state == 2)
                        g_cd_state = 1;
                    p++;
                }
                break;
            case 0x88:
                v1 = *p++;
                if (g_state.cd_current != v1) {
                    if (g_state.cd_current != 0xFF) {
                        cd_mark_finish();
                        cd_fade_out();
                        cd_stop();
                    }
                    cd_play(v1, 0);
                }
                break;
            case 0xA0:
                se_load(*p++);
                break;
            case 0xA1:
                se_unload();
                break;
            case 0xA2: {
                WORD b, a;

                a = *p++;
                b = *p++;
                se_play(a, b * 20);
                break;
            }
            case 0xA3:
                se_stop();
                break;
            case 0xA4:
                se_nop_a4(*p++);
                break;
            case 0xA5:
                se_nop_a5(*p++);
                break;
            case 0xA6:
                blit_back_to_front(&g_dirty_rect);
                se_wait_end();
                if (!g_skip)
                    input_clear();
                typing = 1;
                break;
            case 0xA7: {
                WORD a, b;

                a = *p++;
                b = *p++;
                se_fade_in(a, b * 20);
                break;
            }
            case 0xA8:
                se_fade_out();
                break;
            case 0xB0:
                if (!wrapped) {
                    g_msg_y += 30;
                    g_msg_x = left;
                }
                break;
            case 0xB1:
                g_msg_x = 0;
                if (!wrapped)
                    g_msg_y += 30;
                break;
            case 0xB2: {
                WORD a;

                if (!g_force_fade) {
                    blit_back_to_front(&g_dirty_rect);
                    a = wait_icon_draw(g_msg_x, g_msg_y, 250, g_msg_fg, g_msg_shadow, scenario);
                    if (g_script_stop)
                        return NULL;
                    if (a) {
                        p--;
                        msg_redraw(p);
                    }
                    typing = 1;
                }
                break;
            }
            case 0xB3: {
                WORD a;

                blit_back_to_front(&g_dirty_rect);
                a = wait_icon_draw(g_msg_x, g_msg_y, 253, g_msg_fg, g_msg_shadow, scenario);
                if (g_script_stop)
                    return NULL;
                if (a) {
                    p--;
                    msg_redraw(p);
                } else {
                    typing = 1;
                    if (scenario) {
                        g_msg_pos0 = g_msg_pos = p - mes;
                        g_msg_x0 = g_msg_x = 16;
                        g_msg_y0 = g_msg_y = 10;
                        g_msg_fg0 = g_msg_fg;
                        g_msg_shadow0 = g_msg_shadow;
                    }
                }
                break;
            }
            case 0xB4:
                c = *p++;
                if (c < 8)
                    c += 228;
                else
                    c = 229;
                g_msg_fg = c;
                break;
            case 0xB5:
                c = *p++;
                if (c < 8)
                    c += 228;
                else
                    c = 229;
                g_msg_shadow = c;
                break;
            case 0xB6:
                speed = *p++;
                break;
            case 0xB7:
                if (typing) {
                    if (g_can_skip != 1 || g_auto_skip != 1)
                        wait_ticks(*p);
                    if (!g_skip)
                        input_clear();
                }
                p++;
                break;
            case 0xB8:
                no_skip = 1;
                break;
            case 0xB9:
                left = g_msg_x = *p++ << 3;
                break;
            case 0xBA: {
                WORD a;

                a = *p++;
                a += *p++ << 8;
                g_msg_y = a;
                break;
            }
            case 0xBB:
                blit_back_to_front(&g_dirty_rect);
                pal_copy_all(save, g_pal_cur);
                for (i = 0; i < 15; i++) {
                    g_pal_cur[i].peRed = g_pal_cur[i].peRed * 10 / 15;
                    g_pal_cur[i].peGreen = g_pal_cur[i].peGreen * 10 / 15;
                    g_pal_cur[i].peBlue = g_pal_cur[i].peBlue * 10 / 15;
                }
                pal_fade_to_white(1);
                wait_ticks(50);
                pal_fade_from_white(1);
                pal_copy_all(g_pal_cur, save);
                g_disp_state = 3;
                if (!g_skip)
                    input_clear();
                typing = 1;
                break;
            case 0xBC:
                screen_quake(*p++);
                if (!g_skip)
                    input_clear();
                typing = 1;
                break;
            case 0xBD:
            case 0xBE:
            case 0xBF:
            case 0xC0:
                v4 = *p++;
                v3 = *p++;
                v1 = *p++;
                if (c == 0xBD && (BYTE)v4 == g_state.bg_shown)
                    break;
                if (c == 0xBF && (BYTE)v4 == g_state.cg_v)
                    break;
                if (c == 0xC0 && (BYTE)v4 == g_state.cg_h)
                    break;
                show_back();
                if (v3 != 0 && v3 != 11) {
                    pal_undim();
                    wait_ticks(20);
                }
                if (v3 != 0xFF) {
                    if (g_state.cg_v == 0)
                        trans_out(11);
                    else
                        trans_out(v3);
                }
                switch (c) {
                case 0xBD:
                case 0xBE:
                    bg_load((BYTE)v4);
                    break;
                case 0xBF:
                    cg_load_v((BYTE)v4);
                    break;
                case 0xC0:
                    cg_load_h((BYTE)v4);
                    break;
                }
                if (g_cd_state == 2) {
                    cd_fade_out();
                    if (g_cd_queued)
                        cd_play(g_cd_queued, 1);
                }
                g_cd_queued = 0;
                weather_set(g_state.vars[0xC9]);
                g_state.vars[0xC9] = 0;
                if (v1 != 0xFF) {
                    if (g_state.cg_v == 0)
                        trans_in(11);
                    else
                        trans_in(v1);
                }
                if (v4 != 0 && (g_can_skip != 1 || g_auto_skip != 1))
                    wait_ticks(100);
                pal_dim();
                msg_redraw(p);
                if (!g_skip)
                    input_clear();
                typing = 1;
                break;
            case 0xC1:
            case 0xC2:
            case 0xC3:
                chr_pal_lock(1);
                v1 = v4 = *p++;
                v1 &= 0x0F;
                v4 &= 0x80;
                v3 = *p++;
                v2 = *p++;
                v3 = (v3 << 8) + v2;
                if (c != 0xC3 && g_state.chr_id[v1] == v3)
                    break;
                show_back();
                pal_undim();
                wait_ticks(20);
                if (c == 0xC3) {
                    if (v3 != 0xFFFF && g_state.chr_id[v1] != 0xFFFF && HIBYTE(g_state.chr_id[v1]) != HIBYTE(v3)) {
                        bg_erase(0);
                        chr_fade_a(4);
                        chr_pal_lock(0);
                    } else {
                        bg_erase(0);
                    }
                    v4 = 0x80;
                } else if (c == 0xC1) {
                    if (v3 != 0xFFFF && g_state.chr_id[v1] != 0xFFFF && HIBYTE(g_state.chr_id[v1]) != HIBYTE(v3)) {
                        bg_erase(v1 + 1);
                        chr_fade_b(v1, 4);
                        chr_pal_lock(0);
                    } else {
                        bg_erase(v1 + 1);
                    }
                }
                chr_load(v1, v3);
                if (!v4)
                    chr_fade_b(v1, 4);
                else
                    chr_fade_a(4);
                if (v2 != 0xFF && (g_can_skip != 1 || g_auto_skip != 1))
                    wait_ticks(50);
                pal_dim();
                msg_redraw(p);
                if (!g_skip)
                    input_clear();
                typing = 1;
                chr_pal_lock(0);
                break;
            case 0xC4:
                c = *p++;
                v1 = *p++ << 8;
                v1 += *p++;
                v2 = *p++;
                v3 = *p++;
                v4 = *p++;
                show_back();
                if (v3 != 0 && v3 != 11) {
                    pal_undim();
                    wait_ticks(20);
                }
                if (v3 != 0xFF) {
                    if (g_state.cg_v == 0)
                        trans_out(11);
                    else
                        trans_out(v3);
                }
                bg_load(v2);
                chr_load(c, v1);
                if (g_cd_state == 2) {
                    cd_fade_out();
                    if (g_cd_queued)
                        cd_play(g_cd_queued, 1);
                }
                g_cd_queued = 0;
                weather_set(g_state.vars[0xC9]);
                g_state.vars[0xC9] = 0;
                if (v4 != 0xFF) {
                    if (g_state.cg_v == 0)
                        trans_in(11);
                    else
                        trans_in(v4);
                }
                if (g_can_skip != 1 || g_auto_skip != 1)
                    wait_ticks(100);
                pal_dim();
                msg_redraw(p);
                if (!g_skip)
                    input_clear();
                typing = 1;
                break;
            case 0xC5:
            case 0xC6: {
                WORD lo, id, a;

                chr_pal_lock(1);
                show_back();
                pal_undim();
                wait_ticks(20);
                bg_erase(0);
                if (c == 0xC5) {
                    chr_fade_a(4);
                    for (i = 0; i < 3; i++) {
                        v1 = *p++;
                        v4 = v1;
                        v4 &= 0x0F;
                        v1 &= 0x80;
                        id = *p++ << 8;
                        id += *p++;
                        chr_load(v4, id);
                        if (!v1)
                            chr_fade_b(v4, 4);
                        else
                            chr_fade_a(4);
                    }
                } else {
                    BOOL any;
                    int loaded[3];

                    for (i = 0; i < 3; i++)
                        loaded[i] = 0;
                    for (i = 0; i < 3; i++) {
                        lo = *p++ & 0x0F;
                        id = *p++ << 8;
                        a = *p++;
                        a += id;
                        if ((WORD)g_chr_pal_locked[0] == (WORD)(a & 0xFF00) || (WORD)g_chr_pal_locked[1] == (WORD)(a & 0xFF00)) {
                            chr_load(lo, a);
                            loaded[i] = 1;
                        }
                    }
                    chr_fade_a(4);
                    chr_pal_lock(1);
                    p -= 9;
                    any = 0;
                    for (i = 0; i < 3; i++) {
                        lo = *p++ & 0x0F;
                        a = *p++ << 8;
                        id = *p++;
                        a += id;
                        if (id != 0xFF && !loaded[i]) {
                            chr_load(lo, a);
                            any = 1;
                        }
                    }
                    if (any)
                        chr_fade_a(4);
                }
                if (g_can_skip != 1 || g_auto_skip != 1)
                    wait_ticks(50);
                pal_dim();
                msg_redraw(p);
                if (!g_skip)
                    input_clear();
                typing = 1;
                chr_pal_lock(0);
                break;
            }
            case 0xC7:
                no_skip = 0;
                break;
            case 0xC8:
                g_state.vars[0x9D] = 1;
                g_state.vars[0x9E] = *p++;
                g_state.vars[0x9F] = *p++;
                break;
            case 0xC9:
                msg_redraw(p);
                break;
            case 0xCA:
                claw_effect();
                if (!g_skip)
                    input_clear();
                typing = 1;
                break;
            case 0xCB:
                blood_drip(1);
                if (!g_skip)
                    input_clear();
                typing = 1;
                break;
            case 0xCC:
                g_state.vars[0xA0] = 1;
                g_state.vars[0xA1] = *p++;
                g_state.vars[0xA2] = *p++;
                break;
            case 0xCD:
                blood_slash(1);
                if (!g_skip)
                    input_clear();
                typing = 1;
                break;
            case 0xCE:
                trans_in_push(p[0], p[1]);
                p += 2;
                if (!g_skip)
                    input_clear();
                typing = 1;
                break;
            case 0xCF:
                weather_set(*p++);
                if (!g_skip)
                    input_clear();
                typing = 1;
                break;
            case 0xD1:
            case 0xD2:
            case 0xD3:
            case 0xD4:
            case 0xD5:
            case 0xD6:
                c = g_state.names[0][c - 0xD1];
                if (c != 0xFFFF)
                    draw = 1;
                break;
            case 0xD8:
            case 0xD9:
            case 0xDA:
            case 0xDB:
            case 0xDC:
            case 0xDD:
                c = g_state.names[1][c - 0xD8];
                if (c != 0xFFFF)
                    draw = 1;
                break;
            case 0xDF:
            case 0xE0:
            case 0xE1:
            case 0xE2:
            case 0xE3:
            case 0xE4:
                c = g_state.names[2][c - 0xDF];
                if (c != 0xFFFF)
                    draw = 1;
                break;
            case 0xE6:
            case 0xE7:
            case 0xE8:
            case 0xE9:
            case 0xEA:
            case 0xEB:
                c = g_state.names[3][c - 0xE6];
                if (c != 0xFFFF)
                    draw = 1;
                break;
            case 0xED:
            case 0xEE:
            case 0xEF:
            case 0xF0:
            case 0xF1:
            case 0xF2:
                c = g_state.names[4][c - 0xED];
                if (c != 0xFFFF)
                    draw = 1;
                break;
            case 0xF3:
                chr_pal_lock(*p++);
                break;
            case 0xF4:
                g_can_skip = 1;
                break;
            case 0xF5:
                date_set(*p++);
                if (!g_skip)
                    input_clear();
                typing = 1;
                break;
            case 0xF6:
                time_set(*p++);
                if (!g_skip)
                    input_clear();
                typing = 1;
                break;
            case 0xF7:
                g_state.vars[0xC9] = *p++;
                break;
            case 0xF8:
                zoom_punch(*p++);
                if (!g_skip)
                    input_clear();
                typing = 1;
                break;
            }
        } else {
            c = (WORD)(c << 8) + *p++;
            draw = 1;
        }
        if (draw) {
            wrapped = 0;
            if (g_msg_x >= 592) {
                hang = 0;
                if (g_msg_x < 616) {
                    for (i = 0; i < sizeof(g_kinsoku) / sizeof(g_kinsoku[0]); i++) {
                        if ((g_kinsoku[i][0] << 8) + g_kinsoku[i][1] == c) {
                            hang = 1;
                            break;
                        }
                    }
                }
                if (!hang) {
                    g_msg_y += 30;
                    wrapped = 1;
                    g_msg_x = left;
                }
            }
            if (c) {
                if (c == 0x1FFF)
                    c = 0;
                text_draw_glyph(g_msg_x, g_msg_y, c, g_msg_fg, g_msg_shadow);
            }
            g_msg_x += 24;
            if (g_msg_x >= 616) {
                g_msg_y += 30;
                wrapped = 1;
                g_msg_x = left;
            }
            if (typing) {
                if (g_skip != 1) {
                    if (g_auto_skip == 1) {
                        if (!g_can_skip && type) {
                            blit_back_to_front(&g_dirty_rect);
                            wait_ticks(speed);
                        }
                    } else {
                        if (type) {
                            blit_back_to_front(&g_dirty_rect);
                            wait_ticks(speed);
                        }
                    }
                }
            }
        }
        if (draw && count++ <= 100)
            continue;
        pump_messages();
        count = 0;
        if (g_skip == 1 && (g_input_flags & 0x30)) {
            g_skip = 0;
            input_clear();
        }
    }
    if (g_skip && type)
        blit_back_to_front(&g_dirty_rect);
    return p;
}
