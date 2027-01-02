/* Shared definitions for lvns3-decomp (LVNS3.EXE, ToHeart, Leaf 1997).
 *
 * Readable reconstruction of the engine's global structures, palette layout,
 * input flags, and cross-module prototypes. Every global keeps its original
 * virtual address in the 1997 CD binary (SHA-1 d0af21cf49baa831759d46c77cc412c186228e4b).
 *
 * When compiled with -DLVNS3_PORT (the SDL2 PC/Switch port), includes
 * port/compat.h instead of <windows.h> and aliases all overlapping GameState
 * (0x434C40) and Album (0x43DCB0) fields directly into their packed byte buffers
 * so save/load/album serialization stays 100% bit-exact.
 */
#ifndef LVNS3_H
#define LVNS3_H

#ifdef LVNS3_PORT
#include "compat.h"
#else
#include <windows.h>
#include <mmsystem.h>
#endif

/* PORT_EXTRAS marks what the port deliberately does otherwise than the original:
 * backlog button, auto mode, skipping the opening at any time, pointer straight to the
 * default entry, defined colours where it reads uninitialised memory. -DLVNS3_PLAIN leaves all of it out, for tools/cross. */
#if defined(LVNS3_PORT) && !defined(LVNS3_PLAIN)
#define PORT_EXTRAS
#endif

/* During the Leaf logo and the opening a key ends the fade or transition that is running */
#ifdef PORT_EXTRAS
extern int g_port_fade_skip;
#define FADE_CUT() (g_port_fade_skip && (g_input_flags & (INP_OK | INP_CANCEL | INP_SPACE)))
#else
#define FADE_CUT() 0
#endif

/* Framebuffer geometry & DIB header offset (BITMAPINFOHEADER + 256 RGBQUAD) */
#define LVNS3_WIDTH      640
#define LVNS3_HEIGHT     480
#define LVNS3_DIB_PIXELS (40 + 256 * 4)

/* Palette layout (236 entries: 0x00..0xEB) */
#define PAL_COUNT        236
#define PAL_CHR_BANK0    124   /* 124..171: character palette bank 0 (48 entries) */
#define PAL_CHR_BANK1    172   /* 172..219: character palette bank 1 (48 entries) */
#define PAL_WEATHER      220   /* 220..227 (0xDC..0xE3): rain / sakura petals     */
#define PAL_TEXT_BLACK   0xE4  /* shadow / black                                  */
#define PAL_TEXT_WHITE   0xE5  /* normal text / highlighted menu item             */
#define PAL_TEXT_GREY    0xE6  /* dimmed / unselected menu item                   */
#define PAL_TEXT_DARK    0xE7  /* disabled menu item                              */
#define PAL_TEXT_CURSOR  0xE8  /* name-entry hover/cursor                         */

/* Display states (g_disp_state @ 0x436F87) */
enum {
    DISP_BLACK  = 0,
    DISP_NORMAL = 1,
    DISP_WHITE  = 2,
    DISP_DIM    = 3
};

/* Latched input bitmask (g_input_flags @ 0x43236C) */
#define INP_UP     0x01
#define INP_RIGHT  0x02
#define INP_DOWN   0x04
#define INP_LEFT   0x08
#define INP_CANCEL 0x10   /* right-click / Escape / Home */
#define INP_OK     0x20   /* left-click / Enter          */
#define INP_SPACE  0x40   /* Space                       */
#ifdef LVNS3_PORT
#define INP_BACKLOG 0x80  /* direct backlog shortcut (Switch X / gamepad) */
extern int g_port_in_dialogue;
extern int g_port_ok_from_pad;   /* last INP_OK came from a button or key, not a pointer */
extern int g_port_free_cursor;   /* the d-pad steers the pointer (name entry): keep it visible */
int  port_skip_then(void);       /* INP_CANCEL / INP_BACKLOG: Y or X stopped skipping, open it at the next text */
int  port_skip_then_take(void);  /* the same, and forget it */
int  port_pointer_shown(void);   /* a pointer is on the screen now */
void port_cursor_glide(int x, int y);   /* the original's glide if the pointer shows, else a jump */
#endif

/* Tracked GlobalAlloc slot (g_mem_table @ 0x430750, 256 entries x 28 bytes) */
typedef struct MemSlot {
    HGLOBAL h;
    DWORD   size;
    char    tag[16];
    DWORD   pad;
} MemSlot;

/* LF2 ("LEAF256\0") 24-byte image header */
typedef struct Lf2Header {
    char magic[8];
    WORD x, y;
    WORD w, h;
    BYTE flags;
    BYTE trans_idx;
    BYTE pad[4];
    WORD colors;
} Lf2Header;

/* Scenario backlog history entry (0x435042, 4 bytes) */
typedef struct HistEntry {
    WORD scn;
    WORD msg;
} HistEntry;

/* Memories Album entry (0x43DD9C, 32 bytes) */
typedef struct AlbumEntry {
    BYTE bg;            /* +0x00: background id (0xFF none) */
    BYTE cg_v;          /* +0x01: V-CG id (0xFF none) */
    BYTE cg_h;          /* +0x02: H-CG id (0xFF none) */
    BYTE weather;       /* +0x03: weather mode */
    BYTE filter;        /* +0x04: colour filter */
    BYTE day;           /* +0x05: var 0xAB (day of Mar/Apr/May, 0xFF none) */
    BYTE weekday;       /* +0x06: var 0xAD (0..6) */
    BYTE mark;          /* +0x07: scratch flag during sort/dedup */
    WORD chr_id[6];     /* +0x08..+0x13: character sprite IDs */
    WORD chr_order[6];  /* +0x14..+0x1F: character draw Z-order */
} AlbumEntry;

/* 9028-byte (0x2344) game state / save block (g_gs_now @ 0x434C40).
 * See docs/save.md for the complete field map. */
#define SAVE_SIZE        9028
#define SAVE_KEY_LEN     179
#define HIST_MAX         2000

/* LVNS3.ALB (0x2100 = 8448 bytes): 256 x 32-byte photo entries at +0xEC.
 * See docs/extras-and-endings.md for the full layout. */
#define ALBUM_SIZE       0x2100
#define ALBUM_MAX        256
#define ALBUM_KEY_LEN    227

/* Core globals (see symbols/globals.csv for full list) */
extern HINSTANCE    g_hinst;              /* 0x43C254 */
extern HWND         g_hwnd;               /* 0x432384 */
extern HPALETTE     g_hpal;               /* 0x43BDF8 */
extern HGLOBAL      g_front_buffer;       /* 0x43487C */
extern HGLOBAL      g_back_buffer;        /* 0x43B630 */
extern BYTE        *g_front_pixels;       /* 0x4324FC */
extern BYTE        *g_back_pixels;        /* 0x43B66C */
extern WORD         g_fb_width;           /* 0x4324F2: 640 */
extern WORD         g_fb_height;          /* 0x4324F4: 480 */
extern WORD         g_bpp;                /* 0x43B628 */
extern WORD         g_client_w;           /* 0x43B62A */
extern WORD         g_client_h;           /* 0x43B62C */
extern WORD         g_screen_w;           /* 0x432388 */
extern WORD         g_screen_h;           /* 0x43238A */
extern short        g_menu_height;        /* 0x436F88 */
extern RECT         g_dirty_rect;         /* 0x43CA40 */

extern PALETTEENTRY g_pal_cur[PAL_COUNT];   /* 0x434890 */
extern PALETTEENTRY g_pal_base[PAL_COUNT];  /* 0x43B680 */
extern PALETTEENTRY g_pal_saved[PAL_COUNT]; /* 0x43BA40 */
extern PALETTEENTRY g_pal_bg[PAL_COUNT];    /* 0x43BEA0 */
extern PALETTEENTRY g_pal_prev[PAL_COUNT];  /* 0x43C270 */
extern PALETTEENTRY g_pal_disp[PAL_COUNT];  /* 0x43C650 */
extern BYTE         g_disp_state;           /* 0x436F87 */
extern WORD         g_pal_steps;            /* 0x43C624 */

extern WORD         g_input_flags;        /* 0x43236C */
extern WORD         g_mouse_x;            /* 0x4324F6 */
extern WORD         g_mouse_y;            /* 0x4324F0 */
extern WORD         g_mouse_down;         /* 0x43B626 */
extern BYTE         g_key_state;          /* 0x43CA34 */

extern BYTE        *g_gs_now;             /* 0x428564 -> 0x434C40 */
extern BYTE        *g_gs_prev;            /* 0x428568 -> 0x4392E0 */
extern BYTE        *g_gs_tmp;             /* 0x42856C -> 0x432530 */
extern BYTE        *g_gs_save;            /* 0x428570 -> 0x436F90 */
extern BYTE         g_album_buf[ALBUM_SIZE]; /* 0x43DCB0 */

#ifdef LVNS3_PORT
/* Packed backing blocks for 1:1 save/album serialization on 64-bit hosts */
extern BYTE         g_gs_now_buf[SAVE_SIZE];
extern BYTE         g_gs_prev_buf[SAVE_SIZE];
extern BYTE         g_gs_tmp_buf[SAVE_SIZE];
extern BYTE         g_gs_save_buf[SAVE_SIZE];

#define g_hero_names      (*(WORD (*)[5][6])(g_gs_now_buf + 0x0B4))
#define g_weather         (*(BYTE *)(g_gs_now_buf + 0x0F0))
#define g_chr_order       (*(WORD (*)[6])(g_gs_now_buf + 0x0F2))
#define g_script_pos      (*(WORD *)(g_gs_now_buf + 0x0FE))
#define g_script_num      (*(WORD *)(g_gs_now_buf + 0x100))
#define g_cd_current      (*(BYTE *)(g_gs_now_buf + 0x102))
#define g_se_current      (*(BYTE *)(g_gs_now_buf + 0x103))
#define g_se_state        (*(BYTE *)(g_gs_now_buf + 0x104))
#define g_se_loops        (*(WORD *)(g_gs_now_buf + 0x106))
#define g_se_param        (*(WORD *)(g_gs_now_buf + 0x108))
#define g_bg_shown        (*(BYTE *)(g_gs_now_buf + 0x10A))
#define g_bg_stored       (*(BYTE *)(g_gs_now_buf + 0x10B))
#define g_cg_v            (*(BYTE *)(g_gs_now_buf + 0x10C))
#define g_cg_h            (*(BYTE *)(g_gs_now_buf + 0x10D))
#define g_chr_id          (*(WORD (*)[6])(g_gs_now_buf + 0x10E))
#define g_color_filter    (*(BYTE *)(g_gs_now_buf + 0x11A))
#define g_vars            (*(BYTE (*)[256])(g_gs_now_buf + 0x120))
#define g_cd_queued       (*(BYTE *)(g_gs_now_buf + 0x1AC))
#define g_choice_result   (*(BYTE *)(g_gs_now_buf + 0x1B0))
#define g_msg_offset      (*(WORD *)(g_gs_now_buf + 0x1F2))
#define g_msg_x           (*(WORD *)(g_gs_now_buf + 0x1F4))
#define g_msg_y           (*(WORD *)(g_gs_now_buf + 0x1F6))
#define g_msg_col         (*(WORD *)(g_gs_now_buf + 0x1F8))
#define g_msg_shadow      (*(WORD *)(g_gs_now_buf + 0x1FA))
#define g_seen_flags      (*(BYTE (*)[512])(g_gs_now_buf + 0x1FE))
#define g_hist_count      (*(WORD *)(g_gs_now_buf + 0x3FE))
#define g_hist_cur        (*(WORD *)(g_gs_now_buf + 0x400))
#define g_hist            (*(HistEntry (*)[HIST_MAX])(g_gs_now_buf + 0x402))
#define g_gs_save_empty   (*(BYTE *)(g_gs_save_buf + 0x1BA))
#define g_gs_prev_empty   (*(BYTE *)(g_gs_prev_buf + 0x1AF))
#define g_msg_page_offset (*(WORD *)(g_gs_prev_buf + 0x1F2))
#define g_msg_page_x      (*(WORD *)(g_gs_prev_buf + 0x1F4))
#define g_msg_page_y      (*(WORD *)(g_gs_prev_buf + 0x1F6))
#define g_msg_page_col    (*(WORD *)(g_gs_prev_buf + 0x1F8))
#define g_msg_page_shadow (*(WORD *)(g_gs_prev_buf + 0x1FA))

#define g_album_count     (*(DWORD *)(g_album_buf + 0x00E4))
#define g_album_date_hide (*(BYTE *)(g_album_buf + 0x00E8))
#define g_album_entries   (*(AlbumEntry (*)[ALBUM_MAX])(g_album_buf + 0x00EC))
#define g_album_checksum  (*(DWORD *)(g_album_buf + 0x20F4))
#else
extern WORD         g_hero_names[5][6];   /* 0x434CF4 */
extern BYTE         g_weather;            /* 0x434D30 */
extern WORD         g_chr_order[6];       /* 0x434D32 */
extern WORD         g_script_pos;         /* 0x434D3E */
extern WORD         g_script_num;         /* 0x434D40 */
extern BYTE         g_cd_current;         /* 0x434D42 */
extern BYTE         g_se_current;         /* 0x434D43 */
extern BYTE         g_se_state;           /* 0x434D44 */
extern WORD         g_se_loops;           /* 0x434D46 */
extern WORD         g_se_param;           /* 0x434D48 */
extern BYTE         g_bg_shown;           /* 0x434D4A */
extern BYTE         g_bg_stored;          /* 0x434D4B */
extern BYTE         g_cg_v;               /* 0x434D4C */
extern BYTE         g_cg_h;               /* 0x434D4D */
extern WORD         g_chr_id[6];          /* 0x434D4E */
extern BYTE         g_color_filter;       /* 0x434D5A */
extern BYTE         g_vars[256];          /* 0x434D60 */
extern BYTE         g_cd_queued;          /* 0x434DEC */
extern BYTE         g_choice_result;      /* 0x434DF0 */
extern WORD         g_msg_offset;         /* 0x434E32 */
extern WORD         g_msg_x;              /* 0x434E34 */
extern WORD         g_msg_y;              /* 0x434E36 */
extern WORD         g_msg_col;            /* 0x434E38 */
extern WORD         g_msg_shadow;         /* 0x434E3A */
extern BYTE         g_seen_flags[512];    /* 0x434E3E */
extern WORD         g_hist_count;         /* 0x43503E */
extern WORD         g_hist_cur;           /* 0x435040 */
extern HistEntry    g_hist[HIST_MAX];     /* 0x435042 */
extern BYTE         g_gs_save_empty;      /* 0x43714A */
extern BYTE         g_gs_prev_empty;      /* 0x43948F */
extern WORD         g_msg_page_offset;    /* 0x4394D2 */
extern WORD         g_msg_page_x;         /* 0x4394D4 */
extern WORD         g_msg_page_y;         /* 0x4394D6 */
extern WORD         g_msg_page_col;       /* 0x4394D8 */
extern WORD         g_msg_page_shadow;    /* 0x4394DA */
extern DWORD        g_album_count;        /* 0x43DD94 */
extern BYTE         g_album_date_hide;    /* 0x43DD98 */
extern AlbumEntry   g_album_entries[ALBUM_MAX]; /* 0x43DD9C */
extern DWORD        g_album_checksum;     /* 0x43FDA4 */
#endif

extern WORD         g_skip;               /* 0x43BE70 */
extern WORD         g_can_skip;           /* 0x43BDFC */
extern WORD         g_auto_skip;          /* 0x43C264 */
extern WORD         g_force_fade;         /* 0x436F84 */
extern WORD         g_in_transition;      /* 0x43B62E */
extern BYTE         g_have_prev;          /* 0x436F86 */
extern BYTE         g_ninomae;            /* 0x432368 */
extern WORD         g_script_stop;        /* 0x43C64A */
extern WORD         g_game_mode;          /* 0x43BE84 */
extern BYTE         g_save_slot;          /* 0x43B670 */
extern HGLOBAL      g_event_data;         /* 0x43BE30 */
extern HGLOBAL      g_msg_data;           /* 0x43BE80 */
extern HGLOBAL      g_bg_buf;             /* 0x43BE74 */
extern HGLOBAL      g_chr_pal;            /* 0x43C640 */
extern HGLOBAL      g_font;               /* 0x43BE7C */
extern DWORD        g_font_choice;        /* 0x432354 */
extern BYTE         g_font_present[7];    /* 0x4392D8 */

/* Settings / menu toggles */
extern WORD         g_cd_present;         /* 0x43C648 */
extern WORD         g_se_enabled;         /* 0x43B65C */
extern WORD         g_auto_cursor;        /* 0x43B650 */
extern WORD         g_weather_enable;     /* 0x43B668 */
extern WORD         g_fast_datetime;      /* 0x43C638 */
extern WORD         g_window_mode;        /* 0x43BA30 */

/* Shared cross-module helpers */
void    pump_messages(void);              /* 0x4035D0 */
DWORD   tick(void);                       /* 0x403FF0 */
void    wait_ticks(int n);                /* 0x403FA0 */
void    wait_since(DWORD t0, int n);      /* 0x404000 */
void    wait_confirm(void);               /* 0x404040 */
int     wait_click(void);                 /* 0x404070 */
int     wait_ticks_or_click(int n);       /* 0x4040A0 */
void    cursor_set_pos(int x, int y);     /* 0x404110 */
void    input_clear(void);                /* 0x404180 */
int     random_byte(int mode);            /* 0x403860 */

void    mem_init(void);                   /* 0x41CB60 */
HGLOBAL mem_alloc(DWORD size, const char *tag); /* 0x41CBC0 */
void    mem_free(HGLOBAL h);              /* 0x41CCB0 */
void   *mem_lock(HGLOBAL h);              /* 0x41CDB0 */
void   *mem_wire(HGLOBAL h);              /* 0x41CDC0 */
void    mem_unlock(HGLOBAL h);            /* 0x41CDD0 */
void    mem_unwire(HGLOBAL h);            /* 0x41CDE0 */
void   *mem_lock_once(HGLOBAL h);         /* 0x41CDF0 */
DWORD   mem_size(HGLOBAL h);              /* 0x41CE20 */
void    mem_free_all(void);               /* 0x41CE70 */
void    handle_free(HGLOBAL *h);          /* 0x403500 */

#endif /* LVNS3_H */
