/* SDL2 + Nintendo Switch (libnx) platform shell for lvns3-decomp (-DLVNS3_PORT).
 *
 * Replaces src/win32.c with a portable SDL2 layer while keeping 100% of the
 * original decompiled game logic (pak_img, gfx, trans, text, script, msg,
 * save, effects, opening, menus, name_entry, album, music_staff) untouched.
 */
#ifndef __SWITCH__
#define SDL_MAIN_HANDLED
#endif
#include <SDL.h>

#ifdef __SWITCH__
#include <switch.h>
/* devkitPro switch-sdl2 maps Switch face buttons to SDL's Xbox positional layout:
 * physical A (right) = SDL_CONTROLLER_BUTTON_B, physical B (bottom) = SDL_CONTROLLER_BUTTON_A. */
#define PAD_BTN_OK     SDL_CONTROLLER_BUTTON_B
#define PAD_BTN_CANCEL SDL_CONTROLLER_BUTTON_A
#else
#define PAD_BTN_OK     SDL_CONTROLLER_BUTTON_A
#define PAD_BTN_CANCEL SDL_CONTROLLER_BUTTON_B
#endif

#include "lvns3.h"
#include "exe_data.h"
#include "disc.h"
#include "audio.h"
#include "debug_menu.h"

#include <ctype.h>
#include <dirent.h>
#include <setjmp.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

/* =========================================================================
 * External declarations into decompiled modules & audio bridge
 * ========================================================================= */
extern char         g_game_dir[256];
extern BITMAPINFO  *g_front_bmi;
extern WORD        *g_front_pal_idx;
extern PALETTEENTRY g_pal_default[PAL_COUNT];
extern DWORD        g_chr_pal_locked[2];
extern DWORD        g_chr_pal_slot[2];
extern HANDLE       g_weather_sem;
extern HGLOBAL      g_weather_buf;
extern BYTE         g_text_speed;

void    cd_open(int quiet);
void    cd_close(void);
void    cd_poll_loop(void);
void    pal_set_text_colors(void);
void    pal_copy_all(PALETTEENTRY *dst, const PALETTEENTRY *src);
void    rect_set(RECT *r, int l, int t, int ri, int b);
void    buf_clear_show(HGLOBAL h);
void    blit_back_to_front(RECT *r);
int     pak_init(void);
void    pak_close(void);
HGLOBAL pak_load(const char *name, DWORD *len, int pak);
void    game_main(void);
void    game_exit(const char *msg);
void    album_load(void);
void    font_select(void);
void    weather_redraw(void);
void    name_load_default(WORD *dst, int idx);

/* =========================================================================
 * Platform State
 * ========================================================================= */
static SDL_Window         *s_win;
static SDL_Renderer       *s_ren;
static SDL_Texture        *s_tex;
static SDL_GameController *s_pad;
static SDL_Rect            s_dst_rect = { 0, 0, LVNS3_WIDTH, LVNS3_HEIGHT };

static uint32_t     s_argb[LVNS3_WIDTH * LVNS3_HEIGHT];
static BYTE         s_vram_idx[LVNS3_WIDTH * LVNS3_HEIGHT]; /* last blitted 8-bit screen (top-down, post-pal_idx) */
static PALETTEENTRY s_hw_pal[256];
static int          s_dirty_present = 1;
static RECT         s_inval;              /* what InvalidateRect() marked: only that is copied to the screen */
static int          s_cursor_count = 0;   /* Win32 ShowCursor() counter */
#ifdef __SWITCH__
static int          s_cursor_visible = 0;
#else
static int          s_cursor_visible = 1;
#endif
static SDL_Cursor  *s_cursor = NULL;      /* the game's own pointer (PC) */
static int          s_show_sw_cursor = 0; /* drawn on Switch or when stick moves */
static int          s_mouse_moved = 0;  /* a mouse, not cursor_set_pos(), moved the pointer */
static int          s_fullscreen = 0;

static char         s_save_dir[512];
static char         s_cfg_path[560];
static Disc         s_disc;
static int          s_has_disc = 0;

static BYTE         s_ninomae_flag = 0;
static WORD         s_rng_state = 0x1357;
static BYTE         s_key_prev = 0;
static int          s_ctrl_held = 0;
static int          s_pad_skip_held = 0;
/* Original menu 40030 "skip to next choice": g_skip latched to 1 until the
 * game itself clears it (choice, unread text, click). While latched, the
 * hold-to-skip release logic must not clear g_skip. */
static int          s_skip_latched = 0;
static int          s_skipbtn_prev = 0;
static int          s_skip_then = 0;    /* INP_CANCEL / INP_BACKLOG to open once text shows */
/* the values of these settings at the first start are in settings_defaults() */
static int          s_bgm_vol;
static int          s_se_vol;
static int          s_auto_active = 0;
static int          s_auto_speed_ms;
static int          s_force_skip;
static int          s_scale_mode;       /* 0=4:3 smooth, 1=4:3 sharp, 2=integer pixel */
static int          s_stick_pointer;    /* the left stick moves the pointer instead of being a d-pad */
static int          s_touch_on;         /* the touch screen counts */
static int          s_lang = 0;          /* the settings: 0 Japanese, 1 English */
static BYTE         s_stick_dir[2];     /* the arrow the left and the right stick give now, 0 = none */
static int          s_pad_bind[PORT_ACT_COUNT];
static int          s_key_bind[PORT_ACT_COUNT];
static int          s_binds_inited = 0;
static DWORD        s_last_timer_ms = 0;
static DWORD        s_last_present_ms = 0;
static DWORD        s_last_blit_ms = 0;
static DWORD        s_last_stick_ms = 0;
#ifndef __SWITCH__
static int          s_active_fingers = 0;
#endif
int                 g_port_in_dialogue = 0;
int                 g_port_ok_from_pad = 0;
int                 g_port_free_cursor = 0;

static jmp_buf      s_exit_jmp;
static int          s_in_game = 0;

/* Headless / automated test harness state */
static int          s_headless = 0;
static DWORD        s_virt_ms = 1000;
static char         s_dump_dir[512];

typedef struct TestEvent {
    DWORD at_ms;
    int   kind; /* 0=click, 1=rclick, 2=move, 3=key_ok, 4=key_cancel, 5=key_down, 6=key_up, 7=dump, 8=quit, 9=skip_on, 10=skip_off */
    int   x, y;
    char  name[64];
} TestEvent;

static TestEvent    s_test_events[256];
static int          s_test_count = 0;
static int          s_test_idx = 0;

/* =========================================================================
 * 1. Tracked Memory Allocator (replaces GlobalAlloc tracker 0x41CB60-0x41CE70)
 * ========================================================================= */
typedef struct PortMemSlot {
    void *ptr;
    DWORD size;
    char  tag[20];
} PortMemSlot;

static PortMemSlot s_mem[512];
static int         s_mem_count = 0;

void mem_init(void)
{
    memset(s_mem, 0, sizeof s_mem);
    s_mem_count = 0;
}

HGLOBAL mem_alloc(DWORD size, const char *tag)
{
    void *p;
    if (s_mem_count >= 512) {
        fprintf(stderr, "lvns3: memory table full (%s, %u bytes)\n", tag ? tag : "", (unsigned)size);
        game_exit("Memory table full");
        return NULL;
    }
    p = calloc(1, size ? (size_t)size : 1u);
    if (!p) {
        fprintf(stderr, "lvns3: out of memory (%s, %u bytes)\n", tag ? tag : "", (unsigned)size);
        game_exit("Out of memory");
        return NULL;
    }
    s_mem[s_mem_count].ptr  = p;
    s_mem[s_mem_count].size = size;
    snprintf(s_mem[s_mem_count].tag, sizeof s_mem[s_mem_count].tag, "%s", tag ? tag : "");
    s_mem_count++;
    return (HGLOBAL)p;
}

void mem_free(HGLOBAL h)
{
    int i;
    if (!h) return;
    for (i = 0; i < s_mem_count; i++) {
        if (s_mem[i].ptr == h) {
            int last = s_mem_count - 1;
            if (i != last)
                s_mem[i] = s_mem[last];
            memset(&s_mem[last], 0, sizeof s_mem[last]);
            s_mem_count--;
            break;
        }
    }
    free(h);
}

void *mem_lock(HGLOBAL h)      { return h; }
void *mem_wire(HGLOBAL h)      { return h; }
void  mem_unlock(HGLOBAL h)    { (void)h; }
void  mem_unwire(HGLOBAL h)    { (void)h; }
void *mem_lock_once(HGLOBAL h) { return h; }

DWORD mem_size(HGLOBAL h)
{
    int i;
    for (i = 0; i < s_mem_count; i++) {
        if (s_mem[i].ptr == h)
            return s_mem[i].size;
    }
    return 0;
}

void mem_free_all(void)
{
    while (s_mem_count > 0)
        mem_free((HGLOBAL)s_mem[s_mem_count - 1].ptr);
}

void handle_free(HGLOBAL *h)
{
    if (h && *h) {
        mem_free(*h);
        *h = NULL;
    }
}

/* =========================================================================
 * 2. Virtual File I/O (loose dir + save dir + BIN/CUE ISO9660 streaming)
 * ========================================================================= */
typedef struct VFile {
    int      used;
    int      is_disc;
    FILE    *fp;
    uint32_t disc_lba;
    uint32_t disc_size;
    uint32_t disc_pos;
} VFile;

static VFile s_vfiles[64];

static const char *path_basename(const char *p)
{
    const char *s1 = strrchr(p, '\\');
    const char *s2 = strrchr(p, '/');
    const char *s  = (s1 && s2) ? (s1 > s2 ? s1 : s2) : (s1 ? s1 : s2);
    return s ? s + 1 : p;
}

static int str_icase_eq(const char *a, const char *b)
{
    while (*a && *b) {
        if (tolower((unsigned char)*a) != tolower((unsigned char)*b))
            return 0;
        a++; b++;
    }
    return *a == *b;
}

static int has_ext_icase(const char *name, const char *ext)
{
    size_t nl = strlen(name), el = strlen(ext);
    if (nl < el) return 0;
    return str_icase_eq(name + nl - el, ext);
}

static int is_save_file(const char *base)
{
    return has_ext_icase(base, ".sav") || has_ext_icase(base, ".alb");
}

/* Resolve `base` inside `dir` with case-insensitive fallback (Linux/Switch). */
static int find_in_dir(const char *dir, const char *base, char *out, size_t outlen)
{
    FILE *f;
    DIR  *d;
    struct dirent *de;

    snprintf(out, outlen, "%s/%s", dir, base);
    f = fopen(out, "rb");
    if (f) { fclose(f); return 1; }

    d = opendir(dir);
    if (!d) return 0;
    while ((de = readdir(d)) != NULL) {
        if (str_icase_eq(de->d_name, base)) {
            snprintf(out, outlen, "%s/%s", dir, de->d_name);
            closedir(d);
            return 1;
        }
    }
    closedir(d);
    return 0;
}

UINT lvns3_GetDriveTypeA(LPCSTR lpRootPathName)
{
    if (lpRootPathName && (lpRootPathName[0] == 'X' || lpRootPathName[0] == 'x'))
        return DRIVE_CDROM;
    return DRIVE_FIXED;
}

HFILE lvns3_OpenFile(LPCSTR lpFileName, LPOFSTRUCT lpReOpenBuff, UINT uStyle)
{
    const char *base;
    char        full[1024];
    int         slot, i;

    if (lpReOpenBuff) {
        memset(lpReOpenBuff, 0, sizeof *lpReOpenBuff);
        lpReOpenBuff->cBytes = (BYTE)sizeof(OFSTRUCT);
    }
    if (!lpFileName)
        return HFILE_ERROR;

    base = path_basename(lpFileName);

    /* Virtual CD-ROM disc ID check (X:\LVNS3.ID opened with OF_READ in game_main) */
    if (str_icase_eq(base, "LVNS3.ID") || str_icase_eq(base, "LVNS3.EX")) {
        if (uStyle & OF_EXIST)
            return 1;
        for (i = 1; i < 64; i++) {
            if (!s_vfiles[i].used) {
                s_vfiles[i].used    = 1;
                s_vfiles[i].is_disc = 0;
                s_vfiles[i].fp      = NULL;
                return (HFILE)i;
            }
        }
        return 1;
    }

    if (uStyle & OF_EXIST) {
        const char *dir = is_save_file(base) ? s_save_dir : g_game_dir;
        if (find_in_dir(dir, base, full, sizeof full))
            return 1;
        if (!is_save_file(base) && s_has_disc &&
            disc_find_file(&s_disc, base, NULL, NULL) == 0)
            return 1;
        return HFILE_ERROR;
    }

    slot = -1;
    for (i = 1; i < 64; i++) {
        if (!s_vfiles[i].used) { slot = i; break; }
    }
    if (slot < 0)
        return HFILE_ERROR;

    if (uStyle & (OF_CREATE | OF_WRITE | OF_READWRITE)) {
        const char *dir = is_save_file(base) ? s_save_dir : g_game_dir;
        const char *mode = (uStyle & OF_CREATE) ? "wb+" : "r+b";
        FILE *fp;
        if (!find_in_dir(dir, base, full, sizeof full))
            snprintf(full, sizeof full, "%s/%s", dir, base);
        fp = fopen(full, mode);
        if (!fp && !(uStyle & OF_CREATE))
            fp = fopen(full, "wb+");
        if (!fp)
            return HFILE_ERROR;
        s_vfiles[slot].used    = 1;
        s_vfiles[slot].is_disc = 0;
        s_vfiles[slot].fp      = fp;
        return (HFILE)slot;
    }

    /* Read-only open: try save dir (for saves) or game dir, then ISO9660 disc */
    {
        const char *dir = is_save_file(base) ? s_save_dir : g_game_dir;
        if (find_in_dir(dir, base, full, sizeof full)) {
            FILE *fp = fopen(full, "rb");
            if (fp) {
                s_vfiles[slot].used    = 1;
                s_vfiles[slot].is_disc = 0;
                s_vfiles[slot].fp      = fp;
                return (HFILE)slot;
            }
        }
        if (!is_save_file(base) && s_has_disc) {
            uint32_t lba = 0, sz = 0;
            if (disc_find_file(&s_disc, base, &lba, &sz) == 0) {
                s_vfiles[slot].used      = 1;
                s_vfiles[slot].is_disc   = 1;
                s_vfiles[slot].fp        = NULL;
                s_vfiles[slot].disc_lba  = lba;
                s_vfiles[slot].disc_size = sz;
                s_vfiles[slot].disc_pos  = 0;
                return (HFILE)slot;
            }
        }
        /* Original 1997 installer pre-created 0-byte LVNS3_*.SAV & LVNS3.ALB;
         * treat missing save/album files on OF_READ as virtual 0-byte files so
         * fresh Switch / BIN+CUE setups boot and start New Game cleanly. */
        if (is_save_file(base)) {
            s_vfiles[slot].used      = 1;
            s_vfiles[slot].is_disc   = 1;
            s_vfiles[slot].fp        = NULL;
            s_vfiles[slot].disc_lba  = 0;
            s_vfiles[slot].disc_size = 0;
            s_vfiles[slot].disc_pos  = 0;
            return (HFILE)slot;
        }
    }
    return HFILE_ERROR;
}

UINT lvns3_lread(HFILE hFile, LPVOID lpBuffer, UINT uBytes)
{
    if (hFile <= 0 || hFile >= 64 || !s_vfiles[hFile].used)
        return (UINT)HFILE_ERROR;
    if (s_vfiles[hFile].is_disc) {
        uint32_t got = disc_read_file_range(&s_disc,
                                            s_vfiles[hFile].disc_lba,
                                            s_vfiles[hFile].disc_size,
                                            s_vfiles[hFile].disc_pos,
                                            lpBuffer, uBytes);
        s_vfiles[hFile].disc_pos += got;
        return (UINT)got;
    }
    return (UINT)fread(lpBuffer, 1, uBytes, s_vfiles[hFile].fp);
}

UINT lvns3_lwrite(HFILE hFile, LPCSTR lpBuffer, UINT uBytes)
{
    if (hFile <= 0 || hFile >= 64 || !s_vfiles[hFile].used || s_vfiles[hFile].is_disc)
        return (UINT)HFILE_ERROR;
    return (UINT)fwrite(lpBuffer, 1, uBytes, s_vfiles[hFile].fp);
}

LONG lvns3_llseek(HFILE hFile, LONG lOffset, int iOrigin)
{
    if (hFile <= 0 || hFile >= 64 || !s_vfiles[hFile].used)
        return HFILE_ERROR;
    if (s_vfiles[hFile].is_disc) {
        int64_t np = 0;
        if (iOrigin == FILE_BEGIN)        np = lOffset;
        else if (iOrigin == FILE_CURRENT) np = (int64_t)s_vfiles[hFile].disc_pos + lOffset;
        else if (iOrigin == FILE_END)     np = (int64_t)s_vfiles[hFile].disc_size + lOffset;
        if (np < 0) np = 0;
        if (np > (int64_t)s_vfiles[hFile].disc_size) np = s_vfiles[hFile].disc_size;
        s_vfiles[hFile].disc_pos = (uint32_t)np;
        return (LONG)np;
    }
    {
        int wh = SEEK_SET;
        if (iOrigin == FILE_CURRENT) wh = SEEK_CUR;
        else if (iOrigin == FILE_END) wh = SEEK_END;
        if (fseek(s_vfiles[hFile].fp, lOffset, wh) != 0)
            return HFILE_ERROR;
        return (LONG)ftell(s_vfiles[hFile].fp);
    }
}

HFILE lvns3_lclose(HFILE hFile)
{
    if (hFile <= 0 || hFile >= 64 || !s_vfiles[hFile].used)
        return HFILE_ERROR;
    if (s_vfiles[hFile].fp)
        fclose(s_vfiles[hFile].fp);
    memset(&s_vfiles[hFile], 0, sizeof s_vfiles[hFile]);
    return 0;
}

/* =========================================================================
 * 3. Video / Palette / StretchDIBits / BMP Screenshot Dump
 * ========================================================================= */
static void init_default_binds(void)
{
#ifdef __SWITCH__
    s_pad_bind[PORT_ACT_OK]      = SDL_CONTROLLER_BUTTON_B;             /* physical A (right) */
    s_pad_bind[PORT_ACT_HIDE]    = SDL_CONTROLLER_BUTTON_A;             /* physical B (bottom) */
    s_pad_bind[PORT_ACT_MENU]    = SDL_CONTROLLER_BUTTON_X;             /* physical Y (left) */
    s_pad_bind[PORT_ACT_BACKLOG] = SDL_CONTROLLER_BUTTON_Y;             /* physical X (top) */
#else
    s_pad_bind[PORT_ACT_OK]      = SDL_CONTROLLER_BUTTON_A;
    s_pad_bind[PORT_ACT_HIDE]    = SDL_CONTROLLER_BUTTON_B;
    s_pad_bind[PORT_ACT_MENU]    = SDL_CONTROLLER_BUTTON_X;
    s_pad_bind[PORT_ACT_BACKLOG] = SDL_CONTROLLER_BUTTON_Y;
#endif
    s_pad_bind[PORT_ACT_AUTO]    = SDL_CONTROLLER_BUTTON_LEFTSHOULDER;  /* L */
    s_pad_bind[PORT_ACT_HOLD]    = PORT_PAD_ZR;
    s_pad_bind[PORT_ACT_SKIP]    = SDL_CONTROLLER_BUTTON_RIGHTSHOULDER; /* R */

    s_key_bind[PORT_ACT_OK]      = SDL_SCANCODE_Z;
    s_key_bind[PORT_ACT_HIDE]    = SDL_SCANCODE_SPACE;
    s_key_bind[PORT_ACT_MENU]    = SDL_SCANCODE_X;
    s_key_bind[PORT_ACT_BACKLOG] = SDL_SCANCODE_B;
    s_key_bind[PORT_ACT_AUTO]    = SDL_SCANCODE_A;
    s_key_bind[PORT_ACT_HOLD]    = SDL_SCANCODE_LCTRL;
    s_key_bind[PORT_ACT_SKIP]    = SDL_SCANCODE_TAB;
    s_binds_inited = 1;
}

static void apply_scale_mode(void)
{
    s_dirty_present = 1;
    if (s_headless || !s_ren)
        return;
    SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY, (s_scale_mode == 0) ? "1" : "0");
    if (s_tex)
        SDL_DestroyTexture(s_tex);
    s_tex = SDL_CreateTexture(s_ren, SDL_PIXELFORMAT_ARGB8888,
                              SDL_TEXTUREACCESS_STREAMING,
                              LVNS3_WIDTH, LVNS3_HEIGHT);
}

static void update_dst_rect(void)
{
    int ww = LVNS3_WIDTH, wh = LVNS3_HEIGHT;
    int dw, dh;
    if (!s_ren) return;
    SDL_GetRendererOutputSize(s_ren, &ww, &wh);
    if (s_scale_mode == 2) {
        int sx = ww / LVNS3_WIDTH;
        int sy = wh / LVNS3_HEIGHT;
        int sc = (sx < sy) ? sx : sy;
        if (sc >= 1) {
            dw = LVNS3_WIDTH * sc;
            dh = LVNS3_HEIGHT * sc;
            s_dst_rect.w = dw;
            s_dst_rect.h = dh;
            s_dst_rect.x = (ww - dw) / 2;
            s_dst_rect.y = (wh - dh) / 2;
            return;
        }
    }
    if (ww * 3 > wh * 4) {
        dh = wh;
        dw = (wh * 4) / 3;
    } else {
        dw = ww;
        dh = (ww * 3) / 4;
    }
    s_dst_rect.w = dw;
    s_dst_rect.h = dh;
    s_dst_rect.x = (ww - dw) / 2;
    s_dst_rect.y = (wh - dh) / 2;
}

/* Pointer drawn onto s_argb for Switch / gamepad mode: the game's own quill
 * from the EXE, or a 12x16 arrow if the EXE has none */
static void draw_sw_cursor(int cx, int cy)
{
    static const char *const glyph[16] = {
        "X           ",
        "XX          ",
        "X.X         ",
        "X..X        ",
        "X...X       ",
        "X....X      ",
        "X.....X     ",
        "X......X    ",
        "X.......X   ",
        "X........X  ",
        "X.....XXXXX ",
        "X..X..X     ",
        "X.X X..X    ",
        "XX  X..X    ",
        "X    X..X   ",
        "     XXXX   "
    };
    int r, c;
    if (g_exe_cursor.valid) {
        for (r = 0; r < 32; r++) {
            int y = cy - g_exe_cursor.hot_y + r;
            if (y < 0 || y >= LVNS3_HEIGHT) continue;
            for (c = 0; c < 32; c++) {
                int x   = cx - g_exe_cursor.hot_x + c;
                int bit = 0x80 >> (c & 7);
                if (x < 0 || x >= LVNS3_WIDTH) continue;
                if (g_exe_cursor.and_bits[r * 4 + c / 8] & bit) continue;
                s_argb[y * LVNS3_WIDTH + x] =
                    (g_exe_cursor.xor_bits[r * 4 + c / 8] & bit) ? 0xFFFFFFFFu : 0xFF000000u;
            }
        }
        return;
    }
    for (r = 0; r < 16; r++) {
        int y = cy + r;
        if (y < 0 || y >= LVNS3_HEIGHT) continue;
        for (c = 0; c < 12; c++) {
            int x = cx + c;
            char ch = glyph[r][c];
            if (ch == ' ' || x < 0 || x >= LVNS3_WIDTH) continue;
            s_argb[y * LVNS3_WIDTH + x] = (ch == '.') ? 0xFFFFFFFFu : 0xFF000000u;
        }
    }
}

static void render_vram_to_argb(void)
{
    uint32_t lut[256];
    int      i;

    for (i = 0; i < 256; i++) {
        PALETTEENTRY pe = s_hw_pal[i];
        lut[i] = 0xFF000000u | ((uint32_t)pe.peRed << 16) |
                 ((uint32_t)pe.peGreen << 8) | (uint32_t)pe.peBlue;
    }

    for (i = 0; i < LVNS3_WIDTH * LVNS3_HEIGHT; i++)
        s_argb[i] = lut[s_vram_idx[i]];

    if (debug_menu_is_open())
        debug_menu_draw(s_argb, LVNS3_WIDTH, LVNS3_HEIGHT);

    if (s_show_sw_cursor && s_cursor_visible)
        draw_sw_cursor(g_mouse_x, g_mouse_y);
}

static void render_front_to_argb(void)
{
    BYTE idx_map[256];
    int  i, y, x;

    if (!g_front_pixels) return;
    for (i = 0; i < 256; i++)
        idx_map[i] = (BYTE)((g_front_pal_idx ? g_front_pal_idx[i] : (WORD)i) & 0xFF);

    for (y = s_inval.top; y < s_inval.bottom; y++) {
        const BYTE *src = g_front_pixels + (LVNS3_HEIGHT - 1 - y) * LVNS3_WIDTH;
        BYTE       *dst = s_vram_idx + y * LVNS3_WIDTH;
        for (x = s_inval.left; x < s_inval.right; x++)
            dst[x] = idx_map[src[x]];
    }
    memset(&s_inval, 0, sizeof s_inval);

    render_vram_to_argb();
}

static void present_argb(void)
{
    s_last_present_ms = lvns3_GetTickCount();
    if (s_headless || !s_ren || !s_tex)
        return;
    update_dst_rect();
    SDL_UpdateTexture(s_tex, NULL, s_argb, LVNS3_WIDTH * (int)sizeof(uint32_t));
    SDL_SetRenderDrawColor(s_ren, 0, 0, 0, 255);
    SDL_RenderClear(s_ren);
    SDL_RenderCopy(s_ren, s_tex, NULL, &s_dst_rect);
    SDL_RenderPresent(s_ren);
}

static void present_front(void)
{
    s_dirty_present = 0;
    s_last_blit_ms = lvns3_GetTickCount();
    render_front_to_argb();
    present_argb();
}

static void present_vram(void)
{
    render_vram_to_argb();
    present_argb();
}

static void dump_bmp(const char *path)
{
    FILE *f;
    uint8_t hdr[54];
    int y, x;
    uint32_t img_sz = LVNS3_WIDTH * LVNS3_HEIGHT * 3u;
    uint32_t file_sz = 54u + img_sz;

    render_front_to_argb();
    f = fopen(path, "wb");
    if (!f) return;
    memset(hdr, 0, sizeof hdr);
    hdr[0] = 'B'; hdr[1] = 'M';
    hdr[2] = (uint8_t)(file_sz);       hdr[3] = (uint8_t)(file_sz >> 8);
    hdr[4] = (uint8_t)(file_sz >> 16); hdr[5] = (uint8_t)(file_sz >> 24);
    hdr[10] = 54;
    hdr[14] = 40;
    hdr[18] = (uint8_t)(LVNS3_WIDTH);  hdr[19] = (uint8_t)(LVNS3_WIDTH >> 8);
    hdr[22] = (uint8_t)(LVNS3_HEIGHT); hdr[23] = (uint8_t)(LVNS3_HEIGHT >> 8);
    hdr[26] = 1;
    hdr[28] = 24;
    hdr[34] = (uint8_t)(img_sz);       hdr[35] = (uint8_t)(img_sz >> 8);
    hdr[36] = (uint8_t)(img_sz >> 16); hdr[37] = (uint8_t)(img_sz >> 24);
    fwrite(hdr, 1, 54, f);
    for (y = LVNS3_HEIGHT - 1; y >= 0; y--) {
        uint8_t row[LVNS3_WIDTH * 3];
        for (x = 0; x < LVNS3_WIDTH; x++) {
            uint32_t c = s_argb[y * LVNS3_WIDTH + x];
            row[x * 3 + 0] = (uint8_t)(c & 0xFF);
            row[x * 3 + 1] = (uint8_t)((c >> 8) & 0xFF);
            row[x * 3 + 2] = (uint8_t)((c >> 16) & 0xFF);
        }
        fwrite(row, 1, sizeof row, f);
    }
    fclose(f);
}

BOOL lvns3_AnimatePalette(HPALETTE hPal, UINT iStartIndex, UINT cEntries,
                          const PALETTEENTRY *ppe)
{
    UINT i;
    (void)hPal;
    if (!ppe) return FALSE;
    for (i = 0; i < cEntries && iStartIndex + i < 256; i++)
        s_hw_pal[iStartIndex + i] = ppe[i];
    /* Match Win95 8-bit hardware DAC: update palette of the already-displayed
     * VRAM without prematurely blitting half-composed offscreen g_front_pixels
     * (prevents flicker during OP sky scroll between pal_whiten and credit draw). */
    present_vram();
    return TRUE;
}

UINT lvns3_SetPaletteEntries(HPALETTE hPal, UINT iStart, UINT cEntries,
                             const PALETTEENTRY *lppe)
{
    UINT i;
    (void)hPal;
    if (!lppe) return 0;
    for (i = 0; i < cEntries && iStart + i < 256; i++)
        s_hw_pal[iStart + i] = lppe[i];
    s_dirty_present = 1;
    return i;
}

int lvns3_StretchDIBits(HDC hdc, int xDest, int yDest, int DestWidth, int DestHeight,
                        int xSrc, int ySrc, int SrcWidth, int SrcHeight,
                        const void *lpBits, const BITMAPINFO *lpbmi,
                        UINT iUsage, DWORD rop)
{
    const BYTE *bits = (const BYTE *)lpBits;
    int         bw, bh, dy, dx;
    uint32_t    lut[256];
    int         i;

    (void)hdc; (void)rop;
    if (!bits || !lpbmi || DestWidth <= 0 || DestHeight <= 0 || SrcWidth <= 0 || SrcHeight <= 0)
        return 0;

    bw = (int)lpbmi->bmiHeader.biWidth;
    bh = (int)lpbmi->bmiHeader.biHeight;
    if (bw <= 0 || bh <= 0) return 0;

    /* like GDI: the source pixel under the middle of the destination pixel */
#define STRETCH(d, src, dst) (((2 * (d) + 1) * (src)) / (2 * (dst)))
    if (iUsage == DIB_PAL_COLORS) {
        const WORD *pal_idx = (const WORD *)((const BYTE *)lpbmi + sizeof(BITMAPINFOHEADER));
        for (i = 0; i < 256; i++) {
            PALETTEENTRY pe = s_hw_pal[pal_idx[i] & 0xFF];
            lut[i] = 0xFF000000u | ((uint32_t)pe.peRed << 16) |
                     ((uint32_t)pe.peGreen << 8) | (uint32_t)pe.peBlue;
        }
        for (dy = 0; dy < DestHeight; dy++) {
            int ty = yDest + dy;
            int row;
            if (ty < 0 || ty >= LVNS3_HEIGHT) continue;
            row = ySrc + SrcHeight - 1 - STRETCH(dy, SrcHeight, DestHeight);
            if (row < 0 || row >= bh) continue;
            for (dx = 0; dx < DestWidth; dx++) {
                int tx = xDest + dx;
                int sx;
                BYTE px;
                if (tx < 0 || tx >= LVNS3_WIDTH) continue;
                sx = xSrc + STRETCH(dx, SrcWidth, DestWidth);
                if (sx < 0 || sx >= bw) continue;
                px = bits[row * bw + sx];
                s_vram_idx[ty * LVNS3_WIDTH + tx] = (BYTE)(pal_idx[px] & 0xFF);
                s_argb[ty * LVNS3_WIDTH + tx] = lut[px];
            }
        }
    } else {
        for (i = 0; i < 256; i++) {
            PALETTEENTRY pe = s_hw_pal[i];
            lut[i] = 0xFF000000u | ((uint32_t)pe.peRed << 16) |
                     ((uint32_t)pe.peGreen << 8) | (uint32_t)pe.peBlue;
        }
        for (dy = 0; dy < DestHeight; dy++) {
            int ty = yDest + dy;
            int row;
            if (ty < 0 || ty >= LVNS3_HEIGHT) continue;
            row = ySrc + SrcHeight - 1 - STRETCH(dy, SrcHeight, DestHeight);
            if (row < 0 || row >= bh) continue;
            for (dx = 0; dx < DestWidth; dx++) {
                int tx = xDest + dx;
                int sx;
                BYTE px;
                if (tx < 0 || tx >= LVNS3_WIDTH) continue;
                sx = xSrc + STRETCH(dx, SrcWidth, DestWidth);
                if (sx < 0 || sx >= bw) continue;
                px = bits[row * bw + sx];
                s_vram_idx[ty * LVNS3_WIDTH + tx] = px;
                s_argb[ty * LVNS3_WIDTH + tx] = lut[px];
            }
        }
    }
    if (debug_menu_is_open()) {
        /* only a part was written above and the rest still has the menu on it: the
         * menu changes the picture under it, so it needs the whole frame without it */
        uint32_t plain[256];
        for (i = 0; i < 256; i++) {
            PALETTEENTRY pe = s_hw_pal[i];
            plain[i] = 0xFF000000u | ((uint32_t)pe.peRed << 16) |
                       ((uint32_t)pe.peGreen << 8) | (uint32_t)pe.peBlue;
        }
        for (i = 0; i < LVNS3_WIDTH * LVNS3_HEIGHT; i++)
            s_argb[i] = plain[s_vram_idx[i]];
        debug_menu_draw(s_argb, LVNS3_WIDTH, LVNS3_HEIGHT);
    }

    if (s_show_sw_cursor && s_cursor_visible)
        draw_sw_cursor(g_mouse_x, g_mouse_y);
    s_dirty_present = 0;
    s_last_blit_ms = lvns3_GetTickCount();
    present_argb();
    return SrcHeight;
}

BOOL lvns3_InvalidateRect(HWND hWnd, const RECT *lpRect, BOOL bErase)
{
    RECT r = { 0, 0, LVNS3_WIDTH, LVNS3_HEIGHT };

    (void)hWnd; (void)bErase;
    if (lpRect) {
        if (lpRect->left   > r.left)   r.left   = lpRect->left;
        if (lpRect->top    > r.top)    r.top    = lpRect->top;
        if (lpRect->right  < r.right)  r.right  = lpRect->right;
        if (lpRect->bottom < r.bottom) r.bottom = lpRect->bottom;
    }
    if (r.left < r.right && r.top < r.bottom) {
        if (s_inval.left >= s_inval.right) {
            s_inval = r;
        } else {
            if (r.left   < s_inval.left)   s_inval.left   = r.left;
            if (r.top    < s_inval.top)    s_inval.top    = r.top;
            if (r.right  > s_inval.right)  s_inval.right  = r.right;
            if (r.bottom > s_inval.bottom) s_inval.bottom = r.bottom;
        }
    }
    s_dirty_present = 1;
    return TRUE;
}

BOOL lvns3_UpdateWindow(HWND hWnd)
{
    (void)hWnd;
    if (s_dirty_present) {
#ifdef __SWITCH__
        DWORD now = lvns3_GetTickCount();
        if (s_headless || now - s_last_blit_ms >= 12)
            present_front();
#else
        present_front();
#endif
    }
    return TRUE;
}

HDC      lvns3_GetDC(HWND hWnd)       { (void)hWnd; return (HDC)(uintptr_t)1; }
HDC      lvns3_GetWindowDC(HWND hWnd) { (void)hWnd; return (HDC)(uintptr_t)1; }
int      lvns3_ReleaseDC(HWND hWnd, HDC hDC) { (void)hWnd; (void)hDC; return 1; }
HPALETTE lvns3_SelectPalette(HDC hdc, HPALETTE hPal, BOOL bForceBkgd) { (void)hdc; (void)bForceBkgd; return hPal; }
UINT     lvns3_RealizePalette(HDC hdc) { (void)hdc; s_dirty_present = 1; return PAL_COUNT; }

/* =========================================================================
 * 4. Misc Win32 APIs (Time, Cursor, Menu, Sync, Config/Registry, wsprintfA)
 * ========================================================================= */
#ifdef LVNS3_CROSSCHECK
static DWORD cross_waiting(void);       /* tools/cross */
#endif

DWORD lvns3_GetTickCount(void)
{
#ifdef LVNS3_CROSSCHECK
    s_virt_ms += cross_waiting();
#endif
    if (s_headless)
        return s_virt_ms;
    return (DWORD)SDL_GetTicks();
}

void lvns3_GetLocalTime(LPSYSTEMTIME st)
{
    time_t now;
    struct tm *t;
    if (!st) return;
    memset(st, 0, sizeof *st);
#ifdef LVNS3_CROSSCHECK
    st->wYear = 1997; st->wMonth = 5; st->wDay = 23; st->wDayOfWeek = 5; st->wHour = 12;
    return;
#endif
    now = time(NULL);
    t = localtime(&now);
    if (!t) return;
    st->wYear      = (WORD)(t->tm_year + 1900);
    st->wMonth     = (WORD)(t->tm_mon + 1);
    st->wDayOfWeek = (WORD)t->tm_wday;
    st->wDay       = (WORD)t->tm_mday;
    st->wHour      = (WORD)t->tm_hour;
    st->wMinute    = (WORD)t->tm_min;
    st->wSecond    = (WORD)t->tm_sec;
}

/* The game only ever nests ShowCursor(TRUE) / ShowCursor(FALSE) around menus.
 * In a window the pointer therefore always shows; full screen (0x9C40 in
 * WndProc) takes one off the counter, so there it shows in menus only. */
static void update_cursor_visible(void)
{
#ifdef __SWITCH__
    int fullscreen = 1;
#else
    int fullscreen = s_fullscreen;
#endif
    s_cursor_visible = s_cursor_count - fullscreen >= 0;
    if (!s_headless)
        SDL_ShowCursor(s_cursor_visible ? SDL_ENABLE : SDL_DISABLE);
    if (s_show_sw_cursor)
        s_dirty_present = 1;
}

int lvns3_ShowCursor(BOOL bShow)
{
    s_cursor_count += bShow ? 1 : -1;
    update_cursor_visible();
    return s_cursor_count;
}

/* PC: use the game's own pointer in the window */
static void set_game_cursor(void)
{
    uint8_t data[32 * 4], mask[32 * 4];
    int i;
    if (s_headless || !g_exe_cursor.valid) return;
    for (i = 0; i < 32 * 4; i++) {
        uint8_t a = g_exe_cursor.and_bits[i], x = g_exe_cursor.xor_bits[i];
        mask[i] = (uint8_t)~a;
        data[i] = (uint8_t)(~(a ^ x));      /* SDL: 1 = black where opaque, inverted elsewhere */
    }
    s_cursor = SDL_CreateCursor(data, mask, 32, 32, g_exe_cursor.hot_x, g_exe_cursor.hot_y);
    if (s_cursor)
        SDL_SetCursor(s_cursor);
}

HWND  lvns3_GetFocus(void) { return g_hwnd; }
BOOL  lvns3_DrawMenuBar(HWND hWnd) { (void)hWnd; return TRUE; }
HMENU lvns3_GetMenu(HWND hWnd) { (void)hWnd; return (HMENU)(uintptr_t)1; }
BOOL  lvns3_EnableMenuItem(HMENU hMenu, UINT uIDEnableItem, UINT uEnable)
{
    (void)hMenu; (void)uIDEnableItem; (void)uEnable;
    return TRUE;
}

int lvns3_MessageBoxA(HWND hWnd, LPCSTR lpText, LPCSTR lpCaption, UINT uType)
{
    (void)hWnd; (void)uType;
    fprintf(stderr, "[LVNS3 MessageBox] %s: %s\n",
            lpCaption ? lpCaption : "ToHeart", lpText ? lpText : "");
    return IDOK;
}

DWORD lvns3_WaitForSingleObject(HANDLE hHandle, DWORD dwMilliseconds)
{
    (void)hHandle; (void)dwMilliseconds;
    return WAIT_OBJECT_0;
}

BOOL lvns3_ReleaseSemaphore(HANDLE hSemaphore, LONG lReleaseCount, LONG *lpPreviousCount)
{
    (void)hSemaphore; (void)lReleaseCount;
    if (lpPreviousCount) *lpPreviousCount = 0;
    return TRUE;
}

/* What the settings page can change, as at a start without a file of settings.
 * Seen text and the date are settings of the original and stand as on its first
 * run (0x406FA0). The language, the controls and auto read are not among them. */
static void settings_defaults(void)
{
    s_bgm_vol        = 75;      /* 100 is loud */
    s_se_vol         = 75;
    s_auto_speed_ms  = 2000;
    s_force_skip     = 0;
    g_auto_skip      = 0;
    g_fast_datetime  = 0;
    s_scale_mode     = 0;
    s_stick_pointer  = 0;
    s_touch_on       = 1;
}

static void cfg_save(void)
{
    FILE *f;
    if (!s_cfg_path[0]) return;
    if (!s_binds_inited) init_default_binds();
    f = fopen(s_cfg_path, "wb");
    if (!f) return;
    fprintf(f, "font=%u\ncd=%u\nse=%u\nauto_skip=%u\nauto_cursor=%u\nweather=%u\nfast_dt=%u\n",
            (unsigned)g_font_choice, (unsigned)g_cd_present, (unsigned)g_se_enabled,
            (unsigned)g_auto_skip, (unsigned)g_auto_cursor,
            (unsigned)g_weather_enable, (unsigned)g_fast_datetime);
    fprintf(f, "bgm_vol=%d\nse_vol=%d\nauto_ms=%d\nforce_skip=%d\nscale_mode=%d\nstick_pointer=%d\ntouch=%d\nlang=%d\n",
            s_bgm_vol, s_se_vol, s_auto_speed_ms, s_force_skip, s_scale_mode, s_stick_pointer, s_touch_on, s_lang);
    fprintf(f, "pad_bind=%d,%d,%d,%d,%d,%d,%d\n",
            s_pad_bind[0], s_pad_bind[1], s_pad_bind[2],
            s_pad_bind[3], s_pad_bind[4], s_pad_bind[5], s_pad_bind[6]);
    fprintf(f, "key_bind=%d,%d,%d,%d,%d,%d,%d\n",
            s_key_bind[0], s_key_bind[1], s_key_bind[2],
            s_key_bind[3], s_key_bind[4], s_key_bind[5], s_key_bind[6]);
    fclose(f);
}

static void cfg_load(void)
{
    FILE *f;
    char  line[160];
    if (!s_binds_inited) init_default_binds();
    if (!s_cfg_path[0]) return;
    f = fopen(s_cfg_path, "rb");
    if (!f) return;
    while (fgets(line, sizeof line, f)) {
        unsigned v = 0;
        int iv = 0;
        int b0, b1, b2, b3, b4, b5, b6, n;
        if (sscanf(line, "font=%u", &v) == 1)             g_font_choice = v;
        else if (sscanf(line, "cd=%u", &v) == 1)          g_cd_present = (WORD)v;
        else if (sscanf(line, "se=%u", &v) == 1)          g_se_enabled = (WORD)v;
        else if (sscanf(line, "auto_skip=%u", &v) == 1)   g_auto_skip = (WORD)v;
        else if (sscanf(line, "auto_cursor=%u", &v) == 1) g_auto_cursor = (WORD)v;
        /* "weather=" is ignored on purpose: weather is always on, an old 0 must not stick */
        else if (sscanf(line, "fast_dt=%u", &v) == 1)     g_fast_datetime = (WORD)v;
        else if (sscanf(line, "bgm_vol=%d", &iv) == 1 && iv >= 0 && iv <= 100) s_bgm_vol = iv;
        else if (sscanf(line, "se_vol=%d", &iv) == 1 && iv >= 0 && iv <= 100)  s_se_vol = iv;
        else if (sscanf(line, "auto_ms=%d", &iv) == 1 && iv >= 500 && iv <= 5000) s_auto_speed_ms = iv;
        else if (sscanf(line, "force_skip=%d", &iv) == 1) s_force_skip = iv ? 1 : 0;
        else if (sscanf(line, "scale_mode=%d", &iv) == 1 && iv >= 0 && iv <= 2) s_scale_mode = iv;
        else if (sscanf(line, "stick_pointer=%d", &iv) == 1) s_stick_pointer = iv ? 1 : 0;
        else if (sscanf(line, "touch=%d", &iv) == 1) s_touch_on = iv ? 1 : 0;
        else if (sscanf(line, "lang=%d", &iv) == 1) s_lang = iv ? 1 : 0;
        /* Files from before holding to skip could be bound have six numbers. The
         * sixth was the pad's button that turns skipping on and off, but the key
         * that skips while held; the other of the two keeps its default. */
        else if ((n = sscanf(line, "pad_bind=%d,%d,%d,%d,%d,%d,%d", &b0, &b1, &b2, &b3, &b4, &b5, &b6)) >= 6) {
            int arr[7] = { b0, b1, b2, b3, b4, b5, b6 }, i;
            if (n == 6) { arr[PORT_ACT_SKIP] = b5; arr[PORT_ACT_HOLD] = -1; }
            for (i = 0; i < 7; i++) {
                if ((arr[i] >= 0 && arr[i] < SDL_CONTROLLER_BUTTON_MAX) ||
                    arr[i] == PORT_PAD_ZR || arr[i] == PORT_PAD_ZL)
                    s_pad_bind[i] = arr[i];
            }
        } else if ((n = sscanf(line, "key_bind=%d,%d,%d,%d,%d,%d,%d", &b0, &b1, &b2, &b3, &b4, &b5, &b6)) >= 6) {
            int arr[7] = { b0, b1, b2, b3, b4, b5, b6 }, i;
            if (n == 6) arr[PORT_ACT_SKIP] = (b5 == SDL_SCANCODE_TAB) ? SDL_SCANCODE_LCTRL : -1;
            for (i = 0; i < 7; i++) {
                if (arr[i] > 0 && arr[i] < SDL_NUM_SCANCODES)
                    s_key_bind[i] = arr[i];
            }
        }
    }
    fclose(f);
}

int port_get_bgm_vol(void) { return s_bgm_vol; }
void port_set_bgm_vol(int pct)
{
    if (pct < 0) pct = 0;
    if (pct > 100) pct = 100;
    s_bgm_vol = pct;
    audio_set_bgm_volume(pct);
    cfg_save();
}

int port_get_se_vol(void) { return s_se_vol; }
void port_set_se_vol(int pct)
{
    if (pct < 0) pct = 0;
    if (pct > 100) pct = 100;
    s_se_vol = pct;
    audio_set_se_volume(pct);
    cfg_save();
}

int port_auto_is_active(void) { return s_auto_active; }
void port_auto_set_active(int on)
{
    int nv = on ? 1 : 0;
    if (s_auto_active != nv) {
        s_auto_active = nv;
        s_dirty_present = 1;
    }
}

int port_auto_speed_ms(void) { return s_auto_speed_ms; }
void port_auto_set_speed_ms(int ms)
{
    if (ms < 500) ms = 500;
    if (ms > 5000) ms = 5000;
    s_auto_speed_ms = ms;
    cfg_save();
}

int port_get_auto_skip(void) { return g_auto_skip != 0; }
void port_set_auto_skip(int on)
{
    g_auto_skip = on ? 1 : 0;
    s_dirty_present = 1;
    cfg_save();
}

int port_get_fast_datetime(void) { return g_fast_datetime != 0; }
void port_set_fast_datetime(int on)
{
    g_fast_datetime = on ? 1 : 0;
    cfg_save();
}

int port_get_force_skip(void) { return s_force_skip; }
void port_set_force_skip(int on)
{
    s_force_skip = on ? 1 : 0;
    cfg_save();
}

int port_get_scale_mode(void) { return s_scale_mode; }
void port_set_scale_mode(int mode)
{
    if (mode < 0 || mode > 2) mode = 0;
    s_scale_mode = mode;
    apply_scale_mode();
    cfg_save();
}

int port_get_stick_pointer(void) { return s_stick_pointer; }
void port_set_stick_pointer(int on)
{
    s_stick_pointer = on ? 1 : 0;
    cfg_save();
}

int port_get_touch(void) { return s_touch_on; }
void port_set_touch(int on)
{
    s_touch_on = on ? 1 : 0;
    cfg_save();
}

void port_reset_settings(void)
{
    settings_defaults();
    audio_set_bgm_volume(s_bgm_vol);
    audio_set_se_volume(s_se_vol);
    apply_scale_mode();
    s_dirty_present = 1;
    cfg_save();
}

int port_get_lang(void) { return s_lang; }
void port_set_lang(int en)
{
    s_lang = en ? 1 : 0;
    cfg_save();
}

int port_get_pad_bind(int act)
{
    if (!s_binds_inited) init_default_binds();
    return (act >= 0 && act < PORT_ACT_COUNT) ? s_pad_bind[act] : -1;
}

void port_set_pad_bind(int act, int sdl_btn)
{
    int i, old;
    if (!s_binds_inited) init_default_binds();
    if (act < 0 || act >= PORT_ACT_COUNT || sdl_btn < 0) return;
    old = s_pad_bind[act];
    for (i = 0; i < PORT_ACT_COUNT; i++) {
        if (i != act && s_pad_bind[i] == sdl_btn)
            s_pad_bind[i] = old;
    }
    s_pad_bind[act] = sdl_btn;
    cfg_save();
}

int port_get_key_bind(int act)
{
    if (!s_binds_inited) init_default_binds();
    return (act >= 0 && act < PORT_ACT_COUNT) ? s_key_bind[act] : 0;
}

void port_set_key_bind(int act, int sdl_scancode)
{
    int i, old;
    if (!s_binds_inited) init_default_binds();
    if (act < 0 || act >= PORT_ACT_COUNT || sdl_scancode <= 0) return;
    old = s_key_bind[act];
    for (i = 0; i < PORT_ACT_COUNT; i++) {
        if (i != act && s_key_bind[i] == sdl_scancode)
            s_key_bind[i] = old;
    }
    s_key_bind[act] = sdl_scancode;
    cfg_save();
}

void port_reset_binds(void)
{
    init_default_binds();
    cfg_save();
}

const char *port_pad_btn_name(int b)
{
    if (b == PORT_PAD_ZR) return "ZR";
    if (b == PORT_PAD_ZL) return "ZL";
#ifdef __SWITCH__
    switch (b) {
    case SDL_CONTROLLER_BUTTON_B:             return "A";
    case SDL_CONTROLLER_BUTTON_A:             return "B";
    case SDL_CONTROLLER_BUTTON_Y:             return "X";
    case SDL_CONTROLLER_BUTTON_X:             return "Y";
    case SDL_CONTROLLER_BUTTON_LEFTSHOULDER:  return "L";
    case SDL_CONTROLLER_BUTTON_RIGHTSHOULDER: return "R";
    case SDL_CONTROLLER_BUTTON_LEFTSTICK:     return "L3";
    case SDL_CONTROLLER_BUTTON_RIGHTSTICK:    return "R3";
    default:                                  return "?";
    }
#else
    switch (b) {
    case SDL_CONTROLLER_BUTTON_A:             return "A";
    case SDL_CONTROLLER_BUTTON_B:             return "B";
    case SDL_CONTROLLER_BUTTON_X:             return "X";
    case SDL_CONTROLLER_BUTTON_Y:             return "Y";
    case SDL_CONTROLLER_BUTTON_LEFTSHOULDER:  return "LB";
    case SDL_CONTROLLER_BUTTON_RIGHTSHOULDER: return "RB";
    case SDL_CONTROLLER_BUTTON_LEFTSTICK:     return "LS";
    case SDL_CONTROLLER_BUTTON_RIGHTSTICK:    return "RS";
    default:                                  return "?";
    }
#endif
}

const char *port_key_name(int sc)
{
    static char buf[8];
    const char *raw;
    int i;
    switch (sc) {
    case SDL_SCANCODE_LCTRL:  return "LCTRL";
    case SDL_SCANCODE_RCTRL:  return "RCTRL";
    case SDL_SCANCODE_LSHIFT: return "LSHFT";
    case SDL_SCANCODE_RSHIFT: return "RSHFT";
    case SDL_SCANCODE_LALT:   return "LALT";
    case SDL_SCANCODE_RALT:   return "RALT";
    case SDL_SCANCODE_SPACE:  return "SPACE";
    case SDL_SCANCODE_RETURN: return "ENTER";
    case SDL_SCANCODE_BACKSPACE: return "BKSP";
    case SDL_SCANCODE_TAB:    return "TAB";
    }
    raw = SDL_GetScancodeName((SDL_Scancode)sc);
    if (!raw || !raw[0]) return "?";
    for (i = 0; i < 6 && raw[i]; i++) {
        char c = raw[i];
        if (c >= 'a' && c <= 'z') c = (char)(c - 32);
        buf[i] = c;
    }
    buf[i] = '\0';
    return buf;
}

LONG lvns3_RegCreateKeyA(HKEY hKey, LPCSTR lpSubKey, HKEY *phkResult)
{
    (void)hKey; (void)lpSubKey;
    if (phkResult) *phkResult = (HKEY)(uintptr_t)1;
    return ERROR_SUCCESS;
}

LONG lvns3_RegSetValueExA(HKEY hKey, LPCSTR lpValueName, DWORD Reserved,
                          DWORD dwType, const BYTE *lpData, DWORD cbData)
{
    (void)hKey; (void)lpValueName; (void)Reserved; (void)dwType; (void)lpData; (void)cbData;
    cfg_save();
    return ERROR_SUCCESS;
}

LONG lvns3_RegCloseKey(HKEY hKey) { (void)hKey; return ERROR_SUCCESS; }

int lvns3_wsprintfA(LPSTR lpOut, LPCSTR lpFmt, ...)
{
    va_list ap;
    int n;
    va_start(ap, lpFmt);
    n = vsprintf(lpOut, lpFmt, ap);
    va_end(ap);
    return n;
}

/* =========================================================================
 * 5. Input, RNG, Timing, Message Pump & Automated Test Harness
 * ========================================================================= */
int random_byte(int mode)
{
    WORD next;
    if ((WORD)mode == 2) {
        WORD b15 = (s_rng_state & 0x8000) ? 1 : 0;
        WORD b4  = (s_rng_state & 0x0010) ? 1 : 0;
        WORD bit = (WORD)(b15 ^ b4);
        WORD shifted = (WORD)((s_rng_state << 1) + bit);
        next = (bit & 1) ? (WORD)(shifted & 0xFF7F) : (WORD)(shifted | 0x0080);
    } else {
        next = (WORD)lvns3_GetTickCount();
        if ((WORD)mode == 1)
            next ^= s_rng_state;
    }
    s_rng_state = next;
    return ((next >> 8) ^ next) & 0xFF;
}

static void win_to_game_xy(int wx, int wy, WORD *gx, WORD *gy)
{
    int x = 0, y = 0;
    if (s_dst_rect.w > 0 && s_dst_rect.h > 0) {
        x = ((wx - s_dst_rect.x) * LVNS3_WIDTH) / s_dst_rect.w;
        y = ((wy - s_dst_rect.y) * LVNS3_HEIGHT) / s_dst_rect.h;
    }
    if (x < 0) x = 0;
    if (x >= LVNS3_WIDTH) x = LVNS3_WIDTH - 1;
    if (y < 0) y = 0;
    if (y >= LVNS3_HEIGHT) y = LVNS3_HEIGHT - 1;
    *gx = (WORD)x;
    *gy = (WORD)y;
}

static void port_skip_stop(void)
{
    g_skip = 0;
    s_skip_latched = 0;
}

/* Skip toggle (R / Tab), built on menu 40030 (WndProc, src/win32.c) "skip to
 * the next choice": if (g_game_mode == 4 && g_can_skip == 1) g_skip = 1;
 * A second press stops it. */
/* Whether the button of the pad bound to something is down. A trigger does not
 * count while the other one is down too: both with Plus open the debug menu. */
static int pad_down(int code)
{
    if (!s_pad)
        return 0;
    if (code == PORT_PAD_ZR || code == PORT_PAD_ZL) {
        int zr = SDL_GameControllerGetAxis(s_pad, SDL_CONTROLLER_AXIS_TRIGGERRIGHT) > 16000;
        int zl = SDL_GameControllerGetAxis(s_pad, SDL_CONTROLLER_AXIS_TRIGGERLEFT) > 16000;
        return code == PORT_PAD_ZR ? (zr && !zl) : (zl && !zr);
    }
    return SDL_GameControllerGetButton(s_pad, (SDL_GameControllerButton)code) ? 1 : 0;
}

static void port_toggle_skip(void)
{
    if (s_skip_latched && g_skip == 1) {
        port_skip_stop();
        return;
    }
    if (g_game_mode == 4 && (g_can_skip == 1 || debug_force_skip_enabled())) {
        g_skip = 1;
        s_skip_latched = 1;
        s_auto_active = 0;
        s_skip_then = 0;
    }
}

int port_skip_then(void) { return s_skip_then; }
int port_skip_then_take(void)
{
    int then = s_skip_then;
    s_skip_then = 0;
    return then;
}

/* The buttons while R's skipping runs. btn is what is held: INP_OK the pad's A, which does
 * nothing then; INP_SPACE the pad's B and the keyboard's OK and HIDE, which only stop it;
 * INP_CANCEL the pad's Y and INP_BACKLOG X, which stop it and then open what they always
 * do. Returns cur without the bits used up here, until they are let go. */
static BYTE skip_buttons(BYTE btn, BYTE cur)
{
    static BYTE s_prev = 0, s_swallow = 0;
    BYTE edge = (BYTE)(btn & ~s_prev);

    s_prev = btn;
    if (s_skip_latched && g_skip != 1)
        s_skip_latched = 0;     /* game cleared it: choice / unread / click */
    if (s_skip_latched) {
        if (edge & (INP_SPACE | INP_CANCEL | INP_BACKLOG)) {
            port_skip_stop();
            s_skip_then = (edge & INP_SPACE) ? 0 : (edge & INP_CANCEL) ? INP_CANCEL : INP_BACKLOG;
            s_swallow = (BYTE)(cur & (INP_OK | INP_SPACE | INP_CANCEL | INP_BACKLOG));
        } else {
            s_swallow |= (BYTE)(btn & INP_OK);
        }
    }
    s_swallow &= cur;
    return (BYTE)(cur & ~s_swallow);
}

/* A stick as a d-pad, one arrow at a time: from half-way out until it is back within a
 * third, or until it lies clearly more in another direction. */
static void stick_update(int which, int x, int y)
{
    BYTE was = s_stick_dir[which], dir = 0;
    int  ax = abs(x), ay = abs(y);
    int  along = was == INP_UP ? -y : was == INP_DOWN ? y : was == INP_LEFT ? -x : was == INP_RIGHT ? x : 0;
    int  across = (was & (INP_UP | INP_DOWN)) ? ax : ay;

    if (along > 10900 && across * 2 <= along * 3)
        dir = was;
    else if (ax > 16000 || ay > 16000)
        dir = ax > ay ? (x < 0 ? INP_LEFT : INP_RIGHT) : (y < 0 ? INP_UP : INP_DOWN);
    s_stick_dir[which] = dir;

    if (dir && dir != was && debug_menu_is_open() && !debug_menu_is_capturing()) {
        debug_menu_input(dir == INP_UP ? 0 : dir == INP_DOWN ? 1 : dir == INP_LEFT ? 2 : 3);
        s_dirty_present = 1;
    }
}

/* the arrows the sticks hold down in the game */
static BYTE stick_keys(void)
{
    return (BYTE)((s_stick_pointer ? 0 : s_stick_dir[0]) | s_stick_dir[1]);
}

static void poll_keys_and_pad(void)
{
    BYTE cur = 0;
    BYTE edge;
    int  skip_now = 0;

    if (!s_binds_inited)
        init_default_binds();
    if (g_game_mode != 4)
        s_auto_active = s_skip_then = 0;

    if (!s_headless) {
        const Uint8 *ks = SDL_GetKeyboardState(NULL);
        static int s_prev_in_dlg = 0;
        static int s_hide_prev = 0;     /* pad HIDE button held at the last poll */
        static int s_alt_enter = 0;     /* Enter went down with Alt (full screen) */
        int        hide_now = 0;
        BYTE       btn = 0;             /* for skip_buttons() */
        stick_update(0, s_pad ? SDL_GameControllerGetAxis(s_pad, SDL_CONTROLLER_AXIS_LEFTX) : 0,
                        s_pad ? SDL_GameControllerGetAxis(s_pad, SDL_CONTROLLER_AXIS_LEFTY) : 0);
        stick_update(1, s_pad ? SDL_GameControllerGetAxis(s_pad, SDL_CONTROLLER_AXIS_RIGHTX) : 0,
                        s_pad ? SDL_GameControllerGetAxis(s_pad, SDL_CONTROLLER_AXIS_RIGHTY) : 0);
        if (debug_menu_is_open()) {
            g_key_state = 0;
            s_key_prev = 0xFF;
            return;
        }
        if (g_port_in_dialogue != s_prev_in_dlg) {
            s_prev_in_dlg = g_port_in_dialogue;
            /* The pad's HIDE button changes meaning here: while it stays held it
             * must not count as a new press. Other keys keep their real state,
             * so one pressed right now is not lost. */
            if (s_hide_prev)
                s_key_prev |= INP_SPACE | INP_CANCEL;
        }
        if (ks) {
            if (ks[SDL_SCANCODE_UP])     cur |= INP_UP;
            if (ks[SDL_SCANCODE_RIGHT])  cur |= INP_RIGHT;
            if (ks[SDL_SCANCODE_DOWN])   cur |= INP_DOWN;
            if (ks[SDL_SCANCODE_LEFT])   cur |= INP_LEFT;
            if (ks[s_key_bind[PORT_ACT_HIDE]])    cur |= INP_SPACE;
            if (!ks[SDL_SCANCODE_RETURN])
                s_alt_enter = 0;
            else if (SDL_GetModState() & KMOD_ALT)
                s_alt_enter = 1;
            if ((ks[SDL_SCANCODE_RETURN] && !s_alt_enter) || ks[s_key_bind[PORT_ACT_OK]]) cur |= INP_OK;
            if (ks[SDL_SCANCODE_ESCAPE] || ks[SDL_SCANCODE_HOME] || ks[s_key_bind[PORT_ACT_MENU]])
                cur |= INP_CANCEL;
            if (ks[s_key_bind[PORT_ACT_BACKLOG]]) cur |= INP_BACKLOG;
            btn = (BYTE)(((cur & (INP_OK | INP_SPACE)) ? INP_SPACE : 0) | (cur & INP_BACKLOG));
            s_ctrl_held = (ks[s_key_bind[PORT_ACT_HOLD]] ||
                           (s_key_bind[PORT_ACT_HOLD] == SDL_SCANCODE_LCTRL && ks[SDL_SCANCODE_RCTRL])) ? 1 : 0;
        }
        if (s_pad) {
            DWORD now = lvns3_GetTickCount();
            int lx = SDL_GameControllerGetAxis(s_pad, SDL_CONTROLLER_AXIS_LEFTX);
            int ly = SDL_GameControllerGetAxis(s_pad, SDL_CONTROLLER_AXIS_LEFTY);
            if (SDL_GameControllerGetButton(s_pad, SDL_CONTROLLER_BUTTON_DPAD_UP))    cur |= INP_UP;
            if (SDL_GameControllerGetButton(s_pad, SDL_CONTROLLER_BUTTON_DPAD_RIGHT)) cur |= INP_RIGHT;
            if (SDL_GameControllerGetButton(s_pad, SDL_CONTROLLER_BUTTON_DPAD_DOWN))  cur |= INP_DOWN;
            if (SDL_GameControllerGetButton(s_pad, SDL_CONTROLLER_BUTTON_DPAD_LEFT))  cur |= INP_LEFT;
            {
                /* The d-pad moves the highlight, so drop the pointer the stick brought up
                 * (kept in name entry, where the d-pad steers it) */
                static int s_dpad_prev = 0;
                int dpad = SDL_GameControllerGetButton(s_pad, SDL_CONTROLLER_BUTTON_DPAD_UP)
                        || SDL_GameControllerGetButton(s_pad, SDL_CONTROLLER_BUTTON_DPAD_RIGHT)
                        || SDL_GameControllerGetButton(s_pad, SDL_CONTROLLER_BUTTON_DPAD_DOWN)
                        || SDL_GameControllerGetButton(s_pad, SDL_CONTROLLER_BUTTON_DPAD_LEFT)
                        || stick_keys();
                if (dpad && !s_dpad_prev && s_show_sw_cursor != g_port_free_cursor) {
                    s_show_sw_cursor = g_port_free_cursor;
                    s_dirty_present = 1;
                }
                s_dpad_prev = dpad;
            }
            if (pad_down(s_pad_bind[PORT_ACT_OK])) {
                cur |= INP_OK;
                btn |= INP_OK;
            }
            if (pad_down(s_pad_bind[PORT_ACT_HIDE])) {
                cur |= g_port_in_dialogue ? INP_SPACE : INP_CANCEL;
                btn |= INP_SPACE;
                hide_now = 1;
            }
            if (pad_down(s_pad_bind[PORT_ACT_MENU])) {
                cur |= INP_CANCEL;
                btn |= INP_CANCEL;
            }
            if (pad_down(s_pad_bind[PORT_ACT_BACKLOG])) {
                cur |= INP_BACKLOG;
                btn |= INP_BACKLOG;
            }

            /* the bound button (R) toggles skipping */
            {
                int btn = pad_down(s_pad_bind[PORT_ACT_SKIP]);
                if (btn && !s_skipbtn_prev)
                    port_toggle_skip();
                s_skipbtn_prev = btn;
            }

            /* the bound button (ZR) skips while held */
            s_pad_skip_held = pad_down(s_pad_bind[PORT_ACT_HOLD]);

            if (s_stick_pointer && (abs(lx) > 6000 || abs(ly) > 6000) && now - s_last_stick_ms >= 16) {
                int nx = (int)g_mouse_x + (abs(lx) > 6000 ? lx / 4500 : 0);
                int ny = (int)g_mouse_y + (abs(ly) > 6000 ? ly / 4500 : 0);
                if (nx < 0) nx = 0;
                if (nx >= LVNS3_WIDTH) nx = LVNS3_WIDTH - 1;
                if (ny < 0) ny = 0;
                if (ny >= LVNS3_HEIGHT) ny = LVNS3_HEIGHT - 1;
                g_mouse_x = (WORD)nx;
                g_mouse_y = (WORD)ny;
                s_show_sw_cursor = 1;
                s_dirty_present = 1;
                s_last_stick_ms = now;
            }
        }
        s_hide_prev = hide_now;
        cur = skip_buttons(btn, cur);
        skip_now = s_ctrl_held || s_pad_skip_held;
        if (skip_now) {
            if (g_game_mode == 4 && (g_can_skip == 1 || debug_force_skip_enabled()))
                g_skip = 1;
        } else if (g_skip == 1 && !s_headless && !s_skip_latched) {
            /* Release Ctrl/ZR skip cleanly when no longer held */
            g_skip = 0;
        }
    }

    if (!debug_menu_is_open())
        cur |= stick_keys();
    g_key_state = cur;
    edge = (BYTE)(~s_key_prev & cur);
    s_key_prev = cur;
    g_input_flags |= edge;
    if (edge & INP_OK)
        g_port_ok_from_pad = 1;
    if (edge & (INP_OK | INP_SPACE | INP_DOWN))
        s_skip_then = 0;        /* went on instead */
}

static void toggle_fullscreen(void)
{
    if (!s_win || s_headless) return;
    s_fullscreen = !s_fullscreen;
    SDL_SetWindowFullscreen(s_win, s_fullscreen ? SDL_WINDOW_FULLSCREEN_DESKTOP : 0);
    update_cursor_visible();
    s_dirty_present = 1;
}

/* The touch screen: how many fingers are on it now and where the first one is, in window
 * pixels. One finger points and clicks when it lifts, two are a right click. */
static void touch_update(int fingers, int wx, int wy)
{
    static int s_prev = 0;
    static int s_multi = 0;     /* a second finger was down since the first one landed */
    static int s_ignore = 0;    /* landed in the settings menu, which has no touch */

    if (!s_touch_on) {          /* switched off in the menu, so nothing is held down here */
        s_prev = s_multi = s_ignore = 0;
        return;
    }
    if (debug_menu_is_open() && (fingers || s_prev)) {
        s_ignore = 1;
        g_mouse_down &= (WORD)~INP_OK;
    }
    if (!s_ignore) {
        if (fingers == 1 && !s_multi) {
            win_to_game_xy(wx, wy, &g_mouse_x, &g_mouse_y);
            if (!s_prev) {
                g_mouse_down |= INP_OK;
                if (s_show_sw_cursor) {     /* the finger is the pointer */
                    s_show_sw_cursor = 0;
                    s_dirty_present = 1;
                }
            }
        } else if (fingers > 1) {
            s_multi = 1;
            g_mouse_down &= (WORD)~INP_OK;
        } else if (!fingers && s_prev) {
            if (s_multi) {
                g_input_flags |= INP_CANCEL;
            } else if (g_mouse_down & INP_OK) {
                g_input_flags |= INP_OK;
                g_port_ok_from_pad = 0;
            }
            g_mouse_down &= (WORD)~INP_OK;
        }
    }
    if (!fingers)
        s_multi = s_ignore = 0;
    s_prev = fingers;
}

#ifdef __SWITCH__
/* Not through SDL's finger events: when a finger moves, switch-sdl2 (2.28) reports it under
 * its place in the list instead of its number, which makes up one more finger that never
 * lifts, and after that no tap counts as a single one. */
static void touch_poll(void)
{
    HidTouchScreenState st = { 0 };
    int ww = 1280, wh = 720;

    if (!hidGetTouchScreenStates(&st, 1))
        return;
    SDL_GetRendererOutputSize(s_ren, &ww, &wh);
    touch_update(st.count, (int)(st.touches[0].x * (unsigned)ww / 1280),
                 (int)(st.touches[0].y * (unsigned)wh / 720));
}
#endif

static void pump_test_script(void)
{
    while (s_test_idx < s_test_count && s_virt_ms >= s_test_events[s_test_idx].at_ms) {
        const TestEvent *ev = &s_test_events[s_test_idx++];
        switch (ev->kind) {
        case 0: /* click */
            g_mouse_x = (WORD)ev->x;
            g_mouse_y = (WORD)ev->y;
            g_input_flags |= INP_OK;
            g_port_ok_from_pad = 0;
            break;
        case 1: /* rclick */
            g_mouse_x = (WORD)ev->x;
            g_mouse_y = (WORD)ev->y;
            g_input_flags |= INP_CANCEL;
            break;
        case 2: /* move */
            g_mouse_x = (WORD)ev->x;
            g_mouse_y = (WORD)ev->y;
            break;
        case 3: g_input_flags |= INP_OK; g_port_ok_from_pad = 1; break;
        case 4: g_input_flags |= INP_CANCEL; break;
        case 5: g_input_flags |= INP_DOWN; break;
        case 6: g_input_flags |= INP_UP; break;
        case 17: g_input_flags |= INP_BACKLOG; break;
        case 18: g_input_flags |= skip_buttons((BYTE)ev->x, (BYTE)ev->x); skip_buttons(0, 0); break;
        case 7: { /* dump */
            char path[640];
            snprintf(path, sizeof path, "%s/%s.bmp",
                     s_dump_dir[0] ? s_dump_dir : ".", ev->name);
            dump_bmp(path);
            fprintf(stdout, "[TEST %u ms] dumped %s (mode=%u scn=%u pos=%u disp=%u)\n",
                    (unsigned)s_virt_ms, path, (unsigned)g_game_mode,
                    (unsigned)g_script_num, (unsigned)g_script_pos, (unsigned)g_disp_state);
            fflush(stdout);
            break;
        }
        case 8: /* quit */
            game_exit(NULL);
            break;
        case 9: g_skip = 1; break;
        case 10: g_skip = 0; break;
        case 11: debug_menu_test_jump(ev->x); break;
        case 12: port_toggle_skip(); break;
        case 13: debug_menu_open_settings(); break;
        case 14: debug_menu_input(ev->x); break;   /* d-pad style key into the open menu */
        case 16: stick_update(atoi(ev->name), ev->x, ev->y); break;
        case 15: touch_update(atoi(ev->name), ev->x, ev->y); break;
        }
    }
}

#ifdef LVNS3_CROSSCHECK
#include "../tools/cross/port.h"
#endif

void pump_messages(void)
{
    int had_event = 0;
    DWORD now;

#ifdef __SWITCH__
    if (!appletMainLoop())
        game_exit(NULL);
#endif

    if (s_headless) {
#ifdef LVNS3_CROSSCHECK
        if (cross_whole() && !cross_log)
            cross_start(), cross_on = 1;
#endif
        s_virt_ms += 10;
#ifdef LVNS3_CROSSCHECK
        cross_pump();
#endif
        pump_test_script();
        if (s_virt_ms > 600000u)
            game_exit(NULL);
    } else {
        SDL_Event ev;
        while (SDL_PollEvent(&ev)) {
            had_event = 1;
            switch (ev.type) {
            case SDL_QUIT:
                game_exit(NULL);
                break;
            case SDL_WINDOWEVENT:
                if (ev.window.event == SDL_WINDOWEVENT_EXPOSED ||
                    ev.window.event == SDL_WINDOWEVENT_SIZE_CHANGED)
                    s_dirty_present = 1;
                else if (ev.window.event == SDL_WINDOWEVENT_FOCUS_LOST) {
                    g_mouse_down = 0;
                    s_ctrl_held = 0;
                }
                break;
            case SDL_MOUSEMOTION: {
                if (!s_touch_on && ev.motion.which == SDL_TOUCH_MOUSEID) break;  /* SDL makes these from touches */
                int rx = ev.motion.x, ry = ev.motion.y;
                int ox = g_mouse_x, oy = g_mouse_y;
                s_show_sw_cursor = 0;
                win_to_game_xy(rx, ry, &g_mouse_x, &g_mouse_y);
                if (abs(g_mouse_x - ox) > 2 || abs(g_mouse_y - oy) > 2)
                    s_mouse_moved = 1;
                break;
            }
            case SDL_MOUSEBUTTONDOWN:
                if (!s_touch_on && ev.button.which == SDL_TOUCH_MOUSEID) break;
                if (debug_menu_is_open()) break;
                win_to_game_xy(ev.button.x, ev.button.y, &g_mouse_x, &g_mouse_y);
                if (ev.button.button == SDL_BUTTON_LEFT)
                    g_mouse_down |= INP_OK;
                else if (ev.button.button == SDL_BUTTON_RIGHT)
                    g_mouse_down |= INP_CANCEL;
                break;
            case SDL_MOUSEBUTTONUP:
                if (!s_touch_on && ev.button.which == SDL_TOUCH_MOUSEID) break;
                if (debug_menu_is_open()) {
                    if (ev.button.button == SDL_BUTTON_RIGHT) {
                        debug_menu_input(5);
                        s_dirty_present = 1;
                    }
                    break;
                }
                win_to_game_xy(ev.button.x, ev.button.y, &g_mouse_x, &g_mouse_y);
                if (ev.button.button == SDL_BUTTON_LEFT) {
                    if (g_mouse_down & INP_OK) {
                        g_input_flags |= INP_OK;
                        g_port_ok_from_pad = 0;
                    }
                    g_mouse_down &= (WORD)~INP_OK;
                } else if (ev.button.button == SDL_BUTTON_RIGHT) {
                    if (g_mouse_down & INP_CANCEL)
                        g_input_flags |= INP_CANCEL;
                    g_mouse_down &= (WORD)~INP_CANCEL;
                }
                break;
#ifndef __SWITCH__          /* there touch_poll() asks the screen itself */
            case SDL_FINGERDOWN:
            case SDL_FINGERMOTION:
            case SDL_FINGERUP: {
                int ww = LVNS3_WIDTH, wh = LVNS3_HEIGHT;
                SDL_GetRendererOutputSize(s_ren, &ww, &wh);
                if (ev.type == SDL_FINGERDOWN)
                    s_active_fingers++;
                else if (ev.type == SDL_FINGERUP && s_active_fingers > 0)
                    s_active_fingers--;
                touch_update(s_active_fingers, (int)(ev.tfinger.x * ww), (int)(ev.tfinger.y * wh));
                break;
            }
#endif
            case SDL_KEYDOWN:
                if (ev.key.keysym.sym == SDLK_F1 && !ev.key.repeat) {
                    debug_menu_open_settings();
                    s_dirty_present = 1;
                    break;
                }
                if (ev.key.keysym.sym == SDLK_F9 && !ev.key.repeat) {
                    debug_menu_toggle();
                    s_dirty_present = 1;
                    break;
                }
                if (debug_menu_is_capturing() && !ev.key.repeat) {
                    debug_menu_capture_key((int)ev.key.keysym.scancode);
                    s_dirty_present = 1;
                    break;
                }
                if (debug_menu_is_open()) {
                    switch (ev.key.keysym.sym) {
                    case SDLK_UP:       debug_menu_input(0); break;
                    case SDLK_DOWN:     debug_menu_input(1); break;
                    case SDLK_LEFT:     debug_menu_input(2); break;
                    case SDLK_RIGHT:    debug_menu_input(3); break;
                    case SDLK_RETURN:
                    case SDLK_z:        if (!ev.key.repeat) debug_menu_input(4); break;
                    case SDLK_ESCAPE:
                    case SDLK_x:        if (!ev.key.repeat) debug_menu_input(5); break;
                    case SDLK_PAGEDOWN: debug_menu_input(6); break;
                    case SDLK_PAGEUP:   debug_menu_input(7); break;
                    }
                    s_dirty_present = 1;
                    break;
                }
                if (ev.key.repeat) break;
                if ((int)ev.key.keysym.scancode == s_key_bind[PORT_ACT_AUTO] && g_game_mode == 4) {
                    s_auto_active = !s_auto_active;
                    s_dirty_present = 1;
                } else if (ev.key.keysym.sym == SDLK_F11 ||
                    (ev.key.keysym.sym == SDLK_RETURN && (ev.key.keysym.mod & KMOD_ALT)))
                    toggle_fullscreen();
                else if ((int)ev.key.keysym.scancode == s_key_bind[PORT_ACT_SKIP])
                    port_toggle_skip();
                else if (ev.key.keysym.sym == SDLK_F2) {
                    port_set_auto_skip(!port_get_auto_skip());
                } else if (ev.key.keysym.sym == SDLK_F4) {
                    g_fast_datetime = g_fast_datetime ? 0 : 1;
                    cfg_save();
                }
                break;
            case SDL_CONTROLLERBUTTONDOWN:
                if (debug_menu_is_capturing()) {
                    debug_menu_capture_pad((int)ev.cbutton.button);
                    s_dirty_present = 1;
                    break;
                }
                if (ev.cbutton.button == SDL_CONTROLLER_BUTTON_START) {
                    if (debug_menu_is_open()) {
                        debug_menu_open_settings(); /* toggles closed */
                    } else if (s_pad) {
                        int zl = SDL_GameControllerGetAxis(s_pad, SDL_CONTROLLER_AXIS_TRIGGERLEFT);
                        int zr = SDL_GameControllerGetAxis(s_pad, SDL_CONTROLLER_AXIS_TRIGGERRIGHT);
                        if (zl > 16000 && zr > 16000)
                            debug_menu_toggle();
                        else
                            debug_menu_open_settings();
                    } else {
                        debug_menu_open_settings();
                    }
                    s_dirty_present = 1;
                    break;
                }
                if (debug_menu_is_open()) {
                    switch (ev.cbutton.button) {
                    case SDL_CONTROLLER_BUTTON_DPAD_UP:       debug_menu_input(0); break;
                    case SDL_CONTROLLER_BUTTON_DPAD_DOWN:     debug_menu_input(1); break;
                    case SDL_CONTROLLER_BUTTON_DPAD_LEFT:     debug_menu_input(2); break;
                    case SDL_CONTROLLER_BUTTON_DPAD_RIGHT:    debug_menu_input(3); break;
                    case PAD_BTN_OK:                          debug_menu_input(4); break;
                    case PAD_BTN_CANCEL:                      debug_menu_input(5); break;
                    case SDL_CONTROLLER_BUTTON_LEFTSHOULDER:  debug_menu_input(6); break;
                    case SDL_CONTROLLER_BUTTON_RIGHTSHOULDER: debug_menu_input(7); break;
                    }
                    s_dirty_present = 1;
                    break;
                }
                if ((int)ev.cbutton.button == s_pad_bind[PORT_ACT_AUTO] && g_game_mode == 4) {
                    s_auto_active = !s_auto_active;
                    s_dirty_present = 1;
                }
                break;
            case SDL_CONTROLLERDEVICEADDED:
                if (!s_pad && SDL_IsGameController(ev.cdevice.which))
                    s_pad = SDL_GameControllerOpen(ev.cdevice.which);
                break;
            case SDL_CONTROLLERDEVICEREMOVED:
                if (s_pad && ev.cdevice.which ==
                    SDL_JoystickInstanceID(SDL_GameControllerGetJoystick(s_pad))) {
                    SDL_GameControllerClose(s_pad);
                    s_pad = NULL;
                }
                break;
            }
        }
#ifdef __SWITCH__
        touch_poll();
#endif
        /* The triggers send no button events. One going down counts as a press
         * where the buttons do above: for a binding being chosen and for auto read. */
        if (s_pad) {
            static int s_trig_prev[2];
            int t;
            for (t = 0; t < 2; t++) {
                int code = t ? PORT_PAD_ZL : PORT_PAD_ZR;
                int down = SDL_GameControllerGetAxis(s_pad, t ? SDL_CONTROLLER_AXIS_TRIGGERLEFT
                                                               : SDL_CONTROLLER_AXIS_TRIGGERRIGHT) > 16000;
                if (down && !s_trig_prev[t]) {
                    if (debug_menu_is_capturing()) {
                        debug_menu_capture_pad(code);
                        s_dirty_present = 1;
                    } else if (!debug_menu_is_open() && code == s_pad_bind[PORT_ACT_AUTO] && g_game_mode == 4) {
                        s_auto_active = !s_auto_active;
                        s_dirty_present = 1;
                    }
                }
                s_trig_prev[t] = down;
            }
        }
    }

    /* 80 ms periodic weather tick, ahead of the rest like the original's messages
     * (Win32 SetTimer(g_hwnd, 1, 80, NULL)) */
    now = lvns3_GetTickCount();
    if (now - s_last_timer_ms >= 80) {
        s_last_timer_ms = now;
        if (g_weather && !g_in_transition)
            weather_redraw();
    }
    random_byte(2);
    poll_keys_and_pad();
    cd_poll_loop();

    if (s_dirty_present && (s_headless || now - s_last_present_ms >= 14))
        present_front();
#ifdef __SWITCH__
    /* Docking switches the display without any event from SDL, and the TV stays
     * black until a new frame arrives: show the last one again while idle. */
    else if (!s_headless && now - s_last_present_ms >= 100)
        present_argb();
#endif

    if (!s_headless && !had_event)
        SDL_Delay(1);
}

static int elapsed_ms(DWORD t0)
{
    int d = (int)(lvns3_GetTickCount() - t0);
    return d < 0 ? -d : d;
}

DWORD tick(void) { return lvns3_GetTickCount(); }

void wait_ticks(int n)
{
    DWORD t0;
    short count = (short)n;
    if (!count) return;
    t0 = lvns3_GetTickCount();
    for (;;) {
        pump_messages();
        if (elapsed_ms(t0) > count * 10 || g_skip == 1)
            return;
    }
}

void wait_since(DWORD t0, int n)
{
    short count = (short)n;
    for (;;) {
        pump_messages();
        if (elapsed_ms(t0) > count * 10 || g_skip == 1)
            return;
    }
}

void wait_confirm(void)
{
    g_input_flags &= (WORD)~(INP_OK | INP_SPACE);
    while (!(g_input_flags & (INP_OK | INP_SPACE)))
        pump_messages();
    g_input_flags &= (WORD)~(INP_OK | INP_SPACE);
}

int wait_click(void)
{
    g_input_flags &= (WORD)~(INP_CANCEL | INP_OK | INP_SPACE);
    while (!(g_input_flags & (INP_CANCEL | INP_OK | INP_SPACE)))
        pump_messages();
    return g_input_flags & (INP_CANCEL | INP_OK | INP_SPACE);
}

int wait_ticks_or_click(int n)
{
    DWORD t0 = tick();
    g_input_flags &= (WORD)~(INP_OK | INP_SPACE);
    for (;;) {
        if (g_input_flags & (INP_OK | INP_SPACE))
            return 1;
        pump_messages();
        if (elapsed_ms(t0) > n * 10 || g_skip == 1)
            return 0;
    }
}

void cursor_set_pos(int x, int y)
{
    if (x < 0) x = 0;
    if (x >= LVNS3_WIDTH) x = LVNS3_WIDTH - 1;
    if (y < 0) y = 0;
    if (y >= LVNS3_HEIGHT) y = LVNS3_HEIGHT - 1;
    g_mouse_x = (WORD)x;
    g_mouse_y = (WORD)y;
    if (s_show_sw_cursor)
        s_dirty_present = 1;
    else if (!s_headless && s_win && s_dst_rect.w > 0 && s_dst_rect.h > 0) {
        int wx = s_dst_rect.x + (x * s_dst_rect.w) / LVNS3_WIDTH;
        int wy = s_dst_rect.y + (y * s_dst_rect.h) / LVNS3_HEIGHT;
        SDL_WarpMouseInWindow(s_win, wx, wy);
    }
}

static int pointer_near(int x, int y)
{
    return abs(g_mouse_x - x) <= 2 && abs(g_mouse_y - y) <= 2;
}

/* Is there a pointer on the screen now? The Switch draws one only once the left stick moves
 * it; the d-pad and a touch put it away. On a PC the system's shows wherever the game wants one. */
int port_pointer_shown(void)
{
#ifdef __SWITCH__
    return s_cursor_visible && s_show_sw_cursor;
#else
    return s_cursor_visible;
#endif
}

/* The original's glide, half of what is left at each step. A hand on the mouse stops it
 * there like in the original; anything else, such as a drifting stick, makes it jump to
 * the end. So does a hidden pointer: nobody would see it go. */
void port_cursor_glide(int x, int y)
{
    int cx = g_mouse_x, cy = g_mouse_y, px, py, step;
    int shown = port_pointer_shown();

    for (step = 0; shown && step < 16; step++) {
        if (abs(cx - x) <= 1 && abs(cy - y) <= 1)
            break;
        px = cx;
        py = cy;
        cx = (cx + x) / 2;
        cy = (cy + y) / 2;
        cursor_set_pos(cx, cy);
        s_mouse_moved = 0;
        wait_ticks(1);
        /* SDL reports the moves made here too, rounded and maybe one step late */
        if (!pointer_near(cx, cy) && !pointer_near(px, py)) {
            if (s_mouse_moved)
                return;
            break;
        }
    }
    cursor_set_pos(x, y);
}

void input_clear(void)
{
    g_input_flags = 0;
}

BYTE check_ninomae(void)
{
    return s_ninomae_flag;
}

void port_set_ninomae(int on) { s_ninomae_flag = on ? 1 : 0; }
int  port_get_ninomae(void)   { return s_ninomae_flag ? 1 : 0; }

void game_exit(const char *msg)
{
    if (msg && msg[0])
        fprintf(stderr, "lvns3 fatal: %s\n", msg);
    if (s_in_game)
        longjmp(s_exit_jmp, msg ? 2 : 1);
    exit(msg ? 1 : 0);
}

/* =========================================================================
 * 6. Asset / CUE / LVNS3.EXE Discovery & Initialization
 * ========================================================================= */
static uint8_t *read_whole_file(const char *path, size_t *out_len)
{
    FILE   *f = fopen(path, "rb");
    long    sz;
    uint8_t *buf;
    if (!f) return NULL;
    fseek(f, 0, SEEK_END);
    sz = ftell(f);
    fseek(f, 0, SEEK_SET);
    if (sz <= 0) { fclose(f); return NULL; }
    buf = (uint8_t *)malloc((size_t)sz);
    if (!buf) { fclose(f); return NULL; }
    if (fread(buf, 1, (size_t)sz, f) != (size_t)sz) { free(buf); fclose(f); return NULL; }
    fclose(f);
    *out_len = (size_t)sz;
    return buf;
}

static int find_cue_in_dir(const char *dir, char *out, size_t outlen)
{
    DIR *d = opendir(dir);
    struct dirent *de;
    if (!d) return 0;
    while ((de = readdir(d)) != NULL) {
        if (has_ext_icase(de->d_name, ".cue")) {
            snprintf(out, outlen, "%s/%s", dir, de->d_name);
            closedir(d);
            return 1;
        }
    }
    closedir(d);
    return 0;
}

static int try_load_exe_from_dir_or_disc(const char *dir, const char *explicit_exe,
                                         char *errbuf, size_t errlen)
{
    static const char *const names[] = { "LVNS3.EXE", "LVNS3.EX" };
    uint8_t *buf = NULL;
    size_t   len = 0;
    char     path[1024];
    int      i;

    if (explicit_exe && explicit_exe[0]) {
        buf = read_whole_file(explicit_exe, &len);
        if (buf) {
            int rc = exe_data_load(buf, len, errbuf, errlen);
            free(buf);
            return rc;
        }
    }

    /* 1. Try loose EXE files in game dir */
    for (i = 0; i < 2; i++) {
        if (find_in_dir(dir, names[i], path, sizeof path)) {
            buf = read_whole_file(path, &len);
            if (buf) {
                if (exe_data_load(buf, len, errbuf, errlen) == 0) {
                    free(buf);
                    return 0;
                }
                free(buf);
            }
        }
    }

    /* 2. Try reading LVNS3.EXE / LVNS3.EX directly from the BIN/CUE ISO9660 track */
    if (s_has_disc) {
        for (i = 0; i < 2; i++) {
            buf = disc_read_file(&s_disc, names[i], &len);
            if (buf) {
                if (exe_data_load(buf, len, errbuf, errlen) == 0) {
                    free(buf);
                    return 0;
                }
                free(buf);
            }
        }
    }

    snprintf(errbuf, errlen,
             "Could not locate original 1997 LVNS3.EXE / LVNS3.EX in %s or CD image", dir);
    return -1;
}

static void load_test_script(const char *path)
{
    FILE *f = fopen(path, "rb");
    char  line[256];
    if (!f) {
        fprintf(stderr, "lvns3: failed to open test script: %s\n", path);
        return;
    }
    while (fgets(line, sizeof line, f) && s_test_count < 256) {
        unsigned t = 0;
        char cmd[32], arg[64];
        int x = 0, y = 0;
        if (line[0] == '#' || line[0] == '\n' || line[0] == '\r')
            continue;
        if (sscanf(line, "%u %31s", &t, cmd) != 2)
            continue;
        TestEvent *ev = &s_test_events[s_test_count];
        memset(ev, 0, sizeof *ev);
        ev->at_ms = t;
        if (strcmp(cmd, "click") == 0 && sscanf(line, "%u %*s %d %d", &t, &x, &y) == 3) {
            ev->kind = 0; ev->x = x; ev->y = y; s_test_count++;
        } else if (strcmp(cmd, "rclick") == 0 && sscanf(line, "%u %*s %d %d", &t, &x, &y) == 3) {
            ev->kind = 1; ev->x = x; ev->y = y; s_test_count++;
        } else if (strcmp(cmd, "move") == 0 && sscanf(line, "%u %*s %d %d", &t, &x, &y) == 3) {
            ev->kind = 2; ev->x = x; ev->y = y; s_test_count++;
        } else if (strcmp(cmd, "ok") == 0)     { ev->kind = 3; s_test_count++; }
        else if (strcmp(cmd, "cancel") == 0)   { ev->kind = 4; s_test_count++; }
        else if (strcmp(cmd, "down") == 0)     { ev->kind = 5; s_test_count++; }
        else if (strcmp(cmd, "up") == 0)       { ev->kind = 6; s_test_count++; }
        else if (strcmp(cmd, "backlog") == 0)  { ev->kind = 17; s_test_count++; }
        else if (strcmp(cmd, "dump") == 0 && sscanf(line, "%u %*s %63s", &t, arg) == 2) {
            ev->kind = 7; snprintf(ev->name, sizeof ev->name, "%s", arg); s_test_count++;
        } else if (strcmp(cmd, "quit") == 0)   { ev->kind = 8; s_test_count++; }
        else if (strcmp(cmd, "skip_on") == 0)  { ev->kind = 9; s_test_count++; }
        else if (strcmp(cmd, "skip_off") == 0) { ev->kind = 10; s_test_count++; }
        else if (strcmp(cmd, "tab") == 0)      { ev->kind = 12; s_test_count++; }
        else if (strcmp(cmd, "menu") == 0)     { ev->kind = 13; s_test_count++; }
        else if (strcmp(cmd, "ui") == 0 && sscanf(line, "%u %*s %d", &t, &x) == 2) {
            ev->kind = 14; ev->x = x; s_test_count++;
        } else if (strcmp(cmd, "btn") == 0 && sscanf(line, "%u %*s %x", &t, &x) == 2) {
            ev->kind = 18; ev->x = x; s_test_count++;   /* skip_buttons() bits, pressed and let go */
        } else if (strcmp(cmd, "jump") == 0 && sscanf(line, "%u %*s %x", &t, &x) == 2) {
            ev->kind = 11; ev->x = x; s_test_count++;
        } else if (strcmp(cmd, "touch") == 0 && sscanf(line, "%u %*s %63s %d %d", &t, arg, &x, &y) == 4) {
            ev->kind = 15; ev->x = x; ev->y = y;    /* fingers, x, y */
            snprintf(ev->name, sizeof ev->name, "%s", arg); s_test_count++;
        } else if (strcmp(cmd, "stick") == 0 && sscanf(line, "%u %*s %63s %d %d", &t, arg, &x, &y) == 4) {
            ev->kind = 16; ev->x = x; ev->y = y;    /* 0 left / 1 right, x, y (-32768..32767) */
            snprintf(ev->name, sizeof ev->name, "%s", arg); s_test_count++;
        }
    }
    fclose(f);
}

static void init_buffers_and_globals(void)
{
    DWORD image_bytes = (DWORD)(LVNS3_WIDTH * LVNS3_HEIGHT);
    BITMAPINFOHEADER bmih;
    int i;

    mem_init();

    g_hwnd           = (HWND)(uintptr_t)1;
    g_hpal           = (HPALETTE)(uintptr_t)1;
    g_fb_width       = LVNS3_WIDTH;
    g_fb_height      = LVNS3_HEIGHT;
    g_client_w       = LVNS3_WIDTH;
    g_client_h       = LVNS3_HEIGHT;
    g_screen_w       = LVNS3_WIDTH;
    g_screen_h       = LVNS3_HEIGHT;
    g_bpp            = 8;
    g_pal_steps      = 256;
    g_window_mode    = 40003;
    g_disp_state     = DISP_BLACK;
    g_text_speed     = 1;
    g_cd_present     = 1;
    g_se_enabled     = 1;
    g_auto_cursor    = 1;
    g_weather_enable = 1;
    settings_defaults();
    g_force_fade     = 0;

    g_bg_shown   = 0xFF;
    g_bg_stored  = 0xFF;
    g_cg_v       = 0xFF;
    g_cg_h       = 0xFF;
    g_cd_current = 0xFF;
    g_se_current = 0xFF;
    for (i = 0; i < 6; i++) {
        g_chr_order[i] = 0xFFFF;
        g_chr_id[i]    = 0xFFFF;
    }
    g_chr_pal_slot[0]   = g_chr_pal_slot[1]   = 0xFFFFFFFFu;
    g_chr_pal_locked[0] = g_chr_pal_locked[1] = 0xFFFFFFFFu;

    memset(g_vars, 0, 210);
    memset(g_gs_save + 0x120, 0, 210);
    memset(g_seen_flags, 0, 512);
    memset(g_gs_save + 0x1FE, 0, 512);

#ifndef LVNS3_PLAIN     /* the original leaves them empty until a new game or a load */
    /* Load default hero names (藤田 / 浩之 / ヒロ / ひろゆき / ヒロユキ) */
    for (i = 0; i < 5; i++) {
        name_load_default(g_hero_names[i], i);
        memcpy(g_gs_prev + 0xB4 + i * 12, g_hero_names[i], 12);
        memcpy(g_gs_save + 0xB4 + i * 12, g_hero_names[i], 12);
    }
#endif

    /* Default white palette + text colors at 0xE4..0xEB */
    for (i = 0; i < PAL_COUNT; i++) {
        g_pal_default[i].peRed   = 0xFF;
        g_pal_default[i].peGreen = 0xFF;
        g_pal_default[i].peBlue  = 0xFF;
        g_pal_default[i].peFlags = PC_RESERVED;
    }
    pal_set_text_colors();
    pal_copy_all(g_pal_cur, g_pal_default);
    pal_copy_all(g_pal_disp, g_pal_default);
    pal_copy_all(g_pal_bg, g_pal_default);
    memcpy(s_hw_pal, g_pal_disp, sizeof(PALETTEENTRY) * PAL_COUNT);

    /* Allocate front & back 640x480 8-bit bottom-up DIBs */
    memset(&bmih, 0, sizeof bmih);
    bmih.biSize        = sizeof(BITMAPINFOHEADER);
    bmih.biWidth       = LVNS3_WIDTH;
    bmih.biHeight      = LVNS3_HEIGHT;
    bmih.biPlanes      = 1;
    bmih.biBitCount    = 8;
    bmih.biCompression = BI_RGB;
    bmih.biSizeImage   = image_bytes;

    g_front_buffer  = mem_alloc(image_bytes + 3624, "VmemDIB");
    g_front_bmi     = (BITMAPINFO *)mem_lock(g_front_buffer);
    g_front_pal_idx = (WORD *)((BYTE *)g_front_bmi + sizeof(BITMAPINFOHEADER));
    g_front_pixels  = (BYTE *)g_front_bmi + LVNS3_DIB_PIXELS;
    g_front_bmi->bmiHeader = bmih;
    for (i = 0; i < PAL_COUNT; i++) g_front_pal_idx[i] = (WORD)i;
    for (; i < 256; i++)            g_front_pal_idx[i] = 0;
    memset(g_front_pixels, PAL_TEXT_BLACK, image_bytes);

    g_back_buffer  = mem_alloc(image_bytes + 3624, "VbufDIB");
    {
        BITMAPINFO *bb = (BITMAPINFO *)mem_lock(g_back_buffer);
        WORD       *bp = (WORD *)((BYTE *)bb + sizeof(BITMAPINFOHEADER));
        g_back_pixels  = (BYTE *)bb + LVNS3_DIB_PIXELS;
        bb->bmiHeader  = bmih;
        for (i = 0; i < PAL_COUNT; i++) bp[i] = (WORD)i;
        for (; i < 256; i++)            bp[i] = 0;
        memset(g_back_pixels, PAL_TEXT_BLACK, image_bytes);
    }

    cfg_load();
}

static void show_startup_error(const char *msg)
{
    fprintf(stderr, "lvns3 startup error: %s\n", msg);
    if (!s_headless)
        SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "ToHeart (lvns3-decomp)", msg, s_win);
}

int main(int argc, char **argv)
{
    const char *arg_dir  = NULL;
    const char *arg_save = NULL;
    const char *arg_cue  = NULL;
    const char *arg_exe  = NULL;
    const char *arg_scr  = NULL;
    char        cue_path[1024];
    char        errbuf[512];
    DWORD       pak_len = 0;
    int         i;
    volatile int rc = 0;

    cue_path[0] = '\0';
    errbuf[0]   = '\0';

    for (i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--data-dir") == 0 && i + 1 < argc) arg_dir  = argv[++i];
        else if (strcmp(argv[i], "--save-dir") == 0 && i + 1 < argc) arg_save = argv[++i];
        else if (strcmp(argv[i], "--cue") == 0 && i + 1 < argc) arg_cue  = argv[++i];
        else if (strcmp(argv[i], "--exe") == 0 && i + 1 < argc) arg_exe  = argv[++i];
        else if (strcmp(argv[i], "--script") == 0 && i + 1 < argc) arg_scr = argv[++i];
        else if (strcmp(argv[i], "--dump-dir") == 0 && i + 1 < argc)
            snprintf(s_dump_dir, sizeof s_dump_dir, "%s", argv[++i]);
        else if (strcmp(argv[i], "--headless") == 0) s_headless = 1;
        else if (strcmp(argv[i], "--ninomae") == 0)  s_ninomae_flag = 1;
    }

    /* Locate game directory */
    if (arg_dir) {
        snprintf(g_game_dir, sizeof g_game_dir, "%s", arg_dir);
    } else {
        const char *candidates[6];
        int nc = 0, c;
        char argv0_dir[512];
        if (argc > 0 && argv[0] && argv[0][0]) {
            const char *sl1 = strrchr(argv[0], '/');
            const char *sl2 = strrchr(argv[0], '\\');
            const char *sl  = (sl1 && sl2) ? (sl1 > sl2 ? sl1 : sl2) : (sl1 ? sl1 : sl2);
            if (sl && (size_t)(sl - argv[0]) < sizeof argv0_dir) {
                memcpy(argv0_dir, argv[0], (size_t)(sl - argv[0]));
                argv0_dir[sl - argv[0]] = '\0';
                candidates[nc++] = argv0_dir;
            }
        }
        candidates[nc++] = ".";
#ifdef __SWITCH__
        candidates[nc++] = "sdmc:/switch/lvns3-nx";
        candidates[nc++] = "sdmc:/switch/toheart";
        candidates[nc++] = "sdmc:/switch/lvns3";
#endif
        snprintf(g_game_dir, sizeof g_game_dir, ".");
        for (c = 0; c < nc; c++) {
            char tmp[1024];
            if (find_in_dir(candidates[c], "LVNS3DAT.PAK", tmp, sizeof tmp) ||
                find_cue_in_dir(candidates[c], tmp, sizeof tmp)) {
                snprintf(g_game_dir, sizeof g_game_dir, "%s", candidates[c]);
                break;
            }
        }
    }

    snprintf(s_save_dir, sizeof s_save_dir, "%s", arg_save ? arg_save : g_game_dir);
    snprintf(s_cfg_path, sizeof s_cfg_path, "%s/lvns3_port.cfg", s_save_dir);

    /* Open BIN/CUE disc image if present */
    if (arg_cue) {
        snprintf(cue_path, sizeof cue_path, "%s", arg_cue);
    } else {
        find_cue_in_dir(g_game_dir, cue_path, sizeof cue_path);
    }
    if (cue_path[0]) {
        if (disc_open(&s_disc, cue_path) == 0)
            s_has_disc = 1;
    }

    /* Initialize SDL video & controller */
    if (!s_headless) {
        /* On Switch the software pointer stays hidden until the left stick
         * is moved; showing it from the start drew
         * a stray pointer at (0,0) before the first frame. */
        if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_GAMECONTROLLER | SDL_INIT_AUDIO) != 0) {
            fprintf(stderr, "SDL_Init failed: %s\n", SDL_GetError());
            return 1;
        }
        SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY, "1");
#ifdef __SWITCH__
        s_win = SDL_CreateWindow("Leaf Visual Novel Series Vol.3 「Ｔｏ Ｈｅａｒｔ」", 0, 0, 1280, 720, SDL_WINDOW_FULLSCREEN);
#else
        s_win = SDL_CreateWindow("Leaf Visual Novel Series Vol.3 「Ｔｏ Ｈｅａｒｔ」",
                                 SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
                                 LVNS3_WIDTH, LVNS3_HEIGHT, SDL_WINDOW_RESIZABLE);
#endif
        if (!s_win) {
            fprintf(stderr, "SDL_CreateWindow failed: %s\n", SDL_GetError());
            SDL_Quit();
            return 1;
        }
#ifdef __SWITCH__
        s_ren = SDL_CreateRenderer(s_win, -1,
                                   SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
#else
        s_ren = SDL_CreateRenderer(s_win, -1, SDL_RENDERER_ACCELERATED);
#endif
        if (!s_ren)
            s_ren = SDL_CreateRenderer(s_win, -1, SDL_RENDERER_SOFTWARE);
        s_tex = SDL_CreateTexture(s_ren, SDL_PIXELFORMAT_ARGB8888,
                                  SDL_TEXTUREACCESS_STREAMING,
                                  LVNS3_WIDTH, LVNS3_HEIGHT);
        for (i = 0; i < SDL_NumJoysticks(); i++) {
            if (SDL_IsGameController(i)) {
                s_pad = SDL_GameControllerOpen(i);
                break;
            }
        }
    }

    /* Load .data tables from the user's original 1997 LVNS3.EXE */
    if (try_load_exe_from_dir_or_disc(g_game_dir, arg_exe, errbuf, sizeof errbuf) != 0) {
        show_startup_error(errbuf);
        goto cleanup;
    }

    set_game_cursor();

    if (arg_scr)
        load_test_script(arg_scr);

    init_buffers_and_globals();
    if (s_scale_mode != 0)
        apply_scale_mode();

    /* Initialize audio mixer */
    if (!s_headless) {
        if (s_has_disc)
            audio_use_disc(&s_disc);
        audio_init(g_game_dir);
        audio_set_bgm_volume(s_bgm_vol);
        audio_set_se_volume(s_se_vol);
    }

    /* Engine startup (mirrors src/win32.c game_init()) */
    cd_open(0);
    if (!pak_init()) {
        show_startup_error("Failed to open LVNS3DAT.PAK / LVNS3SCN.PAK");
        rc = 1;
        goto cleanup;
    }
    g_font = pak_load("KNJ_ALL.KNJ", &pak_len, 0);
    if (!g_font) {
        show_startup_error("Failed to load KNJ_ALL.KNJ");
        rc = 1;
        goto cleanup;
    }
    g_chr_pal = pak_load("CHR_PAL.DAT", &pak_len, 0);
    if (!g_chr_pal) {
        show_startup_error("Failed to load CHR_PAL.DAT");
        rc = 1;
        goto cleanup;
    }

    album_load();
    font_select();
    g_weather_buf = mem_alloc(0x3C00, "WEATHER BUF");
    g_weather_sem = (HANDLE)(uintptr_t)1;

    /* Enter the original decompiled game_main() (0x40DD80) */
    s_in_game = 1;
    if (setjmp(s_exit_jmp) == 0) {
#ifdef LVNS3_CROSSCHECK
        cross_clock(1000);
        if (!cross_whole())
            cross_main();
#endif
        game_main();
    }
    s_in_game = 0;
#ifdef LVNS3_CROSSCHECK
    cross_end("the program ended");
#endif

cleanup:
    cd_close();
    if (!s_headless)
        audio_quit();
    pak_close();
    if (s_has_disc)
        disc_close(&s_disc);
    mem_free_all();
    if (s_pad) SDL_GameControllerClose(s_pad);
    if (s_cursor) SDL_FreeCursor(s_cursor);
    if (s_tex) SDL_DestroyTexture(s_tex);
    if (s_ren) SDL_DestroyRenderer(s_ren);
    if (s_win) SDL_DestroyWindow(s_win);
    if (!s_headless) SDL_Quit();
    return rc;
}
