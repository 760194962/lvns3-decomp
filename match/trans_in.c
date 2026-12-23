#include "match.h"
#include "state.h"
extern signed char  g_tile_path[120];
extern signed char  g_tile_path_in[120];
extern WORD g_dither4x4[16];
extern WORD g_random_flag;
extern DWORD g_chr_pal_slot[2];
extern WORD g_game_mode;
extern PALETTEENTRY g_pal_saved[];
extern PALETTEENTRY g_pal_cur[];
extern WORD g_bpp;
extern WORD g_in_transition;
extern WORD g_weather_erase;
extern WORD g_weather_draw_only;
extern WORD g_can_skip;
extern WORD g_auto_skip;
extern WORD g_force_fade;
extern BYTE g_disp_state;

/* Transitions in, from black, and the plain and dithered copies to the window. */

// SYMBOL 0x4274E8 g_tile_path
// SYMBOL 0x429FD8 g_tile_path_in
// SYMBOL 0x429FA0 g_dither4x4
// SYMBOL 0x43235C g_random_flag
// SYMBOL 0x43BE28 g_chr_pal_slot
// SYMBOL 0x43BE84 g_game_mode
// SYMBOL 0x43BA40 g_pal_saved
// SYMBOL 0x434890 g_pal_cur
// SYMBOL 0x434C40 g_state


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

CTX(5, 0, trans_in_dither)


// FUNCTION 0x4191A0
void trans_in_dither(void)
{
    int w;
    short n;
    BYTE *d;
    BYTE *s;
    DWORD t0;
    BYTE *src;
    int i;
    BYTE *dst;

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


// FUNCTION 0x41C9A0
void trans_in_31(void)
{
    pal_set_black();
    buf_copy(g_front_buffer, g_back_buffer);
    blit_back_to_front(NULL);
    pump_messages();
    pal_fade_from_black(4);
}
