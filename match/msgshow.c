/* Messages shown over the waving picture (ghost story and dream scenes) */
#include "match.h"

extern WORD *g_front_index;
extern BYTE *g_front_bmi;
extern HGLOBAL g_msg_data;
extern PALETTEENTRY g_pal_cur[236];
extern WORD g_pal_steps;
extern WORD g_force_fade;
extern WORD g_auto_skip;
extern WORD g_can_skip;
extern WORD g_bpp;
extern BYTE g_msg_overlay_active;
extern BYTE g_disp_state;
extern short g_wave_h_amp;
extern short g_wave_h_phase;
extern short g_wave_v_amp;
extern short g_wave_v_phase;
// SYMBOL 0x43C62C g_front_bmi
// SYMBOL 0x43C63C g_front_index
// SYMBOL 0x434890 g_pal_cur

void    pal_copy_all(PALETTEENTRY *dst, PALETTEENTRY *src);
void    pal_set_entry(PALETTEENTRY *p, BYTE r, BYTE g, BYTE b);
void    pal_set_black(void);
void    pal_scale(short scale, short white);
void    pal_scale_all(short scale, short white);
void    pal_fade_black_to_dim(int units);
void   *mem_wire(HGLOBAL h);
void    mem_unwire(HGLOBAL h);
void    msg_overlay_init(WORD x, WORD y, BYTE *src, WORD col, WORD shadow);
void    msg_overlay_step(void);
DWORD   tick(void);
void    wait_since(DWORD t0, short n);
short   sin_deg(short deg);
void    wave_blit_line_h(BYTE *dst, BYTE *src, int shift);
void    buf_clear_hi_bit(HGLOBAL h);
void    buf_clear_show(HGLOBAL h);
void    buf_copy(HGLOBAL dst, HGLOBAL src);
void    blit_back_to_front(RECT *r);
void    bg_load(BYTE id);

#define DIB_PIXELS 0x428
#define LOCK_INDEX() \
    g_front_bmi = (BYTE *)mem_lock(g_front_buffer); \
    g_front_index = (WORD *)(g_front_bmi + 0x28);


// FUNCTION 0x401FF0
void msg_show_wave_v(short id, short in, short out)
{
    PALETTEENTRY pal[236];
    BYTE *src, *dst, *mes;
    DWORD t0;
    int   off, from;
    short level, i, y;
    WORD  state, quiet, slow;

    LOCK_INDEX()
    for (i = 128; i < 228; i++)
        g_front_index[i] = 229;
    for (i = 236; i < 256; i++)
        g_front_index[i] = 229;
    mem_unlock(g_front_buffer);
    pal_copy_all(pal, g_pal_cur);
    pal_set_entry(&g_pal_cur[124], 0, 0, 0);
    if (in == 1)
        pal_set_black();
    else
        pal_scale(g_pal_steps * 10 / 15, 0);
    slow = g_force_fade == 0;
    if (g_bpp > 8)
        slow = 0;
    dst = (BYTE *)mem_lock(g_front_buffer) + DIB_PIXELS;
    src = (BYTE *)mem_lock(g_back_buffer) + DIB_PIXELS;
    mes = (BYTE *)mem_wire(g_msg_data);
    mes += ((WORD *)mes)[id + 1];
    msg_overlay_init(16, 10, mes, 229, 228);
    state = (WORD)in == 0;
    if (in == 1)
        level = 0;
    else
        level = g_pal_steps * 10 / 15;
    if (in == 2)
        g_wave_v_phase = g_wave_v_amp = 0;
    else
        g_wave_v_amp = 128;
    while (1) {
        t0 = tick();
        quiet = 0;
        off = 0;
        for (y = 0; y < 480; y++) {
            from = (short)(sin_deg(g_wave_v_phase + y * 2) * g_wave_v_amp / 0x40000) + y;
            if (from >= 0 && from < 480) {
                from *= 640;
                __asm {
                    pushfd
                    pushad
                    cld
                    mov     ecx, 160
                    mov     edi, dst
                    add     edi, off
                    mov     esi, src
                    add     esi, from
                copy:
                    mov     eax, [edi]
                    and     eax, 80808080h
                    or      eax, [esi]
                    stosd
                    add     esi, 4
                    loop    copy
                    popad
                    popfd
                }
            } else {
                __asm {
                    pushfd
                    pushad
                    cld
                    mov     ecx, 160
                    mov     edi, dst
                    add     edi, off
                    mov     eax, 80808080h
                    mov     ebx, 7C7C7C7Ch
                blank:
                    and     [edi], eax
                    or      [edi], ebx
                    add     edi, 4
                    loop    blank
                    popad
                    popfd
                }
            }
            off += 640;
        }
        g_wave_v_phase += 3;
        if (g_wave_v_phase >= 360)
            g_wave_v_phase -= 360;
        if (state == 0) {
            if (in == 1) {
                if (level < g_pal_steps * 10 / 15) {
                    if (g_bpp <= 8)
                        level += 3;
                    else
                        level += 6;
                    if (level >= g_pal_steps)
                        level = g_pal_steps * 10 / 15;
                    pal_scale(level, 0);
                    if (g_bpp > 8)
                        quiet = 1;
                } else {
                    state = 1;
                }
            } else if (in == 2) {
                if (g_wave_v_amp < 128) {
                    if (slow)
                        g_wave_v_amp++;
                    else
                        g_wave_v_amp += 4;
                } else {
                    g_wave_v_amp = 128;
                    state = 1;
                }
            } else {
                state = 1;
            }
        } else if (!g_msg_overlay_active && state == 1) {
            buf_clear_hi_bit(g_front_buffer);
            state = 2;
        } else if (state == 2) {
            if (out == 1) {
                if (level == 0)
                    break;
                if (g_bpp <= 8)
                    level -= 3;
                else
                    level -= 6;
                if (level < 0)
                    level = 0;
                pal_scale_all(level, 0);
                if (g_bpp > 8)
                    quiet = 1;
            } else if (out == 2) {
                if (g_wave_v_amp > 0) {
                    if (slow)
                        g_wave_v_amp -= 2;
                    else
                        g_wave_v_amp -= 8;
                } else {
                    g_wave_v_amp = 0;
                    break;
                }
            } else {
                break;
            }
        }
        if (!g_msg_overlay_active) {
            if (g_skip == 1 || (g_auto_skip == 1 && g_can_skip == 1))
                break;
        } else {
            msg_overlay_step();
        }
        if (!quiet)
            blit_back_to_front(NULL);
        wait_since(t0, 1);
    }
    mem_unwire(g_msg_data);
    mem_unlock(g_front_buffer);
    mem_unlock(g_back_buffer);
    LOCK_INDEX()
    for (i = 128; i < 228; i++)
        g_front_index[i] = i;
    for (i = 236; i < 256; i++)
        g_front_index[i] = 0;
    mem_unlock(g_front_buffer);
    if (out == 0) {
        pal_copy_all(g_pal_cur, pal);
        buf_clear_hi_bit(g_front_buffer);
        g_disp_state = 3;
        blit_back_to_front(NULL);
    } else if (out == 1) {
        pal_copy_all(g_pal_cur, pal);
        pal_set_black();
        bg_load(0);
        buf_clear_show(g_front_buffer);
        pal_fade_black_to_dim(1);
    } else if (out == 2) {
        buf_copy(g_front_buffer, g_back_buffer);
        pal_copy_all(g_pal_cur, pal);
        pal_scale(g_pal_steps * 10 / 15, 0);
        g_disp_state = 3;
        blit_back_to_front(NULL);
    }
}

CTX(6, 1, msg_show)


// FUNCTION 0x4025C0
void msg_show(short id, short in, short out)
{
    short y;
    PALETTEENTRY pal[236];
    DWORD t0;
    WORD slow;
    WORD state;
    BYTE *mes;
    BYTE *src;
    short i;
    WORD quiet;
    BYTE *dst;
    short level;
    int off;

    LOCK_INDEX()
    for (i = 128; i < 228; i++)
        g_front_index[i] = 229;
    for (i = 236; i < 256; i++)
        g_front_index[i] = 229;
    mem_unlock(g_front_buffer);
    pal_copy_all(pal, g_pal_cur);
    pal_set_entry(&g_pal_cur[124], 0, 0, 0);
    if (in == 1)
        pal_set_black();
    else
        pal_scale(g_pal_steps * 10 / 15, 0);
    slow = g_force_fade == 0;
    if (g_bpp > 8)
        slow = 0;
    dst = (BYTE *)mem_lock(g_front_buffer) + DIB_PIXELS;
    src = (BYTE *)mem_lock(g_back_buffer) + DIB_PIXELS;
    mes = (BYTE *)mem_wire(g_msg_data);
    mes += ((WORD *)mes)[id + 1];
    msg_overlay_init(16, 10, mes, 229, 228);
    state = (WORD)in == 0;
    if (in == 1)
        level = 0;
    else
        level = g_pal_steps * 10 / 15;
    if (in == 2)
        g_wave_h_phase = g_wave_h_amp = 0;
    else
        g_wave_h_amp = 128;
    while (1) {
        t0 = tick();
        quiet = 0;
        off = 0;
        for (y = 0; y < 480; y++) {
            wave_blit_line_h(dst + off, src + off, (short)(sin_deg(g_wave_h_phase + y) * g_wave_h_amp >> 15));
            off += 640;
        }
        g_wave_h_phase += 2;
        if (g_wave_h_phase >= 360)
            g_wave_h_phase -= 360;
        if (state == 0) {
            if (in == 1) {
                if (level < g_pal_steps) {
                    if (g_bpp <= 8)
                        level += 3;
                    else
                        level += 6;
                    if (level >= g_pal_steps)
                        level = g_pal_steps;
                    pal_scale(level, 0);
                    if (g_bpp > 8)
                        quiet = 1;
                } else {
                    state = 1;
                }
            } else if (in == 2) {
                if (g_wave_h_amp < 128) {
                    if (slow)
                        g_wave_h_amp++;
                    else
                        g_wave_h_amp += 4;
                } else {
                    g_wave_h_amp = 128;
                    state = 1;
                }
            } else {
                state = 1;
            }
        } else if (!g_msg_overlay_active && state == 1) {
            buf_clear_hi_bit(g_front_buffer);
            state = 2;
        } else if (state == 2) {
            if (out == 1) {
                if (level == 0)
                    break;
                if (g_bpp <= 8)
                    level -= 3;
                else
                    level -= 6;
                if (level < 0)
                    level = 0;
                pal_scale_all(level, 0);
                if (g_bpp > 8)
                    quiet = 1;
            } else if (out == 2) {
                if (g_wave_h_amp > 0) {
                    if (slow)
                        g_wave_h_amp -= 2;
                    else
                        g_wave_h_amp -= 8;
                } else {
                    g_wave_h_amp = 0;
                    break;
                }
            } else {
                break;
            }
        }
        if (!g_msg_overlay_active) {
            if (g_skip == 1 || (g_auto_skip == 1 && g_can_skip == 1))
                break;
        } else {
            msg_overlay_step();
        }
        if (!quiet)
            blit_back_to_front(NULL);
        wait_since(t0, 1);
    }
    mem_unwire(g_msg_data);
    mem_unlock(g_front_buffer);
    mem_unlock(g_back_buffer);
    LOCK_INDEX()
    for (i = 128; i < 228; i++)
        g_front_index[i] = i;
    for (i = 236; i < 256; i++)
        g_front_index[i] = 0;
    mem_unlock(g_front_buffer);
    if (out == 0) {
        pal_copy_all(g_pal_cur, pal);
        buf_clear_hi_bit(g_front_buffer);
        g_disp_state = 3;
        blit_back_to_front(NULL);
    } else if (out == 1) {
        pal_copy_all(g_pal_cur, pal);
        pal_set_black();
        bg_load(0);
        buf_clear_show(g_front_buffer);
        pal_fade_black_to_dim(1);
    } else if (out == 2) {
        buf_copy(g_front_buffer, g_back_buffer);
        pal_copy_all(g_pal_cur, pal);
        pal_scale(g_pal_steps * 10 / 15, 0);
        g_disp_state = 3;
        blit_back_to_front(NULL);
    }
}
