/* Text glyphs, the "click to go on" icon and the message overlay */
#include "match.h"
extern WORD g_ov_y;
extern WORD g_fb_width;
extern BYTE g_ov_speed;
extern BYTE *g_front_index;
extern WORD g_ov_offset;
extern BYTE g_msg_overlay_active;
extern WORD g_ov_wait_glyph;
#include "state.h"
extern WORD g_ov_shadow;
extern WORD g_auto_skip;
extern BYTE *g_front_pixels;
extern BYTE g_ov_kinsoku[37][2];
extern WORD g_can_skip;
extern WORD g_ov_col;
extern HGLOBAL g_font;
extern WORD g_ov_blink;
extern WORD g_fb_height;
extern WORD g_game_mode;
extern WORD g_ov_start_y;
extern WORD g_ov_icon_on;
extern BYTE g_ov_delay;
extern WORD g_ov_x;
extern WORD g_ov_waiting;
extern BYTE *g_front_bmi;
extern WORD g_ov_wrapped;
extern WORD g_ov_margin_x;
extern HGLOBAL g_msg_data;
extern WORD g_bpp;

extern void (*g_overlay_step)(void);
// SYMBOL 0x434C40 g_state
// SYMBOL 0x43C62C g_front_bmi
// SYMBOL 0x43C63C g_front_index
// SYMBOL 0x4324FC g_front_pixels
// SYMBOL 0x43B634 g_overlay_step
// SYMBOL 0x430746 g_ov_offset
// SYMBOL 0x430740 g_ov_x
// SYMBOL 0x43073E g_ov_margin_x
// SYMBOL 0x430742 g_ov_y
// SYMBOL 0x430744 g_ov_start_y
// SYMBOL 0x430738 g_ov_col
// SYMBOL 0x430732 g_ov_shadow
// SYMBOL 0x430748 g_ov_speed
// SYMBOL 0x43074C g_ov_delay
// SYMBOL 0x43073A g_ov_wrapped
// SYMBOL 0x43074A g_ov_waiting
// SYMBOL 0x430734 g_ov_wait_glyph
// SYMBOL 0x43073C g_ov_icon_on
// SYMBOL 0x430736 g_ov_blink
// SYMBOL 0x42A350 g_ov_kinsoku

void   *mem_lock_once(HGLOBAL h);
HGLOBAL mem_alloc(DWORD size, char *tag);
void    handle_free(HGLOBAL *h);
void    rect_expand(RECT *r, int x0, int y0, int x1, int y1);
void    input_clear(void);
void    buf_grab_rect(HGLOBAL dst, HGLOBAL src, WORD x, WORD y, WORD w, WORD h);
void    buf_put_rect(HGLOBAL dst, HGLOBAL src, WORD x, WORD y, WORD w, WORD h);
void    buf_copy(HGLOBAL dst, HGLOBAL src);
void    blit_back_to_front(RECT *r);
void    rclick_menu(void);
void    pal_undim(void);
void    pal_dim(void);
void    wait_confirm(void);
void    chr_pal_lock(int lock);
void    text_draw_glyph(short x, short y, short g, short fg, short shadow);
void    msg_overlay_step(void);
void    msg_overlay_wait_icon(void);

#define LOCK_FRONT() \
    g_front_bmi = (BYTE *)mem_lock(g_front_buffer); \
    g_front_index = g_front_bmi + 0x28; \
    g_front_pixels = g_front_index + 0x400;

CTX(2, 4, wait_icon_draw)

CTX(1, 8, wait_icon_draw)

CTX(5, 1, wait_icon_draw)


// FUNCTION 0x414270
int wait_icon_draw(int x, int y, WORD glyph, WORD col, WORD shadow, int allow)
{
    WORD blink;
    HGLOBAL buf[2];
    short timer;
    int t0;
    int ret;

    ret = 0;
    if (g_skip == 1)
        return 0;
    if (g_auto_skip == 1 && g_can_skip == 1 && glyph != 253)
        return 0;
    buf[0] = mem_alloc(26 * 26, "cursor buf 1");
    buf[1] = mem_alloc(26 * 26, "cursor buf 2");
    buf_grab_rect(buf[0], g_back_buffer, x, y, 26, 26);
    text_draw_glyph(x, y, glyph, col, shadow);
    blit_back_to_front(&g_dirty_rect);
    buf_grab_rect(buf[1], g_front_buffer, x, y, 26, 26);
    blink = 0;
    timer = 0;
    input_clear();
    while (g_skip != 1) {
        if ((blink & 3) == 3) {
            if (blink / 4)
                text_draw_glyph(x, y, glyph, col, shadow);
            else
                buf_put_rect(g_front_buffer, buf[0], x, y, 26, 26);
            blit_back_to_front(&g_dirty_rect);
        }
        t0 = GetTickCount();
        do {
            pump_messages();
            if (g_input_flags & 0x70)
                break;
        } while (abs(GetTickCount() - t0) <= 30 && g_skip != 1);
        if (g_game_mode == 8) {
            g_input_flags = 0;
            if (timer >= (glyph == 253 ? 36 : 24))
                g_input_flags = 0x20;
        }
        if (g_input_flags & 0x20)
            break;
        if (g_input_flags & 0x10) {
            if (allow && g_game_mode == 4) {
                rclick_menu();
                ret = 1;
            }
            break;
        }
        if (g_input_flags & 0x40) {
            buf_copy(g_front_buffer, g_back_buffer);
            if (g_state.weather == 0)
                blit_back_to_front(NULL);
            pal_undim();
            wait_confirm();
            pal_dim();
            ret = 1;
            break;
        }
        blink = (blink + 1) & 7;
        timer++;
        pump_messages();
    }
    if (!ret) {
        buf_put_rect(g_front_buffer, buf[0], x, y, 26, 26);
        blit_back_to_front(&g_dirty_rect);
    }
    handle_free(&buf[0]);
    handle_free(&buf[1]);
    input_clear();
    return ret;
}

CTX(3, 7, text_draw_glyph)

CTX(5, 9, text_draw_glyph)


// FUNCTION 0x414540
void text_draw_glyph(short x, short y, short g, short fg, short shadow)
{
    int px;
    int py;
    BYTE *src;
    BYTE *dst;

    if ((WORD)x > 614 || (WORD)y > 454)
        return;
    if (g == 0) {
        rect_expand(&g_dirty_rect, x, y, x + 26, y + 26);
        return;
    }
    g--;
    src = (BYTE *)mem_lock(g_font);
    LOCK_FRONT()
    src += g * 72;
    py = y;
    px = x;
    dst = g_front_pixels + (g_fb_height - py - 1) * g_fb_width + px;
    if (fg != -1 && shadow != -1) {
        __asm {
            pushfd
            pushad
            cld
            mov     ax, fg
            mov     dl, al
            mov     ax, shadow
            mov     dh, al
            mov     edi, dst
            mov     esi, src
            mov     ebx, 24
        lay:
            mov     ecx, 3
        lax:
            lodsb
            shl     al, 1
            jnc     la0
            mov     byte ptr [edi - 1278], dh
            mov     byte ptr [edi], dl
        la0:
            inc     edi
            shl     al, 1
            jnc     la1
            mov     byte ptr [edi - 1278], dh
            mov     byte ptr [edi], dl
        la1:
            inc     edi
            shl     al, 1
            jnc     la2
            mov     byte ptr [edi - 1278], dh
            mov     byte ptr [edi], dl
        la2:
            inc     edi
            shl     al, 1
            jnc     la3
            mov     byte ptr [edi - 1278], dh
            mov     byte ptr [edi], dl
        la3:
            inc     edi
            shl     al, 1
            jnc     la4
            mov     byte ptr [edi - 1278], dh
            mov     byte ptr [edi], dl
        la4:
            inc     edi
            shl     al, 1
            jnc     la5
            mov     byte ptr [edi - 1278], dh
            mov     byte ptr [edi], dl
        la5:
            inc     edi
            shl     al, 1
            jnc     la6
            mov     byte ptr [edi - 1278], dh
            mov     byte ptr [edi], dl
        la6:
            inc     edi
            shl     al, 1
            jnc     la7
            mov     byte ptr [edi - 1278], dh
            mov     byte ptr [edi], dl
        la7:
            inc     edi
            dec     ecx
            jnz     lax
            add     edi, -640 - 24
            dec     ebx
            jnz     lay
            popad
            popfd
        }
    } else if (shadow == -1) {
        __asm {
            pushfd
            pushad
            cld
            mov     ax, fg
            mov     dl, al
            mov     edi, dst
            mov     esi, src
            mov     ebx, 24
        lby:
            mov     ecx, 3
        lbx:
            lodsb
            shl     al, 1
            jnc     lb0
            mov     byte ptr [edi], dl
        lb0:
            inc     edi
            shl     al, 1
            jnc     lb1
            mov     byte ptr [edi], dl
        lb1:
            inc     edi
            shl     al, 1
            jnc     lb2
            mov     byte ptr [edi], dl
        lb2:
            inc     edi
            shl     al, 1
            jnc     lb3
            mov     byte ptr [edi], dl
        lb3:
            inc     edi
            shl     al, 1
            jnc     lb4
            mov     byte ptr [edi], dl
        lb4:
            inc     edi
            shl     al, 1
            jnc     lb5
            mov     byte ptr [edi], dl
        lb5:
            inc     edi
            shl     al, 1
            jnc     lb6
            mov     byte ptr [edi], dl
        lb6:
            inc     edi
            shl     al, 1
            jnc     lb7
            mov     byte ptr [edi], dl
        lb7:
            inc     edi
            dec     ecx
            jnz     lbx
            add     edi, -640 - 24
            dec     ebx
            jnz     lby
            popad
            popfd
        }
    } else if (fg == -1) {
        __asm {
            pushfd
            pushad
            cld
            mov     ax, shadow
            mov     dl, al
            mov     edi, dst
            sub     edi, 1278
            mov     esi, src
            mov     ebx, 24
        lcy:
            mov     ecx, 3
        lcx:
            lodsb
            shl     al, 1
            jnc     lc0
            mov     byte ptr [edi], dl
        lc0:
            inc     edi
            shl     al, 1
            jnc     lc1
            mov     byte ptr [edi], dl
        lc1:
            inc     edi
            shl     al, 1
            jnc     lc2
            mov     byte ptr [edi], dl
        lc2:
            inc     edi
            shl     al, 1
            jnc     lc3
            mov     byte ptr [edi], dl
        lc3:
            inc     edi
            shl     al, 1
            jnc     lc4
            mov     byte ptr [edi], dl
        lc4:
            inc     edi
            shl     al, 1
            jnc     lc5
            mov     byte ptr [edi], dl
        lc5:
            inc     edi
            shl     al, 1
            jnc     lc6
            mov     byte ptr [edi], dl
        lc6:
            inc     edi
            shl     al, 1
            jnc     lc7
            mov     byte ptr [edi], dl
        lc7:
            inc     edi
            dec     ecx
            jnz     lcx
            add     edi, -640 - 24
            dec     ebx
            jnz     lcy
            popad
            popfd
        }
    }
    rect_expand(&g_dirty_rect, px, py, px + 26, py + 26);
    mem_unlock(g_front_buffer);
    mem_unlock(g_font);
}

CTX(7, 6, msg_overlay_init)

CTX(4, 9, msg_overlay_init)

CTX(3, 7, msg_overlay_init)


// FUNCTION 0x41CEE0
void msg_overlay_init(WORD x, WORD y, BYTE *src, WORD col, WORD shadow)
{
    g_ov_offset = src - (BYTE *)mem_lock_once(g_msg_data);
    g_ov_margin_x = g_ov_x = x;
    g_ov_start_y = g_ov_y = y;
    g_ov_col = col;
    g_ov_shadow = shadow;
    g_ov_speed = 0;
    g_ov_delay = 0;
    g_ov_wrapped = 0;
    g_ov_waiting = 0;
    g_overlay_step = msg_overlay_step;
    g_msg_overlay_active = 1;
    g_ov_wait_glyph = 0;
    g_ov_icon_on = 0;
    g_ov_blink = 0;
    input_clear();
}

CTX(5, 6, msg_overlay_step)


// FUNCTION 0x41CF80
void msg_overlay_step(void)
{
    int i;
    WORD hang;
    WORD fast;
    WORD w;
    WORD draw;
    WORD n;
    BYTE *p;
    WORD c;
    WORD stop;

    stop = 0;
    if (g_ov_delay) {
        g_ov_delay--;
        return;
    }
    if (g_ov_waiting) {
        if (g_skip == 1 || (g_auto_skip == 1 && g_can_skip == 1))
            g_input_flags |= 0x20;
        msg_overlay_wait_icon();
        return;
    }
    p = (BYTE *)mem_lock_once(g_msg_data) + g_ov_offset;
    n = 0;
    fast = 0;
    while (1) {
        if (g_input_flags & 0x20) {
            fast = 1;
            g_input_flags &= ~0x20;
        }
        draw = 0;
        c = *p++;
        if (c == 0xAF) {
            g_msg_overlay_active = 0;
        } else if (c >= 0x20) {
            switch ((BYTE)c) {
            case 0xB0:
                if (!g_ov_wrapped) {
                    g_ov_y += 30;
                    g_ov_x = g_ov_margin_x;
                }
                break;
            case 0xB1:
                g_ov_x = 0;
                if (!g_ov_wrapped)
                    g_ov_y += 30;
                break;
            case 0xB2:
                fast = 0;
                if (!g_skip && !(g_auto_skip && g_can_skip)) {
                    g_ov_blink = 4;
                    g_ov_wait_glyph = 250;
                    g_ov_waiting = 1;
                    input_clear();
                    stop = 1;
                }
                break;
            case 0xB3:
                fast = 0;
                if (!g_skip) {
                    g_ov_blink = 4;
                    g_ov_wait_glyph = 253;
                    g_ov_waiting = 1;
                    input_clear();
                    stop = 1;
                }
                break;
            case 0xB4:
                g_ov_col = *p;
                p++;
                break;
            case 0xB5:
                g_ov_shadow = *p;
                p++;
                break;
            case 0xB6:
                g_ov_speed = *p;
                p++;
                break;
            case 0xB9:
            case 0xBA:
                w = *p;
                p++;
                if (c == 0xB9) {
                    g_ov_margin_x = g_ov_x = w << 3;
                } else {
                    w += (WORD)(*p << 8);
                    p++;
                    g_ov_start_y = g_ov_y = w;
                }
                break;
            case 0xC8:
                g_state.vars[0x9D] = 1;
                g_state.vars[0x9E] = *p;
                p++;
                g_state.vars[0x9F] = *p;
                p++;
                break;
            case 0xCC:
                g_state.vars[0xA0] = 1;
                g_state.vars[0xA1] = *p;
                p++;
                g_state.vars[0xA2] = *p;
                p++;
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
            case 0xF6:
            case 0xF7:
                p++;
                break;
            }
        } else {
            c = (c << 8) + *p++;
            draw = 1;
        }
        if (draw) {
            g_ov_wrapped = 0;
            if (g_ov_x >= 592) {
                hang = 0;
                if (g_ov_x < 616) {
                    for (i = 0; i < 37; i++) {
                        if (g_ov_kinsoku[i][1] == c)
                            hang = 1;
                    }
                }
                if (!hang) {
                    g_ov_y += 30;
                    g_ov_wrapped = 1;
                    g_ov_x = g_ov_margin_x;
                }
            }
            if (c) {
                if (c == 0x1FFF)
                    c = 0;
                text_draw_glyph(g_ov_x, g_ov_y, c, 128, -1);
                g_ov_delay = g_ov_speed;
            }
            g_ov_x += 24;
            if (g_ov_x >= 616) {
                g_ov_y += 30;
                g_ov_wrapped = 1;
                g_ov_x = g_ov_margin_x;
            }
        }
        if (!g_msg_overlay_active || stop == 1)
            break;
        if (g_bpp <= 8) {
            if (!fast && !g_skip && !(g_auto_skip && g_can_skip))
                break;
        } else {
            if (n >= 3 && !fast && !g_skip && !(g_auto_skip && g_can_skip))
                break;
        }
        n++;
    }
    g_ov_offset = p - (BYTE *)mem_lock_once(g_msg_data);
}


// FUNCTION 0x41D490
void msg_overlay_wait_icon(void)
{
    BYTE *dst;

    if (g_input_flags & 0x30) {
        LOCK_FRONT()
        dst = g_front_pixels + (g_fb_height - g_ov_y - 1) * g_fb_width + g_ov_x;
        __asm {
            pushfd
            pushad
            cld
            mov     edi, dst
            mov     eax, 7F7F7F7Fh
            mov     ecx, 26
            xor     edx, edx
            mov     dx, g_fb_width
            add     edx, ecx
        row1:
            and     dword ptr [edi], eax
            add     edi, 4
            and     dword ptr [edi], eax
            add     edi, 4
            and     dword ptr [edi], eax
            add     edi, 4
            and     dword ptr [edi], eax
            add     edi, 4
            and     dword ptr [edi], eax
            add     edi, 4
            and     dword ptr [edi], eax
            add     edi, 4
            and     word ptr [edi], ax
            add     edi, 2
            sub     edi, edx
            loop    row1
            popad
            popfd
        }
        mem_unlock(g_front_buffer);
        g_ov_waiting = 0;
        g_ov_icon_on = 0;
        input_clear();
        return;
    }
    if (g_ov_blink) {
        g_ov_blink--;
        return;
    }
    if (!g_ov_icon_on) {
        text_draw_glyph(g_ov_x, g_ov_y, g_ov_wait_glyph, 128, -1);
        g_ov_icon_on = 1;
        g_ov_blink = 4;
    } else {
        LOCK_FRONT()
        dst = g_front_pixels + (g_fb_height - g_ov_y - 1) * g_fb_width + g_ov_x;
        __asm {
            pushfd
            pushad
            cld
            mov     edi, dst
            mov     eax, 7F7F7F7Fh
            mov     ecx, 26
            xor     edx, edx
            mov     dx, g_fb_width
            add     edx, ecx
        row2:
            and     dword ptr [edi], eax
            add     edi, 4
            and     dword ptr [edi], eax
            add     edi, 4
            and     dword ptr [edi], eax
            add     edi, 4
            and     dword ptr [edi], eax
            add     edi, 4
            and     dword ptr [edi], eax
            add     edi, 4
            and     dword ptr [edi], eax
            add     edi, 4
            and     word ptr [edi], ax
            add     edi, 2
            sub     edi, edx
            loop    row2
            popad
            popfd
        }
        mem_unlock(g_front_buffer);
        g_ov_icon_on = 0;
        g_ov_blink = 4;
    }
}
