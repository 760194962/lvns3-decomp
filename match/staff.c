/* Staff roll helpers, music room track line, date page flip, scenario backlog, message overlay start */
#include "match.h"

typedef struct {
    WORD x, y;
} XY16;

extern BYTE g_disp_state;
extern BYTE g_msg_music_no[];
extern DWORD g_staff_lyric_times[];
extern WORD g_pal_steps;
extern WORD g_auto_skip;
extern BYTE * g_staff_last_lyric;
extern BYTE * g_music_titles[];
extern WORD g_weather_draw_only;
extern int g_staff_lyric_idx;
extern DWORD g_staff_clock;
extern WORD g_weather_erase;
extern HGLOBAL g_backlog_mes;
extern BYTE g_msg_music_digit[];
extern WORD g_in_transition;
#include "state.h"
extern WORD g_can_skip;
extern WORD g_bpp;
extern short g_music_composer[];
extern WORD g_backlog_scn;
extern XY16 g_cal_flip_pos[];
extern BYTE * g_music_composers[];

// SYMBOL 0x434C40 g_state
// SYMBOL 0x42F714 g_staff_lyric_idx
// SYMBOL 0x42AAA8 g_staff_lyric_times
// SYMBOL 0x42F710 g_staff_last_lyric
// SYMBOL 0x429778 g_msg_music_no
// SYMBOL 0x429B80 g_msg_music_digit
// SYMBOL 0x429AF8 g_music_titles
// SYMBOL 0x429808 g_music_composers
// SYMBOL 0x425BA8 g_music_composer

#define DIB_PIXELS 0x428

void    input_clear(void);
BYTE   *msg_run(short x, short y, BYTE *msg, WORD fg, WORD shadow, int a, int b);
void    buf_fill_rect(HGLOBAL h, short x0, short y0, short x1, short y1, WORD c);
void    buf_copy_rect(HGLOBAL dst, HGLOBAL src, RECT *r);
void    blit_back_to_front(RECT *r);
void    rect_set(RECT *r, int left, int top, int right, int bottom);
void    weather_redraw(void);
void    pal_restore(void);
void    pal_scale(short mul, short add);
int     lf2_draw(HGLOBAL buf, HGLOBAL img, short x, short y, int base);
int     str_format(char *buf, char *fmt, ...);
HGLOBAL pak_load(char *name, DWORD *size, int which);
HGLOBAL lzss_decode_alloc(BYTE *src, char *tag);
void    mem_unwire(HGLOBAL h);
int     mem_free(HGLOBAL h);


// FUNCTION 0x404BB0
void date_draw_flip_frame(HGLOBAL img, int n)
{
    BYTE *src;
    BYTE *dst;

    lf2_draw(g_front_buffer, img, g_cal_flip_pos[n].x, g_cal_flip_pos[n].y, 0);
    dst = (BYTE *)mem_lock(g_front_buffer) + DIB_PIXELS + (479 - 88) * 640 + 199;
    src = (BYTE *)mem_lock(g_back_buffer) + DIB_PIXELS + 479 * 640;
    __asm {
        pushfd
        pushad
        cld
        mov     edi, dst
        mov     esi, src
        mov     ebx, 242
        mov     ecx, 306
    row:
        push    ecx
        mov     ecx, ebx
    pixel:
        mov     al, [edi]
        cmp     al, 0xD1
        jne     L1
        movsb
        jmp     next
    L1:
        cmp     al, 0xD3
        jne     L2
        mov     al, [esi + ebx]
        stosb
        inc     esi
        jmp     next
    L2:
        inc     edi
        inc     esi
    next:
        loop    pixel
        sub     esi, 640 + 242
        sub     edi, 640 + 242
        pop     ecx
        loop    row
        popad
        popfd
    }
    mem_unlock(g_back_buffer);
    mem_unlock(g_front_buffer);
}


// FUNCTION 0x406B60
void music_room_draw_track(WORD n, WORD y)
{
    g_msg_music_no[9] = g_msg_music_digit[1] + n / 10;
    g_msg_music_no[11] = g_msg_music_digit[1] + n % 10;
    rect_set(&g_dirty_rect, 240, y, 602, y + 55);
    buf_copy_rect(g_front_buffer, g_back_buffer, &g_dirty_rect);
    msg_run(240, y, g_msg_music_no, 229, 228, 0, 0);
    msg_run(384, y, g_music_titles[n], 229, 228, 0, 0);
    msg_run(240, y + 30, g_music_composers[g_music_composer[n]], 229, 228, 0, 0);
    blit_back_to_front(&g_dirty_rect);
}


// FUNCTION 0x40E550
void backlog_load_scn(WORD n)
{
    char    name[32];
    DWORD   size;
    HGLOBAL h;
    BYTE   *p;

    if (n == g_backlog_scn && g_backlog_mes)
        return;
    if (g_backlog_mes) {
        mem_unwire(g_backlog_mes);
        mem_free(g_backlog_mes);
        g_backlog_mes = NULL;
    }
    str_format(name, "%04x.SCN", n);
    h = pak_load(name, &size, 1);
    p = (BYTE *)mem_lock(h);
    g_backlog_mes = lzss_decode_alloc(p + ((WORD *)p)[1] * 16, "VIEW MES DATA");
    mem_unlock(h);
    mem_free(h);
    g_backlog_scn = n;
}

CTX(9, 3, staff_wait_click)


// FUNCTION 0x41E470
int staff_wait_click(DWORD ms)
{
    int   r = 0;
    DWORD t;

    input_clear();
    do {
        pump_messages();
        if (g_input_flags & 0x30) {
            r = 1;
            input_clear();
            break;
        }
        t = GetTickCount();
    } while (g_staff_clock + ms > t);
    return r;
}


// FUNCTION 0x41E4C0
int staff_wait_until(DWORD ms)
{
    DWORD t;

    input_clear();
    do {
        pump_messages();
        t = GetTickCount();
    } while (g_staff_clock + ms > t);
    return 0;
}

CTX(5, 6, staff_fade_from_white)


// FUNCTION 0x41EE80
void staff_fade_from_white(short units)
{
    int   w, run, prev, v, t, total;
    DWORD t0;

    if (g_disp_state == 1)
        return;
    if (g_skip != 1 && units != 0 && (g_auto_skip != 1 || g_can_skip != 1)) {
        if (g_bpp > 8) {
            g_in_transition = 1;
            w = g_state.weather;
            if (w) {
                g_weather_erase = 1;
                weather_redraw();
            }
        } else {
            w = 0;
        }
        total = units * 800;
        run = 1;
        prev = g_pal_steps;
        t0 = GetTickCount();
        do {
            t = GetTickCount() - t0;
            if (t > total) {
                t = total;
                run = 0;
            }
            v = (total - t) * g_pal_steps / total;
            if (prev != v || !run) {
                if (w) {
                    g_weather_draw_only = 1;
                    g_state.weather = w;
                    weather_redraw();
                    pal_scale(g_pal_steps, v);
                    g_state.weather = w;
                    g_weather_erase = 1;
                    weather_redraw();
                } else {
                    pal_scale(g_pal_steps, v);
                }
            }
            prev = v;
            pump_messages();
        } while (run);
        if (w) {
            g_weather_draw_only = 1;
            g_state.weather = w;
            weather_redraw();
        }
        g_in_transition = 0;
    } else {
        pal_restore();
    }
    g_disp_state = 1;
}

CTX(3, 1, staff_fade_to_white)


// FUNCTION 0x41EFF0
void staff_fade_to_white(short units)
{
    int v;
    int w;
    int run;
    DWORD t0;
    int t;
    int total;
    int prev;

    if (g_disp_state == 2)
        return;
    if (g_skip != 1 && units != 0 && (g_auto_skip != 1 || g_can_skip != 1)) {
        if (g_bpp > 8) {
            g_in_transition = 1;
            w = g_state.weather;
            if (w) {
                g_weather_erase = 1;
                weather_redraw();
            }
        } else {
            w = 0;
        }
        prev = 0;
        total = units * 800;
        run = 1;
        t0 = GetTickCount();
        do {
            t = GetTickCount() - t0;
            if (t > total) {
                t = total;
                run = 0;
            }
            v = t * g_pal_steps / total;
            if (prev != v || !run) {
                if (w) {
                    g_weather_draw_only = 1;
                    g_state.weather = w;
                    weather_redraw();
                    pal_scale(g_pal_steps, v);
                    g_state.weather = w;
                    g_weather_erase = 1;
                    weather_redraw();
                } else {
                    pal_scale(g_pal_steps, v);
                }
            }
            prev = v;
            pump_messages();
        } while (run);
        if (w) {
            g_weather_draw_only = 1;
            g_state.weather = w;
            weather_redraw();
        }
        g_in_transition = 0;
    } else {
        pal_scale(0, g_pal_steps);
    }
    g_disp_state = 2;
}


// FUNCTION 0x41F770
BYTE *staff_draw_lyric(BYTE *p, DWORD t)
{
    WORD c;

    if (g_staff_lyric_idx >= 14)
        return p;
    if (*p == 0xAF)
        return p;
    if (g_staff_lyric_times[g_staff_lyric_idx] > t)
        return p;
    if (staff_wait_until(g_staff_lyric_times[g_staff_lyric_idx]))
        return NULL;
    c = g_staff_lyric_idx == 13 ? 0 : 232;
    if (g_staff_lyric_idx == 12)
        g_staff_last_lyric = p;
    buf_fill_rect(g_front_buffer, 0, 420, 639, 450, c);
    p = msg_run(0, 420, p, 234, 233, 0, 0);
    blit_back_to_front(&g_dirty_rect);
    g_staff_lyric_idx++;
    return p;
}
