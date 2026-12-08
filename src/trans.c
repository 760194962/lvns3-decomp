/* Screen transitions (0x408EE0 out, 0x41A180 in) -- the effects the scripts use.
 *
 * Buffers are 640x480 8-bit DIBs kept in GlobalAlloc blocks: the pixels start
 * 0x428 bytes in (BITMAPINFOHEADER + 256 colours) and the rows are bottom-up.
 * Palette index 0xE4 is black. g_front is what the window shows; drawing goes
 * to g_back. blit_back_to_front(NULL) invalidates the whole window.
 *
 * Every effect waits with wait_since(t0, n): until GetTickCount() - t0 > n * 10,
 * t0 taken at the start of the step. On a desktop deeper than 8 bpp
 * (g_bpp > 8) most effects show only every other step and skip the wait of the
 * hidden ones.
 */
#include <windows.h>

#define PIX(h) ((BYTE *)GlobalLock(h) + 0x428)

extern HGLOBAL g_front;              /* 0x43487C */
extern HGLOBAL g_back;               /* 0x43B630 */
extern WORD    g_bpp;                /* 0x43B628 desktop bits per pixel */
extern WORD    g_in_transition;      /* 0x43B62E */
extern BYTE    g_weather;            /* 0x434D30 weather overlay, redrawn around blits */
extern WORD    g_skip, g_skip2, g_skip3, g_menu_mode, g_force_fade; /* 0x43BE70 0x43C264 0x43BDFC 0x43BE84 0x436F84 */
extern const WORD g_dither4x4[16];  /* 0x429FA0: byte offsets in a 4x4 cell */

DWORD tick(void);                    /* 0x403FF0 GetTickCount */
void  wait_since(DWORD t0, int n);   /* 0x404000 */
void  blit_back_to_front(RECT *r);   /* 0x404190 */
void  pal_restore(void);             /* 0x40FB30 */
void  fill_buffer(HGLOBAL h);        /* 0x403CB0: all 0xE4 */
void  weather_redraw(void);          /* 0x4165D0 */

/* Steps of the effects below are shown through this. The weather overlay (if
 * any) is drawn for the blit and taken away again afterwards. */
static void show_step(void)
{
    blit_back_to_front(NULL);
}

/* ---- 3 and 4: diamonds in 32x32 cells ------------------------------------
 * Cell centres are at (16 + 32j, 16 + 32i) in memory coordinates, 20 x 15
 * cells. Ring k of a diamond is walked in four sides; a point (dx, dy) is
 * only drawn if it lies inside the cell, -16 <= dx, dy < 16. */
static void diamond_ring(BYTE *dst, const BYTE *src, int k, int col0, int ncol)
{
    signed char dl, dh;
    int i, j;
#define CELLS(px)                                                              \
    for (i = 0; i < 15; i++)                                                   \
        for (j = col0; j < col0 + ncol; j++) {                                 \
            int o = (16 + 32 * i + dh) * 640 + 16 + 32 * j + dl;               \
            dst[o] = src ? src[o] : 0xE4;                                      \
        }
    if (k == 0) { dl = 0; dh = 0; CELLS(); return; }
    dl = (signed char)k; dh = 0;
    do { if (dl < 16 && dh < 16) CELLS(); dh++; dl--; } while (dl != 0);   /* down-left  */
    do { if (dl >= -16 && dh < 16) CELLS(); dl--; dh--; } while (dh != 0); /* up-left    */
    do { if (dl >= -16 && dh >= -16) CELLS(); dh--; dl++; } while (dl != 0); /* up-right */
    do { if (dl < 16 && dh >= -16) CELLS(); dl++; dh++; } while (dh != 0); /* down-right */
#undef CELLS
}

/* 0x41ABB0 in 3 (src = back) / 0x409930 out 3 (src = NULL: black) */
void trans_diamonds(int out)
{
    BYTE *dst, *src;
    int k;
    DWORD t0;

    g_in_transition = 1;
    if (!out) pal_restore();
    dst = PIX(g_front);
    src = out ? NULL : PIX(g_back);
    for (k = 0; k <= 32; k++) {
        t0 = tick();
        diamond_ring(dst, src, k, 0, 20);
        if (g_bpp > 8 && (k & 1)) continue;        /* hidden step, no wait */
        show_step();
        wait_since(t0, 3);
    }
    GlobalUnlock(g_back);
    GlobalUnlock(g_front);
    if (out) fill_buffer(g_back);
    g_in_transition = 0;
}

/* 0x41AEB0 in 4 / 0x409BD0 out 4: column c starts c steps late */
void trans_diamond_sweep(int out)
{
    BYTE *dst, *src;
    int s, c;
    DWORD t0;

    g_in_transition = 1;
    if (!out) pal_restore();
    dst = PIX(g_front);
    src = out ? NULL : PIX(g_back);
    for (s = 0; s < 52; s++) {
        t0 = tick();
        for (c = 0; c < 20; c++)
            if (s - c >= 0)
                diamond_ring(dst, src, s - c, c, 1);
        if (g_bpp > 8 && !(s & 1)) continue;       /* here the odd steps are shown */
        show_step();
        wait_since(t0, 3);
    }
    GlobalUnlock(g_back);
    GlobalUnlock(g_front);
    g_in_transition = 0;
}

/* ---- 9: squeeze -----------------------------------------------------------
 * The whole picture scaled into h = level * 30 rows in the middle (memory row
 * r of the band shows source row 480 * r / h), black (0xE4) above and below.
 * Driven by GetTickCount: in 9 opens over 200 ms, out 9 closes over 300 ms. */
static void squeeze(BYTE *dst, const BYTE *src, int level)
{
    int h = level * 480 / 16, top = (480 - h) / 2, bottom = 480 - h - top, r;
    memset(dst, 0xE4, top * 640);
    dst += top * 640;
    for (r = 0; r < h; r++, dst += 640)
        memcpy(dst, src + 480 * r / h * 640, 640);
    memset(dst, 0xE4, bottom * 640);
}

/* 0x41B550 */
void trans_in_9(void)
{
    BYTE *dst, *src;
    DWORD start, e;
    int running = 1, last = 0, level;

    g_in_transition = 1;
    pal_restore();
    dst = PIX(g_front);
    src = PIX(g_back);
    start = GetTickCount();
    while (running) {
        e = GetTickCount() - start;
        if (e >= 200) { running = 0; e = 200; }
        level = e * 16 / 200;
        if (level != last) {
            last = level;
            squeeze(dst, src, level);
            show_step();
        }
    }
    GlobalUnlock(g_front);
    GlobalUnlock(g_back);
    g_in_transition = 0;
}

/* 0x40A280: the back buffer (still the old scene) squeezed shut */
void trans_out_9(void)
{
    BYTE *dst, *src;
    DWORD start, e;
    int running = 1, last = 16, level;

    g_in_transition = 1;
    pal_restore();
    dst = PIX(g_front);
    src = PIX(g_back);
    start = GetTickCount();
    while (running) {
        e = GetTickCount() - start;
        if (e >= 300) { running = 0; e = 300; }
        level = (300 - e) * 16 / 300;
        if (level != last) {
            last = level;
            squeeze(dst, src, level);
            show_step();
        }
    }
    GlobalUnlock(g_front);
    GlobalUnlock(g_back);
    g_in_transition = 0;
}

/* ---- 10: every 16th column ------------------------------------------------ */
/* 0x41B730: pass k copies the bytes at offsets k, k+16, ... (x mod 16 = k) */
void trans_in_10(void)
{
    BYTE *dst, *src;
    int k, i;
    DWORD t0;

    g_in_transition = 1;
    pal_restore();
    dst = PIX(g_front);
    src = PIX(g_back);
    for (k = 0; k < 16; k++) {
        t0 = tick();
        for (i = k; i < 640 * 480; i += 16)
            dst[i] = src[i];
        if (g_bpp > 8 && !(k & 1)) continue;
        show_step();
        wait_since(t0, 4);
    }
    GlobalUnlock(g_front);
    GlobalUnlock(g_back);
    g_in_transition = 0;
}

/* ---- dispatchers ---------------------------------------------------------- */
void trans_in_fade(void);      /* 0x41A370: 0, 19-21 */
void trans_in_dither(void);    /* 0x4191A0: 5, 12 (after pal_restore) */
void trans_in_8(void);         /* 0x41B350 */

/* 0x41A180 (only the cases the scripts use; see src/auto for the rest) */
void trans_in(short n)
{
    if ((g_skip == 1 || (g_skip2 == 1 && g_skip3 == 1)) && g_menu_mode != 6)
        n = 11;
    if (g_force_fade == 1)
        n = 0;
    switch (n) {
    case 0: case 19: case 20: case 21: trans_in_fade(); break;
    case 3:  trans_diamonds(0); break;
    case 4:  trans_diamond_sweep(0); break;
    case 5: case 12: pal_restore(); trans_in_dither(); break;
    case 8:  trans_in_8(); break;
    case 9:  trans_in_9(); break;
    case 10: trans_in_10(); break;
    case 11: pal_restore(); /* copy back to front */ blit_back_to_front(NULL); break;
    /* 1, 2, 6, 7, 13-18, 22-30, 31 (0x41C9A0), 32: see src/auto */
    }
}
