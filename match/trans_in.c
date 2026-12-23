#include "match.h"
extern WORD g_client_w;
extern short g_frame_h;
extern PALETTEENTRY g_pal_saved[];
extern short g_frame_w;
extern BITMAPINFO *g_front_bmi;
extern WORD g_auto_skip;
extern WORD g_pal_steps;
extern WORD g_fb_height;
extern WORD g_weather_erase;
extern WORD g_dither4x4[16];
#include "state.h"
extern HWND g_hwnd;
extern signed char  g_tile_path[120];
extern WORD g_window_mode;
extern WORD g_col_x_show[3];
extern WORD g_col_x_wipe[3];
extern BYTE g_disp_state;
extern signed char  g_tile_path_in[120];
extern WORD g_bpp;
extern WORD g_client_h;
extern int g_drip_curve[20];
extern DWORD g_chr_pal_slot[2];
extern WORD g_in_transition;
extern WORD g_can_skip;
extern WORD g_col_x_blinds[3];
extern WORD g_weather_draw_only;
extern PALETTEENTRY g_pal_disp[];
extern WORD g_fb_width;
extern WORD g_force_fade;
extern HPALETTE g_hpal;
extern PALETTEENTRY g_pal_cur[];
extern WORD g_random_flag;
extern BYTE *g_front_pixels;
extern int g_melt_curve[20];
extern WORD g_game_mode;
extern short g_caption_h;

/* Transitions in, from black, and the plain and dithered copies to the window. */

// SYMBOL 0x4274E8 g_tile_path
// SYMBOL 0x429FD8 g_tile_path_in
// SYMBOL 0x429FA0 g_dither4x4
// SYMBOL 0x43235C g_random_flag
// SYMBOL 0x427560 g_drip_curve
// SYMBOL 0x4275B0 g_melt_curve
// SYMBOL 0x429F90 g_col_x_show
// SYMBOL 0x429F98 g_col_x_wipe
// SYMBOL 0x429FD0 g_col_x_blinds
// SYMBOL 0x43C650 g_pal_disp
// SYMBOL 0x43C62C g_front_bmi
// SYMBOL 0x4324FC g_front_pixels
// SYMBOL 0x43B642 g_frame_w
// SYMBOL 0x43B640 g_frame_h
// SYMBOL 0x43BE90 g_caption_h
// SYMBOL 0x43BA30 g_window_mode
// SYMBOL 0x43BE28 g_chr_pal_slot
// SYMBOL 0x43BE84 g_game_mode
// SYMBOL 0x43BA40 g_pal_saved
// SYMBOL 0x434890 g_pal_cur
// SYMBOL 0x434C40 g_state


short sin_half_deg(WORD angle);
short cos_half_deg(WORD angle);
void  buf_fill_rect(HGLOBAL h, short x0, short y0, short x1, short y1, WORD colour);
void  pal_set_entry(PALETTEENTRY *p, BYTE r, BYTE g, BYTE b);
void  pal_scale_all(short scale, short white);
void  screen_fill(WORD colour);
void  show_back_col(BYTE slot);
HGLOBAL mem_alloc(DWORD size, char *tag);
void  handle_free(HGLOBAL *h);
DWORD tick(void);
void  wait_since(DWORD t0, short n);
WORD  random_byte(short n);
void  rect_set(RECT *r, int left, int top, int right, int bottom);
void  rect_expand(RECT *r, int left, int top, int right, int bottom);
void  buf_clear_show(HGLOBAL h);
void  fill_buffer(HGLOBAL h);
void  buf_copy(HGLOBAL dst, HGLOBAL src);
void  blit_back_to_front(RECT *dirty);
void  weather_redraw(void);
void  show_back(void);
void  chr_blinds_all(void);
void  pal_save(void);
void  pal_restore(void);
void  pal_set_black(void);
void  pal_fade_to_black(short units);
void  pal_fade_from_black(short units);
void  pal_fade_dim_to_black(int units);
void  pal_crossfade(PALETTEENTRY *from, PALETTEENTRY *to, int units);
void  trans_in_dither(void);
void  trans_in_fade(void);
void  trans_in_1(void);
void  trans_in_2(void);
void  trans_in_3(void);
void  trans_in_4(void);
void  trans_in_5(void);
void  trans_in_6(void);
void  trans_in_7(void);
void  trans_in_8(void);
void  trans_in_9(void);
void  trans_in_10(void);
void  trans_in_11(void);
void  trans_in_12(void);
void  trans_in_13(void);
void  trans_in_18(void);
void  trans_in_30(void);
void  trans_in_31(void);
void  trans_in_slide(int dir, int units);
void  trans_in_push(int dir, int units);

#define DIB_PIXELS 0x428
#define TILE_OFFSET(x, y) ((479 - (y) * 16) * 640 + (x) * 16)
#define SHOW_STEP(n) (g_bpp <= 8 || ((n) & 1))
#define SHOW_EVEN(n) (g_bpp <= 8 || ((n) & 1) == 0)

/* Weather is drawn into the front buffer, so effects take it out and put it
 * back around every step. */
#define WEATHER_ERASE() { g_weather_erase = 1; weather_redraw(); }
#define WEATHER_DRAW(w) { g_state.weather = w; g_weather_draw_only = 1; weather_redraw(); }
#define WEATHER_ERASE_AGAIN(w) { g_state.weather = w; g_weather_erase = 1; weather_redraw(); }
#define SHOW_FRONT(w, rect)                 \
    if (w) {                                \
        WEATHER_DRAW(w)                     \
        blit_back_to_front(NULL);           \
        WEATHER_ERASE_AGAIN(w)              \
    } else {                                \
        blit_back_to_front(rect);           \
    }
#define SHOW_FRONT_THEN_WAIT(w, rect, t0, n) \
    if (w) {                                \
        WEATHER_DRAW(w)                     \
        blit_back_to_front(NULL);           \
        WEATHER_ERASE_AGAIN(w)              \
        wait_since(t0, n);                  \
    } else {                                \
        blit_back_to_front(rect);           \
        wait_since(t0, n);                  \
    }
#define SHOW_FRONT_WAIT(w, step, t0, n)     \
    if (w) {                                \
        WEATHER_DRAW(w)                     \
        if (SHOW_STEP(step))                \
            blit_back_to_front(NULL);       \
        WEATHER_ERASE_AGAIN(w)              \
        if (SHOW_STEP(step))                \
            wait_since(t0, n);              \
    } else if (SHOW_STEP(step)) {           \
        blit_back_to_front(NULL);           \
        wait_since(t0, n);                  \
    }
#define SHOW_FRONT_WAIT_EVEN(w, step, t0, n)     \
    if (w) {                                \
        WEATHER_DRAW(w)                     \
        if (SHOW_EVEN(step))                \
            blit_back_to_front(NULL);       \
        WEATHER_ERASE_AGAIN(w)              \
        if (SHOW_EVEN(step))                \
            wait_since(t0, n);              \
    } else if (SHOW_EVEN(step)) {           \
        blit_back_to_front(NULL);           \
        wait_since(t0, n);                  \
    }
#define CLEAR_CHARACTERS()                          \
    for (n = 0; n < 6; n++) {                       \
        g_state.chr_order[n] = 0xFFFF;              \
        g_state.chr_id[n] = 0xFFFF;                 \
    }                                               \
    g_chr_pal_slot[0] = g_chr_pal_slot[1] = 0xFFFFFFFF;

CTX(1, 5, show_back)


// FUNCTION 0x418BB0
void show_back(void)
{
    int w;

    g_in_transition = 1;
    w = g_state.weather;
    buf_copy(g_front_buffer, g_back_buffer);
    if (w)
        WEATHER_DRAW(w)
    blit_back_to_front(NULL);
    g_in_transition = 0;
}


// FUNCTION 0x418C10
void show_back_col(BYTE slot)
{
    BYTE *dst, *src;
    WORD *left;
    int w;

    g_in_transition = 1;
    w = g_state.weather;
    if (w)
        WEATHER_ERASE()
    left = &g_col_x_show[slot % 3];
    dst = (BYTE *)mem_lock(g_front_buffer) + *left + DIB_PIXELS;
    src = (BYTE *)mem_lock(g_back_buffer) + *left + DIB_PIXELS;
    __asm {
        pushfd
        pushad
        cld
        mov edi, dst
        mov esi, src
        mov ebx, 480
    row:
        mov ecx, 80
        rep movsd
        add edi, 320
        add esi, 320
        dec ebx
        jnz row
        popad
        popfd
    }
    mem_unlock(g_back_buffer);
    mem_unlock(g_front_buffer);
    if (w) {
        WEATHER_DRAW(w)
        blit_back_to_front(NULL);
    } else {
        rect_set(&g_dirty_rect, *left, 0, *left + 320, 480);
        blit_back_to_front(&g_dirty_rect);
    }
    g_in_transition = 0;
}


// FUNCTION 0x418D40
void chr_wipe_all(void)
{
    BYTE *dst, *src, *dst2, *src2;
    int w, y, bottom;
    DWORD t0;

    if (g_skip == 1 || g_force_fade == 1 || (g_auto_skip == 1 && g_can_skip == 1)) {
        show_back();
        return;
    }
    g_in_transition = 1;
    w = g_state.weather;
    if (w)
        WEATHER_ERASE()
    dst = (BYTE *)mem_lock(g_front_buffer) + DIB_PIXELS;
    src = (BYTE *)mem_lock(g_back_buffer) + DIB_PIXELS;
    dst2 = dst + 479 * 640;
    src2 = src + 479 * 640;
    bottom = 480;
    for (y = 1; y < 481; y += 2) {
        t0 = tick();
        __asm {
            pushfd
            pushad
            cld
            mov edi, dst
            mov esi, src
            mov ecx, 160
            rep movsd
            mov edi, dst2
            mov esi, src2
            mov ecx, 160
            rep movsd
            popad
            popfd
        }
        dst += 2 * 640;
        src += 2 * 640;
        dst2 -= 2 * 640;
        src2 -= 2 * 640;
        if (w) {
            WEATHER_DRAW(w)
            blit_back_to_front(NULL);
            wait_since(t0, 1);
            WEATHER_ERASE_AGAIN(w)
        } else {
            rect_set(&g_dirty_rect, 0, y - 1, 640, y);
            blit_back_to_front(&g_dirty_rect);
            rect_set(&g_dirty_rect, 0, bottom - 1, 640, bottom);
            blit_back_to_front(&g_dirty_rect);
            wait_since(t0, 1);
        }
        bottom -= 2;
    }
    mem_unlock(g_front_buffer);
    mem_unlock(g_back_buffer);
    if (w)
        WEATHER_DRAW(w)
    g_in_transition = 0;
}

CTX(5, 0, chr_wipe_col)


// FUNCTION 0x418F50
void chr_wipe_col(BYTE slot)
{
    BYTE *dst, *src, *dst2, *src2;
    WORD *left;
    int w, y, bottom;
    DWORD t0;

    if (g_skip == 1 || g_force_fade == 1 || (g_auto_skip == 1 && g_can_skip == 1)) {
        show_back_col(slot);
        return;
    }
    g_in_transition = 1;
    w = g_state.weather;
    if (w)
        WEATHER_ERASE()
    left = &g_col_x_wipe[slot % 3];
    dst = (BYTE *)mem_lock(g_front_buffer) + *left + DIB_PIXELS;
    src = (BYTE *)mem_lock(g_back_buffer) + *left + DIB_PIXELS;
    dst2 = dst + 479 * 640;
    src2 = src + 479 * 640;
    bottom = 480;
    for (y = 1; y < 481; y += 2) {
        t0 = tick();
        __asm {
            pushfd
            pushad
            cld
            mov edi, dst
            mov esi, src
            mov ecx, 80
            rep movsd
            mov edi, dst2
            mov esi, src2
            mov ecx, 80
            rep movsd
            popad
            popfd
        }
        dst += 2 * 640;
        src += 2 * 640;
        dst2 -= 2 * 640;
        src2 -= 2 * 640;
        if (w) {
            WEATHER_DRAW(w)
            blit_back_to_front(NULL);
            wait_since(t0, 1);
            WEATHER_ERASE_AGAIN(w)
        } else {
            rect_set(&g_dirty_rect, *left, y - 1, *left + 320, y);
            blit_back_to_front(&g_dirty_rect);
            rect_set(&g_dirty_rect, *left, bottom - 1, *left + 320, bottom);
            blit_back_to_front(&g_dirty_rect);
            wait_since(t0, 1);
        }
        bottom -= 2;
    }
    mem_unlock(g_front_buffer);
    mem_unlock(g_back_buffer);
    if (w)
        WEATHER_DRAW(w)
    g_in_transition = 0;
}


// FUNCTION 0x4191A0
void trans_in_dither(void)
{
    BYTE *dst, *src, *d, *s;
    int w, i;
    DWORD t0;
    short n;

    if (g_skip == 1 || g_force_fade == 1 || (g_auto_skip == 1 && g_can_skip == 1)) {
        show_back();
        return;
    }
    n = g_bpp > 8 ? 8 : 4;
    g_in_transition = 1;
    w = g_state.weather;
    if (w)
        WEATHER_ERASE()
    dst = (BYTE *)mem_lock(g_front_buffer) + DIB_PIXELS;
    src = (BYTE *)mem_lock(g_back_buffer) + DIB_PIXELS;
    GetTickCount();
    for (i = 0; i < 16; i++) {
        t0 = tick();
        d = dst + g_dither4x4[i];
        s = src + g_dither4x4[i];
        __asm {
            pushfd
            pushad
            cld
            mov edi, d
            mov esi, s
            mov ebx, 120
        row:
            mov ecx, 160
        next:
            movsb
            add edi, 3
            add esi, 3
            loop next
            add edi, 3 * 640
            add esi, 3 * 640
            dec ebx
            jnz row
            popad
            popfd
        }
        SHOW_FRONT_WAIT(w, i, t0, n)
    }
    mem_unlock(g_front_buffer);
    mem_unlock(g_back_buffer);
    if (w)
        WEATHER_DRAW(w)
    g_in_transition = 0;
}

CTX(5, 4, chr_blinds_all)

CTX(11, 9, chr_blinds_all)

CTX(4, 5, chr_blinds_all)


// FUNCTION 0x419D10
void chr_blinds_all(void)
{
    int w;
    DWORD *src;
    DWORD *d;
    DWORD *dst;
    int i;
    DWORD t0;
    int n;
    int k;
    int y;
    DWORD *s;

    if (g_skip == 1 || g_force_fade == 1 || (g_auto_skip == 1 && g_can_skip == 1)) {
        show_back();
        return;
    }
    g_in_transition = 1;
    w = g_state.weather;
    if (w)
        WEATHER_ERASE()
    dst = (DWORD *)((BYTE *)mem_lock(g_front_buffer) + DIB_PIXELS);
    src = (DWORD *)((BYTE *)mem_lock(g_back_buffer) + DIB_PIXELS);
    for (i = 0; i < 736; i += 16) {
        t0 = tick();
        y = i;
        n = 479 - y;
        d = dst + n * 640 / 4;
        s = src + n * 640 / 4;
        rect_set(&g_dirty_rect, 640, 480, 0, 0);
        for (k = 0; k < 16; k++) {
            if (y >= 0 && y < 480) {
                __asm {
                    pushfd
                    pushad
                    cld
                    mov edi, d
                    mov esi, s
                    mov ecx, 160
                    rep movsd
                    popad
                    popfd
                }
                d += 17 * 160;
                s += 17 * 160;
                rect_expand(&g_dirty_rect, 0, y, 640, y + 1);
            } else {
                d += 17 * 160;
                s += 17 * 160;
            }
            y -= 17;
        }
        if (w) {
            WEATHER_DRAW(w)
            blit_back_to_front(NULL);
            wait_since(t0, 2);
            WEATHER_ERASE_AGAIN(w)
        } else {
            blit_back_to_front(&g_dirty_rect);
            wait_since(t0, 2);
        }
    }
    mem_unlock(g_front_buffer);
    mem_unlock(g_back_buffer);
    if (w)
        WEATHER_DRAW(w)
    g_in_transition = 0;
}

CTX(1, 8, chr_blinds_col)

CTX(0, 6, chr_blinds_col)

CTX(1, 4, chr_blinds_col)


// FUNCTION 0x419F30
void chr_blinds_col(BYTE slot)
{
    int i;
    int w;
    int y;
    int n;
    DWORD t0;
    DWORD *s;
    WORD *left;
    int k;
    DWORD *dst;
    DWORD *d;
    DWORD *src;

    if (g_skip == 1 || g_force_fade == 1 || (g_auto_skip == 1 && g_can_skip == 1)) {
        show_back_col(slot);
        return;
    }
    g_in_transition = 1;
    w = g_state.weather;
    if (w)
        WEATHER_ERASE()
    dst = (DWORD *)((BYTE *)mem_lock(g_front_buffer) + DIB_PIXELS);
    src = (DWORD *)((BYTE *)mem_lock(g_back_buffer) + DIB_PIXELS);
    left = &g_col_x_blinds[slot % 3];
    for (i = 0; i < 736; i += 16) {
        t0 = tick();
        y = i;
        n = 479 - y;
        d = dst + (n * 640 / 4 + *left / 4);
        s = src + (n * 640 / 4 + *left / 4);
        rect_set(&g_dirty_rect, 640, 480, 0, 0);
        for (k = 0; k < 16; k++) {
            if (y >= 0 && y < 480) {
                __asm {
                    pushfd
                    pushad
                    cld
                    mov edi, d
                    mov esi, s
                    mov ecx, 80
                    rep movsd
                    popad
                    popfd
                }
                d += 17 * 160;
                s += 17 * 160;
                rect_expand(&g_dirty_rect, *left, y, *left + 320, y + 1);
            } else {
                d += 17 * 160;
                s += 17 * 160;
            }
            y -= 17;
        }
        if (w) {
            WEATHER_DRAW(w)
            blit_back_to_front(NULL);
            wait_since(t0, 2);
            WEATHER_ERASE_AGAIN(w)
        } else {
            blit_back_to_front(&g_dirty_rect);
            wait_since(t0, 2);
        }
    }
    mem_unlock(g_front_buffer);
    mem_unlock(g_back_buffer);
    if (w)
        WEATHER_DRAW(w)
    g_in_transition = 0;
}


// FUNCTION 0x41A180
void trans_in(short n)
{
    if (g_skip == 1 || (g_auto_skip == 1 && g_can_skip == 1)) {
        if (g_game_mode != 6)
            n = 11;
    }
    if (g_force_fade == 1)
        n = 0;
    switch (n) {
    default:
        trans_in_fade();
        break;
    case 0:
        trans_in_fade();
        break;
    case 1:
        trans_in_1();
        break;
    case 2:
        trans_in_2();
        break;
    case 3:
        trans_in_3();
        break;
    case 4:
        trans_in_4();
        break;
    case 5:
        trans_in_5();
        break;
    case 6:
        trans_in_6();
        break;
    case 7:
        trans_in_7();
        break;
    case 8:
        trans_in_8();
        break;
    case 9:
        trans_in_9();
        break;
    case 10:
        trans_in_10();
        break;
    case 11:
        trans_in_11();
        break;
    case 12:
        trans_in_12();
        break;
    case 13:
        trans_in_13();
        break;
    case 14:
        trans_in_slide(0, 1);
        break;
    case 15:
        trans_in_slide(1, 1);
        break;
    case 16:
        trans_in_slide(2, 1);
        break;
    case 17:
        trans_in_slide(3, 1);
        break;
    case 18:
        trans_in_18();
        break;
    case 19:
        trans_in_fade();
        break;
    case 20:
        trans_in_fade();
        break;
    case 21:
        trans_in_fade();
        break;
    case 22:
        trans_in_push(0, 12);
        break;
    case 23:
        trans_in_push(1, 12);
        break;
    case 24:
        trans_in_push(2, 12);
        break;
    case 25:
        trans_in_push(3, 12);
        break;
    case 26:
        trans_in_push(0, 4);
        break;
    case 27:
        trans_in_push(1, 4);
        break;
    case 28:
        trans_in_push(2, 4);
        break;
    case 29:
        trans_in_push(3, 4);
        break;
    case 30:
        trans_in_30();
        break;
    case 31:
        trans_in_31();
        break;
    case 32:
        pal_crossfade(g_pal_saved, g_pal_cur, 1);
        break;
    }
}


// FUNCTION 0x41A370
void trans_in_fade(void)
{
    pal_set_black();
    show_back();
    pump_messages();
    pal_fade_from_black(1);
}


// FUNCTION 0x41A390
void trans_in_1(void)
{
    BYTE *dst, *src;
    int w, off;
    DWORD t0;
    short x, y, tx, ty, i, count;

    g_in_transition = 1;
    w = g_state.weather;
    if (w)
        WEATHER_ERASE()
    pal_restore();
    dst = (BYTE *)mem_lock(g_front_buffer) + DIB_PIXELS;
    src = (BYTE *)mem_lock(g_back_buffer) + DIB_PIXELS;
    x = g_tile_path_in[118];
    y = g_tile_path_in[119];
    i = 116;
    off = TILE_OFFSET(x, y);
    count = 0;
    t0 = tick();
    rect_set(&g_dirty_rect, 640, 480, 0, 0);
    for (;;) {
        tx = g_tile_path_in[i];
        ty = g_tile_path_in[i + 1];
        if (tx != x) {
            if (tx > x) {
                for (; tx > x; x++) {
                    __asm {
                        pushfd
                        pushad
                        cld
                        mov edi, dst
                        mov esi, src
                        add edi, off
                        add esi, off
                        mov ecx, 16
                    next1:
                        movsd
                        movsd
                        movsd
                        movsd
                        sub edi, 640 + 16
                        sub esi, 640 + 16
                        loop next1
                        popad
                        popfd
                    }
                    off += 16;
                    rect_expand(&g_dirty_rect, x * 16, y * 16, (x + 1) * 16, (y + 1) * 16);
                    count++;
                    if ((count & 7) == 0) {
                        if (w) {
                            wait_since(t0, 2);
                            t0 = tick();
                            WEATHER_DRAW(w)
                            blit_back_to_front(NULL);
                            WEATHER_ERASE_AGAIN(w)
                        } else {
                            wait_since(t0, 2);
                            t0 = tick();
                            blit_back_to_front(&g_dirty_rect);
                        }
                    }
                }
            } else {
                for (; tx < x; x--) {
                    __asm {
                        pushfd
                        pushad
                        cld
                        mov edi, dst
                        mov esi, src
                        add edi, off
                        add esi, off
                        mov ecx, 16
                    next2:
                        movsd
                        movsd
                        movsd
                        movsd
                        sub edi, 640 + 16
                        sub esi, 640 + 16
                        loop next2
                        popad
                        popfd
                    }
                    off -= 16;
                    rect_expand(&g_dirty_rect, x * 16, y * 16, (x + 1) * 16, (y + 1) * 16);
                    count++;
                    if ((count & 7) == 0) {
                        if (w) {
                            wait_since(t0, 2);
                            t0 = tick();
                            WEATHER_DRAW(w)
                            blit_back_to_front(NULL);
                            WEATHER_ERASE_AGAIN(w)
                        } else {
                            wait_since(t0, 2);
                            t0 = tick();
                            blit_back_to_front(&g_dirty_rect);
                        }
                    }
                }
            }
        } else {
            if (ty > y) {
                for (; ty > y; y++) {
                    __asm {
                        pushfd
                        pushad
                        cld
                        mov edi, dst
                        mov esi, src
                        add edi, off
                        add esi, off
                        mov ecx, 16
                    next3:
                        movsd
                        movsd
                        movsd
                        movsd
                        sub edi, 640 + 16
                        sub esi, 640 + 16
                        loop next3
                        popad
                        popfd
                    }
                    off -= 16 * 640;
                    rect_expand(&g_dirty_rect, x * 16, y * 16, (x + 1) * 16, (y + 1) * 16);
                    count++;
                    if ((count & 7) == 0) {
                        if (w) {
                            wait_since(t0, 2);
                            t0 = tick();
                            WEATHER_DRAW(w)
                            blit_back_to_front(NULL);
                            WEATHER_ERASE_AGAIN(w)
                        } else {
                            wait_since(t0, 2);
                            t0 = tick();
                            blit_back_to_front(&g_dirty_rect);
                        }
                    }
                }
            } else {
                for (; ty < y; y--) {
                    __asm {
                        pushfd
                        pushad
                        cld
                        mov edi, dst
                        mov esi, src
                        add edi, off
                        add esi, off
                        mov ecx, 16
                    next4:
                        movsd
                        movsd
                        movsd
                        movsd
                        sub edi, 640 + 16
                        sub esi, 640 + 16
                        loop next4
                        popad
                        popfd
                    }
                    off += 16 * 640;
                    rect_expand(&g_dirty_rect, x * 16, y * 16, (x + 1) * 16, (y + 1) * 16);
                    count++;
                    if ((count & 7) == 0) {
                        if (w) {
                            wait_since(t0, 2);
                            t0 = tick();
                            WEATHER_DRAW(w)
                            blit_back_to_front(NULL);
                            WEATHER_ERASE_AGAIN(w)
                        } else {
                            wait_since(t0, 2);
                            t0 = tick();
                            blit_back_to_front(&g_dirty_rect);
                        }
                    }
                }
            }
        }
        if (i == 0)
            break;
        i -= 2;
    }
    blit_back_to_front(NULL);
    mem_unlock(g_back_buffer);
    mem_unlock(g_front_buffer);
    if (w)
        WEATHER_DRAW(w)
    g_in_transition = 0;
}


// FUNCTION 0x41A8F0
void trans_in_2(void)
{
    BYTE *dst, *src;
    int w, off;
    DWORD t0;
    short i, k;
    short x, y, tile;
    BYTE used[1200];

    g_in_transition = 1;
    w = g_state.weather;
    if (w)
        WEATHER_ERASE()
    pal_restore();
    dst = (BYTE *)mem_lock(g_front_buffer) + DIB_PIXELS;
    src = (BYTE *)mem_lock(g_back_buffer) + DIB_PIXELS;
    random_byte(1);
    memset(used, 0, sizeof(used));
    t0 = tick();
    rect_set(&g_dirty_rect, 640, 480, 0, 0);
    g_random_flag = 1;
    for (i = 0; i < 1200; i++) {
        random_byte(2);
        x = random_byte(2) * 40 / 256;
        y = random_byte(2) * 30 / 256;
        tile = y * 40 + x;
        if (used[tile] != 0) {
            for (k = 0; k < 1200; k++) {
                tile++;
                if (tile >= 1200)
                    tile = 0;
                if (used[tile] == 0) {
                    x = tile % 40;
                    y = tile / 40;
                    break;
                }
            }
        }
        used[tile] = 1;
        off = TILE_OFFSET(x, y);
        __asm {
            pushfd
            pushad
            cld
            mov edi, dst
            add edi, off
            mov esi, src
            add esi, off
            mov ecx, 16
            mov eax, 0E4E4E4E4h
        next:
            movsd
            movsd
            movsd
            movsd
            sub edi, 640 + 16
            sub esi, 640 + 16
            loop next
            popad
            popfd
        }
        rect_expand(&g_dirty_rect, x * 16, y * 16, (x + 1) * 16, (y + 1) * 16);
        if ((i & 31) == 0) {
            if (w) {
                wait_since(t0, 1);
                t0 = tick();
                WEATHER_DRAW(w)
                blit_back_to_front(NULL);
                WEATHER_ERASE_AGAIN(w)
            } else {
                wait_since(t0, 1);
                t0 = tick();
                blit_back_to_front(&g_dirty_rect);
            }
        }
    }
    blit_back_to_front(NULL);
    mem_unlock(g_back_buffer);
    mem_unlock(g_front_buffer);
    if (w)
        WEATHER_DRAW(w)
    g_in_transition = 0;
}


// FUNCTION 0x41ABB0
void trans_in_3(void)
{
    BYTE *dst, *src, *p, *q, *p0, *q0;
    int w, i, dist;
    DWORD t0;

    g_in_transition = 1;
    w = g_state.weather;
    if (w)
        WEATHER_ERASE()
    pal_restore();
    dst = (BYTE *)mem_lock(g_front_buffer) + DIB_PIXELS;
    src = (BYTE *)mem_lock(g_back_buffer) + DIB_PIXELS;
    for (i = 0; i <= 32; i++) {
        t0 = tick();
        if (i == 0) {
            p0 = dst + 16 * 640 + 16;
            q0 = src + 16 * 640 + 16;
            __asm {
                pushfd
                pushad
                cld
                mov edi, p0
                mov esi, q0
                mov ebx, 15
            row0:
                mov ecx, 20
            dot0:
                movsb
                add edi, 31
                add esi, 31
                loop dot0
                add edi, 32 * 640 - 640
                add esi, 32 * 640 - 640
                dec ebx
                jnz row0
                popad
                popfd
            }
        } else {
            dist = i;
            p = dst + i + 16 * 640 + 16;
            q = src + i + 16 * 640 + 16;
            __asm {
                pushfd
                pushad
                cld
                mov edi, p
                mov esi, q
                mov edx, dist
                xor dh, dh
                xor al, al
            side1:
                cmp dl, 16
                jge s1
                cmp dh, 16
                jge s1
                mov ebx, 15
            row1:
                mov ecx, 20
            dot1:
                movsb
                add edi, 31
                add esi, 31
                loop dot1
                add edi, 32 * 640 - 640
                add esi, 32 * 640 - 640
                dec ebx
                jnz row1
            s1:
                mov edi, p
                add edi, 640 - 1
                mov p, edi
                mov esi, q
                add esi, 640 - 1
                mov q, esi
                inc dh
                dec dl
                jnz side1
            side2:
                cmp dl, -16
                jl s2
                cmp dh, 16
                jge s2
                mov ebx, 15
            row2:
                mov ecx, 20
            dot2:
                movsb
                add edi, 31
                add esi, 31
                loop dot2
                add edi, 32 * 640 - 640
                add esi, 32 * 640 - 640
                dec ebx
                jnz row2
            s2:
                mov edi, p
                add edi, -640 - 1
                mov p, edi
                mov esi, q
                add esi, -640 - 1
                mov q, esi
                dec dl
                dec dh
                jnz side2
            side3:
                cmp dl, -16
                jl s3
                cmp dh, -16
                jl s3
                mov ebx, 15
            row3:
                mov ecx, 20
            dot3:
                movsb
                add edi, 31
                add esi, 31
                loop dot3
                add edi, 32 * 640 - 640
                add esi, 32 * 640 - 640
                dec ebx
                jnz row3
            s3:
                mov edi, p
                add edi, 1 - 640
                mov p, edi
                mov esi, q
                add esi, 1 - 640
                mov q, esi
                dec dh
                inc dl
                jnz side3
            side4:
                cmp dl, 16
                jge s4
                cmp dh, -16
                jl s4
                mov ebx, 15
            row4:
                mov ecx, 20
            dot4:
                movsb
                add edi, 31
                add esi, 31
                loop dot4
                add edi, 32 * 640 - 640
                add esi, 32 * 640 - 640
                dec ebx
                jnz row4
            s4:
                mov edi, p
                add edi, 640 + 1
                mov p, edi
                mov esi, q
                add esi, 640 + 1
                mov q, esi
                inc dl
                inc dh
                jnz side4
                popad
                popfd
            }
        }
        SHOW_FRONT_WAIT_EVEN(w, i, t0, 3)
    }
    mem_unlock(g_back_buffer);
    mem_unlock(g_front_buffer);
    if (w)
        WEATHER_DRAW(w)
    g_in_transition = 0;
}


// FUNCTION 0x41AEB0
void trans_in_4(void)
{
    BYTE *dst, *src, *p, *q;
    int w, i, j, dist;
    DWORD t0;

    g_in_transition = 1;
    w = g_state.weather;
    if (w)
        WEATHER_ERASE()
    pal_restore();
    dst = (BYTE *)mem_lock(g_front_buffer) + DIB_PIXELS;
    src = (BYTE *)mem_lock(g_back_buffer) + DIB_PIXELS;
    for (i = 0; i < 52; i++) {
        t0 = tick();
        for (j = 0; j < 20; j++) {
            dist = i - j;
            if (dist >= 0) {
                p = dst + (j * 32 + dist) + 16 * 640 + 16;
                q = src + (j * 32 + dist) + 16 * 640 + 16;
                if (dist == 0) {
                    __asm {
                        pushfd
                        pushad
                        cld
                        mov edi, p
                        mov esi, q
                        mov ecx, 15
                    dot0:
                        movsb
                        add edi, 32 * 640 - 1
                        add esi, 32 * 640 - 1
                        loop dot0
                        popad
                        popfd
                    }
                } else {
                    __asm {
                        pushfd
                        pushad
                        cld
                        mov edi, p
                        mov esi, q
                        mov edx, dist
                        xor dh, dh
                    side1:
                        cmp dl, 16
                        jge s1
                        cmp dh, 16
                        jge s1
                        mov ecx, 15
                    dot1:
                        movsb
                        add edi, 32 * 640 - 1
                        add esi, 32 * 640 - 1
                        loop dot1
                    s1:
                        mov edi, p
                        add edi, 640 - 1
                        mov p, edi
                        mov esi, q
                        add esi, 640 - 1
                        mov q, esi
                        inc dh
                        dec dl
                        jnz side1
                    side2:
                        cmp dl, -16
                        jl s2
                        cmp dh, 16
                        jge s2
                        mov ecx, 15
                    dot2:
                        movsb
                        add edi, 32 * 640 - 1
                        add esi, 32 * 640 - 1
                        loop dot2
                    s2:
                        mov edi, p
                        add edi, -640 - 1
                        mov p, edi
                        mov esi, q
                        add esi, -640 - 1
                        mov q, esi
                        dec dl
                        dec dh
                        jnz side2
                    side3:
                        cmp dl, -16
                        jl s3
                        cmp dh, -16
                        jl s3
                        mov ecx, 15
                    dot3:
                        movsb
                        add edi, 32 * 640 - 1
                        add esi, 32 * 640 - 1
                        loop dot3
                    s3:
                        mov edi, p
                        add edi, 1 - 640
                        mov p, edi
                        mov esi, q
                        add esi, 1 - 640
                        mov q, esi
                        dec dh
                        inc dl
                        jnz side3
                    side4:
                        cmp dl, 16
                        jge s4
                        cmp dh, -16
                        jl s4
                        mov ecx, 15
                    dot4:
                        movsb
                        add edi, 32 * 640 - 1
                        add esi, 32 * 640 - 1
                        loop dot4
                    s4:
                        mov edi, p
                        add edi, 640 + 1
                        mov p, edi
                        mov esi, q
                        add esi, 640 + 1
                        mov q, esi
                        inc dl
                        inc dh
                        jnz side4
                        popad
                        popfd
                    }
                }
            }
        }
        SHOW_FRONT_WAIT(w, i, t0, 3)
    }
    mem_unlock(g_back_buffer);
    mem_unlock(g_front_buffer);
    if (w)
        WEATHER_DRAW(w)
    g_in_transition = 0;
}


// FUNCTION 0x41B170
void trans_in_5(void)
{
    pal_restore();
    trans_in_dither();
}


// FUNCTION 0x41B180
void trans_in_6(void)
{
    pal_restore();
    chr_blinds_all();
}


// FUNCTION 0x41B190
void trans_in_7(void)
{
    BYTE *dst, *src;
    int w, off;
    short i, k;
    DWORD t0;
    short x;

    g_in_transition = 1;
    w = g_state.weather;
    if (w)
        WEATHER_ERASE()
    pal_restore();
    dst = (BYTE *)mem_lock(g_front_buffer) + DIB_PIXELS;
    src = (BYTE *)mem_lock(g_back_buffer) + DIB_PIXELS;
    for (i = 0; i < 56; i++) {
        t0 = tick();
        rect_set(&g_dirty_rect, 640, 480, 0, 0);
        for (k = 0; k < 16; k++) {
            x = i * 16 - k * 15;
            off = x;
            if (off >= 0 && off < 640) {
                __asm {
                    pushfd
                    pushad
                    cld
                    mov edi, dst
                    add edi, off
                    mov esi, src
                    add esi, off
                    mov ecx, 480
                next:
                    movsb
                    add edi, 639
                    add esi, 639
                    loop next
                    popad
                    popfd
                }
                rect_expand(&g_dirty_rect, x, 0, x + 1, 480);
            }
        }
        SHOW_FRONT_THEN_WAIT(w, &g_dirty_rect, t0, 2)
    }
    mem_unlock(g_front_buffer);
    mem_unlock(g_back_buffer);
    if (w)
        WEATHER_DRAW(w)
    g_in_transition = 0;
}


// FUNCTION 0x41B350
void trans_in_8(void)
{
    BYTE *dst, *src;
    int w, off;
    short i, k;
    DWORD t0;
    short x;

    g_in_transition = 1;
    w = g_state.weather;
    if (w)
        WEATHER_ERASE()
    pal_restore();
    dst = (BYTE *)mem_lock(g_front_buffer) + DIB_PIXELS;
    src = (BYTE *)mem_lock(g_back_buffer) + DIB_PIXELS;
    for (i = 0; i < 56; i++) {
        t0 = tick();
        rect_set(&g_dirty_rect, 640, 480, 0, 0);
        for (k = 0; k < 16; k++) {
            x = (i - k) * 16;
            if (x >= 0 && x < 640) {
                off = g_dither4x4[k] + x;
                __asm {
                    pushfd
                    pushad
                    cld
                    mov edi, dst
                    add edi, off
                    mov esi, src
                    add esi, off
                    mov ecx, 120
                next:
                    movsb
                    add edi, 3
                    add esi, 3
                    movsb
                    add edi, 3
                    add esi, 3
                    movsb
                    add edi, 3
                    add esi, 3
                    movsb
                    add edi, 4 * 640 - 13
                    add esi, 4 * 640 - 13
                    loop next
                    popad
                    popfd
                }
                rect_expand(&g_dirty_rect, x, 0, x + 16, 480);
            }
        }
        SHOW_FRONT_THEN_WAIT(w, &g_dirty_rect, t0, 2)
    }
    mem_unlock(g_front_buffer);
    mem_unlock(g_back_buffer);
    if (w)
        WEATHER_DRAW(w)
    g_in_transition = 0;
}

CTX(9, 4, trans_in_9)


// FUNCTION 0x41B550
void trans_in_9(void)
{
    BYTE *dst, *src;
    int w, run, last, height, rest, top, bottom;
    DWORD start, t;
    int level;

    g_in_transition = 1;
    w = g_state.weather;
    if (w)
        WEATHER_ERASE()
    pal_restore();
    dst = (BYTE *)mem_lock(g_front_buffer) + DIB_PIXELS;
    src = (BYTE *)mem_lock(g_back_buffer) + DIB_PIXELS;
    run = 1;
    last = 0;
    start = GetTickCount();
    while (run) {
        t = GetTickCount() - start;
        if (t >= 200) {
            run = 0;
            t = 200;
        }
        level = t * 16 / 200;
        if (last != level) {
            last = level;
            height = level * 480 / 16;
            rest = 480 - height;
            top = rest / 2;
            bottom = rest - top;
            top = top * 160;
            bottom = bottom * 160;
            __asm {
                pushfd
                pushad
                cld
                mov edi, dst
                mov esi, src
                mov ecx, top
                or ecx, ecx
                jz no_top
                mov eax, 0E4E4E4E4h
                rep stosd
            no_top:
                mov ebx, height
                or ebx, ebx
                jz no_middle
            row:
                mov eax, 480
                mov edx, height
                sub edx, ebx
                mul edx
                xor edx, edx
                div height
                mov edx, 640
                mul edx
                add eax, src
                mov esi, eax
                mov ecx, 160
                rep movsd
                dec ebx
                jnz row
            no_middle:
                mov ecx, bottom
                or ecx, ecx
                jz no_bottom
                mov eax, 0E4E4E4E4h
                rep stosd
            no_bottom:
                popad
                popfd
            }
            SHOW_FRONT(w, NULL)
        }
    }
    mem_unlock(g_front_buffer);
    mem_unlock(g_back_buffer);
    if (w)
        WEATHER_DRAW(w)
    g_in_transition = 0;
}


// FUNCTION 0x41B730
void trans_in_10(void)
{
    BYTE *dst, *src;
    int w, i;
    DWORD t0;

    g_in_transition = 1;
    w = g_state.weather;
    if (w)
        WEATHER_ERASE()
    pal_restore();
    dst = (BYTE *)mem_lock(g_front_buffer) + DIB_PIXELS;
    src = (BYTE *)mem_lock(g_back_buffer) + DIB_PIXELS;
    for (i = 0; i < 16; i++) {
        t0 = tick();
        __asm {
            pushfd
            pushad
            cld
            mov edi, dst
            mov esi, src
            add edi, i
            add esi, i
            mov ecx, 640 * 480 / 16
        next:
            movsb
            add edi, 15
            add esi, 15
            loop next
            popad
            popfd
        }
        SHOW_FRONT_WAIT(w, i, t0, 4)
    }
    mem_unlock(g_front_buffer);
    mem_unlock(g_back_buffer);
    if (w)
        WEATHER_DRAW(w)
    g_in_transition = 0;
}


// FUNCTION 0x41B8A0
void trans_in_11(void)
{
    pal_restore();
    buf_copy(g_front_buffer, g_back_buffer);
    blit_back_to_front(NULL);
}


// FUNCTION 0x41B8D0
void trans_in_12(void)
{
    pal_restore();
    trans_in_dither();
}

CTX(7, 4, trans_in_13)

CTX(3, 3, trans_in_13)


// FUNCTION 0x41B8E0
void trans_in_13(void)
{
    int draw;
    DWORD rows;
    DWORD last;
    DWORD x;
    DWORD len;
    int run;
    DWORD t;
    DWORD x0;
    BYTE *dst;
    DWORD r;
    BYTE *src;
    int i;
    DWORD top;
    DWORD y0;
    int w;
    DWORD off;
    DWORD start;
    DWORD y;

    g_in_transition = 1;
    w = g_state.weather;
    if (w)
        WEATHER_ERASE()
    pal_restore();
    dst = (BYTE *)mem_lock(g_front_buffer) + DIB_PIXELS;
    src = (BYTE *)mem_lock(g_back_buffer) + DIB_PIXELS;
    run = 1;
    last = 0;
    start = GetTickCount();
    while (run) {
        t = GetTickCount() - start;
        if (t >= 700) {
            run = 0;
            t = 700;
        }
        r = t * 384 / 700;
        if (last != r) {
            last = r;
            x0 = sin_half_deg(0) * r >> 15;
            if (x0 > 320)
                x0 = 320;
            y0 = cos_half_deg(0) * r >> 15;
            top = y0;
            if (y0 > 240)
                y0 = 240;
            for (i = 1; i < 181; i++) {
                y = cos_half_deg(i) * r >> 15;
                if (y > 240)
                    y = 240;
                x = sin_half_deg(i) * r >> 15;
                if (x > 320)
                    x = 320;
                if (y == y0)
                    x0 = x;
                draw = 0;
                if ((y < y0 && x0 < x && x0 != 0 && y0 != 0) || (i == 180 && y < y0 && x0 != 0 && y0 != 0))
                    draw = 1;
                if (draw) {
                    off = (240 - y0) * 640 + 320 - x0;
                    len = x0 * 2;
                    rows = y0 - y;
                    __asm {
                        pushfd
                        pushad
                        cld
                        mov esi, src
                        add esi, off
                        mov edi, dst
                        add edi, off
                        mov edx, rows
                    row1:
                        push esi
                        push edi
                        mov ecx, len
                        shr ecx, 1
                        jnc even1
                        movsb
                    even1:
                        shr ecx, 1
                        jnc whole1
                        movsw
                    whole1:
                        or ecx, ecx
                        jz done1
                        rep movsd
                    done1:
                        pop edi
                        pop esi
                        add edi, 640
                        add esi, 640
                        dec edx
                        jnz row1
                        popad
                        popfd
                    }
                    off = (240 + y) * 640 + 320 - x0;
                    len = x0 * 2;
                    rows = y0 - y;
                    __asm {
                        pushfd
                        pushad
                        cld
                        mov esi, src
                        add esi, off
                        mov edi, dst
                        add edi, off
                        mov edx, rows
                    row2:
                        push esi
                        push edi
                        mov ecx, len
                        shr ecx, 1
                        jnc even2
                        movsb
                    even2:
                        shr ecx, 1
                        jnc whole2
                        movsw
                    whole2:
                        or ecx, ecx
                        jz done2
                        rep movsd
                    done2:
                        pop edi
                        pop esi
                        add edi, 640
                        add esi, 640
                        dec edx
                        jnz row2
                        popad
                        popfd
                    }
                    x0 = x;
                    y0 = y;
                }
            }
            if (w) {
                WEATHER_DRAW(w)
                blit_back_to_front(NULL);
                WEATHER_ERASE_AGAIN(w)
            } else {
                rect_set(&g_dirty_rect, 320 - top, 240 - top, 320 + top, 240 + top);
                blit_back_to_front(&g_dirty_rect);
            }
        }
    }
    mem_unlock(g_back_buffer);
    mem_unlock(g_front_buffer);
    if (w)
        WEATHER_DRAW(w)
    g_in_transition = 0;
    show_back();
}


// FUNCTION 0x41BC40
void trans_in_slide(int dir, int units)
{
    BYTE *dst, *src;
    int w;
    DWORD total, start, t, n, part, off;

    pal_restore();
    g_in_transition = 1;
    w = g_state.weather;
    if (w)
        WEATHER_ERASE()
    dst = (BYTE *)mem_lock(g_front_buffer) + DIB_PIXELS;
    src = (BYTE *)mem_lock(g_back_buffer) + DIB_PIXELS;
    switch (dir) {
    case 0:
        total = units * 500;
        start = GetTickCount();
        for (;;) {
            t = GetTickCount() - start;
            if (t >= total)
                break;
            n = t * 480 / total;
            if (n != 0) {
                part = n * 640;
                off = 640 * 480 - part;
                part /= 4;
                __asm {
                    pushfd
                    pushad
                    cld
                    mov esi, src
                    add esi, off
                    mov edi, dst
                    mov ecx, part
                    rep movsd
                    popad
                    popfd
                }
                if (w)
                    WEATHER_DRAW(w)
                blit_back_to_front(NULL);
            }
            pump_messages();
        }
        buf_copy(g_front_buffer, g_back_buffer);
        break;
    case 1:
        total = units * 500;
        start = GetTickCount();
        for (;;) {
            t = GetTickCount() - start;
            if (t >= total)
                break;
            n = t * 640 / total / 4;
            if (n != 0) {
                part = n;
                off = n * 4;
                __asm {
                    pushfd
                    pushad
                    cld
                    mov edi, dst
                    mov esi, src
                    add esi, 640
                    sub esi, off
                    mov edx, 480
                    mov ebx, part
                rowa:
                    push edi
                    push esi
                    mov ecx, ebx
                    rep movsd
                    pop esi
                    pop edi
                    add esi, 640
                    add edi, 640
                    dec edx
                    jnz rowa
                    popad
                    popfd
                }
                if (w)
                    WEATHER_DRAW(w)
                blit_back_to_front(NULL);
            }
            pump_messages();
        }
        buf_copy(g_front_buffer, g_back_buffer);
        break;
    case 2:
        total = units * 500;
        start = GetTickCount();
        for (;;) {
            t = GetTickCount() - start;
            if (t >= total)
                break;
            n = t * 480 / total;
            if (n != 0) {
                part = n * 640;
                off = part;
                part /= 4;
                __asm {
                    pushfd
                    pushad
                    cld
                    mov edi, dst
                    add edi, 640 * 480
                    sub edi, off
                    mov esi, src
                    mov ecx, part
                    rep movsd
                    popad
                    popfd
                }
                if (w)
                    WEATHER_DRAW(w)
                blit_back_to_front(NULL);
            }
            pump_messages();
        }
        buf_copy(g_front_buffer, g_back_buffer);
        break;
    case 3:
        total = units * 500;
        start = GetTickCount();
        for (;;) {
            t = GetTickCount() - start;
            if (t >= total)
                break;
            n = t * 640 / total / 4;
            if (n != 0) {
                part = n;
                off = n * 4;
                __asm {
                    pushfd
                    pushad
                    cld
                    mov edi, dst
                    add edi, 640
                    sub edi, off
                    mov esi, src
                    mov edx, 480
                    mov ebx, part
                rowb:
                    push edi
                    push esi
                    mov ecx, ebx
                    rep movsd
                    pop esi
                    pop edi
                    add esi, 640
                    add edi, 640
                    dec edx
                    jnz rowb
                    popad
                    popfd
                }
                if (w)
                    WEATHER_DRAW(w)
                blit_back_to_front(NULL);
            }
            pump_messages();
        }
        buf_copy(g_front_buffer, g_back_buffer);
        break;
    }
    blit_back_to_front(NULL);
    mem_unlock(g_back_buffer);
    mem_unlock(g_front_buffer);
    DrawMenuBar(g_hwnd);
    if (w)
        WEATHER_DRAW(w)
    g_in_transition = 0;
}

CTX(3, 4, trans_in_18)


// FUNCTION 0x41BFC0
void trans_in_18(void)
{
    DWORD t0;
    int i;
    BYTE *src;
    BYTE used[480];
    int n;
    int w;
    int off;
    int k;
    int j;
    BYTE *dst;

    g_in_transition = 1;
    w = g_state.weather;
    if (w)
        WEATHER_ERASE()
    pal_restore();
    dst = (BYTE *)mem_lock(g_front_buffer) + DIB_PIXELS;
    src = (BYTE *)mem_lock(g_back_buffer) + DIB_PIXELS;
    memset(used, 0, sizeof(used));
    for (i = 0; i < 30; i++) {
        t0 = tick();
        for (j = 0; j < 480; j += 30) {
            n = random_byte(2) * 30 / 256;
            for (;;) {
                k = j + n;
                if (used[k] == 0)
                    break;
                n = (n + 1) % 30;
            }
            used[k] = 1;
            if (k >= 0 && k < 480) {
                off = k * 640;
                __asm {
                    pushfd
                    pushad
                    cld
                    mov edi, dst
                    add edi, off
                    mov esi, src
                    add esi, off
                    mov ecx, 160
                    rep movsd
                    popad
                    popfd
                }
            }
        }
        SHOW_FRONT_THEN_WAIT(w, NULL, t0, 4)
    }
    mem_unlock(g_back_buffer);
    mem_unlock(g_front_buffer);
    if (w)
        WEATHER_DRAW(w)
    g_in_transition = 0;
}


// FUNCTION 0x41C180
void trans_in_push(int dir, int units)
{
    HGLOBAL old;
    BYTE *dst, *src, *prev, *p, *pixels;
    WORD *index;
    int w, i;
    DWORD total, start, t, n, part, off;
    BITMAPINFOHEADER bih;

    pal_restore();
    g_in_transition = 1;
    w = g_state.weather;
    if (w)
        WEATHER_ERASE()
    bih.biSize = sizeof(bih);
    bih.biWidth = 640;
    bih.biHeight = 480;
    bih.biPlanes = 1;
    bih.biBitCount = 8;
    bih.biCompression = 0;
    bih.biSizeImage = 640 * 480;
    bih.biXPelsPerMeter = 0;
    bih.biYPelsPerMeter = 0;
    bih.biClrUsed = 0;
    bih.biClrImportant = 0;
    old = mem_alloc(DIB_PIXELS + 640 * 484, "op_disp22 buf");
    p = (BYTE *)mem_lock(old);
    index = (WORD *)(p + sizeof(bih));
    pixels = p + DIB_PIXELS;
    *(BITMAPINFOHEADER *)p = bih;
    for (i = 0; i < 236; i++)
        index[i] = i;
    for (; i < 256; i++)
        index[i] = 0;
    buf_copy(old, g_front_buffer);
    dst = (BYTE *)mem_lock(g_front_buffer) + DIB_PIXELS;
    prev = pixels;
    src = (BYTE *)mem_lock(g_back_buffer) + DIB_PIXELS;
    switch (dir) {
    case 0:
        total = units * 1000;
        start = GetTickCount();
        for (;;) {
            t = GetTickCount() - start;
            if (t >= total)
                break;
            n = t * 480 / total;
            if (n != 0) {
                part = n * 640;
                off = 640 * 480 - part;
                part /= 4;
                __asm {
                    pushfd
                    pushad
                    cld
                    mov esi, src
                    add esi, off
                    mov edi, dst
                    mov ecx, part
                    rep movsd
                    mov esi, prev
                    mov ecx, 640 * 480 / 4
                    mov eax, part
                    sub ecx, eax
                    rep movsd
                    popad
                    popfd
                }
                if (w)
                    WEATHER_DRAW(w)
                blit_back_to_front(NULL);
            }
            pump_messages();
        }
        buf_copy(g_front_buffer, g_back_buffer);
        break;
    case 1:
        total = units * 1000;
        start = GetTickCount();
        for (;;) {
            t = GetTickCount() - start;
            if (t >= total)
                break;
            n = t * 640 / total / 4;
            if (n != 0) {
                part = n;
                off = n * 4;
                __asm {
                    pushfd
                    pushad
                    cld
                    mov edi, dst
                    mov esi, src
                    add esi, 640
                    sub esi, off
                    mov edx, 480
                    mov ebx, part
                rowa:
                    push edi
                    push esi
                    mov ecx, ebx
                    rep movsd
                    pop esi
                    pop edi
                    add esi, 640
                    add edi, 640
                    dec edx
                    jnz rowa
                    mov edi, dst
                    add edi, off
                    mov esi, prev
                    mov edx, 480
                    mov ebx, 160
                    sub ebx, part
                rowb:
                    push edi
                    push esi
                    mov ecx, ebx
                    rep movsd
                    pop esi
                    pop edi
                    add esi, 640
                    add edi, 640
                    dec edx
                    jnz rowb
                    popad
                    popfd
                }
                if (w)
                    WEATHER_DRAW(w)
                blit_back_to_front(NULL);
            }
            pump_messages();
        }
        buf_copy(g_front_buffer, g_back_buffer);
        break;
    case 2:
        total = units * 1000;
        start = GetTickCount();
        for (;;) {
            t = GetTickCount() - start;
            if (t >= total)
                break;
            n = t * 480 / total;
            if (n != 0) {
                part = n * 640;
                off = part;
                part /= 4;
                __asm {
                    pushfd
                    pushad
                    cld
                    mov esi, prev
                    add esi, off
                    mov edi, dst
                    mov ecx, 640 * 480 / 4
                    mov eax, part
                    sub ecx, eax
                    rep movsd
                    mov esi, src
                    mov ecx, part
                    rep movsd
                    popad
                    popfd
                }
                if (w)
                    WEATHER_DRAW(w)
                blit_back_to_front(NULL);
            }
            pump_messages();
        }
        buf_copy(g_front_buffer, g_back_buffer);
        break;
    case 3:
        total = units * 1000;
        start = GetTickCount();
        for (;;) {
            t = GetTickCount() - start;
            if (t >= total)
                break;
            n = t * 640 / total / 4;
            if (n != 0) {
                part = n;
                off = n * 4;
                __asm {
                    pushfd
                    pushad
                    cld
                    mov edi, dst
                    mov esi, prev
                    add esi, off
                    mov edx, 480
                    mov ebx, 160
                    sub ebx, part
                rowc:
                    push edi
                    push esi
                    mov ecx, ebx
                    rep movsd
                    pop esi
                    pop edi
                    add esi, 640
                    add edi, 640
                    dec edx
                    jnz rowc
                    mov edi, dst
                    add edi, 640
                    sub edi, off
                    mov esi, src
                    mov edx, 480
                    mov ebx, part
                rowd:
                    push edi
                    push esi
                    mov ecx, ebx
                    rep movsd
                    pop esi
                    pop edi
                    add esi, 640
                    add edi, 640
                    dec edx
                    jnz rowd
                    popad
                    popfd
                }
                if (w)
                    WEATHER_DRAW(w)
                blit_back_to_front(NULL);
            }
            pump_messages();
        }
        buf_copy(g_front_buffer, g_back_buffer);
        break;
    }
    mem_unlock(g_back_buffer);
    mem_unlock(g_front_buffer);
    handle_free(&old);
    DrawMenuBar(g_hwnd);
    if (w)
        WEATHER_DRAW(w)
    g_in_transition = 0;
}

CTX(1, 7, trans_in_30)


// FUNCTION 0x41C640
void trans_in_30(void)
{
    int level;
    int run;
    int w;
    int start;
    DWORD t0;
    int i;
    int t;
    HDC dc;
    int y;
    int x;

    pal_set_black();
    buf_copy(g_front_buffer, g_back_buffer);
    g_in_transition = 1;
    w = g_state.weather;
    if (w)
        WEATHER_ERASE()
    if (g_window_mode == 40000)
        dc = GetWindowDC(g_hwnd);
    else
        dc = GetDC(g_hwnd);
    SelectPalette(dc, g_hpal, FALSE);
    RealizePalette(dc);
    g_front_bmi = (BITMAPINFO *)mem_lock(g_front_buffer);
    g_front_pixels = (BYTE *)g_front_bmi + DIB_PIXELS;
    run = 1;
    start = GetTickCount();
    while (run) {
        t = GetTickCount();
        t0 = tick();
        t -= start;
        if (t > 1200) {
            run = 0;
            t = 1200;
        }
        x = (1200 - t) * 320 / 1200;
        y = (1200 - t) * 240 / 1200;
        level = t * g_pal_steps / 1200;
        if (g_bpp <= 8) {
            pal_scale_all(level, 0);
        } else {
            for (i = 0; i < 228; i++) {
                g_pal_disp[i].peRed = g_pal_cur[i].peRed * level / g_pal_steps;
                g_pal_disp[i].peGreen = g_pal_cur[i].peGreen * level / g_pal_steps;
                g_pal_disp[i].peBlue = g_pal_cur[i].peBlue * level / g_pal_steps;
            }
            for (; i < 236; i++) {
                g_pal_disp[i].peRed = g_pal_cur[i].peRed;
                g_pal_disp[i].peGreen = g_pal_cur[i].peGreen;
                g_pal_disp[i].peBlue = g_pal_cur[i].peBlue;
            }
            AnimatePalette(g_hpal, 0, 236, g_pal_disp);
            SetPaletteEntries(g_hpal, 0, 236, g_pal_disp);
        }
        if (w)
            WEATHER_DRAW(w)
        if (g_window_mode == 40000)
            StretchDIBits(dc, g_frame_w, g_caption_h + g_frame_h, g_client_w, g_client_h, x, y, g_fb_width - x * 2, g_fb_height - y * 2,
                          g_front_pixels, g_front_bmi, DIB_PAL_COLORS, SRCCOPY);
        else
            StretchDIBits(dc, 0, 0, g_client_w, g_client_h, x, y, g_fb_width - x * 2, g_fb_height - y * 2,
                          g_front_pixels, g_front_bmi, DIB_PAL_COLORS, SRCCOPY);
        wait_since(t0, 2);
        if (w)
            WEATHER_ERASE_AGAIN(w)
    }
    mem_unlock(g_front_buffer);
    ReleaseDC(g_hwnd, dc);
    DrawMenuBar(g_hwnd);
    if (w)
        WEATHER_DRAW(w)
    g_in_transition = 0;
    pal_restore();
}


// FUNCTION 0x41C9A0
void trans_in_31(void)
{
    pal_set_black();
    buf_copy(g_front_buffer, g_back_buffer);
    blit_back_to_front(NULL);
    pump_messages();
    pal_fade_from_black(4);
}
