/* Calendar page and clock */
#include "match.h"

typedef struct {
    WORD x, y;
} XY16;

extern char * g_name_clock;
extern char * g_name_cal_month;
#include "state.h"
extern XY16 g_cal_flip_pos[];
extern char * g_name_cal_week;
extern WORD g_fast_datetime;
extern WORD g_can_skip;
extern char * g_name_cal_flip;
extern char * g_name_cal_base;
extern char * g_name_cal_digit2;
extern char * g_name_cal_digit1;
extern HWND g_hwnd;

// SYMBOL 0x434C40 g_state
// SYMBOL 0x4252F8 g_name_clock
// SYMBOL 0x4252FC g_name_cal_base
// SYMBOL 0x425300 g_name_cal_flip
// SYMBOL 0x425304 g_name_cal_month
// SYMBOL 0x425308 g_name_cal_week
// SYMBOL 0x42530C g_name_cal_digit1
// SYMBOL 0x425310 g_name_cal_digit2

#define DIB_PIXELS 0x428

int     str_format(char *buf, char *fmt, ...);
HGLOBAL pak_load(char *name, DWORD *size, int which);
void    handle_free(HGLOBAL *h);
int     lf2_draw(HGLOBAL buf, HGLOBAL img, short x, short y, int base);
int     lf2_draw_abs(HGLOBAL buf, HGLOBAL img, short x, short y, int base);
void    pal_undim(void);
void    pal_set_black(void);
void    pal_restore(void);
void    buf_clear_show(HGLOBAL h);
void    fill_buffer(HGLOBAL h);
void    buf_copy(HGLOBAL dst, HGLOBAL src);
void    blit_back_to_front(RECT *r);
void    trans_in(short n);
void    trans_out(short n);
int     wait_ticks_or_click(int n);
void    wait_since(DWORD t0, short n);
DWORD   tick(void);
void    se_load(BYTE n);
void    se_play(WORD loops, WORD param);
void    se_wait_end(void);
void    se_unload(void);
void    bg_erase(BYTE slot);
void    chr_fade_b(int slot, int n);
void    show_back_col(BYTE slot);
void    input_clear(void);
void    date_render_page(int day, int slot);
void    date_draw_flip_frame(HGLOBAL img, int n);

CTX(12, 6, time_set)


// FUNCTION 0x4042F0
void time_set(int t)
{
    int cur;
    char name[80];
    HGLOBAL h;
    int i;
    WORD skip;
    DWORD size;
    int fast;
    int prev;
    int chime;
    HMENU menu;

    fast = g_fast_datetime;
    if (t == 240) {
        g_state.vars[174] = 0;
        g_state.vars[175] = 0;
        return;
    }
    if (t == 241) {
        skip = g_can_skip;
        g_can_skip = 1;
        menu = GetMenu(g_hwnd);
        EnableMenuItem(menu, 40030, MF_ENABLED);
        DrawMenuBar(g_hwnd);
        pal_undim();
        cur = g_state.vars[174];
        str_format(name, g_name_clock, cur);
        h = pak_load(name, &size, 0);
        lf2_draw(g_back_buffer, h, 160, 0, 124);
        handle_free(&h);
        chime = 1;
        if (cur == 1 || cur == 4 || cur == 7 || cur == 10 || cur == 12 || cur == 14 || cur == 17)
            chime = 0;
        if (chime) {
            se_load(23);
            se_play(1, 0);
        }
        chr_fade_b(2, 4);
        wait_ticks_or_click(120);
        if (chime) {
            se_wait_end();
            se_unload();
        }
        bg_erase(3);
        chr_fade_b(2, 4);
        g_can_skip = skip;
        if (!skip) {
            g_skip = 0;
            EnableMenuItem(menu, 40030, MF_GRAYED | MF_DISABLED);
            DrawMenuBar(g_hwnd);
        }
        return;
    }
    prev = g_state.vars[174];
    g_state.vars[174] = t;
    if (prev >= t)
        return;
    skip = g_can_skip;
    g_can_skip = 1;
    menu = GetMenu(g_hwnd);
    EnableMenuItem(menu, 40030, MF_ENABLED);
    DrawMenuBar(g_hwnd);
    pal_undim();
    if (fast)
        prev = t;
    for (i = prev; i <= t; i++) {
        str_format(name, g_name_clock, i);
        h = pak_load(name, &size, 0);
        lf2_draw(g_back_buffer, h, 160, 0, 124);
        handle_free(&h);
        if (prev == i) {
            chr_fade_b(2, 4);
            wait_ticks_or_click(30);
        } else if (fast) {
            show_back_col(2);
        } else {
            chr_fade_b(2, 1);
        }
        if (g_skip == 1) {
            pump_messages();
            if (g_input_flags & 0x30) {
                g_skip = 0;
                input_clear();
            }
        }
    }
    chime = 1;
    if (t == 1 || t == 4 || t == 7 || t == 10 || t == 12 || t == 14 || t == 17)
        chime = 0;
    if (chime) {
        se_load(23);
        se_play(1, 0);
    }
    wait_ticks_or_click(120);
    if (chime) {
        se_wait_end();
        se_unload();
    }
    bg_erase(3);
    chr_fade_b(2, 4);
    g_can_skip = skip;
    if (!skip) {
        g_skip = 0;
        EnableMenuItem(menu, 40030, MF_GRAYED | MF_DISABLED);
        DrawMenuBar(g_hwnd);
    }
}

CTX(9, 4, date_set)

CTX(12, 0, date_set)


// FUNCTION 0x404650
void date_set(int day)
{
    HGLOBAL h;
    DWORD size;
    DWORD t0;
    HMENU menu;
    int fast;
    int i;
    int prev;
    char name[128];
    WORD skip;
    BYTE se;
    HGLOBAL frames[8];

    fast = g_fast_datetime;
    if (day == 240) {
        g_state.vars[171] = 3;
        g_state.vars[172] = 0;
        g_state.vars[173] = 1;
        return;
    }
    if (day == 0) {
        skip = g_can_skip;
        g_can_skip = 1;
        menu = GetMenu(g_hwnd);
        EnableMenuItem(menu, 40030, MF_ENABLED);
        DrawMenuBar(g_hwnd);
        prev = g_state.vars[171];
        pal_set_black();
        buf_clear_show(g_front_buffer);
        fill_buffer(g_back_buffer);
        date_render_page(prev, 0);
        str_format(name, g_name_cal_base, 0);
        h = pak_load(name, &size, 0);
        lf2_draw(g_front_buffer, h, 0, 0, 0);
        handle_free(&h);
        str_format(name, g_name_cal_flip, 0);
        frames[0] = pak_load(name, &size, 0);
        date_draw_flip_frame(frames[0], 0);
        handle_free(&frames[0]);
        blit_back_to_front(NULL);
        buf_copy(g_back_buffer, g_front_buffer);
        trans_in(30);
        wait_ticks_or_click(120);
        trans_out(30);
        buf_clear_show(g_front_buffer);
        fill_buffer(g_back_buffer);
        pal_restore();
        g_can_skip = skip;
        if (!skip) {
            g_skip = 0;
            EnableMenuItem(menu, 40030, MF_GRAYED | MF_DISABLED);
            DrawMenuBar(g_hwnd);
        }
        return;
    }
    prev = g_state.vars[171];
    if (day == 241)
        day = prev + 1;
    g_state.vars[171] = day;
    g_state.vars[173] = (day + 5) % 7;
    if (prev < day) {
        skip = g_can_skip;
        g_can_skip = 1;
        menu = GetMenu(g_hwnd);
        EnableMenuItem(menu, 40030, MF_ENABLED);
        DrawMenuBar(g_hwnd);
        pal_set_black();
        buf_clear_show(g_front_buffer);
        fill_buffer(g_back_buffer);
        for (i = 0; i < 8; i++) {
            str_format(name, g_name_cal_flip, i);
            frames[i] = pak_load(name, &size, 0);
        }
        if (fast)
            prev = g_state.vars[171];
        date_render_page(prev, 0);
        str_format(name, g_name_cal_base, 0);
        h = pak_load(name, &size, 0);
        lf2_draw(g_front_buffer, h, 0, 0, 0);
        handle_free(&h);
        date_draw_flip_frame(frames[0], 0);
        blit_back_to_front(NULL);
        buf_copy(g_back_buffer, g_front_buffer);
        trans_in(30);
        fill_buffer(g_back_buffer);
        if (!fast) {
            se = 0xFF;
            if (!g_state.se_state) {
                se = g_state.se_current;
                se_load(5);
            }
            for (; prev < day; prev++) {
                date_render_page(prev, 0);
                date_render_page(prev + 1, 1);
                for (i = 0; i < 8; i++) {
                    if (i == 3)
                        se_play(1, 0);
                    t0 = tick();
                    if (i < 6)
                        date_draw_flip_frame(frames[i], i);
                    else
                        lf2_draw(g_front_buffer, frames[i], g_cal_flip_pos[i].x, g_cal_flip_pos[i].y, 0);
                    blit_back_to_front(&g_dirty_rect);
                    wait_since(t0, 10);
                }
            }
            if (g_state.se_current != 0xFF) {
                se_wait_end();
                se_unload();
            }
            if (se != 0xFF)
                se_load(se);
        }
        wait_ticks_or_click(120);
        buf_copy(g_back_buffer, g_front_buffer);
        trans_out(30);
        buf_clear_show(g_front_buffer);
        fill_buffer(g_back_buffer);
        for (i = 0; i < 8; i++)
            handle_free(&frames[i]);
        pal_restore();
        g_can_skip = skip;
        if (!skip) {
            g_skip = 0;
            EnableMenuItem(menu, 40030, MF_GRAYED | MF_DISABLED);
            DrawMenuBar(g_hwnd);
        }
    } else {
        buf_clear_show(g_front_buffer);
        fill_buffer(g_back_buffer);
        pal_restore();
    }
}

CTX(10, 2, date_render_page)


// FUNCTION 0x404C80
void date_render_page(int day, int slot)
{
    DWORD size;
    int month;
    int week;
    HGLOBAL h;
    int x;
    BYTE *p;
    char name[128];
    int holiday;
    int tens;
    int d;
    int shift;
    int ones;

    holiday = 0;
    day--;
    if (day < 31) {
        month = 3;
        d = day + 1;
        if (d == 20)
            holiday = 1;
    } else if ((d = day - 31) < 30) {
        month = 4;
        d++;
        if (d == 29)
            holiday = 1;
    } else {
        month = 5;
        d -= 29;
        if (d == 3 || d == 5)
            holiday = 1;
    }
    week = (day + 6) % 7;
    tens = d / 10;
    ones = d % 10;
    if (tens > 3)
        tens = 0;
    x = slot * 242;
    str_format(name, g_name_cal_month, month);
    h = pak_load(name, &size, 0);
    lf2_draw(g_back_buffer, h, (short)x, 0, 0);
    handle_free(&h);
    if (tens == 0) {
        str_format(name, g_name_cal_digit1, ones);
        h = pak_load(name, &size, 0);
        lf2_draw_abs(g_back_buffer, h, (short)((short)x + 65), 106, 0);
        handle_free(&h);
    } else {
        str_format(name, g_name_cal_digit2, tens);
        h = pak_load(name, &size, 0);
        lf2_draw_abs(g_back_buffer, h, (short)((short)x + 36), 108, 0);
        handle_free(&h);
        str_format(name, g_name_cal_digit2, ones);
        h = pak_load(name, &size, 0);
        lf2_draw_abs(g_back_buffer, h, (short)((short)x + 122), 108, 0);
        handle_free(&h);
    }
    str_format(name, g_name_cal_week, week);
    h = pak_load(name, &size, 0);
    lf2_draw_abs(g_back_buffer, h, (short)((short)x + 82), 257, 0);
    handle_free(&h);
    shift = 0;
    if (week == 0 || holiday)
        shift = 26;
    else if (week == 6)
        shift = 52;
    if (shift) {
        p = (BYTE *)mem_lock(g_back_buffer) + DIB_PIXELS + 479 * 640 + x;
        __asm {
            pushfd
            pushad
            cld
            mov     edi, p
            mov     ebx, 242
            mov     ecx, 306
            mov     edx, shift
        row:
            push    ecx
            mov     ecx, ebx
        pixel:
            mov     al, [edi]
            cmp     al, 26
            jge     next
            add     al, dl
            mov     [edi], al
        next:
            inc     edi
            loop    pixel
            sub     edi, 640 + 242
            pop     ecx
            loop    row
            popad
            popfd
        }
    }
}
