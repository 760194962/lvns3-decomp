/* Characters fading in: all of them, or one of the three columns */
#include "match.h"
#include "state.h"
extern WORD g_force_fade;
extern WORD g_auto_skip;
extern WORD g_can_skip;
extern WORD g_bpp;
extern WORD g_in_transition;
extern WORD g_weather_erase;
extern WORD g_weather_draw_only;
extern int g_chr_pal_locked[2];
extern int g_chr_pal_slot[2];
extern PALETTEENTRY g_pal_cur[236];
extern WORD g_dither4x4[16];
extern WORD g_col_x_fade[3];

// SYMBOL 0x434C40 g_state
// SYMBOL 0x434890 g_pal_cur
// SYMBOL 0x429FA0 g_dither4x4
// SYMBOL 0x429FC8 g_col_x_fade

void    chr_palette(PALETTEENTRY *dst, int group);
void    pal_copy_range(PALETTEENTRY *dst, PALETTEENTRY *src, int start, int count);
void    pal_apply_filter(BYTE filter, BYTE show);
void    pal_restore(void);
void    weather_redraw(void);
void    blit_back_to_front(RECT *r);
DWORD   tick(void);
void    wait_since(DWORD t0, short n);
void    rect_set(RECT *r, int left, int top, int right, int bottom);
void    show_back(void);
void    show_back_col(BYTE slot);

#define DIB_PIXELS 0x428
#define CHR_PAL (g_pal_cur + 124)
#define SHOW_STEP(n) (g_bpp <= 8 || ((n) & 1))
#define WEATHER_ERASE() { g_weather_erase = 1; weather_redraw(); }
#define WEATHER_DRAW(w) { g_weather_draw_only = 1; g_state.weather = w; weather_redraw(); }
#define WEATHER_ERASE_AGAIN(w) { g_weather_erase = 1; g_state.weather = w; weather_redraw(); }

/* Old and new colours of one pair of characters; mix is set when they differ */
#define FADE_COLOURS(k)                                                     \
    if (g_chr_pal_locked[k] != -1) {                                        \
        chr_palette(from + k * 48, g_chr_pal_locked[k] / 256);              \
        if (g_chr_pal_slot[k] != -1 && g_chr_pal_slot[k] != g_chr_pal_locked[k]) { \
            chr_palette(to + k * 48, g_chr_pal_slot[k] / 256);              \
            mix = 1;                                                        \
        } else {                                                            \
            chr_palette(to + k * 48, g_chr_pal_locked[k] / 256);            \
        }                                                                   \
    } else if (g_chr_pal_slot[k] != -1) {                                   \
        i = g_chr_pal_slot[k] / 256;                                        \
        chr_palette(from + k * 48, i);                                      \
        chr_palette(to + k * 48, i);                                        \
        pal_copy_range(CHR_PAL, from, k * 48, 48);                          \
    }


// FUNCTION 0x4193A0
void chr_fade_a(int delay)
{
    PALETTEENTRY to[96], from[96];
    BYTE *dst, *src, *dst2, *src2;
    DWORD t0;
    int   mix, w, n, i, off;

    if (g_skip == 1 || g_force_fade == 1 || (g_auto_skip == 1 && g_can_skip == 1)) {
        pal_restore();
        show_back();
        return;
    }
    if (g_bpp > 8)
        delay *= 2;
    g_in_transition = 1;
    w = g_state.weather;
    if (w)
        WEATHER_ERASE()
    dst = (BYTE *)mem_lock(g_front_buffer) + DIB_PIXELS;
    src = (BYTE *)mem_lock(g_back_buffer) + DIB_PIXELS;
    mix = 0;
    FADE_COLOURS(0)
    FADE_COLOURS(1)
    if (!mix) {
        if (g_state.color_filter)
            pal_apply_filter(g_state.color_filter, 0);
        pal_restore();
    }
    t0 = GetTickCount();
    for (n = 0; n < 16; n++) {
        t0 = GetTickCount();
        off = g_dither4x4[n];
        dst2 = dst + off;
        src2 = src + off;
        __asm {
            pushfd
            pushad
            cld
            mov     edi, dst2
            mov     esi, src2
            mov     ebx, 120
        yy:
            mov     ecx, 160
        xx:
            movsb
            add     edi, 3
            add     esi, 3
            loop    xx
            add     edi, 640 * 4 - 640
            add     esi, 640 * 4 - 640
            dec     ebx
            jnz     yy
            popad
            popfd
        }
        if (w)
            WEATHER_DRAW(w)
        if (SHOW_STEP(n)) {
            if (mix) {
                for (i = 0; i < 96; i++) {
                    CHR_PAL[i].peRed = (from[i].peRed * (15 - n) + to[i].peRed * n) / 15;
                    CHR_PAL[i].peGreen = (from[i].peGreen * (15 - n) + to[i].peGreen * n) / 15;
                    CHR_PAL[i].peBlue = (from[i].peBlue * (15 - n) + to[i].peBlue * n) / 15;
                }
                pal_restore();
                if (g_bpp <= 8)
                    blit_back_to_front(NULL);
            } else {
                blit_back_to_front(NULL);
            }
        }
        if (w)
            WEATHER_ERASE_AGAIN(w)
        if (SHOW_STEP(n))
            wait_since(t0, delay);
    }
    mem_unlock(g_front_buffer);
    mem_unlock(g_back_buffer);
    if (w)
        WEATHER_DRAW(w)
    g_in_transition = 0;
}

CTX(5, 3, chr_fade_b)


// FUNCTION 0x419820
void chr_fade_b(BYTE slot, int delay)
{
    PALETTEENTRY from[96], to[96];
    BYTE *dst, *src, *dst2, *src2;
    DWORD t0;
    WORD *left;
    int   mix, w, n, i, off;

    if (g_skip == 1 || g_force_fade == 1 || (g_auto_skip == 1 && g_can_skip == 1)) {
        pal_restore();
        show_back_col(slot);
        return;
    }
    if (g_bpp > 8)
        delay *= 2;
    g_in_transition = 1;
    w = g_state.weather;
    if (w)
        WEATHER_ERASE()
    dst = (BYTE *)mem_lock(g_front_buffer) + DIB_PIXELS;
    src = (BYTE *)mem_lock(g_back_buffer) + DIB_PIXELS;
    mix = 0;
    FADE_COLOURS(0)
    FADE_COLOURS(1)
    if (!mix) {
        if (g_state.color_filter)
            pal_apply_filter(g_state.color_filter, 0);
        pal_restore();
    }
    left = &g_col_x_fade[slot % 3];
    for (n = 0; n < 16; n++) {
        t0 = tick();
        off = g_dither4x4[n] + *left;
        dst2 = dst + off;
        src2 = src + off;
        __asm {
            pushfd
            pushad
            cld
            mov     edi, dst2
            mov     esi, src2
            mov     ebx, 120
        yy:
            mov     ecx, 80
        xx:
            movsb
            add     edi, 3
            add     esi, 3
            loop    xx
            add     edi, 640 * 4 - 320
            add     esi, 640 * 4 - 320
            dec     ebx
            jnz     yy
            popad
            popfd
        }
        if (w)
            WEATHER_DRAW(w)
        if (SHOW_STEP(n)) {
            rect_set(&g_dirty_rect, *left, 0, *left + 320, 480);
            if (mix) {
                for (i = 0; i < 96; i++) {
                    CHR_PAL[i].peRed = (to[i].peRed * n + from[i].peRed * (15 - n)) / 15;
                    CHR_PAL[i].peGreen = (to[i].peGreen * n + from[i].peGreen * (15 - n)) / 15;
                    CHR_PAL[i].peBlue = (to[i].peBlue * n + from[i].peBlue * (15 - n)) / 15;
                }
                pal_restore();
                if (g_bpp <= 8) {
                    if (w)
                        blit_back_to_front(NULL);
                    else
                        blit_back_to_front(&g_dirty_rect);
                }
            } else {
                if (w)
                    blit_back_to_front(NULL);
                else
                    blit_back_to_front(&g_dirty_rect);
            }
        }
        if (w)
            WEATHER_ERASE_AGAIN(w)
        if (SHOW_STEP(n))
            wait_since(t0, delay);
    }
    mem_unlock(g_front_buffer);
    mem_unlock(g_back_buffer);
    if (w)
        WEATHER_DRAW(w)
    g_in_transition = 0;
}
