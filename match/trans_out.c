#include "match.h"
extern WORD g_in_transition;
extern WORD g_force_fade;
extern WORD g_can_skip;
extern WORD g_col_x_show[3];
extern int g_melt_curve[20];
extern WORD g_fb_height;
extern WORD g_dither4x4[16];
extern PALETTEENTRY g_pal_saved[];
extern PALETTEENTRY g_pal_cur[];
extern WORD g_col_x_wipe[3];
extern WORD g_client_w;
extern BITMAPINFO *g_front_bmi;
extern HWND g_hwnd;
extern BYTE *g_front_pixels;
extern WORD g_client_h;
extern WORD g_pal_steps;
extern WORD g_col_x_blinds[3];
extern WORD g_weather_erase;
extern short g_frame_w;
extern HPALETTE g_hpal;
extern WORD g_window_mode;
extern signed char  g_tile_path[120];
extern WORD g_bpp;
extern WORD g_game_mode;
extern int g_drip_curve[20];
extern WORD g_fb_width;
extern WORD g_random_flag;
extern BYTE g_disp_state;
extern WORD g_auto_skip;
extern short g_caption_h;
extern short g_frame_h;
#include "state.h"
extern DWORD g_chr_pal_slot[2];
extern WORD g_weather_draw_only;
extern PALETTEENTRY g_pal_disp[];
extern signed char  g_tile_path_in[120];

/* Transitions out, to black. */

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
void  trans_out_fade(void);
void  trans_out_1(void);
void  trans_out_2(void);
void  trans_out_3(void);
void  trans_out_4(void);
void  trans_out_5(void);
void  trans_out_6(void);
void  trans_out_7(void);
void  trans_out_8(void);
void  trans_out_9(void);
void  trans_out_10(void);
void  trans_out_11(void);
void  trans_out_13(void);
void  trans_out_18(void);
void  trans_out_19(void);
void  trans_out_21(void);
void  trans_out_30(void);
void  trans_out_fade_slow(void);
void  trans_out_scroll(int dir, int units);
void  blood_drip(int keep_red);
void  trans_in_dither(void);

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


// FUNCTION 0x408EE0
void trans_out(short n)
{
    if (g_skip == 1 || (g_auto_skip == 1 && g_can_skip == 1)) {
        if (g_game_mode != 6)
            n = 11;
    }
    if (g_force_fade == 1)
        n = 0;
    switch (n) {
    default:
        trans_out_fade();
        break;
    case 0:
        trans_out_fade();
        break;
    case 1:
        trans_out_1();
        break;
    case 2:
        trans_out_2();
        break;
    case 3:
        trans_out_3();
        break;
    case 4:
        trans_out_4();
        break;
    case 5:
        trans_out_5();
        break;
    case 6:
        trans_out_6();
        break;
    case 7:
        trans_out_7();
        break;
    case 8:
        trans_out_8();
        break;
    case 9:
        trans_out_9();
        break;
    case 10:
        trans_out_10();
        break;
    case 11:
        trans_out_11();
        break;
    case 12:
        trans_out_fade();
        break;
    case 13:
        trans_out_13();
        break;
    case 14:
        trans_out_scroll(0, 1);
        break;
    case 15:
        trans_out_scroll(1, 1);
        break;
    case 16:
        trans_out_scroll(2, 1);
        break;
    case 17:
        trans_out_scroll(3, 1);
        break;
    case 18:
        trans_out_18();
        break;
    case 19:
        trans_out_19();
        break;
    case 20:
        blood_drip(0);
        break;
    case 21:
        trans_out_21();
        break;
    case 22:
        trans_out_fade();
        break;
    case 23:
        trans_out_fade();
        break;
    case 24:
        trans_out_fade();
        break;
    case 25:
        trans_out_fade();
        break;
    case 26:
        trans_out_fade();
        break;
    case 27:
        trans_out_fade();
        break;
    case 28:
        trans_out_fade();
        break;
    case 29:
        trans_out_fade();
        break;
    case 30:
        trans_out_30();
        break;
    case 31:
        trans_out_fade_slow();
        break;
    case 32:
        pal_save();
        break;
    }
    g_state.bg_shown = 0xFF;
    g_state.cg_v = 0xFF;
    g_state.cg_h = 0xFF;
}

CTX(3, 6, trans_out_fade)


// FUNCTION 0x409110
void trans_out_fade(void)
{
    int n;

    if (g_disp_state == 1)
        pal_fade_to_black(1);
    else
        pal_fade_dim_to_black(1);
    buf_clear_show(g_front_buffer);
    fill_buffer(g_back_buffer);
    CLEAR_CHARACTERS()
}


// FUNCTION 0x409180
void trans_out_1(void)
{
    BYTE *dst;
    int w, off, n;
    DWORD t0;
    short x, y, tx, ty, i, count;

    g_in_transition = 1;
    w = g_state.weather;
    if (w)
        WEATHER_ERASE()
    dst = (BYTE *)mem_lock(g_front_buffer) + DIB_PIXELS;
    x = g_tile_path[0];
    y = g_tile_path[1];
    i = 2;
    off = TILE_OFFSET(x, y);
    count = 0;
    t0 = tick();
    rect_set(&g_dirty_rect, 640, 480, 0, 0);
    for (; i < sizeof(g_tile_path); i += 2) {
        tx = g_tile_path[i];
        ty = g_tile_path[i + 1];
        if (tx != x) {
            if (tx > x) {
                for (; tx > x; x++) {
                    __asm {
                        pushfd
                        pushad
                        cld
                        mov edi, dst
                        add edi, off
                        mov ecx, 16
                        mov eax, 0E4E4E4E4h
                    next1:
                        stosd
                        stosd
                        stosd
                        stosd
                        sub edi, 640 + 16
                        loop next1
                        popad
                        popfd
                    }
                    off += 16;
                    rect_expand(&g_dirty_rect, x * 16, y * 16, (x + 1) * 16, (y + 1) * 16);
                    count++;
                    if ((count & 7) == 0) {
                        SHOW_FRONT_THEN_WAIT(w, &g_dirty_rect, t0, 2)
                        t0 = tick();
                    }
                }
            } else {
                for (; tx < x; x--) {
                    __asm {
                        pushfd
                        pushad
                        cld
                        mov edi, dst
                        add edi, off
                        mov ecx, 16
                        mov eax, 0E4E4E4E4h
                    next2:
                        stosd
                        stosd
                        stosd
                        stosd
                        sub edi, 640 + 16
                        loop next2
                        popad
                        popfd
                    }
                    off -= 16;
                    rect_expand(&g_dirty_rect, x * 16, y * 16, (x + 1) * 16, (y + 1) * 16);
                    count++;
                    if ((count & 7) == 0) {
                        SHOW_FRONT_THEN_WAIT(w, &g_dirty_rect, t0, 2)
                        t0 = tick();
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
                        add edi, off
                        mov ecx, 16
                        mov eax, 0E4E4E4E4h
                    next3:
                        stosd
                        stosd
                        stosd
                        stosd
                        sub edi, 640 + 16
                        loop next3
                        popad
                        popfd
                    }
                    off -= 16 * 640;
                    rect_expand(&g_dirty_rect, x * 16, y * 16, (x + 1) * 16, (y + 1) * 16);
                    count++;
                    if ((count & 7) == 0) {
                        SHOW_FRONT_THEN_WAIT(w, &g_dirty_rect, t0, 2)
                        t0 = tick();
                    }
                }
            } else {
                for (; ty < y; y--) {
                    __asm {
                        pushfd
                        pushad
                        cld
                        mov edi, dst
                        add edi, off
                        mov ecx, 16
                        mov eax, 0E4E4E4E4h
                    next4:
                        stosd
                        stosd
                        stosd
                        stosd
                        sub edi, 640 + 16
                        loop next4
                        popad
                        popfd
                    }
                    off += 16 * 640;
                    rect_expand(&g_dirty_rect, x * 16, y * 16, (x + 1) * 16, (y + 1) * 16);
                    count++;
                    if ((count & 7) == 0) {
                        SHOW_FRONT_THEN_WAIT(w, &g_dirty_rect, t0, 2)
                        t0 = tick();
                    }
                }
            }
        }
    }
    blit_back_to_front(NULL);
    mem_unlock(g_front_buffer);
    fill_buffer(g_back_buffer);
    if (w)
        WEATHER_DRAW(w)
    g_in_transition = 0;
    CLEAR_CHARACTERS()
}

CTX(5, 0, trans_out_2)


// FUNCTION 0x409690
void trans_out_2(void)
{
    BYTE *dst;
    int w, off, n;
    DWORD t0;
    int i, k;
    short x, y, tile;
    BYTE used[1200];

    g_in_transition = 1;
    w = g_state.weather;
    if (w)
        WEATHER_ERASE()
    dst = (BYTE *)mem_lock(g_front_buffer) + DIB_PIXELS;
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
            mov ecx, 16
            mov eax, 0E4E4E4E4h
        next:
            stosd
            stosd
            stosd
            stosd
            sub edi, 640 + 16
            loop next
            popad
            popfd
        }
        rect_expand(&g_dirty_rect, x * 16, y * 16, (x + 1) * 16, (y + 1) * 16);
        if ((i & 31) == 0) {
            SHOW_FRONT_THEN_WAIT(w, &g_dirty_rect, t0, 1)
            t0 = tick();
        }
    }
    blit_back_to_front(NULL);
    mem_unlock(g_front_buffer);
    fill_buffer(g_back_buffer);
    if (w)
        WEATHER_DRAW(w)
    g_in_transition = 0;
    CLEAR_CHARACTERS()
}


// FUNCTION 0x409930
void trans_out_3(void)
{
    BYTE *dst, *p, *q;
    int w, i, dist, n;
    DWORD t0;

    g_in_transition = 1;
    w = g_state.weather;
    if (w)
        WEATHER_ERASE()
    dst = (BYTE *)mem_lock(g_front_buffer) + DIB_PIXELS;
    for (i = 0; i <= 32; i++) {
        t0 = tick();
        if (i == 0) {
            q = dst + 16 * 640 + 16;
            __asm {
                pushfd
                pushad
                cld
                mov edi, q
                mov ebx, 15
                mov eax, 0E4E4E4E4h
            row0:
                mov ecx, 20
            dot0:
                stosb
                add edi, 31
                loop dot0
                add edi, 32 * 640 - 640
                dec ebx
                jnz row0
                popad
                popfd
            }
        } else {
            dist = i;
            p = dst + i + 16 * 640 + 16;
            __asm {
                pushfd
                pushad
                cld
                mov edi, p
                mov edx, dist
                xor dh, dh
                mov eax, 0E4E4E4E4h
            side1:
                cmp dl, 16
                jge s1
                cmp dh, 16
                jge s1
                mov ebx, 15
            row1:
                mov ecx, 20
            dot1:
                mov [edi], al
                add edi, 32
                loop dot1
                add edi, 32 * 640 - 640
                dec ebx
                jnz row1
            s1:
                mov edi, p
                add edi, 640 - 1
                mov p, edi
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
                mov [edi], al
                add edi, 32
                loop dot2
                add edi, 32 * 640 - 640
                dec ebx
                jnz row2
            s2:
                mov edi, p
                add edi, -640 - 1
                mov p, edi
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
                mov [edi], al
                add edi, 32
                loop dot3
                add edi, 32 * 640 - 640
                dec ebx
                jnz row3
            s3:
                mov edi, p
                add edi, 1 - 640
                mov p, edi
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
                mov [edi], al
                add edi, 32
                loop dot4
                add edi, 32 * 640 - 640
                dec ebx
                jnz row4
            s4:
                mov edi, p
                add edi, 640 + 1
                mov p, edi
                inc dl
                inc dh
                jnz side4
                popad
                popfd
            }
        }
        SHOW_FRONT_WAIT_EVEN(w, i, t0, 3)
    }
    mem_unlock(g_front_buffer);
    fill_buffer(g_back_buffer);
    if (w)
        WEATHER_DRAW(w)
    g_in_transition = 0;
    CLEAR_CHARACTERS()
}

CTX(2, 8, trans_out_4)

// FUNCTION 0x409BD0
void trans_out_4(void)
{
    int unused;
    DWORD t0;
    int i;
    BYTE *p;
    BYTE *dst;
    int n;
    int j;
    int w;
    int dist;

    g_in_transition = 1;
    w = g_state.weather;
    if (w)
        WEATHER_ERASE()
    dst = (BYTE *)mem_lock(g_front_buffer) + DIB_PIXELS;
    for (i = 0; i < 52; i++) {
        t0 = tick();
        for (j = 0; j < 20; j++) {
            dist = i - j;
            if (dist >= 0) {
                p = dst + (dist + j * 32) + 16 * 640 + 16;
                if (dist == 0) {
                    __asm {
                        pushfd
                        pushad
                        cld
                        mov edi, p
                        mov eax, 0E4E4E4E4h
                        mov ecx, 15
                    dot0:
                        stosb
                        add edi, 32 * 640 - 1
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
                        mov edx, dist
                        xor dh, dh
                        mov eax, 0E4E4E4E4h
                    side1:
                        cmp dl, 16
                        jge s1
                        cmp dh, 16
                        jge s1
                        mov ecx, 15
                    dot1:
                        stosb
                        add edi, 32 * 640 - 1
                        loop dot1
                    s1:
                        mov edi, p
                        add edi, 640 - 1
                        mov p, edi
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
                        stosb
                        add edi, 32 * 640 - 1
                        loop dot2
                    s2:
                        mov edi, p
                        add edi, -640 - 1
                        mov p, edi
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
                        stosb
                        add edi, 32 * 640 - 1
                        loop dot3
                    s3:
                        mov edi, p
                        add edi, 1 - 640
                        mov p, edi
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
                        stosb
                        add edi, 32 * 640 - 1
                        loop dot4
                    s4:
                        mov edi, p
                        add edi, 640 + 1
                        mov p, edi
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
    mem_unlock(g_front_buffer);
    fill_buffer(g_back_buffer);
    if (w)
        WEATHER_DRAW(w)
    g_in_transition = 0;
    CLEAR_CHARACTERS()
}


// FUNCTION 0x409E40
void trans_out_5(void)
{
    int n;

    fill_buffer(g_back_buffer);
    trans_in_dither();
    CLEAR_CHARACTERS()
}


// FUNCTION 0x409E80
void trans_out_6(void)
{
    int n;

    fill_buffer(g_back_buffer);
    chr_blinds_all();
    CLEAR_CHARACTERS()
}


// FUNCTION 0x409EC0
void trans_out_7(void)
{
    BYTE *dst;
    int w, off, n;
    int i, k;
    DWORD t0;
    short x;

    g_in_transition = 1;
    w = g_state.weather;
    if (w)
        WEATHER_ERASE()
    dst = (BYTE *)mem_lock(g_front_buffer) + DIB_PIXELS;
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
                    mov ecx, 480
                    mov eax, 0E4E4E4E4h
                next:
                    stosb
                    add edi, 639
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
    buf_clear_show(g_front_buffer);
    fill_buffer(g_back_buffer);
    if (w)
        WEATHER_DRAW(w)
    g_in_transition = 0;
    CLEAR_CHARACTERS()
}


// FUNCTION 0x40A090
void trans_out_8(void)
{
    BYTE *dst;
    int w, off, n;
    int i, k;
    DWORD t0;
    short x;

    g_in_transition = 1;
    w = g_state.weather;
    if (w)
        WEATHER_ERASE()
    dst = (BYTE *)mem_lock(g_front_buffer) + DIB_PIXELS;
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
                    mov ecx, 120
                    mov eax, 0E4E4E4E4h
                next:
                    stosb
                    add edi, 3
                    stosb
                    add edi, 3
                    stosb
                    add edi, 3
                    stosb
                    add edi, 4 * 640 - 13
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
    fill_buffer(g_back_buffer);
    if (w)
        WEATHER_DRAW(w)
    g_in_transition = 0;
    CLEAR_CHARACTERS()
}

CTX(0, 4, trans_out_9)

CTX(6, 0, trans_out_9)


// FUNCTION 0x40A280
void trans_out_9(void)
{
    BYTE *dst, *src;
    int w, run, last, height, rest, top, bottom, n;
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
    last = 16;
    start = GetTickCount();
    while (run) {
        t = GetTickCount() - start;
        if (t >= 300) {
            run = 0;
            t = 300;
        }
        level = (300 - t) * 16 / 300;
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
    CLEAR_CHARACTERS()
}


// FUNCTION 0x40A490
void trans_out_10(void)
{
    BYTE *dst;
    int w, i;
    DWORD t0;

    g_in_transition = 1;
    w = g_state.weather;
    if (w)
        WEATHER_ERASE()
    pal_restore();
    dst = (BYTE *)mem_lock(g_front_buffer) + DIB_PIXELS;
    for (i = 0; i < 16; i++) {
        t0 = tick();
        __asm {
            pushfd
            pushad
            cld
            mov edi, dst
            add edi, i
            mov eax, 0E4E4E4E4h
            mov ecx, 640 * 480 / 16
        next:
            stosb
            add edi, 15
            loop next
            popad
            popfd
        }
        SHOW_FRONT_WAIT(w, i, t0, 4)
    }
    mem_unlock(g_front_buffer);
    fill_buffer(g_back_buffer);
    if (w)
        WEATHER_DRAW(w)
    g_in_transition = 0;
    for (i = 0; i < 6; i++) {
        g_state.chr_order[i] = 0xFFFF;
        g_state.chr_id[i] = 0xFFFF;
    }
    g_chr_pal_slot[0] = g_chr_pal_slot[1] = 0xFFFFFFFF;
}


// FUNCTION 0x40A620
void trans_out_11(void)
{
    int n;

    buf_clear_show(g_front_buffer);
    fill_buffer(g_back_buffer);
    CLEAR_CHARACTERS()
}

CTX(6, 4, trans_out_13)

CTX(3, 0, trans_out_13)

CTX(9, 6, trans_out_13)

CTX(3, 2, trans_out_13)

CTX(6, 0, trans_out_13)

CTX(12, 8, trans_out_13)

CTX(0, 4, trans_out_13)


// FUNCTION 0x40A670
void trans_out_13(void)
{
    DWORD r;
    int first;
    int draw;
    DWORD x;
    DWORD top;
    int n;
    DWORD t;
    DWORD last;
    DWORD x0;
    int i;
    DWORD start;
    DWORD y0;
    DWORD y;
    int w;

    g_in_transition = 1;
    w = g_state.weather;
    if (w)
        WEATHER_ERASE()
    mem_lock(g_front_buffer);
    rect_set(&g_dirty_rect, 0, 0, 639, 479);
    last = 384;
    start = GetTickCount();
    for (;;) {
        t = GetTickCount() - start;
        if (t >= 700)
            break;
        r = 384 - t * 384 / 700;
        if (last == r)
            continue;
        last = r;
        x0 = sin_half_deg(0) * r >> 15;
        if (x0 >= 320)
            x0 = 320;
        y0 = cos_half_deg(0) * r >> 15;
        top = y0;
        if (y0 >= 240)
            y0 = 240;
        first = 1;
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
                if (first == 1) {
                    if (y0 <= 239) {
                        buf_fill_rect(g_front_buffer, 0, 0, 639, 240 - y0, 0xE4);
                        buf_fill_rect(g_front_buffer, 0, 239 + y0, 639, 479, 0xE4);
                    }
                    first = 0;
                }
                if (x0 <= 320) {
                    buf_fill_rect(g_front_buffer, 0, 240 - y0, 320 - x0, 240 - y, 0xE4);
                    buf_fill_rect(g_front_buffer, 0, 239 + y, 320 - x0, 239 + y0, 0xE4);
                    buf_fill_rect(g_front_buffer, 319 + x0, 240 - y0, 639, 240 - y, 0xE4);
                    buf_fill_rect(g_front_buffer, 319 + x0, 240 + y, 639, 239 + y0, 0xE4);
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
            blit_back_to_front(&g_dirty_rect);
            rect_set(&g_dirty_rect, 320 - top, 240 - top, 320 + top, 240 + top);
        }
    }
    mem_unlock(g_front_buffer);
    buf_clear_show(g_front_buffer);
    fill_buffer(g_back_buffer);
    if (w)
        WEATHER_DRAW(w)
    g_in_transition = 0;
    CLEAR_CHARACTERS()
}


// FUNCTION 0x40AA40
void trans_out_scroll(int dir, int units)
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
                    mov edi, dst
                    mov ecx, part
                    mov eax, 0E4E4E4E4h
                    rep stosd
                    mov esi, src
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
                    mov edx, 480
                    mov ebx, part
                    mov eax, 0E4E4E4E4h
                rowa:
                    push edi
                    mov ecx, ebx
                    rep stosd
                    pop edi
                    add edi, 640
                    dec edx
                    jnz rowa
                    mov edi, dst
                    add edi, off
                    mov esi, src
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
                    mov esi, src
                    add esi, off
                    mov edi, dst
                    mov ecx, 640 * 480 / 4
                    mov eax, part
                    sub ecx, eax
                    rep movsd
                    mov ecx, part
                    mov eax, 0E4E4E4E4h
                    rep stosd
                    popad
                    popfd
                }
                if (w)
                    WEATHER_DRAW(w)
                blit_back_to_front(NULL);
            }
            pump_messages();
        }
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
                    mov esi, src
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
                    mov edx, 480
                    mov ebx, part
                    mov eax, 0E4E4E4E4h
                rowd:
                    push edi
                    mov ecx, ebx
                    rep stosd
                    pop edi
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
        break;
    }
    mem_unlock(g_back_buffer);
    mem_unlock(g_front_buffer);
    buf_clear_show(g_front_buffer);
    fill_buffer(g_back_buffer);
    DrawMenuBar(g_hwnd);
    if (w)
        WEATHER_DRAW(w)
    g_in_transition = 0;
}

CTX(3, 2, trans_out_18)


// FUNCTION 0x40AE30
void trans_out_18(void)
{
    BYTE used[480];
    int i;
    int j;
    BYTE *dst;
    int w;
    int n;
    int off;
    int k;
    DWORD t0;

    g_in_transition = 1;
    w = g_state.weather;
    if (w)
        WEATHER_ERASE()
    memset(used, 0, sizeof(used));
    fill_buffer(g_back_buffer);
    dst = (BYTE *)mem_lock(g_front_buffer) + DIB_PIXELS;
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
                    mov ecx, 160
                    mov eax, 0E4E4E4E4h
                    rep stosd
                    popad
                    popfd
                }
            }
        }
        SHOW_FRONT_THEN_WAIT(w, NULL, t0, 4)
    }
    mem_unlock(g_front_buffer);
    if (w)
        WEATHER_DRAW(w)
    g_in_transition = 0;
    CLEAR_CHARACTERS()
}

CTX(2, 9, trans_out_19)

CTX(9, 4, trans_out_19)

CTX(3, 2, trans_out_19)

CTX(2, 9, trans_out_19)

CTX(8, 0, trans_out_19)

CTX(3, 0, trans_out_19)

CTX(7, 1, trans_out_19)

CTX(0, 5, trans_out_19)


// FUNCTION 0x40B000
void trans_out_19(void)
{
    struct { short y, speed; } column[640];
    BYTE used[640];
    BYTE *dst;
    int i, j, k, n, x, found, active, step, rows, off, pos;
    DWORD t0;

    g_in_transition = 1;
    for (i = 0; i < 640; i++) {
        column[i].y = 0;
        column[i].speed = 1;
    }
    dst = (BYTE *)mem_lock(g_front_buffer) + DIB_PIXELS;
    do {
        random_byte(1);
        t0 = tick();
        active = 0;
        memset(used, 0, sizeof(used));
        for (j = 0; j < 640; j += 80) {
            for (i = 0; i < 40; i++) {
                n = random_byte(2) * 80 / 256;
                found = 0;
                for (k = 0; k < 80; k++) {
                    x = j + n;
                    if (used[x] == 0 && column[x].y < 480) {
                        found = 1;
                        used[x] = 1;
                        step = column[x].speed;
                        column[x].y += step;
                        column[x].speed += random_byte(2) * 4 / 256;
                        rows = 480 - column[x].y;
                        off = step * 640 + x;
                        pos = x;
                        break;
                    }
                    n = (n + 7) % 80;
                }
                if (found == 1) {
                    active = 1;
                    if (rows > 0) {
                        __asm {
                            pushfd
                            pushad
                            cld
                            mov esi, dst
                            mov edi, dst
                            add esi, off
                            add edi, pos
                            mov ecx, rows
                        move:
                            movsb
                            add esi, 639
                            add edi, 639
                            loop move
                            mov al, 0E4h
                            mov ecx, step
                        black1:
                            stosb
                            add edi, 639
                            loop black1
                            popad
                            popfd
                        }
                    } else {
                        __asm {
                            pushfd
                            pushad
                            cld
                            mov edi, dst
                            add edi, pos
                            mov al, 0E4h
                            mov ecx, step
                        black2:
                            stosb
                            add edi, 639
                            loop black2
                            popad
                            popfd
                        }
                    }
                }
            }
        }
        blit_back_to_front(NULL);
        wait_since(t0, 2);
    } while (active);
    mem_unlock(g_front_buffer);
    fill_buffer(g_back_buffer);
    g_in_transition = 0;
    CLEAR_CHARACTERS()
}

CTX(9, 1, blood_drip)

CTX(10, 1, blood_drip)

CTX(3, 4, blood_drip)

CTX(9, 3, blood_drip)

CTX(4, 1, blood_drip)

CTX(0, 9, blood_drip)

// FUNCTION 0x40B230
void blood_drip(int keep_red)
{
    int x;
    int active;
    short edge[33];
    int i;
    int j;
    DWORD t0;
    BYTE *dst;
    int top;
    int n;
    int bottom;
    short pos[17];
    int off;
    int y;
    short speed[17];

    g_in_transition = 1;
    n = g_state.weather;
    if (n)
        WEATHER_ERASE()
    pal_set_entry(&g_pal_cur[0xDC], 255, 0, 0);
    pal_restore();
    dst = (BYTE *)mem_lock(g_front_buffer) + DIB_PIXELS;
    for (i = 0; i < 17; i++)
        speed[i] = 1;
    for (i = 0; i < 17; i++)
        pos[i] = 0;
    do {
        t0 = tick();
        random_byte(1);
        active = 0;
        bottom = 0;
        top = 480;
        for (i = 0; i < 4; i++)
            speed[random_byte(2) * 17 / 256]++;
        for (i = 0; i < 17; i++) {
            y = pos[i];
            if (top > y)
                top = y;
            y += speed[i];
            if (bottom < y)
                bottom = y;
            edge[i * 2] = y;
            pos[i] = y;
        }
        for (i = 0; i < 16; i++)
            edge[i * 2 + 1] = (pos[i] + pos[i + 1]) / 2;
        for (i = 0; i < 32; i++) {
            for (j = 0; j < 20; j++) {
                x = i * 20 + j;
                if (i & 1)
                    y = ((edge[i + 1] - edge[i]) * g_drip_curve[j] >> 16) + edge[i];
                else
                    y = ((edge[i] - edge[i + 1]) * g_drip_curve[19 - j] >> 16) + edge[i + 1];
                if (y < 480)
                    active = 1;
                else
                    y = 479;
                off = (479 - top) * 640 + x;
                __asm {
                    pushfd
                    pushad
                    cld
                    mov edi, dst
                    add edi, off
                    mov ecx, y
                    sub ecx, top
                    inc ecx
                    mov al, 0DCh
                next:
                    stosb
                    sub edi, 641
                    loop next
                    popad
                    popfd
                }
            }
        }
        if (n) {
            WEATHER_DRAW(n)
            blit_back_to_front(NULL);
            WEATHER_ERASE_AGAIN(n)
            wait_since(t0, 2);
        } else {
            rect_set(&g_dirty_rect, 0, top, 639, bottom);
            blit_back_to_front(&g_dirty_rect);
            wait_since(t0, 2);
        }
    } while (active);
    mem_unlock(g_front_buffer);
    if (n)
        WEATHER_DRAW(n)
    g_in_transition = 0;
    if (keep_red == 0) {
        fill_buffer(g_back_buffer);
        pal_fade_to_black(1);
        buf_clear_show(g_front_buffer);
    } else {
        pal_set_entry(&g_pal_cur[0], 255, 0, 0);
        pal_restore();
        screen_fill(0);
        buf_copy(g_back_buffer, g_front_buffer);
        g_state.bg_shown = 0xFD;
        g_state.cg_v = 0xFF;
        g_state.cg_h = 0xFF;
    }
    CLEAR_CHARACTERS()
}


// FUNCTION 0x40B5C0
void trans_out_21(void)
{
    DWORD t0;
    int h;
    int x;
    WORD column[640];
    int off;
    int i;
    short speed[17];
    int j;
    int active;
    short pos[17];
    BYTE *dst;
    int y;
    BYTE *src;
    int n;
    int top;
    short edge[33];
    int g;

    g_in_transition = 1;
    dst = (BYTE *)mem_lock(g_front_buffer);
    src = (BYTE *)mem_lock(g_back_buffer);
    off = 479 * 640 + DIB_PIXELS;
    dst += off;
    src += off;
    for (i = 0; i < 17; i++)
        speed[i] = 1;
    for (i = 0; i < 17; i++)
        pos[i] = 0;
    do {
        t0 = tick();
        random_byte(1);
        active = 0;
        top = 479;
        for (i = 0; i < 16; i++) {
            n = random_byte(2) * 17 / 256;
            speed[n]++;
        }
        for (i = 0; i < 17; i++) {
            y = pos[i];
            if (top > y)
                top = y;
            y += speed[i];
            edge[i * 2] = y;
            pos[i] = y;
        }
        for (i = 0; i < 16; i++)
            edge[i * 2 + 1] = (edge[i * 2 + 2] + edge[i * 2]) / 2;
        x = 0;
        for (i = 0; i < 32; i++) {
            for (j = 0; j < 20; j++) {
                h = ((edge[i] - edge[i + 1]) * g_melt_curve[19 - j] >> 16) + edge[i + 1];
                if (h < 480)
                    active = 1;
                else
                    h = 479;
                column[x++] = h;
            }
            i++;
            for (j = 0; j < 20; j++) {
                g = ((edge[i + 1] - edge[i]) * g_melt_curve[j] >> 16) + edge[i];
                if (g < 480)
                    active = 1;
                else
                    g = 479;
                column[x++] = g;
            }
        }
        off = top * 640;
        __asm {
            pushfd
            pushad
            cld
            mov edi, dst
            sub edi, off
            add edi, 639
            mov esi, src
            add esi, 639
            mov ebx, 640
        next:
            dec ebx
            push esi
            push edi
            movzx ecx, word ptr column[ebx * 2]
            mov edx, ecx
            sub ecx, top
            inc ecx
            mov al, 0E4h
        black:
            stosb
            sub edi, 641
            loop black
            mov ecx, 479
            sub ecx, edx
            jle full
        copy:
            movsb
            sub edi, 641
            sub esi, 641
            loop copy
        full:
            pop edi
            pop esi
            dec edi
            dec esi
            or ebx, ebx
            jz done
            jmp next
        done:
            popad
            popfd
        }
        rect_set(&g_dirty_rect, 0, top, 639, 479);
        blit_back_to_front(&g_dirty_rect);
        wait_since(t0, 2);
    } while (active);
    mem_unlock(g_front_buffer);
    fill_buffer(g_back_buffer);
    buf_clear_show(g_front_buffer);
    g_in_transition = 0;
    CLEAR_CHARACTERS()
}

CTX(1, 8, trans_out_30)


// FUNCTION 0x40B8A0
void trans_out_30(void)
{
    HDC dc;
    int run;
    int start;
    int t;
    int x;
    int n;
    int i;
    int w;
    int y;
    DWORD t0;
    int level;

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
        x = t * 320 / 1200;
        y = t * 240 / 1200;
        level = (1200 - t) * g_pal_steps / 1200;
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
    buf_clear_show(g_front_buffer);
    fill_buffer(g_back_buffer);
    DrawMenuBar(g_hwnd);
    if (w)
        WEATHER_DRAW(w)
    g_in_transition = 0;
    CLEAR_CHARACTERS()
}


// FUNCTION 0x40BC20
void trans_out_fade_slow(void)
{
    int n;

    if (g_disp_state == 1)
        pal_fade_to_black(4);
    else
        pal_fade_dim_to_black(4);
    buf_clear_show(g_front_buffer);
    fill_buffer(g_back_buffer);
    CLEAR_CHARACTERS()
}
