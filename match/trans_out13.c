/* trans_out_13, in a file of its own: the functions ahead of it change its registers */
#include "match.h"
extern WORD g_can_skip;
extern WORD g_bpp;
extern signed char  g_tile_path[120];
extern PALETTEENTRY g_pal_saved[];
extern WORD g_in_transition;
extern WORD g_random_flag;
extern WORD g_auto_skip;
extern WORD g_col_x_show[3];
extern WORD g_fb_height;
extern HWND g_hwnd;
extern PALETTEENTRY g_pal_disp[];
extern int g_melt_curve[20];
extern WORD g_dither4x4[16];
extern WORD g_weather_erase;
extern WORD g_force_fade;
extern WORD g_fb_width;
extern WORD g_client_w;
extern WORD g_client_h;
extern WORD g_col_x_blinds[3];
extern BYTE g_disp_state;
extern WORD g_weather_draw_only;
extern short g_caption_h;
#include "state.h"
extern DWORD g_chr_pal_slot[2];
extern short g_frame_w;
extern BITMAPINFO *g_front_bmi;
extern HPALETTE g_hpal;
extern PALETTEENTRY g_pal_cur[];
extern int g_drip_curve[20];
extern short g_frame_h;
extern signed char  g_tile_path_in[120];
extern WORD g_game_mode;
extern WORD g_window_mode;
extern BYTE *g_front_pixels;
extern WORD g_pal_steps;
extern WORD g_col_x_wipe[3];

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

CTX(8, 0, trans_out_13)

// FUNCTION 0x40A670
void trans_out_13(void)
{
    short t484;
    DWORD t100;
    DWORD x;
    LONG i;
    LONG n;
    DWORD start;
    unsigned last;
    DWORD top;
    int first;
    short unused454;
    DWORD y0;
    int draw;
    DWORD x0;
    int w;
    DWORD r;
    DWORD t;
    unsigned y;

    g_in_transition = 1;
    t484 = g_state.weather;
    w = t484;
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
        x0 = (sin_half_deg(0) * r >> 15);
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
            x = sin_half_deg((DWORD)i) * r >> 15;
            if (x > 320)
                x = 320;
            if (y0 == y)
                x0 = x;
            draw = 0;
            if ((y < y0 && x0 < x && x0 != 0 && y0 != 0) || (180 == i && y < y0 && 0 != x0 && y0 != 0))
                draw = (WORD)1;
            if (draw) {
                if (first == 1) {
                    if (y0 <= 239) {
                        buf_fill_rect(g_front_buffer, 0, 0, 639, 240 - y0, 0xE4);
                        buf_fill_rect(g_front_buffer, 0, y0 + 239, 639, 479, 0xE4);
                    }
                    first = 0;
                }
                if (320 >= x0) {
                    buf_fill_rect(g_front_buffer, 0, 240 - y0, 320 - x0, 240 - y, 0xE4);
                    buf_fill_rect(g_front_buffer, 0, y + 239, 320 - x0, 239 + y0, 0xE4);
                    buf_fill_rect(g_front_buffer, 319 + x0, 240 - y0, 639, 240 - y, 0xE4);
                    buf_fill_rect(g_front_buffer, x0 + 319, 240 + y, 639, 239 + y0, 0xE4);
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
            rect_set(&g_dirty_rect, 320 - top, 240 - top, 320 + top, top + 240);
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
