/* Scenario loading, bytecode VM, op21 subcommands, and interactive choices.
 *
 * Address ranges:
 *   0x401D30-0x401E60   opcode 0x21 subcommand dispatcher & millisecond wait
 *   0x402BA0            title2.lf2 interstitial card (bytecode 21 03)
 *   0x402C70-0x402E50   %04x.SCN scenario loader & unloader
 *   0x408270            bytecode 0x91 no-op stub
 *   0x40CA90            bytecode VM interpreter (opcodes 0x20..0xA8 / 0xCF)
 *   0x410330-0x410610   standard choice (0x24) and place choice (0x2B / 0x2C)
 *
 * Hand-cleaned from src/auto/. Each %04x.SCN in LVNS3SCN.PAK holds two LZSS
 * blocks referenced by 16-byte paragraph offsets at hdr[0] (EVENT DATA) and
 * hdr[1] (MESSAGE DATA). Each decoded block starts with u16 count followed by
 * u16 offset[count] entry offsets.
 */
#include <stdlib.h>
#include <string.h>
#include "lvns3.h"

/* Module-specific globals with original LVNS3.EXE virtual addresses */
extern const BYTE g_flag_table[];    /* 0x427708 prompt passed to confirm_dialog by 5C/5D */
extern BYTE       g_4324f9;          /* 0x4324F9 cleared on scenario load with reset_pos  */
extern DWORD      g_cd_state;        /* 0x434880 0 stopped, 1 playing, 2 finish           */
extern BYTE       g_cd_queued;       /* 0x434DEC (var 0x8C) music queued by opcode 0x87   */
extern BYTE       g_choice_result;   /* 0x434DF0 (var 0x90) result of opcode 0x24         */
extern WORD       g_msg_y;           /* 0x434E36 (vars 0xD6..0xD7) current message y      */
extern DWORD      g_op21_clock;      /* 0x43DCA8 GetTickCount base for bytecode 21 08     */

/* Cross-module prototypes */
void    cd_play(BYTE n, int loop);                                   /* 0x401230 */
void    cd_stop(void);                                               /* 0x401490 */
void    cd_mark_finish(void);                                        /* 0x401510 */
void    cd_fade_out(void);                                           /* 0x401520 */
void    cd_wait_end(void);                                           /* 0x401610 */

void    se_play(WORD loops, WORD param);                             /* 0x4016B0 */
void    se_stop(void);                                               /* 0x401930 */
void    se_load(BYTE id);                                            /* 0x401A20 */
void    se_unload(void);                                             /* 0x401A90 */
void    se_nop_a4(DWORD arg);                                        /* 0x401AD0 */
void    se_nop_a5(DWORD arg);                                        /* 0x401AE0 */
void    se_wait_end(void);                                           /* 0x401AF0 */
void    se_fade_in(WORD loops, WORD param);                          /* 0x401D00 */
void    se_fade_out(void);                                           /* 0x401D20 */

void    msg_show_wave_v(short msg_id, WORD arg1, WORD arg2);         /* 0x401FF0 */
void    msg_show(short msg_id, WORD arg1, WORD arg2);                /* 0x4025C0 */
void    buf_fill_rect(HGLOBAL h, int x0, int y0, int x1, int y1, WORD col); /* 0x403B60 */
void    buf_copy(HGLOBAL dst, HGLOBAL src);                          /* 0x403D00 */
void    blit_back_to_front(RECT *r);                                 /* 0x404190 */
void    time_set(DWORD mode);                                        /* 0x4042F0 */
void    date_set(int mode);                                          /* 0x404650 */

WORD    save_read_slot(short slot);                                  /* 0x405060 */
void    save_write_slot(short slot);                                 /* 0x405220 */
void    sys_save_merge(void);                                        /* 0x405630 */

void    bg_load(BYTE id);                                            /* 0x405930 */
void    bg_erase(BYTE mode);                                         /* 0x405C40 */
void    bg_free(void);                                               /* 0x405DB0 */
void    screen_fill(WORD colour);                                    /* 0x405DD0 */
void    pal_apply_filter(BYTE filter, BYTE fade);                    /* 0x406160 */

void    screen_quake(int mode);                                      /* 0x408280 */
void    blood_slash(int mode);                                       /* 0x4086A0 */
void    claw_effect(void);                                           /* 0x408920 */
void    zoom_punch(int mode);                                        /* 0x408A20 */
void    trans_out(int fx);                                           /* 0x408EE0 */
void    blood_drip(int mode);                                        /* 0x40B230 */

void    lf2_draw(HGLOBAL dst, HGLOBAL lf2, int x, int y, int pal_base); /* 0x40BCC0 */
HGLOBAL pak_load(const char *name, DWORD *len, int pak);             /* 0x40C6B0 */
void    history_push(BYTE msg_id);                                   /* 0x40E620 */

void    pal_set_entry(PALETTEENTRY *pe, BYTE r, BYTE g, BYTE b);     /* 0x40E770 */
void    pal_fade_black_to_dim(int units);                            /* 0x40EB40 */
void    pal_fade_dim_to_black(int units);                            /* 0x40EC20 */
void    pal_dim(void);                                               /* 0x40ED00 */
void    pal_undim(void);                                             /* 0x40EFA0 */
void    pal_fade_from_black(short units);                            /* 0x40F550 */
void    pal_fade_to_black(short units);                              /* 0x40F6C0 */
void    pal_fade_from_white(short units);                            /* 0x40F830 */
void    pal_fade_to_white(short units);                              /* 0x40F9B0 */
void    pal_restore(void);                                           /* 0x40FB30 */
void    pal_set_black(void);                                         /* 0x40FB80 */
void    pal_save(void);                                              /* 0x40FBE0 */
void    pal_load_saved(void);                                        /* 0x40FC00 */

void    gs_save_tmp(void);                                           /* 0x40FC20 */
void    gs_commit_prev(void);                                        /* 0x40FC50 */
void    gs_save_prev(void);                                          /* 0x40FCE0 */
void    game_load(int from_prev);                                    /* 0x40FD10 */

void    cg_load_h(WORD id);                                          /* 0x40FF70 */
void    cg_load_v(WORD id);                                          /* 0x410090 */
char    confirm_dialog(const BYTE *prompt);                          /* 0x410240 */

BYTE   *msg_run(WORD x, WORD y, const BYTE *msg, WORD fg, WORD shadow,
                DWORD allow_skip, int allow_rclick);                 /* 0x4121A0 */
WORD    menu_run(const BYTE **items, WORD count, const BYTE *enabled,
                 WORD default_sel, WORD cancel_ok, WORD rclick_ok,
                 WORD auto_cursor);                                  /* 0x4157D0 */

void    weather_set(BYTE mode);                                      /* 0x415F70 */
void    weather_stop(void);                                          /* 0x416570 */
void    show_back(void);                                             /* 0x418BB0 */
void    show_back_col(BYTE slot);                                    /* 0x418C10 */
void    chr_wipe_all(void);                                          /* 0x418D40 */
void    chr_wipe_col(BYTE slot);                                     /* 0x418F50 */
void    chr_fade_a(int delay);                                       /* 0x4193A0 */
void    chr_fade_b(BYTE slot, int delay);                            /* 0x419820 */
void    chr_blinds_all(void);                                        /* 0x419D10 */
void    chr_blinds_col(BYTE slot);                                   /* 0x419F30 */
void    trans_in(int fx);                                            /* 0x41A180 */
void    trans_in_push(DWORD dir, DWORD dur);                         /* 0x41C180 */

HGLOBAL lzss_decode_alloc(const BYTE *src, const char *tag);         /* 0x41DCB0 */
void    str_format(char *dst, const char *fmt, ...);                 /* 0x41DD20 */
void    staff_roll_credits(DWORD arg);                               /* 0x41E4F0 */
void    staff_roll_lyrics(DWORD arg);                                /* 0x41F160 */
void    chr_load(BYTE slot, WORD id);                                /* 0x421560 */
void    chr_pal_lock(int lock);                                      /* 0x4218C0 */

/* Internal forward declarations */
BYTE *op21_wait_ms(BYTE *pc);
void  title2_card(void);

/* =========================================================================
 * Scenario loading & unloading (0x402C70-0x402E50)
 * ========================================================================= */

/* 0x402C70: load %04x.SCN EVENT DATA (g_event_data) and MESSAGE DATA (g_msg_data),
 * update g_seen_flags / g_can_skip / menu item 40030, and reset g_script_pos
 * when reset_pos is non-zero (0 when called from game_load). */
void script_load(WORD script_num, int reset_pos)
{
    char name[32];
    DWORD len;
    HGLOBAL scn;
    const WORD *hdr;

    /* Disable fast-skip menu (40030) if unseen and outside scripts 0x0020..0x007F */
    if (!(g_seen_flags[script_num >> 3] & (1 << (script_num & 7))) &&
        (script_num < 32 || script_num >= 128)) {
        EnableMenuItem(GetMenu(g_hwnd), 40030, MF_BYCOMMAND | MF_GRAYED | MF_DISABLED);
        DrawMenuBar(g_hwnd);
        g_can_skip = 0;
        g_skip = 0;
    } else {
        EnableMenuItem(GetMenu(g_hwnd), 40030, MF_BYCOMMAND | MF_ENABLED);
        DrawMenuBar(g_hwnd);
        g_can_skip = 1;
    }

    /* Mark the outgoing scenario as seen in the 4096-bit (512-byte) flag table */
    if ((g_script_num >> 3) < 0x200)
        g_seen_flags[g_script_num >> 3] |= (BYTE)(1 << (g_script_num & 7));

    if (g_script_num != script_num) {
        handle_free(&g_event_data);
        handle_free(&g_msg_data);
        str_format(name, "%04x.SCN", script_num);
        scn = pak_load(name, &len, 1); /* 1 = LVNS3SCN.PAK */
        hdr = (const WORD *)mem_lock(scn);
        g_event_data = lzss_decode_alloc((const BYTE *)hdr + 16 * hdr[0], "EVENT DATA");
        g_msg_data   = lzss_decode_alloc((const BYTE *)hdr + 16 * hdr[1], "MESSAGE DATA");
        mem_unlock(scn);
        mem_free(scn);
        g_script_num = script_num;
    }

    if (!reset_pos)
        return;

    g_4324f9 = 0;
    if (g_cd_state != 1)
        cd_fade_out();
    g_script_pos = *(const WORD *)((const BYTE *)mem_lock(g_event_data) + 2);
    mem_unlock(g_event_data);
    g_vars[0x8D] = 1; /* 0x434DED */
}

/* 0x402E50: free g_event_data and g_msg_data if g_script_num != script_num,
 * and reset g_script_num to 0xFFFF (called by game_main). */
void script_unload(WORD script_num)
{
    if (g_script_num != script_num) {
        handle_free(&g_event_data);
        handle_free(&g_msg_data);
        g_script_num = 0xFFFF;
    }
}

/* =========================================================================
 * Opcode 0x21 subcommands & helpers (0x401D30-0x401E60, 0x402BA0, 0x408270)
 * ========================================================================= */

/* 0x401D30: bytecode 21: dispatch extended sub-commands.
 *   00: stop script (g_script_stop = 1)
 *   01 (3 args): msg_show (horizontal wave overlay message)
 *   02 (3 args): msg_show_wave_v (vertical wave overlay message)
 *   03 (0 args): title2_card
 *   04..07 (0 args): unused no-ops
 *   08 (4 args): op21_wait_ms (u32 ms relative to g_op21_clock) */
BYTE *op21_subcommand(BYTE *pc)
{
    BYTE sub = *pc++;

    switch (sub) {
    case 0:
        g_script_stop = 1;
        return pc;
    case 1:
        history_push(pc[0]);
        mem_wire(g_front_buffer);
        mem_wire(g_font);
        msg_show(pc[0], pc[1], pc[2]);
        mem_unwire(g_font);
        mem_unwire(g_front_buffer);
        return pc + 3;
    case 2:
        history_push(pc[0]);
        mem_wire(g_front_buffer);
        mem_wire(g_font);
        msg_show_wave_v(pc[0], pc[1], pc[2]);
        mem_unwire(g_font);
        mem_unwire(g_front_buffer);
        return pc + 3;
    case 3:
        title2_card();
        return pc;
    case 4:
    case 5:
    case 6:
    case 7:
    default:
        return pc;
    case 8:
        return op21_wait_ms(pc);
    }
}

/* 0x401E60: bytecode 21 08: if u32 arg == 0xFFFFFFFF, anchor g_op21_clock to
 * GetTickCount(); otherwise pump messages until |GetTickCount() - g_op21_clock|
 * reaches ms (or g_skip == 1, pulling g_op21_clock back to at most now - ms). */
BYTE *op21_wait_ms(BYTE *pc)
{
    DWORD now  = GetTickCount();
    DWORD ms   = *(const DWORD *)pc;
    BYTE *next = pc + 4;

    if (ms == 0xFFFFFFFFu) {
        g_op21_clock = now;
        return next;
    }
    do {
        DWORD elapsed;
        pump_messages();
        now = GetTickCount();
        elapsed = (DWORD)abs((int)(now - g_op21_clock));
        if (elapsed >= ms)
            return next;
    } while (g_skip != 1);

    if (g_op21_clock > now - ms)
        g_op21_clock = now - ms;
    return next;
}

/* 0x402BA0: bytecode 21 03: display title2.lf2 on off-white (255, 254, 253)
 * with falling sakura petals (weather 4). */
void title2_card(void)
{
    HGLOBAL lf2;
    DWORD len;

    pal_fade_to_white(1);
    pal_set_entry(&g_pal_cur[0], 255, 254, 253);
    buf_fill_rect(g_back_buffer, 0, 0, LVNS3_WIDTH - 1, LVNS3_HEIGHT - 1, 0);
    lf2 = pak_load("title2.lf2", &len, 0);
    lf2_draw(g_back_buffer, lf2, 0, 0, PAL_CHR_BANK0); /* pal_base = 124 */
    handle_free(&lf2);
    show_back();
    wait_ticks(100);
    weather_set(4);
    pal_fade_from_white(2);
    wait_ticks(300);
    pal_fade_to_white(2);
    weather_stop();
}

/* 0x408270: bytecode 91: no-op stub */
void op91_nop(void)
{
}

/* =========================================================================
 * Interactive choices (0x410330-0x410610)
 * ========================================================================= */

/* 0x410330: bytecode 24: standard choice.
 * Layout after opcode: u8 prompt_msg, u8 count (capped at 12),
 * followed by count pairs of { u8 item_msg, s8 rel_jump }.
 * Stores chosen index in g_choice_result (var 0x90) and returns new pc. */
BYTE *choice_run(BYTE *pc)
{
    BYTE prompt_msg = pc[0];
    WORD count      = pc[1];
    BYTE msg_ids[12];
    BYTE enabled[12];
    short rel_jumps[12];
    const BYTE *items[12];
    const BYTE *msg_base;
    WORD i;

    pc += 2;
    if ((short)count > 12)
        count = 12;

    for (i = 0; (short)i < (short)count; i++) {
        msg_ids[i]   = *pc++;
        rel_jumps[i] = (signed char)*pc++;
    }

    history_push(prompt_msg);
    msg_base = (const BYTE *)mem_wire(g_msg_data);
    msg_run(16, 10, msg_base + *(const WORD *)(msg_base + prompt_msg * 2 + 2),
            PAL_TEXT_WHITE, PAL_TEXT_BLACK, 1, 1);
    blit_back_to_front(&g_dirty_rect);
    g_msg_y += 12;
    if (g_script_stop) {
        mem_unwire(g_msg_data);
        return NULL;
    }

    for (i = 0; (short)i < (short)count; i++) {
        enabled[i] = 1;
        items[i]   = msg_base + *(const WORD *)(msg_base + msg_ids[i] * 2 + 2);
    }

    g_skip = 0;
    g_choice_result = (BYTE)menu_run(items, count, enabled, 0xFFFF, 0, 1, 1);
    mem_unwire(g_msg_data);
    g_skip = 0;
    if (!g_script_stop) {
        history_push(msg_ids[g_choice_result]);
        return pc + rel_jumps[g_choice_result];
    }
    return NULL;
}

/* 0x410490: bytecode 2B: where-to-go place choice.
 * Layout after opcode: u8 jump_stride, u8 prompt_msg.
 * Candidates are read from the 12-slot table in g_vars[0xB1..0xBC] (msg id)
 * and g_vars[0xBD..0xC8] (jump index, multiplied by jump_stride).
 * Stores the chosen candidate slot (0..11) in g_vars[0xB0] (0x434E10). */
BYTE *place_choice_run(BYTE *pc)
{
    BYTE stride     = pc[0];
    BYTE prompt_msg = pc[1];
    BYTE slot_map[12];
    BYTE msg_ids[12];
    BYTE enabled[12];
    WORD rel_jumps[12];
    const BYTE *items[12];
    const BYTE *msg_base;
    WORD count = 0;
    WORD i;
    BYTE sel;

    pc += 2;
    for (i = 0; i < 12; i++) {
        BYTE msg_id = g_vars[0xB1 + i]; /* 0x434E11 */
        if (msg_id) {
            slot_map[count]  = (BYTE)i;
            msg_ids[count]   = msg_id;
            rel_jumps[count] = (WORD)(stride * g_vars[0xBD + i]); /* 0x434E1D */
            count++;
        }
    }

    history_push(prompt_msg);
    msg_base = (const BYTE *)mem_wire(g_msg_data);
    msg_run(16, 10, msg_base + *(const WORD *)(msg_base + prompt_msg * 2 + 2),
            PAL_TEXT_WHITE, PAL_TEXT_BLACK, 1, 1);
    blit_back_to_front(&g_dirty_rect);
    g_msg_y += 12;
    if (g_script_stop) {
        mem_unwire(g_msg_data);
        return NULL;
    }

    for (i = 0; (short)i < (short)count; i++) {
        enabled[i] = 1;
        items[i]   = msg_base + *(const WORD *)(msg_base + msg_ids[i] * 2 + 2);
    }

    g_skip = 0;
    sel = (BYTE)(menu_run(items, count, enabled, 0xFFFF, 0, 1, 1) & 0xFF);
    g_vars[0xB0] = slot_map[sel]; /* 0x434E10 */
    mem_unwire(g_msg_data);
    g_skip = 0;
    if (!g_script_stop) {
        history_push(msg_ids[sel]);
        return pc + rel_jumps[sel];
    }
    return NULL;
}

/* 0x410610: bytecode 2C: clear 12-entry where-to-go choice table (vars 0xB1..0xC8) */
void place_choice_clear(void)
{
    memset(&g_vars[0xB1], 0, 24); /* 6 DWORDs at 0x434E11..0x434E28 */
}

/* =========================================================================
 * Bytecode VM interpreter (0x40CA90)
 * ========================================================================= */

/* 0x40CA90: scenario bytecode interpreter.
 * Switch on (opcode - 0x20) at 0x40CAC0 (index table 0x40DC98, jump table
 * 0x40DB08, range 0x00..0x88 -> opcodes 0x20..0xA8; opcodes outside this range,
 * including 0xA9..0xCF and 0xFF, consume 1 byte via default). */
void script_run(void)
{
    BYTE *base = (BYTE *)mem_wire(g_event_data);
    BYTE *pc   = base + g_script_pos;
    WORD running = 1;

    while (running) {
        BYTE op;

        g_script_pos = (WORD)(pc - base);
        op = *pc++;

        switch (op) {
        /* ---- Control flow, choices & timing (0x20..0x35) ---- */

        case 0x20: /* 0 args: end this interpreter level and set g_script_stop */
            running = 0;
            g_script_stop = 1;
            break;

        case 0x21: /* variable args: extended subcommands (0x401D30) */
            pc = op21_subcommand(pc);
            if (g_script_stop)
                running = 0;
            break;

        case 0x22: { /* 1 arg (entry): recursively execute local entry, then resume */
            WORD ret_off = (WORD)(pc - base) + 1;
            g_script_pos = *(const WORD *)(base + 2 * pc[0] + 2);
            script_run();
            pc = base + ret_off;
            break;
        }

        case 0x23: /* 1 arg (ticks): wait n * 10 ms */
            wait_ticks(*pc++);
            break;

        case 0x24: /* 2 + 2*n args: choice menu */
            g_script_pos = (WORD)(pc - base) - 1;
            gs_save_tmp();
            blit_back_to_front(&g_dirty_rect);
            if (g_disp_state == DISP_NORMAL)
                pal_dim();
            if (g_disp_state == DISP_BLACK)
                pal_fade_black_to_dim(1);
            pc = choice_run(pc);
            if (g_script_stop) {
                running = 0;
            } else {
                g_have_prev = 1;
                gs_commit_prev();
                if (g_script_stop)
                    running = 0;
            }
            break;

        case 0x25: /* 0 args: wait for click / Enter / Space */
            wait_confirm();
            break;

        case 0x26: /* 0 args: snapshot current state as previous choice */
            g_script_pos = (WORD)(pc - base);
            gs_save_prev();
            break;

        case 0x27: /* 0 args: reload previous-choice snapshot */
            game_load(1);
            break;

        case 0x28: { /* 3 args (scn_hi, scn_lo, entry): load scenario and jump to entry */
            WORD scn   = (WORD)(pc[0] * 0x100 + pc[1]);
            BYTE entry = pc[2];
            mem_unwire(g_event_data);
            script_load(scn, 1);
            base = (BYTE *)mem_wire(g_event_data);
            g_script_pos = *(const WORD *)(base + 2 * entry + 2);
            pc = base + g_script_pos;
            break;
        }

        case 0x29: /* 1 arg (entry): jump to local entry */
            g_script_pos = *(const WORD *)(base + 2 * pc[0] + 2);
            pc = base + g_script_pos;
            break;

        case 0x2A: /* 0 args: jump to daily hub scenario (0x0031 + day), entry 1 */
            mem_unwire(g_event_data);
            script_load((WORD)(g_vars[0xAB] + 49), 1); /* 0x434E0B + 49 */
            base = (BYTE *)mem_wire(g_event_data);
            g_script_pos = *(const WORD *)(base + 4);  /* entry 1 */
            pc = base + g_script_pos;
            break;

        case 0x2B: /* 2 args (stride, prompt_msg): where-to-go place choice */
            g_script_pos = (WORD)(pc - base) - 1;
            gs_save_tmp();
            if (g_disp_state == DISP_NORMAL)
                pal_dim();
            if (g_disp_state == DISP_BLACK)
                pal_fade_black_to_dim(1);
            g_vars[0xB0] = 0; /* 0x434E10 */
            blit_back_to_front(&g_dirty_rect);
            pc = place_choice_run(pc);
            if (g_script_stop) {
                running = 0;
            } else {
                g_have_prev = 1;
                gs_commit_prev();
                if (g_script_stop)
                    running = 0;
            }
            break;

        case 0x2C: /* 0 args: clear 12-entry place choice table */
            place_choice_clear();
            break;

        case 0x2D: /* 3 args (hi, lo, entry): store return target in slot 1 (vars 0xA3..0xA6) */
            g_vars[0xA3] = pc[0];
            g_vars[0xA4] = pc[1];
            g_vars[0xA5] = pc[2];
            g_vars[0xA6] = 0;
            pc += 3;
            break;

        case 0x2E: { /* 0 args: jump to return target stored in slot 1 */
            WORD scn   = (WORD)(g_vars[0xA3] * 0x100 + g_vars[0xA4]);
            BYTE entry = g_vars[0xA5];
            g_vars[0xA3] = 0;
            g_vars[0xA4] = 0;
            g_vars[0xA5] = 0;
            mem_unwire(g_event_data);
            script_load(scn, 1);
            base = (BYTE *)mem_wire(g_event_data);
            g_script_pos = *(const WORD *)(base + 2 * entry + 2);
            pc = base + g_script_pos;
            break;
        }

        case 0x2F: /* 3 args (hi, lo, entry): store return target in slot 2 (vars 0xA7..0xAA) */
            g_vars[0xA7] = pc[0];
            g_vars[0xA8] = pc[1];
            g_vars[0xA9] = pc[2];
            g_vars[0xAA] = 0;
            pc += 3;
            break;

        case 0x30: { /* 0 args: jump to return target stored in slot 2 */
            WORD scn   = (WORD)(g_vars[0xA7] * 0x100 + g_vars[0xA8]);
            BYTE entry = g_vars[0xA9];
            g_vars[0xA7] = 0;
            g_vars[0xA8] = 0;
            g_vars[0xA9] = 0;
            mem_unwire(g_event_data);
            script_load(scn, 1);
            base = (BYTE *)mem_wire(g_event_data);
            g_script_pos = *(const WORD *)(base + 2 * entry + 2);
            pc = base + g_script_pos;
            break;
        }

        case 0x31: /* 0 args: allow fast-skip in current scenario */
            g_can_skip = 1;
            break;

        case 0x32: /* 1 arg (val): update calendar date (var 0xAB) */
            date_set(*pc++);
            break;

        case 0x33: /* 1 arg (val): update time of day (var 0xAE) */
            time_set(*pc++);
            break;

        case 0x34: { /* 2 args (var, imm): saturating unsigned add (clamp 255) */
            BYTE *v = &g_vars[pc[0]];
            int sum = *v + pc[1];
            *v = (BYTE)(sum > 0xFF ? 0xFF : sum);
            pc += 2;
            break;
        }

        case 0x35: { /* 2 args (var, imm): saturating unsigned subtract (clamp 0) */
            BYTE *v = &g_vars[pc[0]];
            if (*v <= pc[1])
                *v = 0;
            else
                *v = (BYTE)(*v - pc[1]);
            pc += 2;
            break;
        }

        /* ---- Backgrounds, CGs, characters, transitions & weather (0x3C..0x4B) ---- */

        case 0x3C: /* 1 arg (bg_id): load background S%02d%c.LF2 */
            bg_load(*pc++);
            break;

        case 0x3D: /* 1 arg (mode): erase characters over background */
            bg_erase(*pc++);
            break;

        case 0x3E: /* 0 args: free cached raw background handle */
            bg_free();
            break;

        case 0x3F: /* 1 arg (colour): fill screen with palette index immediately */
            screen_fill(*pc++);
            buf_copy(g_front_buffer, g_back_buffer);
            blit_back_to_front(NULL);
            break;

        case 0x40: /* 1 arg (fx): out transition to black */
            trans_out(*pc++);
            break;

        case 0x41: /* 1 arg (id): load H-event CG H%02x.LF2 */
            cg_load_h(*pc++);
            break;

        case 0x42: /* 1 arg (id): load V-event CG V%02x.LF2 */
            cg_load_v(*pc++);
            break;

        case 0x43: { /* 3 args (slot, id_hi, id_lo): load character sprite C%04x.LF2 */
            BYTE slot = pc[0];
            WORD id   = (WORD)(pc[1] * 0x100 + pc[2]);
            pc += 3;
            chr_load(slot, id);
            break;
        }

        case 0x44: { /* 2 args (mode, slot): reveal back buffer (0=copy, 1=wipe, 2=fade, 3=blinds) */
            BYTE mode = pc[0];
            BYTE slot = pc[1];
            pc += 2;
            switch (mode) {
            case 0:
                if (!slot)
                    show_back();
                else
                    show_back_col((BYTE)(slot - 1));
                break;
            case 1:
                if (!slot)
                    chr_wipe_all();
                else
                    chr_wipe_col((BYTE)(slot - 1));
                break;
            case 2:
                if (!slot)
                    chr_fade_a(4);
                else
                    chr_fade_b((BYTE)(slot - 1), 4);
                break;
            case 3:
                if (!slot)
                    chr_blinds_all();
                else
                    chr_blinds_col((BYTE)(slot - 1));
                break;
            default:
                break;
            }
            break;
        }

        case 0x45: /* 1 arg (fx): in transition from back buffer */
            trans_in(*pc++);
            break;

        case 0x46: /* 1 arg (filter): apply colour filter with fade */
            pal_apply_filter(*pc++, 1);
            break;

        case 0x47: /* 1 arg (filter): queue colour filter for next bg/CG (var 0x8E) */
            g_vars[0x8E] = *pc++; /* 0x434DEE */
            break;

        case 0x48: /* 1 arg (filter): apply colour filter immediately (no fade) */
            pal_apply_filter(*pc++, 0);
            break;

        case 0x49: /* 2 args (dir, dur): push-scroll back buffer over front */
            trans_in_push(pc[0], pc[1]);
            pc += 2;
            break;

        case 0x4A: /* 1 arg (mode): start/stop weather overlay now */
            weather_set(*pc++);
            break;

        case 0x4B: /* 1 arg (mode): queue weather for next scene change (var 0xC9) */
            g_vars[0xC9] = *pc++; /* 0x434E29 */
            break;

        /* ---- Branches & variable arithmetic (0x55..0x63) ---- */

        case 0x55: /* 1 arg (s8 rel): unconditional relative jump */
            pc += (signed char)pc[0] + 1;
            break;

        case 0x56: /* 3 args (var, imm, s8 rel): jump if var == imm */
            if (g_vars[pc[0]] == pc[1])
                pc += (signed char)pc[2];
            pc += 3;
            break;

        case 0x57: /* 3 args (var, imm, s8 rel): jump if var != imm */
            if (g_vars[pc[0]] != pc[1])
                pc += (signed char)pc[2];
            pc += 3;
            break;

        case 0x58: /* 3 args (var, imm, s8 rel): jump if (s8)var > (s8)imm */
            if ((signed char)g_vars[pc[0]] > (signed char)pc[1])
                pc += (signed char)pc[2];
            pc += 3;
            break;

        case 0x59: /* 3 args (var, imm, s8 rel): jump if (s8)var < (s8)imm */
            if ((signed char)g_vars[pc[0]] < (signed char)pc[1])
                pc += (signed char)pc[2];
            pc += 3;
            break;

        case 0x5A: /* 3 args (var, imm, s8 rel): jump if (s8)var >= (s8)imm */
            if ((signed char)g_vars[pc[0]] >= (signed char)pc[1])
                pc += (signed char)pc[2];
            pc += 3;
            break;

        case 0x5B: /* 3 args (var, imm, s8 rel): jump if (s8)var <= (s8)imm */
            if ((signed char)g_vars[pc[0]] <= (signed char)pc[1])
                pc += (signed char)pc[2];
            pc += 3;
            break;

        case 0x5C: /* 1 arg (s8 rel): jump if confirm_dialog(0x427708) returns non-zero */
            if (confirm_dialog(g_flag_table))
                pc += (signed char)pc[0];
            pc += 1;
            break;

        case 0x5D: /* 1 arg (s8 rel): jump if confirm_dialog(0x427708) returns zero */
            if (!confirm_dialog(g_flag_table))
                pc += (signed char)pc[0];
            pc += 1;
            break;

        case 0x5E: /* 3 args (var, bit, s8 rel): jump if bit of var is set */
            if (g_vars[pc[0]] & (1 << (pc[1] & 31)))
                pc += (signed char)pc[2];
            pc += 3;
            break;

        case 0x5F: /* 3 args (var, bit, s8 rel): jump if bit of var is clear */
            if (!(g_vars[pc[0]] & (1 << (pc[1] & 31))))
                pc += (signed char)pc[2];
            pc += 3;
            break;

        case 0x60: /* 1 arg (s8 rel): jump if INP_OK (0x20) is latched */
            if (g_input_flags & INP_OK)
                pc += (signed char)pc[0];
            pc += 1;
            break;

        case 0x61: /* 2 args (var, imm): var = imm */
            g_vars[pc[0]] = pc[1];
            pc += 2;
            break;

        case 0x62: /* 2 args (var, imm): var += imm (wrapping byte) */
            g_vars[pc[0]] = (BYTE)(g_vars[pc[0]] + pc[1]);
            pc += 2;
            break;

        case 0x63: /* 3 args (var, bit, val): set (val != 0) or clear bit of var */
            if (pc[2])
                g_vars[pc[0]] |= (BYTE)(1 << (pc[1] & 31));
            else
                g_vars[pc[0]] &= (BYTE)~(1 << (pc[1] & 31));
            pc += 3;
            break;

        /* ---- Messages (0x69..0x6C) ---- */

        case 0x69: /* 1 arg (msg_id): show message, keep text on screen */
        case 0x6A: /* 1 arg (msg_id): show message, then show_back() */
            if (g_vars[0x9D]) {
                /* Pending horizontal wave message armed by msg code C8 */
                BYTE msg_id = *pc++;
                g_vars[0x9D] = 0; /* 0x434DFD */
                history_push(msg_id);
                mem_wire(g_front_buffer);
                mem_wire(g_font);
                msg_show(msg_id, g_vars[0x9E], g_vars[0x9F]);
                mem_unwire(g_font);
                mem_unwire(g_front_buffer);
            } else if (g_vars[0xA0]) {
                /* Pending vertical wave message armed by msg code CC */
                BYTE msg_id = *pc++;
                g_vars[0xA0] = 0; /* 0x434E00 */
                history_push(msg_id);
                mem_wire(g_front_buffer);
                mem_wire(g_font);
                msg_show_wave_v(msg_id, g_vars[0xA1], g_vars[0xA2]);
                mem_unwire(g_font);
                mem_unwire(g_front_buffer);
            } else {
                BYTE msg_id = *pc++;
                const BYTE *msg_base;
                if (g_disp_state == DISP_NORMAL)
                    pal_dim();
                if (g_disp_state == DISP_BLACK)
                    pal_fade_black_to_dim(1);
                history_push(msg_id);
                msg_base = (const BYTE *)mem_wire(g_msg_data);
                mem_wire(g_front_buffer);
                mem_wire(g_font);
                msg_run(16, 10, msg_base + *(const WORD *)(msg_base + msg_id * 2 + 2),
                        PAL_TEXT_WHITE, PAL_TEXT_BLACK, 1, 1);
                mem_unwire(g_font);
                mem_unwire(g_front_buffer);
                mem_unwire(g_msg_data);
                if (g_script_stop)
                    running = 0;
                else if (op == 0x6A)
                    show_back();
            }
            break;

        case 0x6B: /* 0 args: clear front-buffer text by restoring back buffer */
            show_back();
            break;

        case 0x6C: /* 1 arg: skipped / ignored */
            pc += 1;
            break;

        /* ---- Palette operations (0x70..0x7D) ---- */

        case 0x70: /* 0 args: restore normal display palette */
            pal_restore();
            break;

        case 0x71: /* 0 args: set display palette to black immediately */
            pal_set_black();
            break;

        case 0x72: /* 1 arg (units): fade to black (units * 800 ms) */
            pal_fade_to_black(*pc++);
            break;

        case 0x73: /* 1 arg (units): fade from black (units * 800 ms) */
            pal_fade_from_black(*pc++);
            break;

        case 0x74: /* 0 args: save current palette to g_pal_saved */
            pal_save();
            break;

        case 0x75: /* 0 args: load g_pal_saved into g_pal_cur */
            pal_load_saved();
            break;

        case 0x76: { /* 0 args: set palette 0x00..0xE3 (228 entries) to white */
            int i;
            for (i = 0; i < 228; i++) {
                g_pal_cur[i].peRed   = 0xFF;
                g_pal_cur[i].peGreen = 0xFF;
                g_pal_cur[i].peBlue  = 0xFF;
            }
            pal_restore();
            g_disp_state = DISP_WHITE;
            break;
        }

        case 0x77: /* 1 arg (units): fade to white (units * 800 ms) */
            pal_fade_to_white(*pc++);
            break;

        case 0x78: /* 1 arg (units): fade from white (units * 800 ms) */
            pal_fade_from_white(*pc++);
            break;

        case 0x79: /* 0 args: undim display palette (300 ms) */
            pal_undim();
            break;

        case 0x7A: /* 0 args: dim display palette to 2/3 (300 ms) */
            pal_dim();
            break;

        case 0x7B: /* 1 arg (units): fade black -> dimmed */
            pal_fade_black_to_dim(*pc++);
            break;

        case 0x7C: /* 1 arg (units): fade dimmed -> black */
            pal_fade_dim_to_black(*pc++);
            break;

        case 0x7D: /* 1 arg (lock): lock/unlock character palette banks across fades */
            chr_pal_lock(*pc++);
            break;

        /* ---- CD music control (0x80..0x88) ---- */

        case 0x80: { /* 1 arg (track): play looping CD music */
            BYTE trk = *pc++;
            if (trk != g_cd_current) {
                if (g_cd_current != 0xFF) {
                    cd_mark_finish();
                    cd_fade_out();
                    cd_stop();
                }
                cd_play(trk, 1);
            }
            break;
        }

        case 0x81: /* 0 args: mark current track to finish at loop point */
            cd_mark_finish();
            break;

        case 0x82: /* 0 args: stop CD music immediately */
            cd_stop();
            break;

        case 0x83: /* 1 arg: unused / ignored */
            pc += 1;
            break;

        case 0x84: /* 1 arg: unused / ignored */
            pc += 1;
            break;

        case 0x85: /* 0 args: fade out CD music (32 x 30 ms) and stop */
            cd_fade_out();
            break;

        case 0x86: /* 0 args: wait for one-shot CD track to stop */
            cd_wait_end();
            break;

        case 0x87: { /* 1 arg (track): queue music for next scene change */
            BYTE trk = *pc++;
            if (g_cd_current != trk) {
                g_cd_queued = trk;
            } else {
                g_cd_queued = 0;
                if (g_cd_state == 2)
                    g_cd_state = 1;
            }
            break;
        }

        case 0x88: { /* 1 arg (track): play one-shot CD music */
            BYTE trk = *pc++;
            if (trk != g_cd_current) {
                if (g_cd_current != 0xFF) {
                    cd_mark_finish();
                    cd_fade_out();
                    cd_stop();
                }
                cd_play(trk, 0);
            }
            break;
        }

        /* ---- Flags, RNG, ending save, staff roll & special effects (0x90..0x9A) ---- */

        case 0x90: { /* 2 args (u16 BE bit): set bit in 512-byte g_seen_flags */
            WORD bit = (WORD)(pc[0] * 0x100 + pc[1]);
            pc += 2;
            if ((bit >> 3) < 0x200)
                g_seen_flags[bit >> 3] |= (BYTE)(1 << (bit & 7));
            break;
        }

        case 0x91: /* 0 args: no-op stub */
            op91_nop();
            break;

        case 0x92: /* 1 arg (mode): screen shake */
            screen_quake(*pc++);
            break;

        case 0x93: { /* 2 args (var, max): var = (random_byte(2) * max) >> 8 */
            WORD r = (WORD)random_byte(2);
            g_vars[pc[0]] = (BYTE)((pc[1] * r) >> 8);
            pc += 2;
            break;
        }

        case 0x94: { /* 0 args: commit cleared-route vars & seen flags to slot + LVNS3_99.SAV */
            HGLOBAL tmp_h = mem_alloc(SAVE_SIZE, "save tmp");
            BYTE *tmp     = (BYTE *)mem_lock(tmp_h);
            int i;

            memcpy(tmp, g_gs_now, SAVE_SIZE);
            save_read_slot(g_save_slot);

            /* Copy persistent cleared-route vars 0x50..0x8B (save +0x120) and
             * the 512-byte seen/event flag bitset (save +0x1FE) into g_gs_save. */
            for (i = 0x50; i < 0x8C; i++)
                g_gs_save[0x120 + i] = tmp[0x120 + i];
            for (i = 0; i < 0x200; i++)
                g_gs_save[0x1FE + i] = tmp[0x1FE + i];

            if (tmp[0x1BA] == 1) {
                g_gs_save[0x1B9] = 0; /* 0x437149 clear count */
                g_gs_save[0x1AF] = 1; /* 0x43713F var 0x8F    */
            } else {
                if (g_gs_save[0x1B9] != 0xFF)
                    g_gs_save[0x1B9]++;
            }
            g_gs_save[0x1BA] = 0; /* 0x43714A */

            if ((g_script_num >> 3) < 0x200)
                g_gs_save[0x1FE + (g_script_num >> 3)] |= (BYTE)(1 << (g_script_num & 7));

            save_write_slot(g_save_slot);
            memcpy(g_gs_now, tmp, SAVE_SIZE);
            sys_save_merge();
            handle_free(&tmp_h);
            break;
        }

        case 0x95: { /* 1 arg (kind): 0 = credits staff roll, non-zero = lyrics staff roll */
            BYTE kind = *pc++;
            g_have_prev = 0;
            if (!kind)
                staff_roll_credits(kind);
            else
                staff_roll_lyrics(kind);
            break;
        }

        case 0x96: { /* 1 arg (bit): 80-bit CG counter at vars[0x82..0x8B] -> vars[0x9B] */
            BYTE bit = *pc++;
            BYTE before = 0, after = 0;
            int i;

            for (i = 0; i < 80; i++) {
                if (g_vars[0x82 + (i >> 3)] & (1 << (i & 7)))
                    before++;
            }
            if (bit < 80)
                g_vars[0x82 + (bit >> 3)] |= (BYTE)(1 << (bit & 7));
            for (i = 0; i < 80; i++) {
                if (g_vars[0x82 + (i >> 3)] & (1 << (i & 7)))
                    after++;
            }
            g_vars[0x9B] = (after == 17 && before == 16) ? 1 : 0; /* 0x434DFB */
            break;
        }

        case 0x97: /* 0 args: claw slash overlay (CLAW01W..04W.LFG + SE 18) */
            claw_effect();
            break;

        case 0x98: /* 0 args: red blood dripping down screen */
            blood_drip(1);
            break;

        case 0x99: /* 0 args: diagonal blood splatter */
            blood_slash(1);
            break;

        case 0x9A: /* 1 arg (mode): sine-eased zoom punch */
            zoom_punch(*pc++);
            break;

        /* ---- PCM sound effects (0xA0..0xA8) ---- */

        case 0xA0: /* 1 arg (id): load TH_VD%02d.P16 */
            se_load(*pc++);
            break;

        case 0xA1: /* 0 args: stop & free loaded SE */
            se_unload();
            break;

        case 0xA2: /* 2 args (loops, param): play loaded SE (param scaled x20) */
            se_play(pc[0], (WORD)(pc[1] * 20));
            pc += 2;
            break;

        case 0xA3: /* 0 args: stop playing SE */
            se_stop();
            break;

        case 0xA4: /* 1 arg: no-op SE stub */
            se_nop_a4(*pc++);
            break;

        case 0xA5: /* 1 arg: no-op SE stub */
            se_nop_a5(*pc++);
            break;

        case 0xA6: /* 0 args: wait for SE (or fade out if looping) */
            se_wait_end();
            break;

        case 0xA7: /* 2 args (loops, param): play loaded SE with 32-step fade-in */
            se_fade_in(pc[0], (WORD)(pc[1] * 20));
            pc += 2;
            break;

        case 0xA8: /* 0 args: fade out and stop SE */
            se_fade_out();
            break;

        /* Unused switch slots (0x36..0x3B, 0x4C..0x54, 0x64..0x68, 0x6D..0x6F,
         * 0x7E..0x7F, 0x89..0x8F, 0x9B..0x9F) and out-of-range bytes (0x00..0x1F,
         * 0xA9..0xCF..0xFF): consume 1 byte and continue. */
        default:
            break;
        }

        random_byte(1);
        pump_messages();
    }

    mem_unwire(g_event_data);
}
