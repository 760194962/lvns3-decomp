/* Screen transitions (0x408EE0-0x40BC20 out, 0x4191A0 & 0x41A180-0x41C9A0 in).
 *
 * Hand-cleaned from src/auto/.
 * Buffers are 640x480 8-bit bottom-up DIBs kept in GlobalAlloc handles: pixels
 * start at +LVNS3_DIB_PIXELS (0x428). Palette index 0xE4 is black.
 * Most stepped effects pace frames with wait_since(t0, n) (n x 10 ms) and on
 * desktops > 8 bpp (g_bpp > 8) display every second step without waiting on
 * hidden steps. Out transitions clear g_chr_order/g_chr_id and palette banks
 * on completion via trans_out_cleanup().
 */
#include "lvns3.h"

extern const WORD  g_dither4x4[16];          /* 0x429FA0 byte offsets inside 4x4 cell */
extern const BYTE  g_tile_path[60][2];       /* 0x4274E8 16x16 spiral corner vertices (out 1) */
extern const signed char g_tile_path_in[60][2]; /* 0x429FD8 same for in 1, walked from the end */
extern const int   g_melt_curve[20];         /* 0x4275B0..0x4275FC wavy curtain table (out 21) */
extern DWORD       g_chr_pal_slot[2];        /* 0x43BE28 */
extern WORD        g_weather_erase;          /* 0x43B652 */
extern WORD        g_weather_draw_only;      /* 0x43CA08 */
extern BITMAPINFO *g_front_bmi;              /* 0x43C62C */
extern short       g_frame_h;                /* 0x43B640 SM_CYFIXEDFRAME */
extern short       g_frame_w;                /* 0x43B642 SM_CXFIXEDFRAME */
extern short       g_caption_h;              /* 0x43BE90 SM_CYCAPTION */

/* Cross-module prototypes */
void    rect_set(RECT *r, int l, int t, int ri, int b);                   /* 0x403A70 */
void    rect_expand(RECT *r, int l, int t, int ri, int b);                /* 0x403A90 */
void    buf_fill_rect(HGLOBAL h, int x0, int y0, int x1, int y1, WORD c); /* 0x403B60 */
void    buf_clear_show(HGLOBAL h);                                        /* 0x403C40 */
void    fill_buffer(HGLOBAL h);                                           /* 0x403CB0 */
void    buf_copy(HGLOBAL dst, HGLOBAL src);                               /* 0x403D00 */
void    blit_back_to_front(RECT *dirty);                                  /* 0x404190 */
void    blood_drip(int keep_red);                                         /* 0x40B230 */
void    pal_crossfade(PALETTEENTRY *from, PALETTEENTRY *to, int units);   /* 0x40E790 */
void    pal_fade_dim_to_black(int units);                                 /* 0x40EC20 */
void    pal_scale_all(short scale, short white);                          /* 0x40F360 */
void    pal_fade_from_black(short units);                                 /* 0x40F550 */
void    pal_fade_to_black(short units);                                   /* 0x40F6C0 */
void    pal_restore(void);                                                /* 0x40FB30 */
void    pal_set_black(void);                                              /* 0x40FB80 */
void    pal_save(void);                                                   /* 0x40FBE0 */
void    weather_redraw(void);                                             /* 0x4165D0 */
void    show_back(void);                                                  /* 0x418BB0 */
void    chr_blinds_all(void);                                             /* 0x419D10 */
short   sin_half_deg(WORD half_deg);                                      /* 0x41CAA0 */
short   cos_half_deg(WORD half_deg);                                      /* 0x41CB00 */

#define DIB_PIX(h) ((BYTE *)mem_lock(h) + LVNS3_DIB_PIXELS)

/* Common cleanup at the end of every out transition: clear character slots & palette banks. */
static void trans_out_clear_chrs(void)
{
    int i;
    for (i = 0; i < 6; i++) {
        g_chr_order[i] = 0xFFFF;
        g_chr_id[i] = 0xFFFF;
    }
    g_chr_pal_slot[0] = 0xFFFFFFFF;
    g_chr_pal_slot[1] = 0xFFFFFFFF;
}

static BYTE weather_suspend(void)
{
    BYTE w = g_weather;
    if (w) {
        g_weather_erase = 1;
        weather_redraw();
    }
    return w;
}

static void weather_resume(BYTE w)
{
    if (w) {
        g_weather_draw_only = 1;
        g_weather = w;
        weather_redraw();
    }
}

static void blit_step(BYTE saved_weather, RECT *dirty)
{
    if (saved_weather) {
        g_weather_draw_only = 1;
        g_weather = saved_weather;
        weather_redraw();
        blit_back_to_front(NULL);
        g_weather_erase = 1;
        g_weather = saved_weather;
        weather_redraw();
    } else {
        blit_back_to_front(dirty);
    }
}

/* ---- 0 / 11 / 31: fades & instant ---------------------------------------- */

/* 0x409110: out 0 / 12 / 22-29: fade to black (1 unit = 800 ms), then clear. */
void trans_out_fade(void)
{
    if (g_disp_state == DISP_NORMAL)
        pal_fade_to_black(1);
    else
        pal_fade_dim_to_black(1);
    buf_clear_show(g_front_buffer);
    fill_buffer(g_back_buffer);
    trans_out_clear_chrs();
}

/* 0x40BC20: out 31: slow fade to black (4 units = 3200 ms), then clear. */
void trans_out_fade_slow(void)
{
    if (g_disp_state == DISP_NORMAL)
        pal_fade_to_black(4);
    else
        pal_fade_dim_to_black(4);
    buf_clear_show(g_front_buffer);
    fill_buffer(g_back_buffer);
    trans_out_clear_chrs();
}

/* 0x40A620: out 11: clear both buffers at once. */
void trans_out_11(void)
{
    buf_clear_show(g_front_buffer);
    fill_buffer(g_back_buffer);
    trans_out_clear_chrs();
}

/* 0x41A370: in 0 / 19-21: black, copy back to front, fade from black (800 ms). */
void trans_in_fade(void)
{
    pal_set_black();
    show_back();
    pump_messages();
    pal_fade_from_black(1);
}

/* 0x41B8A0: in 11: restore palette and copy back to front at once. */
void trans_in_11(void)
{
    pal_restore();
    buf_copy(g_front_buffer, g_back_buffer);
    blit_back_to_front(NULL);
}

/* 0x41C9A0: in 31: black, copy back to front, slow fade from black (4 units = 3200 ms). */
void trans_in_31(void)
{
    pal_set_black();
    buf_copy(g_front_buffer, g_back_buffer);
    blit_back_to_front(NULL);
    pump_messages();
    pal_fade_from_black(4);
}

/* ---- 1 & 2: 16x16 tile wipes (40x30 = 1200 tiles) ------------------------ */

static void copy_tile16(BYTE *dst, const BYTE *src, int tx, int ty)
{
    int r;
    int off = (LVNS3_HEIGHT - 1 - ty * 16) * LVNS3_WIDTH + tx * 16;
    for (r = 0; r < 16; r++, off -= LVNS3_WIDTH) {
        if (src) memcpy(dst + off, src + off, 16);
        else     memset(dst + off, PAL_TEXT_BLACK, 16);
    }
}

/* 0x409180 (out=1) / 0x41A390 (out=0): 16x16 tiles along a 60-vertex spiral.
 * Out walks 0x4274E8 inward from the top-left corner. In walks 0x429FD8 from its last vertex,
 * so it opens outward from the centre and stops at (-1,0) once (0,0) is drawn. Each leg stops
 * short of its end vertex; both walks still cover all 1200 tiles. */
static void trans_tiles_path(int out)
{
    BYTE *dst, *src;
    BYTE w;
    int i, cx, cy, batch = 0;
    DWORD t0;

    g_in_transition = 1;
    w = weather_suspend();
    if (!out) pal_restore();
    dst = DIB_PIX(g_front_buffer);
    src = out ? NULL : DIB_PIX(g_back_buffer);

    cx = out ? g_tile_path[0][0] : g_tile_path_in[59][0];
    cy = out ? g_tile_path[0][1] : g_tile_path_in[59][1];
    t0 = tick();
    rect_set(&g_dirty_rect, LVNS3_WIDTH, LVNS3_HEIGHT, 0, 0);
    for (i = 1; i < 60; i++) {
        int tx = out ? g_tile_path[i][0] : g_tile_path_in[59 - i][0];
        int ty = out ? g_tile_path[i][1] : g_tile_path_in[59 - i][1];
        while (cx != tx || cy != ty) {
            copy_tile16(dst, src, cx, cy);
            rect_expand(&g_dirty_rect, cx * 16, cy * 16, cx * 16 + 16, cy * 16 + 16);
            if (!(++batch & 7)) {
                if (out) {
                    blit_step(w, &g_dirty_rect);
                    wait_since(t0, 2);
                    t0 = tick();
                } else { /* here the blit counts towards the next step's time */
                    wait_since(t0, 2);
                    t0 = tick();
                    blit_step(w, &g_dirty_rect);
                }
                rect_set(&g_dirty_rect, LVNS3_WIDTH, LVNS3_HEIGHT, 0, 0);
            }
            if (cx < tx)      cx++;
            else if (cx > tx) cx--;
            else if (cy < ty) cy++;
            else if (cy > ty) cy--;
        }
    }
    blit_back_to_front(NULL);
    mem_unlock(g_front_buffer);
    if (!out) mem_unlock(g_back_buffer);
    else      fill_buffer(g_back_buffer);
    weather_resume(w);
    g_in_transition = 0;
    if (out) trans_out_clear_chrs();
}

void trans_out_1(void) { trans_tiles_path(1); } /* 0x409180 */
void trans_in_1(void)  { trans_tiles_path(0); } /* 0x41A390 */

/* 0x409690 (out=1) / 0x41A8F0 (out=0): random 16x16 tiles (40x30 grid). */
static void trans_tiles_random(int out)
{
    BYTE used[1200];
    BYTE *dst, *src;
    BYTE w;
    int i;
    DWORD t0;

    memset(used, 0, sizeof used);
    g_in_transition = 1;
    w = weather_suspend();
    if (!out) pal_restore();
    dst = DIB_PIX(g_front_buffer);
    src = out ? NULL : DIB_PIX(g_back_buffer);
    random_byte(1);

    t0 = tick();
    rect_set(&g_dirty_rect, LVNS3_WIDTH, LVNS3_HEIGHT, 0, 0);
    for (i = 0; i < 1200; i++) {
        int tx, ty, idx;
        random_byte(2);
        tx = (random_byte(2) * 40) >> 8;
        ty = (random_byte(2) * 30) >> 8;
        idx = ty * 40 + tx;
        while (used[idx])
            idx = (idx + 1) % 1200;
        used[idx] = 1;
        tx = idx % 40;
        ty = idx / 40;
        copy_tile16(dst, src, tx, ty);
        rect_expand(&g_dirty_rect, tx * 16, ty * 16, tx * 16 + 16, ty * 16 + 16);
        if (!(i & 31)) {
            if (out) {
                blit_step(w, &g_dirty_rect);
                wait_since(t0, 1);
                t0 = tick();
            } else {
                wait_since(t0, 1);
                t0 = tick();
                blit_step(w, &g_dirty_rect);
            }
            rect_set(&g_dirty_rect, LVNS3_WIDTH, LVNS3_HEIGHT, 0, 0);
        }
    }
    blit_back_to_front(NULL);
    mem_unlock(g_front_buffer);
    if (!out) mem_unlock(g_back_buffer);
    else      fill_buffer(g_back_buffer);
    weather_resume(w);
    g_in_transition = 0;
    if (out) trans_out_clear_chrs();
}

void trans_out_2(void) { trans_tiles_random(1); } /* 0x409690 */
void trans_in_2(void)  { trans_tiles_random(0); } /* 0x41A8F0 */

/* ---- 3 & 4: diamonds in 32x32 cells (20x15 cells) ------------------------ */

static void diamond_ring(BYTE *dst, const BYTE *src, int k, int col0, int ncol)
{
    signed char dl, dh;
    int i, j;
#define DRAW_CELLS()                                                           \
    for (i = 0; i < 15; i++)                                                   \
        for (j = col0; j < col0 + ncol; j++) {                                 \
            int o = (16 + 32 * i + dh) * 640 + 16 + 32 * j + dl;               \
            dst[o] = src ? src[o] : PAL_TEXT_BLACK;                            \
        }
    if (k == 0) { dl = 0; dh = 0; DRAW_CELLS(); return; }
    dl = (signed char)k; dh = 0;
    do { if (dl < 16 && dh < 16)   DRAW_CELLS(); dh++; dl--; } while (dl != 0);
    do { if (dl >= -16 && dh < 16) DRAW_CELLS(); dl--; dh--; } while (dh != 0);
    do { if (dl >= -16 && dh >= -16) DRAW_CELLS(); dh--; dl++; } while (dl != 0);
    do { if (dl < 16 && dh >= -16) DRAW_CELLS(); dl++; dh++; } while (dh != 0);
#undef DRAW_CELLS
}

static void trans_diamonds(int out)
{
    BYTE *dst, *src;
    BYTE w;
    int k;

    g_in_transition = 1;
    w = weather_suspend();
    if (!out) pal_restore();
    dst = DIB_PIX(g_front_buffer);
    src = out ? NULL : DIB_PIX(g_back_buffer);
    for (k = 0; k <= 32; k++) {
        DWORD t0 = tick();
        diamond_ring(dst, src, k, 0, 20);
        if (g_bpp > 8 && (k & 1)) continue;
        blit_step(w, NULL);
        wait_since(t0, 3);
    }
    mem_unlock(g_front_buffer);
    if (!out) mem_unlock(g_back_buffer);
    else      fill_buffer(g_back_buffer);
    weather_resume(w);
    g_in_transition = 0;
    if (out) trans_out_clear_chrs();
}

void trans_out_3(void) { trans_diamonds(1); } /* 0x409930 */
void trans_in_3(void)  { trans_diamonds(0); } /* 0x41ABB0 */

static void trans_diamond_sweep(int out)
{
    BYTE *dst, *src;
    BYTE w;
    int s, c;

    g_in_transition = 1;
    w = weather_suspend();
    if (!out) pal_restore();
    dst = DIB_PIX(g_front_buffer);
    src = out ? NULL : DIB_PIX(g_back_buffer);
    for (s = 0; s < 52; s++) {
        DWORD t0 = tick();
        for (c = 0; c < 20; c++)
            if (s - c >= 0)
                diamond_ring(dst, src, s - c, c, 1);
        if (g_bpp > 8 && !(s & 1)) continue;
        blit_step(w, NULL);
        wait_since(t0, 3);
    }
    mem_unlock(g_front_buffer);
    if (!out) mem_unlock(g_back_buffer);
    else      fill_buffer(g_back_buffer);
    weather_resume(w);
    g_in_transition = 0;
    if (out) trans_out_clear_chrs();
}

void trans_out_4(void) { trans_diamond_sweep(1); } /* 0x409BD0 */
void trans_in_4(void)  { trans_diamond_sweep(0); } /* 0x41AEB0 */

/* ---- 5 / 12: 4x4 ordered dither ------------------------------------------ */

/* 0x4191A0: 16-pass 4x4 ordered dither from g_back_buffer to g_front_buffer. */
void trans_in_dither(void)
{
    BYTE *dst, *src;
    BYTE w;
    int pass, wait_n;

    if (g_skip == 1 || g_force_fade == 1 || (g_auto_skip == 1 && g_can_skip == 1)) {
        show_back();
        return;
    }
    wait_n = (g_bpp > 8) ? 8 : 4;
    g_in_transition = 1;
    w = weather_suspend();
    dst = DIB_PIX(g_front_buffer);
    src = DIB_PIX(g_back_buffer);

    for (pass = 0; pass < 16; pass++) {
        DWORD t0 = tick();
        BYTE *d = dst + g_dither4x4[pass];
        const BYTE *s = src + g_dither4x4[pass];
        int row, col;
        for (row = 0; row < 120; row++, d += 1920, s += 1920)
            for (col = 0; col < 160; col++, d += 4, s += 4)
                *d = *s;
        if (g_bpp > 8 && !(pass & 1))
            continue;
        blit_step(w, NULL);
        wait_since(t0, wait_n);
        if (FADE_CUT())
            break;
    }
    mem_unlock(g_front_buffer);
    mem_unlock(g_back_buffer);
    weather_resume(w);
    g_in_transition = 0;
}

void trans_out_5(void) { fill_buffer(g_back_buffer); trans_in_dither(); trans_out_clear_chrs(); } /* 0x409E40 */
void trans_in_5(void)  { pal_restore(); trans_in_dither(); }                                      /* 0x41B170 */
void trans_in_12(void) { pal_restore(); trans_in_dither(); }                                      /* 0x41B8D0 */

/* ---- 6 & 7: horizontal & vertical blinds --------------------------------- */

void trans_out_6(void) { fill_buffer(g_back_buffer); chr_blinds_all(); trans_out_clear_chrs(); } /* 0x409E80 */
void trans_in_6(void)  { pal_restore(); chr_blinds_all(); }                                      /* 0x41B180 */

/* 0x409EC0 (out=1) / 0x41B190 (out=0): 56-step vertical blinds (16 columns per step). */
static void trans_vblinds(int out)
{
    BYTE *dst, *src;
    BYTE w;
    int step, k, y;

    g_in_transition = 1;
    w = weather_suspend();
    if (!out) pal_restore();
    dst = DIB_PIX(g_front_buffer);
    src = out ? NULL : DIB_PIX(g_back_buffer);

    for (step = 0; step < 56; step++) {
        DWORD t0 = tick();
        int x = step * 16;
        rect_set(&g_dirty_rect, LVNS3_WIDTH, LVNS3_HEIGHT, 0, 0);
        for (k = 0; k < 16; k++, x -= 15) {
            if (x >= 0 && x < LVNS3_WIDTH) {
                for (y = 0; y < LVNS3_HEIGHT; y++)
                    dst[y * LVNS3_WIDTH + x] = src ? src[y * LVNS3_WIDTH + x] : PAL_TEXT_BLACK;
                rect_expand(&g_dirty_rect, x, 0, x + 1, LVNS3_HEIGHT);
            }
        }
        blit_step(w, &g_dirty_rect);
        wait_since(t0, 2);
    }
    mem_unlock(g_front_buffer);
    if (!out) mem_unlock(g_back_buffer);
    else { buf_clear_show(g_front_buffer); fill_buffer(g_back_buffer); }
    weather_resume(w);
    g_in_transition = 0;
    if (out) trans_out_clear_chrs();
}

void trans_out_7(void) { trans_vblinds(1); } /* 0x409EC0 */
void trans_in_7(void)  { trans_vblinds(0); } /* 0x41B190 */

/* ---- 8: dithered left-to-right wipe -------------------------------------- */

/* 0x40A090 (out=1) / 0x41B350 (out=0): 56-step 16-px banded 4x4 dithered wipe. */
static void trans_wipe_left(int out)
{
    BYTE *dst, *src;
    BYTE w;
    int step, i, r;

    g_in_transition = 1;
    w = weather_suspend();
    if (!out) pal_restore();
    dst = DIB_PIX(g_front_buffer);
    src = out ? NULL : DIB_PIX(g_back_buffer);

    for (step = 0; step < 56; step++) {
        DWORD t0 = tick();
        int x = step * 16;
        rect_set(&g_dirty_rect, LVNS3_WIDTH, LVNS3_HEIGHT, 0, 0);
        for (i = 0; i < 16; i++, x -= 16) {
            if (x >= 0 && x < LVNS3_WIDTH) {
                int off = x + g_dither4x4[i];
                for (r = 0; r < 120; r++, off += 2560) {
                    int c;
                    for (c = 0; c < 16; c += 4)
                        dst[off + c] = src ? src[off + c] : PAL_TEXT_BLACK;
                }
                rect_expand(&g_dirty_rect, x, 0, x + 16, LVNS3_HEIGHT);
            }
        }
        blit_step(w, &g_dirty_rect);
        wait_since(t0, 2);
    }
    mem_unlock(g_front_buffer);
    if (!out) mem_unlock(g_back_buffer);
    else      fill_buffer(g_back_buffer);
    weather_resume(w);
    g_in_transition = 0;
    if (out) trans_out_clear_chrs();
}

void trans_out_8(void) { trans_wipe_left(1); } /* 0x40A090 */
void trans_in_8(void)  { trans_wipe_left(0); } /* 0x41B350 */

/* ---- 9: vertical squeeze shutter ----------------------------------------- */

static void squeeze_rows(BYTE *dst, const BYTE *src, int level)
{
    int h = level * LVNS3_HEIGHT / 16;
    int top = (LVNS3_HEIGHT - h) / 2;
    int bot = LVNS3_HEIGHT - h - top;
    int r;

    memset(dst, PAL_TEXT_BLACK, (size_t)(top * LVNS3_WIDTH));
    dst += top * LVNS3_WIDTH;
    for (r = 0; r < h; r++, dst += LVNS3_WIDTH)
        memcpy(dst, src + (LVNS3_HEIGHT * r / h) * LVNS3_WIDTH, LVNS3_WIDTH);
    memset(dst, PAL_TEXT_BLACK, (size_t)(bot * LVNS3_WIDTH));
}

/* 0x41B550: open from the horizontal centre line over 200 ms. */
void trans_in_9(void)
{
    BYTE *dst, *src;
    BYTE w;
    DWORD start;
    int running = 1, last = 0;

    g_in_transition = 1;
    w = weather_suspend();
    pal_restore();
    dst = DIB_PIX(g_front_buffer);
    src = DIB_PIX(g_back_buffer);
    start = GetTickCount();
    while (running) {
        DWORD e = GetTickCount() - start;
        int level;
        if (e >= 200) { e = 200; running = 0; }
        level = (int)(e * 16 / 200);
        if (level != last) {
            last = level;
            squeeze_rows(dst, src, level);
            blit_step(w, NULL);
        }
    }
    mem_unlock(g_front_buffer);
    mem_unlock(g_back_buffer);
    weather_resume(w);
    g_in_transition = 0;
}

/* 0x40A280: squeeze back buffer shut to black over 300 ms. */
void trans_out_9(void)
{
    BYTE *dst, *src;
    BYTE w;
    DWORD start;
    int running = 1, last = 16;

    g_in_transition = 1;
    w = weather_suspend();
    pal_restore();
    dst = DIB_PIX(g_front_buffer);
    src = DIB_PIX(g_back_buffer);
    start = GetTickCount();
    while (running) {
        DWORD e = GetTickCount() - start;
        int level;
        if (e >= 300) { e = 300; running = 0; }
        level = (int)((300 - e) * 16 / 300);
        if (level != last) {
            last = level;
            squeeze_rows(dst, src, level);
            blit_step(w, NULL);
        }
    }
    mem_unlock(g_front_buffer);
    mem_unlock(g_back_buffer);
    weather_resume(w);
    g_in_transition = 0;
    trans_out_clear_chrs();
}

/* ---- 10: every 16th column ----------------------------------------------- */

static void trans_col16(int out)
{
    BYTE *dst, *src;
    BYTE w;
    int k, i;

    g_in_transition = 1;
    w = weather_suspend();
    pal_restore();
    dst = DIB_PIX(g_front_buffer);
    src = out ? NULL : DIB_PIX(g_back_buffer);
    for (k = 0; k < 16; k++) {
        DWORD t0 = tick();
        for (i = k; i < LVNS3_WIDTH * LVNS3_HEIGHT; i += 16)
            dst[i] = src ? src[i] : PAL_TEXT_BLACK;
        if (g_bpp > 8 && !(k & 1)) continue;
        blit_step(w, NULL);
        wait_since(t0, 4);
        if (FADE_CUT())
            break;
    }
    mem_unlock(g_front_buffer);
    if (!out) mem_unlock(g_back_buffer);
    else      fill_buffer(g_back_buffer);
    weather_resume(w);
    g_in_transition = 0;
    if (out) trans_out_clear_chrs();
}

void trans_out_10(void) { trans_col16(1); } /* 0x40A490 */
void trans_in_10(void)  { trans_col16(0); } /* 0x41B730 */

/* ---- 13: circular iris out / in (700 ms, radius 0..384) ------------------ */

/* 0x40A670: shrinking circular iris to black over 700 ms. */
void trans_out_13(void)
{
    BYTE w;
    DWORD start;
    int prev_r = 384;

    g_in_transition = 1;
    w = weather_suspend();
    mem_lock(g_front_buffer);
    rect_set(&g_dirty_rect, 0, 0, 639, 479);
    start = GetTickCount();

    for (;;) {
        DWORD el = GetTickCount() - start;
        int r, px, py, max_y, j, first = 1;
        if (el >= 700)
            break;
        r = 384 - (int)(el * 384 / 700);
        if (r == prev_r) continue;
        prev_r = r;

        px = (r * sin_half_deg(0)) >> 15; if (px >= 320) px = 320;
        py = (r * cos_half_deg(0)) >> 15; max_y = py; if (py >= 240) py = 240;
        for (j = 1; j <= 180; j++) {
            int ny = (r * cos_half_deg((WORD)j)) >> 15; if (ny > 240) ny = 240;
            int nx = (r * sin_half_deg((WORD)j)) >> 15; if (nx > 320) nx = 320;
            if (ny == py) px = nx;
            if ((ny < py && nx > px && px && py) || (j == 180 && ny < py && px && py)) {
                if (first) {
                    if (py <= 239) {
                        buf_fill_rect(g_front_buffer, 0, 0, 639, 240 - py, PAL_TEXT_BLACK);
                        buf_fill_rect(g_front_buffer, 0, 239 + py, 639, 479, PAL_TEXT_BLACK);
                    }
                    first = 0;
                }
                if (px <= 320) {
                    buf_fill_rect(g_front_buffer, 0,        240 - py, 320 - px, 240 - ny, PAL_TEXT_BLACK);
                    buf_fill_rect(g_front_buffer, 0,        239 + ny, 320 - px, 239 + py, PAL_TEXT_BLACK);
                    buf_fill_rect(g_front_buffer, 319 + px, 240 - py, 639,      240 - ny, PAL_TEXT_BLACK);
                    buf_fill_rect(g_front_buffer, 319 + px, 240 + ny, 639,      239 + py, PAL_TEXT_BLACK);
                }
                px = nx; py = ny;
            }
        }
        blit_step(w, &g_dirty_rect);
        if (!w) rect_set(&g_dirty_rect, 320 - max_y, 240 - max_y, 320 + max_y, 240 + max_y);
    }

    mem_unlock(g_front_buffer);
    buf_clear_show(g_front_buffer);
    fill_buffer(g_back_buffer);
    weather_resume(w);
    g_in_transition = 0;
    trans_out_clear_chrs();
}

/* 0x41B8E0: expanding circular iris from centre over 700 ms. */
void trans_in_13(void)
{
    BYTE *dst, *src;
    BYTE w;
    DWORD start;
    int running = 1, prev_r = 0;

    g_in_transition = 1;
    w = weather_suspend();
    pal_restore();
    dst = DIB_PIX(g_front_buffer);
    src = DIB_PIX(g_back_buffer);
    start = GetTickCount();

    while (running) {
        DWORD el = GetTickCount() - start;
        int r, px, py, max_y, j;
        if (el >= 700) { el = 700; running = 0; }
        r = (int)(el * 384 / 700);
        if (r == prev_r) continue;
        prev_r = r;

        px = (r * sin_half_deg(0)) >> 15; if (px > 320) px = 320;
        py = (r * cos_half_deg(0)) >> 15; max_y = py; if (py > 240) py = 240;
        for (j = 1; j <= 180; j++) {
            int ny = (r * cos_half_deg((WORD)j)) >> 15; if (ny > 240) ny = 240;
            int nx = (r * sin_half_deg((WORD)j)) >> 15; if (nx > 320) nx = 320;
            if (ny == py) px = nx;
            if ((ny < py && nx > px && px && py) || (j == 180 && ny < py && px && py)) {
                int y, span = px * 2, rows = py - ny;
                int off_lo = (240 - py) * LVNS3_WIDTH + (320 - px);
                int off_hi = (240 + ny) * LVNS3_WIDTH + (320 - px);
                for (y = 0; y < rows; y++) {
                    memcpy(dst + off_lo + y * LVNS3_WIDTH, src + off_lo + y * LVNS3_WIDTH, (size_t)span);
                    memcpy(dst + off_hi + y * LVNS3_WIDTH, src + off_hi + y * LVNS3_WIDTH, (size_t)span);
                }
                px = nx; py = ny;
            }
        }
        rect_set(&g_dirty_rect, 320 - max_y, 240 - max_y, 320 + max_y, 240 + max_y);
        blit_step(w, &g_dirty_rect);
    }

    mem_unlock(g_back_buffer);
    mem_unlock(g_front_buffer);
    weather_resume(w);
    g_in_transition = 0;
    show_back();
}

/* ---- 14-17 & 22-29: directional scroll, slide, and push ------------------ */

/* 0x40AA40: out 14-17: scroll front buffer off to black (dir 0=down, 1=right, 2=up, 3=left). */
void trans_out_scroll(int dir, int units)
{
    BYTE *front, *back;
    BYTE w;
    DWORD dur = (DWORD)units * 500, start;

    pal_restore();
    g_in_transition = 1;
    w = weather_suspend();
    front = DIB_PIX(g_front_buffer);
    back  = DIB_PIX(g_back_buffer);
    start = GetTickCount();

    for (;;) {
        DWORD el = GetTickCount() - start;
        int d, y;
        if (el >= dur) break;
        if (dir == 0 || dir == 2) {
            d = (int)(el * LVNS3_HEIGHT / dur);
            if (d > 0) {
                DWORD b = (DWORD)d * LVNS3_WIDTH, rem = LVNS3_WIDTH * LVNS3_HEIGHT - b;
                if (dir == 0) { memset(front, PAL_TEXT_BLACK, b); memcpy(front + b, back, rem); }
                else          { memcpy(front, back + b, rem); memset(front + rem, PAL_TEXT_BLACK, b); }
                blit_step(w, NULL);
            }
        } else {
            d = (int)(el * LVNS3_WIDTH / dur) & ~3; /* moves in whole dwords */
            if (d > 0) {
                for (y = 0; y < LVNS3_HEIGHT; y++) {
                    BYTE *fr = front + y * LVNS3_WIDTH;
                    const BYTE *br = back + y * LVNS3_WIDTH;
                    if (dir == 1) { memset(fr, PAL_TEXT_BLACK, (size_t)d); memcpy(fr + d, br, (size_t)(LVNS3_WIDTH - d)); }
                    else          { memcpy(fr, br + d, (size_t)(LVNS3_WIDTH - d)); memset(fr + LVNS3_WIDTH - d, PAL_TEXT_BLACK, (size_t)d); }
                }
                blit_step(w, NULL);
            }
        }
        pump_messages();
    }

    mem_unlock(g_front_buffer);
    mem_unlock(g_back_buffer);
    buf_clear_show(g_front_buffer);
    fill_buffer(g_back_buffer);
    DrawMenuBar(g_hwnd);
    weather_resume(w);
    g_in_transition = 0; /* unlike the other outs, character slots are kept */
}

/* 0x41BC40: in 14-17: slide g_back_buffer over g_front_buffer from 4 directions (units x 500 ms). */
void trans_in_slide(int dir, int units)
{
    BYTE *front, *back;
    BYTE w;
    DWORD dur = (DWORD)units * 500, start;

    pal_restore();
    g_in_transition = 1;
    w = weather_suspend();
    front = DIB_PIX(g_front_buffer);
    back  = DIB_PIX(g_back_buffer);
    start = GetTickCount();

    for (;;) {
        DWORD el = GetTickCount() - start;
        int d, y;
        if (el >= dur) break;
        if (dir == 0 || dir == 2) {
            d = (int)(el * LVNS3_HEIGHT / dur);
            if (d > 0) {
                DWORD b = (DWORD)d * LVNS3_WIDTH, rem = LVNS3_WIDTH * LVNS3_HEIGHT - b;
                if (dir == 0) memcpy(front, back + rem, b);
                else          memcpy(front + rem, back, b);
                blit_step(w, NULL);
            }
        } else {
            d = (int)(el * LVNS3_WIDTH / dur) & ~3; /* moves in whole dwords */
            if (d > 0) {
                for (y = 0; y < LVNS3_HEIGHT; y++) {
                    BYTE *fr = front + y * LVNS3_WIDTH;
                    const BYTE *br = back + y * LVNS3_WIDTH;
                    if (dir == 1) memcpy(fr, br + LVNS3_WIDTH - d, (size_t)d);
                    else          memcpy(fr + LVNS3_WIDTH - d, br, (size_t)d);
                }
                blit_step(w, NULL);
            }
        }
        pump_messages();
    }

    buf_copy(g_front_buffer, g_back_buffer);
    blit_back_to_front(NULL);
    mem_unlock(g_front_buffer);
    mem_unlock(g_back_buffer);
    DrawMenuBar(g_hwnd);
    weather_resume(w);
    g_in_transition = 0;
}

/* 0x41C180: in 22-29 / msg CE: push old front buffer off while scrolling back buffer in (units x 1000 ms). */
void trans_in_push(int dir, int units)
{
    HGLOBAL old_dib;
    BYTE *old_pix, *front, *back;
    BYTE w;
    DWORD dur = (DWORD)units * 1000, start;

    pal_restore();
    g_in_transition = 1;
    w = weather_suspend();
    old_dib = mem_alloc(310824, "op_disp22 buf");
    buf_copy(old_dib, g_front_buffer);
    old_pix = DIB_PIX(old_dib);
    front   = DIB_PIX(g_front_buffer);
    back    = DIB_PIX(g_back_buffer);
    start   = GetTickCount();

    for (;;) {
        DWORD el = GetTickCount() - start;
        int d, y;
        if (el >= dur) break;
        if (dir == 0 || dir == 2) {
            d = (int)(el * LVNS3_HEIGHT / dur);
            if (d > 0) {
                DWORD b = (DWORD)d * LVNS3_WIDTH, rem = LVNS3_WIDTH * LVNS3_HEIGHT - b;
                if (dir == 0) { memcpy(front, back + rem, b); memcpy(front + b, old_pix, rem); }
                else          { memcpy(front, old_pix + b, rem); memcpy(front + rem, back, b); }
                blit_step(w, NULL);
            }
        } else {
            d = (int)(el * LVNS3_WIDTH / dur) & ~3; /* moves in whole dwords */
            if (d > 0) {
                for (y = 0; y < LVNS3_HEIGHT; y++) {
                    BYTE *fr = front + y * LVNS3_WIDTH;
                    const BYTE *br = back + y * LVNS3_WIDTH;
                    const BYTE *orow = old_pix + y * LVNS3_WIDTH;
                    if (dir == 1) { memcpy(fr, br + LVNS3_WIDTH - d, (size_t)d); memcpy(fr + d, orow, (size_t)(LVNS3_WIDTH - d)); }
                    else          { memcpy(fr, orow + d, (size_t)(LVNS3_WIDTH - d)); memcpy(fr + LVNS3_WIDTH - d, br, (size_t)d); }
                }
                blit_step(w, NULL);
            }
        }
        pump_messages();
    }

    buf_copy(g_front_buffer, g_back_buffer);
    mem_unlock(g_front_buffer);
    mem_unlock(g_back_buffer);
    handle_free(&old_dib);
    DrawMenuBar(g_hwnd);
    weather_resume(w);
    g_in_transition = 0;
}

/* ---- 18 / 19 / 21: random scanlines, melting columns, wavy curtain ------- */

static void trans_random_lines(int out)
{
    BYTE used[LVNS3_HEIGHT];
    BYTE *dst, *src;
    BYTE w;
    int step, band;

    memset(used, 0, sizeof used);
    g_in_transition = 1;
    w = weather_suspend();
    if (!out) pal_restore();
    else      fill_buffer(g_back_buffer);
    dst = DIB_PIX(g_front_buffer);
    src = out ? NULL : DIB_PIX(g_back_buffer);

    for (step = 0; step < 30; step++) {
        DWORD t0 = tick();
        for (band = 0; band < LVNS3_HEIGHT; band += 30) {
            int off = (random_byte(2) * 30) >> 8;
            while (used[band + off])
                off = (off + 1) % 30;
            used[band + off] = 1;
            if (src) memcpy(dst + (band + off) * LVNS3_WIDTH, src + (band + off) * LVNS3_WIDTH, LVNS3_WIDTH);
            else     memset(dst + (band + off) * LVNS3_WIDTH, PAL_TEXT_BLACK, LVNS3_WIDTH);
        }
        blit_step(w, NULL);
        wait_since(t0, 4);
    }
    mem_unlock(g_front_buffer);
    if (!out) mem_unlock(g_back_buffer);
    weather_resume(w);
    g_in_transition = 0;
    if (out) trans_out_clear_chrs();
}

void trans_out_18(void) { trans_random_lines(1); } /* 0x40AE30 */
void trans_in_18(void)  { trans_random_lines(0); } /* 0x41BFC0 */

/* 0x40B000: out 19: 640 1-px vertical columns accelerating downward off screen to black.
 * Each frame moves only 40 random columns out of every group of 80. */
void trans_out_19(void)
{
    WORD col_y[LVNS3_WIDTH];
    WORD col_vy[LVNS3_WIDTH];
    BYTE moved[LVNS3_WIDTH];
    BYTE *front;
    int i, active;

    g_in_transition = 1;
    for (i = 0; i < LVNS3_WIDTH; i++) { col_y[i] = 0; col_vy[i] = 1; }
    front = DIB_PIX(g_front_buffer);

    do {
        DWORD t0;
        int group, k;
        active = 0;
        random_byte(1);
        t0 = tick();
        memset(moved, 0, sizeof moved);
        for (group = 0; group < LVNS3_WIDTH; group += 80) {
            for (k = 0; k < 40; k++) {
                int r = (random_byte(2) * 80) >> 8;
                int tries;
                for (tries = 0; tries < 80; tries++, r = (r + 7) % 80) {
                    int x = group + r;
                    BYTE *col = front + x;
                    int step, rem, row;

                    if (moved[x] || col_y[x] >= LVNS3_HEIGHT)
                        continue;
                    moved[x] = 1;
                    step = col_vy[x];
                    col_y[x] = (WORD)(col_y[x] + step);
                    col_vy[x] = (WORD)(col_vy[x] + ((random_byte(2) * 4) >> 8));
                    rem = LVNS3_HEIGHT - col_y[x];
                    /* bottom-up DIB: row 0 is the bottom scanline */
                    for (row = 0; row < rem; row++)
                        col[row * LVNS3_WIDTH] = col[(row + step) * LVNS3_WIDTH];
                    if (rem < 0)
                        row = 0;
                    for (i = 0; i < step; i++, row++)
                        col[row * LVNS3_WIDTH] = PAL_TEXT_BLACK;
                    active = 1;
                    break;
                }
            }
        }
        blit_back_to_front(NULL);
        wait_since(t0, 2);
    } while (active);

    mem_unlock(g_front_buffer);
    fill_buffer(g_back_buffer);
    g_in_transition = 0;
    trans_out_clear_chrs();
}

/* 0x40B5C0: out 21: wavy curtain melt down to black using 17 random-velocity
 * control points interpolated by the 20-entry curve table g_melt_curve (0x4275B0). */
void trans_out_21(void)
{
    WORD  vel[17];
    WORD  pos[17];
    WORD  ctrl[33];
    WORD  col_y[LVNS3_WIDTH];
    BYTE *front = DIB_PIX(g_front_buffer);
    const BYTE *back = DIB_PIX(g_back_buffer);
    int   i, active;

    g_in_transition = 1;
    for (i = 0; i < 17; i++) {
        vel[i] = 1;
        pos[i] = 0;
    }

    do {
        DWORD t0 = tick();
        int min_y = LVNS3_HEIGHT - 1;
        int seg, j, x, y, out_x;

        random_byte(1);
        active = 0;
        for (i = 0; i < 16; i++) {
            int idx = (random_byte(2) * 17) >> 8;
            vel[idx]++;
        }

        for (i = 0; i < 17; i++) {
            short cur = (short)pos[i];
            if (cur < min_y)
                min_y = cur;
            cur = (short)(cur + (short)vel[i]);
            pos[i] = (WORD)cur;
            ctrl[i * 2] = (WORD)cur;
        }
        for (i = 0; i < 16; i++)
            ctrl[i * 2 + 1] = (WORD)(((short)ctrl[i * 2] + (short)ctrl[i * 2 + 2]) / 2);

        out_x = 0;
        for (seg = 0; seg < 16; seg++) {
            int c0 = (short)ctrl[seg * 2];
            int cm = (short)ctrl[seg * 2 + 1];
            int c1 = (short)ctrl[seg * 2 + 2];
            int d0 = c0 - cm;
            int d1 = c1 - cm;
            for (j = 0; j < 20; j++) {
                int v = cm + ((g_melt_curve[19 - j] * d0) >> 16);
                if (v < LVNS3_HEIGHT) active = 1;
                else                  v = LVNS3_HEIGHT - 1;
                col_y[out_x++] = (WORD)v;
            }
            for (j = 0; j < 20; j++) {
                int v = cm + ((g_melt_curve[j] * d1) >> 16);
                if (v < LVNS3_HEIGHT) active = 1;
                else                  v = LVNS3_HEIGHT - 1;
                col_y[out_x++] = (WORD)v;
            }
        }

        for (x = 0; x < LVNS3_WIDTH; x++) {
            int drop = col_y[x];
            int rem  = (LVNS3_HEIGHT - 1) - drop;
            for (y = min_y; y <= drop; y++)
                front[(LVNS3_HEIGHT - 1 - y) * LVNS3_WIDTH + x] = PAL_TEXT_BLACK;
            for (y = 0; y < rem; y++)
                front[(LVNS3_HEIGHT - 1 - (drop + 1 + y)) * LVNS3_WIDTH + x] =
                    back[(LVNS3_HEIGHT - 1 - y) * LVNS3_WIDTH + x];
        }

        rect_set(&g_dirty_rect, 0, min_y, LVNS3_WIDTH - 1, LVNS3_HEIGHT - 1);
        blit_back_to_front(&g_dirty_rect);
        wait_since(t0, 2);
    } while (active);

    mem_unlock(g_back_buffer);
    mem_unlock(g_front_buffer);
    fill_buffer(g_back_buffer);
    buf_clear_show(g_front_buffer);
    g_in_transition = 0;
    trans_out_clear_chrs();
}

/* ---- 30: StretchDIBits zoom + palette fade (1200 ms) --------------------- */

static void trans_zoom_fade(int in)
{
    BYTE w;
    HDC hdc;
    DWORD start;
    int running = 1;

    if (in) {
        pal_set_black();
        buf_copy(g_front_buffer, g_back_buffer);
    }
    g_in_transition = 1;
    w = weather_suspend();
    hdc = (g_window_mode == 40000) ? GetWindowDC(g_hwnd) : GetDC(g_hwnd);
    SelectPalette(hdc, g_hpal, FALSE);
    RealizePalette(hdc);
    g_front_bmi = (BITMAPINFO *)mem_lock(g_front_buffer);
    g_front_pixels = (BYTE *)g_front_bmi + LVNS3_DIB_PIXELS;
    start = GetTickCount();

    while (running) {
        DWORD t0 = tick();
        int el = (int)(GetTickCount() - start);
        int z, sx, sy, scale, i;

        if (el > 1200) { el = 1200; running = 0; }
        z = in ? (1200 - el) : el;
        sx = z * 320 / 1200;
        sy = z * 240 / 1200;
        scale = g_pal_steps * (in ? el : (1200 - el)) / 1200;

        if (g_bpp <= 8) {
            pal_scale_all((short)scale, 0);
        } else {
            for (i = 0; i < 228; i++) {
                g_pal_disp[i].peRed   = (BYTE)(scale * g_pal_cur[i].peRed   / g_pal_steps);
                g_pal_disp[i].peGreen = (BYTE)(scale * g_pal_cur[i].peGreen / g_pal_steps);
                g_pal_disp[i].peBlue  = (BYTE)(scale * g_pal_cur[i].peBlue  / g_pal_steps);
            }
            for (; i < PAL_COUNT; i++)
                g_pal_disp[i] = g_pal_cur[i];
            AnimatePalette(g_hpal, 0, PAL_COUNT, g_pal_disp);
            SetPaletteEntries(g_hpal, 0, PAL_COUNT, g_pal_disp);
        }

        if (w) { g_weather_draw_only = 1; g_weather = w; weather_redraw(); }
        StretchDIBits(hdc,
                      (g_window_mode == 40000) ? g_frame_w : 0,
                      (g_window_mode == 40000) ? (g_frame_h + g_caption_h) : 0,
                      g_client_w, g_client_h,
                      sx, sy, g_fb_width - sx * 2, g_fb_height - sy * 2,
                      g_front_pixels, g_front_bmi, DIB_PAL_COLORS, SRCCOPY);
        wait_since(t0, 2);
        if (w) { g_weather_erase = 1; g_weather = w; weather_redraw(); }
    }

    mem_unlock(g_front_buffer);
    ReleaseDC(g_hwnd, hdc);
    if (!in) { buf_clear_show(g_front_buffer); fill_buffer(g_back_buffer); }
    DrawMenuBar(g_hwnd);
    weather_resume(w);
    g_in_transition = 0;
    if (in) pal_restore();
    else    trans_out_clear_chrs();
}

void trans_out_30(void) { trans_zoom_fade(0); } /* 0x40B8A0 */
void trans_in_30(void)  { trans_zoom_fade(1); } /* 0x41C640 */

/* ---- Top-level dispatchers ----------------------------------------------- */

/* 0x408EE0: out transition n (to black), then reset active background/CG IDs. */
void trans_out(short n)
{
    if ((g_skip == 1 || (g_auto_skip == 1 && g_can_skip == 1)) && g_game_mode != 6)
        n = 11;
    if (g_force_fade == 1)
        n = 0;
    switch (n) {
    case 0:  trans_out_fade(); break;
    case 1:  trans_out_1(); break;
    case 2:  trans_out_2(); break;
    case 3:  trans_out_3(); break;
    case 4:  trans_out_4(); break;
    case 5:  trans_out_5(); break;
    case 6:  trans_out_6(); break;
    case 7:  trans_out_7(); break;
    case 8:  trans_out_8(); break;
    case 9:  trans_out_9(); break;
    case 10: trans_out_10(); break;
    case 11: trans_out_11(); break;
    case 13: trans_out_13(); break;
    case 14: trans_out_scroll(0, 1); break;
    case 15: trans_out_scroll(1, 1); break;
    case 16: trans_out_scroll(2, 1); break;
    case 17: trans_out_scroll(3, 1); break;
    case 18: trans_out_18(); break;
    case 19: trans_out_19(); break;
    case 20: blood_drip(0); break;
    case 21: trans_out_21(); break;
    case 30: trans_out_30(); break;
    case 31: trans_out_fade_slow(); break;
    case 32: pal_save(); break;
    default: trans_out_fade(); break; /* 12, 22-29, unknown */
    }
    g_bg_shown = 0xFF;
    g_cg_v = 0xFF;
    g_cg_h = 0xFF;
}

/* 0x41A180: in transition n (from g_back_buffer to g_front_buffer). */
void trans_in(short n)
{
    if ((g_skip == 1 || (g_auto_skip == 1 && g_can_skip == 1)) && g_game_mode != 6)
        n = 11;
    if (g_force_fade == 1)
        n = 0;
    switch (n) {
    case 0: case 19: case 20: case 21: trans_in_fade(); break;
    case 1:  trans_in_1(); break;
    case 2:  trans_in_2(); break;
    case 3:  trans_in_3(); break;
    case 4:  trans_in_4(); break;
    case 5:  trans_in_5(); break;
    case 6:  trans_in_6(); break;
    case 7:  trans_in_7(); break;
    case 8:  trans_in_8(); break;
    case 9:  trans_in_9(); break;
    case 10: trans_in_10(); break;
    case 11: trans_in_11(); break;
    case 12: trans_in_12(); break;
    case 13: trans_in_13(); break;
    case 14: trans_in_slide(0, 1); break;
    case 15: trans_in_slide(1, 1); break;
    case 16: trans_in_slide(2, 1); break;
    case 17: trans_in_slide(3, 1); break;
    case 18: trans_in_18(); break;
    case 22: trans_in_push(0, 12); break;
    case 23: trans_in_push(1, 12); break;
    case 24: trans_in_push(2, 12); break;
    case 25: trans_in_push(3, 12); break;
    case 26: trans_in_push(0, 4); break;
    case 27: trans_in_push(1, 4); break;
    case 28: trans_in_push(2, 4); break;
    case 29: trans_in_push(3, 4); break;
    case 30: trans_in_30(); break;
    case 31: trans_in_31(); break;
    case 32: pal_crossfade(g_pal_saved, g_pal_cur, 1); break;
    default: trans_in_fade(); break;
    }
}
