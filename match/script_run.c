/* The event script interpreter */
#include "match.h"
extern HGLOBAL g_event_data;
extern WORD g_script_stop;
extern HGLOBAL g_font;
extern int g_cd_state;
#include "state.h"
extern WORD g_can_skip;
extern HGLOBAL g_msg_data;
extern BYTE g_disp_state;
extern BYTE *g_gs_now;
extern PALETTEENTRY g_pal_cur[236];
extern BYTE g_save_slot;
extern BYTE g_have_prev;
extern GameState g_state_save;
extern BYTE g_flag_table[];
extern BYTE g_cd_queued;
extern WORD g_script_pos;
extern WORD g_script_num;

// SYMBOL 0x434C40 g_state
// SYMBOL 0x436F90 g_state_save
// SYMBOL 0x436F86 g_have_prev
// SYMBOL 0x43B670 g_save_slot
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
void    wait_ticks(short n);
void    screen_quake(int n);
void    weather_set(int n);
void    claw_effect(void);
void    blood_drip(int n);
void    blood_slash(int n);
void    date_set(int n);
void    time_set(int n);
void    zoom_punch(int n);
void   *mem_wire(HGLOBAL h);
void    mem_unwire(HGLOBAL h);
HGLOBAL mem_alloc(DWORD size, char *name);
void    handle_free(HGLOBAL *h);
void    buf_copy(HGLOBAL dst, HGLOBAL src);
BYTE   *op21_subcommand(BYTE *p);
BYTE   *choice_run(BYTE *p);
BYTE   *place_choice_run(BYTE *p);
void    place_choice_clear(void);
void    gs_save_tmp(void);
void    gs_save_prev(void);
void    gs_commit_prev(void);
void    game_load(int prev);
void    script_load(WORD num, int event);
BYTE    confirm_dialog(BYTE *msg);
void    history_push(BYTE id);
void    msg_show(short id, short in, short out);
void    msg_show_wave_v(short id, short in, short out);
BYTE   *msg_run(WORD x, WORD y, BYTE *p, WORD fg, WORD shadow, int type, int scenario);
WORD    random_byte(int which);
void    op91_nop(void);
void    save_read_slot(WORD slot);
void    save_write_slot(WORD slot);
void    sys_save_merge(void);
void    staff_roll_credits(WORD kind);
void    staff_roll_lyrics(WORD kind);

CTX(0, 3, script_run)

// FUNCTION 0x40CA90
void script_run(void)
{
    BYTE *p;
    BYTE b3;
    BYTE b4;
    BYTE op;
    BYTE b2;
    BYTE *base;
    BYTE b1;
    WORD running;

    base = (BYTE *)mem_wire(g_event_data);
    running = 1;
    p = base + g_script_pos;
    while (running) {
        g_script_pos = p - base;
        op = *p++;
        switch (op) {
        case 0x20:
            running = 0;
            g_script_stop = 1;
            break;
        case 0x21:
            p = op21_subcommand(p);
            if (g_script_stop)
                running = 0;
            break;
        case 0x22: {
            WORD pos;

            g_script_pos = ((WORD *)base)[*p + 1];
            script_run();
            pos = p - base;
            pos++;
            p = base + pos;
            break;
        }
        case 0x23:
            wait_ticks(*p++);
            break;
        case 0x24:
            g_script_pos = p - base - 1;
            gs_save_tmp();
            blit_back_to_front(&g_dirty_rect);
            if (g_disp_state == 1)
                pal_dim();
            if (g_disp_state == 0)
                pal_fade_black_to_dim(1);
            p = choice_run(p);
            if (!g_script_stop) {
                g_have_prev = 1;
                gs_commit_prev();
            }
            if (g_script_stop)
                running = 0;
            break;
        case 0x25:
            wait_confirm();
            break;
        case 0x26:
            g_script_pos = p - base;
            gs_save_prev();
            break;
        case 0x27:
            game_load(1);
            break;
        case 0x28: {

            b1 = *p++;
            b4 = *p++;
            op = *p++;
            mem_unwire(g_event_data);
            script_load((b1 << 8) + b4, 1);
            base = (BYTE *)mem_wire(g_event_data);
            g_script_pos = ((WORD *)base)[op + 1];
            p = base + g_script_pos;
            break;
        }
        case 0x29:
            g_script_pos = ((WORD *)base)[*p + 1];
            p = base + g_script_pos;
            break;
        case 0x2A: {
            BYTE vop;

            vop = g_state.vars[0xAB] + 1;
            mem_unwire(g_event_data);
            script_load(vop + 48, 1);
            base = (BYTE *)mem_wire(g_event_data);
            g_script_pos = ((WORD *)base)[2];
            p = base + g_script_pos;
            break;
        }
        case 0x2B:
            g_script_pos = p - base - 1;
            gs_save_tmp();
            if (g_disp_state == 1)
                pal_dim();
            if (g_disp_state == 0)
                pal_fade_black_to_dim(1);
            g_state.vars[0xB0] = 0;
            blit_back_to_front(&g_dirty_rect);
            p = place_choice_run(p);
            if (!g_script_stop) {
                g_have_prev = 1;
                gs_commit_prev();
            }
            if (g_script_stop)
                running = 0;
            break;
        case 0x2C:
            place_choice_clear();
            break;
        case 0x2D:
            g_state.vars[0xA3] = *p++;
            g_state.vars[0xA4] = *p++;
            g_state.vars[0xA5] = *p++;
            g_state.vars[0xA6] = 0;
            break;
        case 0x2E: {

            b1 = g_state.vars[0xA3];
            b4 = g_state.vars[0xA4];
            op = g_state.vars[0xA5];
            g_state.vars[0xA3] = 0;
            g_state.vars[0xA4] = 0;
            g_state.vars[0xA5] = 0;
            mem_unwire(g_event_data);
            script_load((b1 << 8) + b4, 1);
            base = (BYTE *)mem_wire(g_event_data);
            g_script_pos = ((WORD *)base)[op + 1];
            p = base + g_script_pos;
            break;
        }
        case 0x2F:
            g_state.vars[0xA7] = *p++;
            g_state.vars[0xA8] = *p++;
            g_state.vars[0xA9] = *p++;
            g_state.vars[0xAA] = 0;
            break;
        case 0x30: {

            b1 = g_state.vars[0xA7];
            b4 = g_state.vars[0xA8];
            op = g_state.vars[0xA9];
            g_state.vars[0xA7] = 0;
            g_state.vars[0xA8] = 0;
            g_state.vars[0xA9] = 0;
            mem_unwire(g_event_data);
            script_load((b1 << 8) + b4, 1);
            base = (BYTE *)mem_wire(g_event_data);
            g_script_pos = ((WORD *)base)[op + 1];
            p = base + g_script_pos;
            break;
        }
        case 0x31:
            g_can_skip = 1;
            break;
        case 0x32:
            date_set(*p++);
            break;
        case 0x33:
            time_set(*p++);
            break;
        case 0x34: {
            BYTE *v;

            v = &g_state.vars[*p];
            b4 = *v;
            b3 = p[1];
            if (b4 + p[1] > 255)
                b4 = 255;
            else
                b4 += p[1];
            *v = b4;
            p += 2;
            break;
        }
        case 0x35: {
            BYTE *v;

            v = &g_state.vars[*p];
            b4 = *v;
            b3 = p[1];
            if (b4 <= p[1])
                b4 = 0;
            else
                b4 -= p[1];
            *v = b4;
            p += 2;
            break;
        }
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
            buf_copy(g_front_buffer, g_back_buffer);
            blit_back_to_front(NULL);
            break;
        case 0x40:
            trans_out(*p++);
            break;
        case 0x41:
            cg_load_h(*p++);
            break;
        case 0x42:
            cg_load_v(*p++);
            break;
        case 0x43: {
            BYTE vb1;
            BYTE vb2;
            BYTE vb3;

            vb1 = *p++;
            vb2 = *p++;
            vb3 = *p++;
            chr_load(vb1, (vb2 << 8) + vb3);
            break;
        }
        case 0x44: {

            b1 = *p++;
            op = *p++;
            switch (b1) {
            case 0:
                if (op == 0)
                    show_back();
                else
                    show_back_col(op - 1);
                break;
            case 1:
                if (op == 0)
                    chr_wipe_all();
                else
                    chr_wipe_col(op - 1);
                break;
            case 2:
                if (op == 0)
                    chr_fade_a(4);
                else
                    chr_fade_b(op - 1, 4);
                break;
            case 3:
                if (op == 0)
                    chr_blinds_all();
                else
                    chr_blinds_col(op - 1);
                break;
            }
            break;
        }
        case 0x45:
            trans_in(*p++);
            break;
        case 0x46:
            pal_apply_filter(*p++, 1);
            break;
        case 0x47:
            g_state.vars[0x8E] = *p++;
            break;
        case 0x48:
            pal_apply_filter(*p++, 0);
            break;
        case 0x49:
            trans_in_push(p[0], p[1]);
            p += 2;
            break;
        case 0x4A:
            weather_set(*p++);
            break;
        case 0x4B:
            g_state.vars[0xC9] = *p++;
            break;
        case 0x55:
            p += (char)*p + 1;
            break;
        case 0x56:
            if (g_state.vars[p[0]] == p[1])
                p += (char)p[2];
            p += 3;
            break;
        case 0x57:
            if (g_state.vars[p[0]] != p[1])
                p += (char)p[2];
            p += 3;
            break;
        case 0x58:
            if (g_state.vars[p[0]] > p[1])
                p += (char)p[2];
            p += 3;
            break;
        case 0x59:
            if (g_state.vars[p[0]] < p[1])
                p += (char)p[2];
            p += 3;
            break;
        case 0x5A:
            if (g_state.vars[p[0]] >= p[1])
                p += (char)p[2];
            p += 3;
            break;
        case 0x5B:
            if (g_state.vars[p[0]] <= p[1])
                p += (char)p[2];
            p += 3;
            break;
        case 0x5C:
            if (confirm_dialog(g_flag_table))
                p += (char)*p;
            p++;
            break;
        case 0x5D:
            if (!confirm_dialog(g_flag_table))
                p += (char)*p;
            p++;
            break;
        case 0x5E:
            if (g_state.vars[p[0]] & (1 << p[1]))
                p += (char)p[2];
            p += 3;
            break;
        case 0x5F:
            if (!(g_state.vars[p[0]] & (1 << p[1])))
                p += (char)p[2];
            p += 3;
            break;
        case 0x60:
            if (g_input_flags & 0x20)
                p += (char)*p;
            p++;
            break;
        case 0x61:
            g_state.vars[p[0]] = p[1];
            p += 2;
            break;
        case 0x62:
            g_state.vars[p[0]] += p[1];
            p += 2;
            break;
        case 0x63:
            if (p[2])
                g_state.vars[p[0]] |= 1 << p[1];
            else
                g_state.vars[p[0]] &= ~(1 << p[1]);
            p += 3;
            break;
        case 0x69:
        case 0x6A: {
            BYTE *mes;
            DWORD pos;

            if (g_state.vars[0x9D]) {
                g_state.vars[0x9D] = 0;
                history_push(*p);
                mem_wire(g_front_buffer);
                mem_wire(g_font);
                msg_show(*p, g_state.vars[0x9E], g_state.vars[0x9F]);
                mem_unwire(g_font);
                mem_unwire(g_front_buffer);
                p++;
            } else if (g_state.vars[0xA0]) {
                g_state.vars[0xA0] = 0;
                history_push(*p);
                mem_wire(g_front_buffer);
                mem_wire(g_font);
                msg_show_wave_v(*p, g_state.vars[0xA1], g_state.vars[0xA2]);
                mem_unwire(g_font);
                mem_unwire(g_front_buffer);
                p++;
            } else {
                if (g_disp_state == 1)
                    pal_dim();
                if (g_disp_state == 0)
                    pal_fade_black_to_dim(1);
                b4 = *p++;
                history_push(b4);
                mes = (BYTE *)mem_wire(g_msg_data);
                pos = ((WORD *)mes)[b4 + 1];
                mem_wire(g_front_buffer);
                mem_wire(g_font);
                mes += pos;
                msg_run(16, 10, mes, 229, 228, 1, 1);
                mem_unwire(g_font);
                mem_unwire(g_front_buffer);
                mem_unwire(g_msg_data);
                if (g_script_stop)
                    running = 0;
                else if (op == 0x6A)
                    show_back();
            }
            break;
        }
        case 0x6B:
            show_back();
            break;
        case 0x6C:
            p++;
            break;
        case 0x70:
            pal_restore();
            break;
        case 0x71:
            pal_set_black();
            break;
        case 0x72:
            pal_fade_to_black(*p++);
            break;
        case 0x73:
            pal_fade_from_black(*p++);
            break;
        case 0x74:
            pal_save();
            break;
        case 0x75:
            pal_load_saved();
            break;
        case 0x76: {
            short i;

            for (i = 0; i < 228; i++)
                g_pal_cur[i].peRed = g_pal_cur[i].peGreen = g_pal_cur[i].peBlue = 255;
            pal_restore();
            g_disp_state = 2;
            break;
        }
        case 0x77:
            pal_fade_to_white(*p++);
            break;
        case 0x78:
            pal_fade_from_white(*p++);
            break;
        case 0x79:
            pal_undim();
            break;
        case 0x7A:
            pal_dim();
            break;
        case 0x7B:
            pal_fade_black_to_dim(*p++);
            break;
        case 0x7C:
            pal_fade_dim_to_black(*p++);
            break;
        case 0x7D:
            chr_pal_lock(*p++);
            break;
        case 0x80: {

            b3 = *p++;
            if (b3 != g_state.cd_current) {
                if (g_state.cd_current != 0xFF) {
                    cd_mark_finish();
                    cd_fade_out();
                    cd_stop();
                }
                cd_play(b3, 1);
            }
            break;
        }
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
            break;
        case 0x86:
            cd_wait_end();
            break;
        case 0x87:
            if (g_state.cd_current != *p) {
                g_cd_queued = *p++;
            } else {
                g_cd_queued = 0;
                if (g_cd_state == 2)
                    g_cd_state = 1;
                p++;
            }
            break;
        case 0x88: {

            b3 = *p++;
            if (b3 != g_state.cd_current) {
                if (g_state.cd_current != 0xFF) {
                    cd_mark_finish();
                    cd_fade_out();
                    cd_stop();
                }
                cd_play(b3, 0);
            }
            break;
        }
        case 0x90: {
            short n, k;

            n = *p++;
            k = *p++;
            n = (n << 8) + k;
            k = n / 8;
            if (k < 512)
                g_state.seen[k] |= 1 << (n % 8);
            break;
        }
        case 0x91:
            op91_nop();
            break;
        case 0x92:
            screen_quake(*p++);
            break;
        case 0x93:
            g_state.vars[p[0]] = random_byte(2) * p[1] / 256;
            p += 2;
            break;
        case 0x94: {
            HGLOBAL h;
            GameState *tmp;
            short i;
            short k;

            h = mem_alloc(sizeof(GameState), "save tmp");
            tmp = (GameState *)mem_lock(h);
            for (i = 0; i < sizeof(GameState); i++)
                ((BYTE *)tmp)[i] = g_gs_now[i];
            save_read_slot(g_save_slot);
            if (tmp->vars[0x9A] == 1) {
                for (i = 80; i < 140; i++)
                    g_state_save.vars[i] = tmp->vars[i];
                for (k = 0; k < 512; k++)
                    g_state_save.seen[k] = tmp->seen[k];
                g_state_save.vars[0x99] = 0;
                g_state_save.vars[0x8F] = 1;
            } else {
                for (i = 80; i < 140; i++)
                    g_state_save.vars[i] = tmp->vars[i];
                for (k = 0; k < 512; k++)
                    g_state_save.seen[k] = tmp->seen[k];
                if (g_state_save.vars[0x99] != 0xFF)
                    g_state_save.vars[0x99]++;
            }
            g_state_save.vars[0x9A] = 0;
            if (g_script_num / 8 < 512)
                g_state_save.seen[g_script_num / 8] |= 1 << (g_script_num % 8);
            save_write_slot(g_save_slot);
            for (i = 0; i < sizeof(GameState); i++)
                g_gs_now[i] = ((BYTE *)tmp)[i];
            sys_save_merge();
            handle_free(&h);
            break;
        }
        case 0x95:
            g_have_prev = 0;
            if (*p == 0)
                staff_roll_credits(*p++);
            else
                staff_roll_lyrics(*p++);
            break;
        case 0x96: {
            short i;

            b1 = *p++;
            b3 = 0;
            for (i = 0; i < 80; i++) {
                if (g_state.vars[0x82 + (short)(i / 8)] & (1 << (i % 8)))
                    b3++;
            }
            if (b1 < 80)
                g_state.vars[0x82 + b1 / 8] |= 1 << (b1 % 8);
            b2 = 0;
            for (i = 0; i < 80; i++) {
                if (g_state.vars[0x82 + (short)(i / 8)] & (1 << (i % 8)))
                    b2++;
            }
            g_state.vars[0x9B] = 0;
            if (b2 == 17 && b3 == 16)
                g_state.vars[0x9B] = 1;
            break;
        }
        case 0x97:
            claw_effect();
            break;
        case 0x98:
            blood_drip(1);
            break;
        case 0x99:
            blood_slash(1);
            break;
        case 0x9A:
            zoom_punch(*p++);
            break;
        case 0xA0:
            se_load(*p++);
            break;
        case 0xA1:
            se_unload();
            break;
        case 0xA2: {

            op = *p++;
            b4 = *p++;
            se_play(op, b4 * 20);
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
            se_wait_end();
            break;
        case 0xA7: {

            b3 = *p++;
            b2 = *p++;
            se_fade_in(b3, b2 * 20);
            break;
        }
        case 0xA8:
            se_fade_out();
            break;
        }
        random_byte(1);
        pump_messages();
    }
    mem_unwire(g_event_data);
}
