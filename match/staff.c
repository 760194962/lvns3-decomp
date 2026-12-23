/* Staff roll helpers, music room track line, date page flip, scenario backlog, message overlay start */
#include "match.h"

typedef struct {
    WORD x, y;
} XY16;

extern PALETTEENTRY g_pal_cur[];
extern WORD g_auto_skip;
extern WORD g_weather_erase;
extern WORD g_backlog_scn;
extern BYTE g_staff_lyrics[];
extern int g_staff_lyric_idx;
extern WORD g_in_transition;
extern WORD g_weather_draw_only;
extern WORD g_can_skip;
extern DWORD g_staff_lyric_times[];
extern BYTE g_staff_bgs[];
extern short g_music_composer[];
extern BYTE g_msg_music_digit[];
extern WORD g_game_mode;
extern DWORD g_staff_page_times[];
extern DWORD g_staff_shrink_time;
extern HGLOBAL g_bg_buf;
extern PALETTEENTRY g_pal_default[];
extern DWORD g_staff_leaf_time;
extern BYTE * g_staff_last_lyric;
extern BYTE g_disp_state;
#include "state.h"
extern BYTE * g_music_composers[];
extern HGLOBAL g_backlog_mes;
extern WORD g_bpp;
extern DWORD g_staff_clock;
extern XY16 g_cal_flip_pos[];
extern BYTE * g_music_titles[];
extern WORD g_pal_steps;
extern BYTE g_msg_music_no[];

// SYMBOL 0x434C40 g_state
// SYMBOL 0x42AAE0 g_staff_shrink_time
// SYMBOL 0x42AAE8 g_staff_page_times
// SYMBOL 0x42AB88 g_staff_leaf_time
// SYMBOL 0x42AA98 g_staff_bgs
// SYMBOL 0x42A898 g_staff_lyrics
// SYMBOL 0x42F714 g_staff_lyric_idx
// SYMBOL 0x42AAA8 g_staff_lyric_times
// SYMBOL 0x42F710 g_staff_last_lyric
// SYMBOL 0x429778 g_msg_music_no
// SYMBOL 0x429B80 g_msg_music_digit
// SYMBOL 0x429AF8 g_music_titles
// SYMBOL 0x429808 g_music_composers
// SYMBOL 0x425BA8 g_music_composer

#define DIB_PIXELS 0x428

void    wait_ticks(short n);
BYTE   *staff_draw_lyric(BYTE *p, DWORD t);
void    wait_confirm(void);
void    cd_mark_finish(void);
void    cd_fade_out(void);
void    cd_play(BYTE track, int loop);
void    cg_load_v(WORD id);
void    bg_load(BYTE id);
void    trans_in(short n);
void    pal_undim(void);
void    pal_set_entry(PALETTEENTRY *p, BYTE r, BYTE g, BYTE b);
void    pal_set_text_colors(void);
void    pal_copy_all(PALETTEENTRY *dst, PALETTEENTRY *src);
void    pal_fade_any_to_black(int units);
void    image_shrink(BYTE *dst, BYTE *src, DWORD width, DWORD height);
void    weather_set(BYTE mode);
void    weather_stop(void);
void    text_clear(void);
void    buf_copy(HGLOBAL dst, HGLOBAL src);
void    buf_clear_show(HGLOBAL h);
void    fill_buffer(HGLOBAL h);
void    handle_free(HGLOBAL *h);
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

CTX(3, 6, date_draw_flip_frame)

CTX(3, 6, date_draw_flip_frame)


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

CTX(6, 5, music_room_draw_track)

CTX(0, 1, music_room_draw_track)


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

CTX(8, 5, staff_wait_click)

CTX(0, 4, staff_wait_click)


// FUNCTION 0x41E470
int staff_wait_click(DWORD ms)
{
    int r = 0;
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

CTX(7, 5, staff_fade_from_white)

CTX(5, 4, staff_fade_from_white)


// FUNCTION 0x41EE80
void staff_fade_from_white(short units)
{
    int t;
    int w;
    int v;
    int total;
    DWORD t0;
    int run;
    int prev;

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


// FUNCTION 0x41F160
void staff_roll_lyrics(void)
{
    HGLOBAL h;
    BYTE *dst;
    int n;
    BYTE *back;
    DWORD size;
    int r;
    BYTE *p;
    int run;
    WORD mode;
    int scale;
    BYTE *front;
    BYTE *src;
    RECT rc;
    int last;
    DWORD t0;
    int weather;

    mode = g_game_mode;
    g_game_mode = 6;
    g_skip = 0;
    g_can_skip = 0;
    if (g_disp_state == 3)
        pal_undim();
    wait_ticks(120);
    cd_mark_finish();
    cd_fade_out();
    wait_ticks(60);
    cd_play(31, 0);
    g_staff_clock = GetTickCount();
    if (g_state.cg_v == 0) {
        cg_load_v(152);
        trans_in(0);
    }
    back = (BYTE *)mem_lock(g_back_buffer) + DIB_PIXELS;
    front = (BYTE *)mem_lock(g_front_buffer) + DIB_PIXELS;
    back += 479 * 640;
    front += 479 * 640;
    g_in_transition = 1;
    weather = g_state.weather;
    if (weather) {
        g_weather_erase = 1;
        weather_redraw();
    }
    pal_set_entry(&g_pal_cur[232], 255, 255, 255);
    pal_set_entry(&g_pal_cur[234], 255, 10, 127);
    pal_set_entry(&g_pal_cur[233], 255, 194, 229);
    pal_restore();
    r = staff_wait_until(g_staff_shrink_time);
    if (!r) {
        run = 1;
        t0 = GetTickCount();
        last = 1000;
        do {
            scale = 1000 - (GetTickCount() - t0) * 300 / 2000;
            if (scale <= 700) {
                run = 0;
                scale = 700;
            }
            if (last != scale) {
                last = scale;
                buf_fill_rect(g_front_buffer, 0, 0, 639, 479, 232);
                image_shrink(front, back, scale * 640 / 1000, scale * 480 / 1000);
                if (weather) {
                    g_weather_draw_only = 1;
                    g_state.weather = weather;
                    weather_redraw();
                    blit_back_to_front(NULL);
                    g_weather_erase = 1;
                    g_state.weather = weather;
                    weather_redraw();
                } else {
                    blit_back_to_front(NULL);
                }
            }
            pump_messages();
        } while (run);
        mem_unlock(g_front_buffer);
        mem_unlock(g_back_buffer);
    }
    if (weather) {
        g_weather_draw_only = 1;
        g_state.weather = weather;
        weather_redraw();
    }
    g_in_transition = 0;
    rc.left = 0;
    rc.top = 420;
    rc.right = 640;
    rc.bottom = 450;
    if (!r) {
        g_staff_lyric_idx = 0;
        p = g_staff_lyrics;
        for (n = 0; n < 14; n++) {
            if (r)
                break;
            p = staff_draw_lyric(p, g_staff_page_times[n * 3]);
            if (!p) {
                r = 1;
                break;
            }
            if (n == 13)
                break;
            r = staff_wait_until(g_staff_page_times[n * 3]);
            if (r)
                break;
            staff_fade_to_white(1);
            bg_load(g_staff_bgs[n]);
            back = (BYTE *)mem_lock(g_bg_buf);
            dst = (BYTE *)mem_lock(g_back_buffer) + DIB_PIXELS;
            dst += 479 * 640;
            buf_fill_rect(g_back_buffer, 0, 0, 639, 479, 232);
            image_shrink(dst, back + 479 * 640, 448, 336);
            mem_unlock(g_back_buffer);
            mem_unlock(g_bg_buf);
            buf_copy_rect(g_back_buffer, g_front_buffer, &rc);
            weather_set(4);
            text_clear();
            p = staff_draw_lyric(p, g_staff_page_times[n * 3 + 1]);
            if (!p) {
                r = 1;
                break;
            }
            r = staff_wait_until(g_staff_page_times[n * 3 + 1]);
            if (r)
                break;
            staff_fade_from_white(2);
        }
        if (!r)
            r = staff_wait_until(g_staff_page_times[n * 3]);
    }
    if (!r) {
        staff_fade_to_white(2);
        pal_set_entry(&g_pal_cur[0], 255, 255, 255);
        buf_fill_rect(g_back_buffer, 0, 0, 639, 479, 0);
        h = pak_load("leaf.lf2", &size, 0);
        lf2_draw(g_back_buffer, h, 0, 0, 124);
        handle_free(&h);
        g_in_transition = 1;
        weather = g_state.weather;
        buf_copy(g_front_buffer, g_back_buffer);
        msg_run(0, 420, g_staff_last_lyric, 234, 233, 0, 0);
        buf_copy_rect(g_back_buffer, g_front_buffer, &rc);
        if (weather) {
            g_weather_draw_only = 1;
            g_state.weather = weather;
            weather_redraw();
        }
        blit_back_to_front(NULL);
        g_in_transition = 0;
        r = staff_wait_until(g_staff_leaf_time);
    }
    if (!r) {
        staff_fade_from_white(2);
        if (!staff_draw_lyric(p, 9999999))
            r = 1;
    }
    if (!r) {
        wait_confirm();
        pal_fade_any_to_black(1);
    }
    if (r)
        pal_fade_any_to_black(1);
    weather_stop();
    buf_clear_show(g_front_buffer);
    fill_buffer(g_back_buffer);
    pal_set_text_colors();
    pal_copy_all(g_pal_cur, g_pal_default);
    pal_restore();
    cd_mark_finish();
    cd_fade_out();
    g_game_mode = mode;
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
