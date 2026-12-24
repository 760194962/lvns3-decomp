/* Win32 shell, lifecycle, registry config, input/timing, and tracked allocator.
 *
 * Covers:
 *   0x402E90-0x4038E0  game_init, game_shutdown, game_init_globals, handle_free,
 *                      game_exit, pump_messages, check_display_mode, random_byte,
 *                      input_poll_keys
 *   0x403FA0-0x4042C0  wait_ticks, tick, wait_since, wait_confirm, wait_click,
 *                      wait_ticks_or_click, cursor_set_pos, input_clear, sjis_strlen
 *   0x406E50-0x407210  check_ninomae, reg_load_config, reg_save_config
 *   0x408260           stub_ret0
 *   0x416FD0-0x4172F0  enum_find_instance, WinMain, WndProc
 *   0x41CB60-0x41CE70  mem_init .. mem_free_all (256-slot GlobalAlloc tracker)
 *
 * Hand-cleaned from src/auto/. Uses the exact globals, menu IDs (40000-40050),
 * DIB layout (40-byte header + 256-entry palette/index table, bottom-up 640x480),
 * and registry layout of the 1997 LVNS3.EXE binary.
 */
#include <stdlib.h>
#include <string.h>
#include "lvns3.h"
#include <commctrl.h>

/* Window size preset pair in g_wnd_sizes_short (0x428578, 8 entries) */
typedef struct WndSize {
    short w;
    short h;
} WndSize;

/* Win95 IMM/NLS helper imported from USER32 */
BOOL WINAPI WINNLSEnableIME(HWND hwnd, BOOL enable);

/* ---- Module globals not already in lvns3.h ---- */
extern const WndSize g_wnd_sizes_short[8];    /* 0x428578: presets for menu 40001..40008 */
extern const char   *g_window_title;          /* 0x428598: main window title             */
extern const char   *s_msg_title;             /* 0x42859C: dialog caption                */
extern const char   *s_about_title;           /* 0x4285A0: About dialog caption          */
extern const char   *s_about_text;            /* 0x429DB8: About dialog body             */
extern const char    s_exit_prompt[];         /* 0x429F70: quit confirmation text        */
extern const char    s_fatal_title[];         /* 0x425140: game_exit error box caption   */
extern const char    s_disp_cant_8bpp[];      /* 0x42514C: cannot switch to 256 colors   */
extern const char    s_disp_need_256[];       /* 0x42518C: requires 256 colors           */
extern const char    s_disp_lt8_prompt[];     /* 0x42519C: <8 bpp switch prompt          */
extern const char    s_disp_reboot_prompt[];  /* 0x4251F0: reboot required prompt        */
extern const char    s_disp_gt8_prompt[];     /* 0x42523C: >8 bpp switch prompt          */
extern const char    s_mem_oom[];             /* 0x42A324: GlobalAlloc failure message   */
extern const char    s_mem_full[];            /* 0x42A334: 256-slot tracker overflow     */

/* Registry key & value name pointers (0x428D68..0x428D94) */
extern const char   *s_reg_key;               /* 0x428D68: "SoftWare\\Leaf\\ToHeart"     */
extern const char   *s_reg_dir;               /* 0x428D6C: install directory value       */
extern const char   *s_reg_cd;                /* 0x428D70: CD audio enable               */
extern const char   *s_reg_se;                /* 0x428D74: SE enable                     */
extern const char   *s_reg_skip;              /* 0x428D78: MesSkip (g_auto_skip)         */
extern const char   *s_reg_cursor;            /* 0x428D7C: auto-cursor                   */
extern const char   *s_reg_weather;           /* 0x428D80: weather animation enable      */
extern const char   *s_reg_datetime;          /* 0x428D84: fast date/time                */
extern const char   *s_reg_fade;              /* 0x428D88: force fade (g_force_fade)     */
extern const char   *s_reg_font;              /* 0x428D8C: font choice (0..7)            */
extern const char   *s_reg_wndsize;           /* 0x428D90: window size index (0..8)      */
extern const char   *s_reg_ninomae;           /* 0x428D94: "Ninomae" Easter egg flag     */

extern PALETTEENTRY  g_pal_default[PAL_COUNT]; /* 0x4285B8 */
extern PALETTEENTRY  g_pal_backup[PAL_COUNT];  /* 0x428968 */

extern BYTE          g_key_prev;              /* 0x425128: previous keyboard bitmask     */
extern DWORD         g_key_suppress;          /* 0x429DBC: drop one edge/click after act */
extern DWORD         g_cursor_in_client;      /* 0x429DC0: WM_NCHITTEST == HTCLIENT      */
extern WORD          g_match_count;           /* 0x429DC4: matching windows in enum      */
extern WORD          g_enum_count;            /* 0x429DC8: total windows inspected       */
extern WORD          g_rng_state;             /* 0x42F398: 16-bit LFSR RNG state         */
extern WORD          g_mem_count;             /* 0x43074E: active tracked allocations    */
extern MemSlot       g_mem_table[256];        /* 0x430750: tracked GlobalAlloc slots     */

extern DWORD         g_wnd_style;             /* 0x432358: 0x90CA0000                    */
extern WORD          g_timer_cd1;             /* 0x43235C: decremented on WM_TIMER       */
extern DWORD         g_432364;                /* 0x432364 */
extern WORD          g_click_x;               /* 0x43236A: last button-up client x       */
extern WORD          g_click_y;               /* 0x43236E: last button-up client y       */
extern DWORD         g_43238C;                /* 0x43238C */
extern char          g_win_title_buf[96];     /* 0x432390: EnumWindows title scratch     */
extern char          g_game_dir[256];         /* 0x4323F0: game data directory           */
extern HWND          g_existing_hwnd;         /* 0x432520: already-running game HWND     */
extern WORD          g_text_speed;            /* 0x434878: 1 (x 10 ms per glyph)         */
extern WORD          g_se_param;              /* 0x434D48: second parameter to se_play   */
extern BYTE          g_434D4C;                /* 0x434D4C: CG slot state (0xFF none)     */
extern BYTE          g_434D4D;                /* 0x434D4D: CG slot state (0xFF none)     */
extern WORD          g_435040;                /* 0x435040: history head/cursor           */

extern WORD          g_fs_menu_visible;       /* 0x43B624: menu bar shown in fullscreen  */
extern DWORD         g_chr_pal_locked[2];     /* 0x43B638: locked character palette IDs  */
extern short         g_frame_h;               /* 0x43B640: SM_CYFIXEDFRAME               */
extern short         g_frame_w;               /* 0x43B642: SM_CXFIXEDFRAME               */
extern BYTE          g_se_done;               /* 0x43B644: set on MM_WOM_DONE            */
extern HGLOBAL       g_dat_pak_index;         /* 0x43B648: LVNS3DAT.PAK directory        */
extern DWORD         g_43B64C;                /* 0x43B64C */
extern DWORD         g_43B654;                /* 0x43B654 */
extern DWORD         g_43B658;                /* 0x43B658: result of stub_ret0()         */
extern BYTE          g_key_edge;              /* 0x43B65E: rising-edge key bits          */
extern WORD          g_timer_ticks;           /* 0x43B660: incremented every 80 ms       */
extern DWORD         g_43B664;                /* 0x43B664 */
extern DWORD         g_43BA34;                /* 0x43BA34 */

extern WNDENUMPROC   g_enum_proc;             /* 0x43BDF0: enum_find_instance pointer    */
extern BITMAPINFOHEADER g_back_bmih;          /* 0x43BE00: back DIB header template      */
extern DWORD         g_chr_pal_slot[2];       /* 0x43BE28: active character palette IDs  */
extern BITMAPINFOHEADER g_front_bmih;         /* 0x43BE40: front DIB header template     */
extern WORD          g_instance_found;        /* 0x43BE68: 1 if existing instance found  */
extern HANDLE        g_weather_sem;           /* 0x43BE6C: "sWtr" semaphore              */
extern WORD         *g_back_pal_idx;          /* 0x43BE88: back DIB_PAL_COLORS table     */
extern BITMAPINFO   *g_back_bmi_alt;          /* 0x43BE8C: locked back BITMAPINFO ptr    */
extern short         g_caption_h;             /* 0x43BE90: SM_CYCAPTION                  */
extern WORD          g_43C250;                /* 0x43C250 */
extern DWORD         g_paint_done;            /* 0x43C25C: set to 1 after WM_PAINT       */
extern BITMAPINFO   *g_front_bmi_alt;         /* 0x43C260: locked front BITMAPINFO ptr   */
extern HGLOBAL       g_se_buf;                /* 0x43C620: loaded SE PCM buffer          */
extern BITMAPINFO   *g_back_bmi;              /* 0x43C628: locked back BITMAPINFO ptr    */
extern BITMAPINFO   *g_front_bmi;             /* 0x43C62C: locked front BITMAPINFO ptr   */
extern WORD          g_cd_holdoff;            /* 0x43C634: CD loop poll holdoff ticks    */
extern BYTE          g_43C636;                /* 0x43C636 */
extern WORD          g_prev_window_mode;      /* 0x43C63A: saved mode across fullscreen  */
extern WORD         *g_front_pal_idx;         /* 0x43C63C: front DIB_PAL_COLORS table    */
extern HGLOBAL       g_43C64C;                /* 0x43C64C: auxiliary buffer handle       */
extern WORD          g_timer_cd2;             /* 0x43CA00: decremented on WM_TIMER       */
extern DWORD         g_display_change_pending;/* 0x43CA04: deferred WM_DISPLAYCHANGE     */
extern WORD          g_audio_toggle_lock;     /* 0x43CA0A: guards CD/SE menu toggles     */
extern HGLOBAL       g_weather_buf;           /* 0x43CA30: 0x3C00-byte weather save buf  */
extern DWORD         g_modal_active;          /* 0x43CA38: pauses weather during dialogs */

/* ---- Cross-module prototypes ---- */
void    cd_open(int quiet);                                    /* 0x401000 */
void    cd_close(void);                                        /* 0x401140 */
void    cd_poll_loop(void);                                    /* 0x401190 */
void    cd_play(BYTE n, int loop);                             /* 0x401230 */
void    cd_stop(void);                                         /* 0x401490 */
void    se_play(int loops, int param);                         /* 0x4016B0 */
void    se_stop(void);                                         /* 0x401930 */
void    se_wave_close(void);                                   /* 0x4019A0 */
void    pal_set_text_colors(void);                             /* 0x403430 */
void    pal_copy_all(PALETTEENTRY *dst, PALETTEENTRY *src);    /* 0x4039E0 */
void    rect_set(RECT *r, int l, int t, int ri, int b);        /* 0x403A70 */
void    buf_clear_show(HGLOBAL h);                             /* 0x403C40 */
void    blit_back_to_front(RECT *r);                           /* 0x404190 */
int     pak_init(void);                                        /* 0x40C330 */
void    pak_close(void);                                       /* 0x40C690 */
HGLOBAL pak_load(const char *name, int *len, int x);           /* 0x40C6B0 */
void    game_main(void);                                       /* 0x40DD80 */
void    album_load(void);                                      /* 0x410880 */
void    font_select(void);                                     /* 0x4147F0 */
void    weather_stop(void);                                    /* 0x416570 */
void    weather_redraw(void);                                  /* 0x4165D0 */
void    str_format(char *dst, const char *fmt, ...);           /* 0x41DD20 */

/* Forward declarations within win32.c */
LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam);
int     game_init(void);
void    game_shutdown(void);
void    game_init_globals(void);
void    game_exit(const char *msg);
void    check_display_mode(void);
void    input_poll_keys(void);
WORD    sjis_strlen(const char *s);
void    reg_load_config(void);
void    reg_save_config(void);
int     stub_ret0(void);

/* ============================================================================
 * Win32 Shell (0x416FD0 - 0x4172F0)
 * ============================================================================ */

/* 0x416FD0: EnumWindows callback to detect an already-running game window by title. */
BOOL CALLBACK enum_find_instance(HWND hwnd, LPARAM lParam)
{
    WORD i;
    WORD match = 1;
    int title_len;
    short target_len;

    (void)lParam;
    GetWindowTextA(hwnd, g_win_title_buf, 80);
    title_len = GetWindowTextLengthA(hwnd);
    g_enum_count++;
    g_win_title_buf[title_len] = '\0';

    target_len = (short)sjis_strlen(g_window_title);
    if (target_len > 0) {
        i = 0;
        do {
            if (g_window_title[i] != g_win_title_buf[i]) {
                match = 0;
                break;
            }
            i++;
        } while ((short)sjis_strlen(g_window_title) > (short)i);
    }

    if (match == 1) {
        g_match_count++;
        g_existing_hwnd = hwnd;
        g_instance_found = 1;
    }
    return g_instance_found != 1;
}

/* 0x417070: entry point. Single-instance check, register LEAF_MAX3, create centered
 * 640x480 window, InitCommonControls, color-depth check, start game via WM_USER. */
int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance,
                   LPSTR lpCmdLine, int nCmdShow)
{
    WNDCLASSEXA wc;
    RECT rc;
    MSG msg;
    int win_w, win_h;

    (void)lpCmdLine;

    g_enum_proc = enum_find_instance;
    g_instance_found = 0;
    EnumWindows(enum_find_instance, 0);
    if (g_instance_found == 1) {
        if (IsIconic(g_existing_hwnd))
            ShowWindow(g_existing_hwnd, SW_RESTORE);
        SetForegroundWindow(g_existing_hwnd);
        return 0;
    }
    if (hPrevInstance)
        return 0;

    mem_init();
    game_init_globals();

    wc.cbSize        = sizeof(WNDCLASSEXA); /* 48 */
    wc.style         = 0;
    wc.lpfnWndProc   = WndProc;
    wc.cbClsExtra    = 0;
    wc.cbWndExtra    = 4;
    wc.hInstance     = hInstance;
    wc.hIcon         = LoadIconA(hInstance, "MAX_ICON");
    wc.hIconSm       = LoadIconA(hInstance, "MAX_ICON");
    wc.hCursor       = LoadCursorA(hInstance, "MAX_CURSOR");
    wc.hbrBackground = (HBRUSH)GetStockObject(NULL_BRUSH);
    wc.lpszMenuName  = "MAX_MENU";
    wc.lpszClassName = "LEAF_MAX3";
    if (!RegisterClassExA(&wc))
        return 0;

    g_frame_w     = (short)GetSystemMetrics(SM_CXFIXEDFRAME);
    g_frame_h     = (short)GetSystemMetrics(SM_CYFIXEDFRAME);
    g_menu_height = (short)GetSystemMetrics(SM_CYMENU);
    g_caption_h   = (short)GetSystemMetrics(SM_CYCAPTION);
    g_screen_h    = (WORD)GetSystemMetrics(SM_CYSCREEN);
    g_screen_w    = (WORD)GetSystemMetrics(SM_CXSCREEN);

    /* WS_POPUP | WS_VISIBLE | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX */
    g_wnd_style = 0x90CA0000;
    rect_set(&rc, 0, 0, LVNS3_WIDTH, LVNS3_HEIGHT);
    AdjustWindowRect(&rc, g_wnd_style, TRUE);
    win_w = rc.right - rc.left;
    win_h = rc.bottom - rc.top;

    g_hwnd = CreateWindowExA(
        WS_EX_RIGHTSCROLLBAR, "LEAF_MAX3", g_window_title, g_wnd_style,
        (int)(g_screen_w - win_w) / 2, (int)(g_screen_h - win_h) / 2,
        win_w, win_h, NULL, NULL, hInstance, NULL);
    g_hinst = hInstance;

    InitCommonControls();
    check_display_mode();
    ShowWindow(g_hwnd, nCmdShow);
    UpdateWindow(g_hwnd);
    SendMessageA(g_hwnd, WM_USER, 0, 0);

    while (GetMessageA(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessageA(&msg);
        input_poll_keys();
    }

    mem_free_all();
    return (int)msg.wParam;
}

/* Helper used by WndProc to update radio checkmarks on window-size menu 40000..40008. */
static void update_window_menu_checks(HMENU hmenu)
{
    UINT id;
    for (id = 40000; id <= 40008; id++)
        CheckMenuItem(hmenu, id, (g_window_mode == id) ? MF_CHECKED : MF_UNCHECKED);
}

/* 0x4172F0: main window procedure. Handles DIB/palette creation, WM_PAINT,
 * fullscreen & preset window sizing (40000-40008), option toggles (40021-40026),
 * skip/help/about/exit (40030-40050), mouse input, 80 ms timer, and WM_USER start. */
LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
    DEVMODEA dm;
    PAINTSTRUCT ps;
    RECT rc, update_rc;

    g_hwnd = hwnd;

    switch (msg) {
    case WM_CREATE: {
        HDC hdc = GetDC(hwnd);
        HLOCAL hlogpal;
        LOGPALETTE *lp;
        HMENU hmenu;
        DWORD stride_bytes, image_bytes;
        UINT mode_idx;
        UINT fs_flags;
        int i;

        g_bpp = (WORD)GetDeviceCaps(hdc, BITSPIXEL);
        g_pal_steps = 256;

        /* Create 236-entry logical palette */
        hlogpal = LocalAlloc(LMEM_MOVEABLE, 0x1DA0);
        lp = (LOGPALETTE *)LocalLock(hlogpal);
        lp->palVersion    = 0x0300;
        lp->palNumEntries = PAL_COUNT;
        pal_copy_all(lp->palPalEntry, g_pal_default);
        pal_copy_all(g_pal_cur, g_pal_default);
        pal_copy_all(g_pal_disp, g_pal_default);
        g_hpal = CreatePalette(lp);
        SetPaletteEntries(g_hpal, 0, PAL_COUNT, g_pal_disp);
        LocalUnlock(hlogpal);
        LocalFree(hlogpal);

        /* Allocate front DIB (VmemDIB): 40-byte header + 1024-byte table + pixels */
        g_front_bmih.biSize          = sizeof(BITMAPINFOHEADER);
        g_front_bmih.biWidth         = g_fb_width;
        g_front_bmih.biHeight        = g_fb_height;
        g_front_bmih.biPlanes        = 1;
        g_front_bmih.biBitCount      = 8;
        g_front_bmih.biCompression   = BI_RGB;
        stride_bytes                 = (DWORD)((((g_fb_width * 8) / 8 + 3) / 4) * 4);
        image_bytes                  = stride_bytes * g_fb_height;
        g_front_bmih.biSizeImage     = image_bytes;
        g_front_bmih.biXPelsPerMeter = 0;
        g_front_bmih.biYPelsPerMeter = 0;
        g_front_bmih.biClrUsed       = 0;
        g_front_bmih.biClrImportant  = 0;

        g_front_buffer  = mem_alloc(image_bytes + 3624, "VmemDIB");
        g_front_bmi_alt = (BITMAPINFO *)mem_lock(g_front_buffer);
        g_front_bmi     = g_front_bmi_alt;
        g_front_pal_idx = (WORD *)((BYTE *)g_front_bmi_alt + sizeof(BITMAPINFOHEADER));
        g_front_pixels  = (BYTE *)g_front_bmi_alt + LVNS3_DIB_PIXELS;
        g_front_bmi_alt->bmiHeader = g_front_bmih;

        /* Allocate back DIB (VbufDIB) */
        g_back_bmih.biSize          = sizeof(BITMAPINFOHEADER);
        g_back_bmih.biWidth         = g_fb_width;
        g_back_bmih.biHeight        = g_fb_height;
        g_back_bmih.biPlanes        = 1;
        g_back_bmih.biBitCount      = 8;
        g_back_bmih.biCompression   = BI_RGB;
        stride_bytes                = (DWORD)((((g_fb_width * 8) / 8 + 3) / 4) * 4);
        image_bytes                 = stride_bytes * g_fb_height;
        g_back_bmih.biSizeImage     = image_bytes;
        g_back_bmih.biXPelsPerMeter = 0;
        g_back_bmih.biYPelsPerMeter = 0;
        g_back_bmih.biClrUsed       = 0;
        g_back_bmih.biClrImportant  = 0;

        g_back_buffer  = mem_alloc(image_bytes + 3624, "VbufDIB");
        g_back_bmi     = (BITMAPINFO *)mem_lock(g_back_buffer);
        g_back_bmi_alt = g_back_bmi;
        g_back_pal_idx = (WORD *)((BYTE *)g_back_bmi + sizeof(BITMAPINFOHEADER));
        g_back_pixels  = (BYTE *)g_back_bmi + LVNS3_DIB_PIXELS;
        g_back_bmi->bmiHeader = g_back_bmih;

        /* Identity DIB_PAL_COLORS map (0..235) and fill both buffers black (0xE4) */
        for (i = 0; i < PAL_COUNT; i++)
            g_front_pal_idx[i] = (WORD)i;
        for (; i < 256; i++)
            g_front_pal_idx[i] = 0;
        memset(g_front_pixels, PAL_TEXT_BLACK, LVNS3_WIDTH * LVNS3_HEIGHT);

        for (i = 0; i < PAL_COUNT; i++)
            g_back_pal_idx[i] = (WORD)i;
        for (; i < 256; i++)
            g_back_pal_idx[i] = 0;
        memset(g_back_pixels, PAL_TEXT_BLACK, LVNS3_WIDTH * LVNS3_HEIGHT);

        mem_unlock(g_back_buffer);
        mem_unlock(g_front_buffer);

        /* Enable fullscreen only if the adapter advertises a 640x480 mode */
        hmenu = GetMenu(g_hwnd);
        mode_idx = 0;
        for (;;) {
            if (!EnumDisplaySettingsA(NULL, mode_idx, &dm)) {
                fs_flags = MF_GRAYED | MF_DISABLED; /* 3 */
                break;
            }
            if (dm.dmPelsWidth == LVNS3_WIDTH && dm.dmPelsHeight == LVNS3_HEIGHT) {
                fs_flags = MF_ENABLED;
                break;
            }
            mode_idx++;
        }
        EnableMenuItem(hmenu, 40000, fs_flags);

        /* Disable preset sizes larger than the desktop */
        for (i = 0; i < 8; i++) {
            if (g_wnd_sizes_short[i].w > (short)g_screen_w ||
                g_wnd_sizes_short[i].h > (short)g_screen_h)
                EnableMenuItem(hmenu, (UINT)(40001 + i), MF_GRAYED | MF_DISABLED);
        }
        EnableMenuItem(hmenu, 40030, MF_GRAYED | MF_DISABLED); /* Skip */

        g_window_mode = 40003; /* default 640x480 */
        update_window_menu_checks(hmenu);
        g_display_change_pending = 0;

        ReleaseDC(g_hwnd, hdc);
        InvalidateRect(g_hwnd, NULL, FALSE);
        return 0;
    }

    case WM_DESTROY:
        game_exit(NULL);
        return 0;

    case WM_MOVE:
        SetPaletteEntries(g_hpal, 0, PAL_COUNT, g_pal_disp);
        InvalidateRect(g_hwnd, NULL, FALSE);
        return DefWindowProcA(g_hwnd, msg, wParam, lParam);

    case WM_SIZE:
        if (g_window_mode != 40000) {
            int i;
            g_client_w = LOWORD(lParam);
            g_client_h = HIWORD(lParam);
            g_window_mode = 40009; /* custom */
            for (i = 0; i < 8; i++) {
                if (g_wnd_sizes_short[i].w == (short)g_client_w &&
                    g_wnd_sizes_short[i].h == (short)g_client_h)
                    g_window_mode = (WORD)(40001 + i);
            }
        }
        InvalidateRect(hwnd, NULL, FALSE);
        return 0;

    case WM_ACTIVATE:
        if (g_display_change_pending == 1) {
            g_display_change_pending = 0;
            PostMessageA(hwnd, WM_DISPLAYCHANGE, 0, 0);
        }
        g_key_suppress = 1;
        g_input_flags = 0;
        SetPaletteEntries(g_hpal, 0, PAL_COUNT, g_pal_disp);
        InvalidateRect(g_hwnd, NULL, FALSE);
        return DefWindowProcA(g_hwnd, msg, wParam, lParam);

    case WM_PAINT:
        update_rc.top = LVNS3_HEIGHT;
        GetUpdateRect(hwnd, &update_rc, FALSE);
        BeginPaint(g_hwnd, &ps);
        if (g_bpp > 8)
            SetPaletteEntries(g_hpal, 0, PAL_COUNT, g_pal_disp);
        SelectPalette(ps.hdc, g_hpal, FALSE);
        RealizePalette(ps.hdc);

        g_front_bmi    = (BITMAPINFO *)mem_lock(g_front_buffer);
        g_front_pixels = (BYTE *)g_front_bmi + LVNS3_DIB_PIXELS;

        if (g_window_mode == 40000) {
            int vis_h = LVNS3_HEIGHT - g_menu_height;
            if (g_fs_menu_visible != 1 && update_rc.top < g_menu_height)
                DrawMenuBar(g_hwnd);
            SetDIBitsToDevice(ps.hdc, 0, 0, LVNS3_WIDTH, vis_h,
                              0, 0, 0, vis_h,
                              g_front_pixels, g_front_bmi, DIB_PAL_COLORS);
        } else if (g_window_mode == 40003) {
            SetDIBitsToDevice(ps.hdc, 0, 0, g_fb_width, g_fb_height,
                              0, 0, 0, g_fb_height,
                              g_front_pixels, g_front_bmi, DIB_PAL_COLORS);
        } else {
            SetStretchBltMode(ps.hdc, COLORONCOLOR);
            StretchDIBits(ps.hdc, 0, 0, g_client_w, g_client_h,
                          0, 0, g_fb_width, g_fb_height,
                          g_front_pixels, g_front_bmi, DIB_PAL_COLORS, SRCCOPY);
        }
        mem_unlock(g_front_buffer);
        EndPaint(g_hwnd, &ps);
        g_paint_done = 1;
        return 0;

    case WM_ACTIVATEAPP:
        g_input_flags = 0;
        if (g_window_mode == 40000 && !wParam)
            SendMessageA(hwnd, WM_COMMAND, 40003, 0);
        return DefWindowProcA(g_hwnd, msg, wParam, lParam);

    case WM_DISPLAYCHANGE:
        if (!IsIconic(hwnd)) {
            g_frame_w     = (short)GetSystemMetrics(SM_CXFIXEDFRAME);
            g_frame_h     = (short)GetSystemMetrics(SM_CYFIXEDFRAME);
            g_menu_height = (short)GetSystemMetrics(SM_CYMENU);
            g_caption_h   = (short)GetSystemMetrics(SM_CYCAPTION);
            g_screen_h    = (WORD)GetSystemMetrics(SM_CYSCREEN);
            g_screen_w    = (WORD)GetSystemMetrics(SM_CXSCREEN);
            if (g_window_mode != 40000) {
                HMENU hmenu = GetMenu(g_hwnd);
                int i;
                for (i = 0; i < 8; i++) {
                    UINT fl = (g_wnd_sizes_short[i].w <= (short)g_screen_w &&
                               g_wnd_sizes_short[i].h <= (short)g_screen_h)
                              ? MF_ENABLED : (MF_GRAYED | MF_DISABLED);
                    EnableMenuItem(hmenu, (UINT)(40001 + i), fl);
                }
                if (g_prev_window_mode == 40009)
                    SendMessageA(hwnd, WM_COMMAND, 40003, 0);
            }
        } else {
            g_display_change_pending = 1;
        }
        return DefWindowProcA(g_hwnd, msg, wParam, lParam);

    case WM_NCHITTEST: {
        LRESULT hit = DefWindowProcA(hwnd, msg, wParam, lParam);
        if (g_window_mode == 40000) {
            if (hit == HTCLIENT) {
                g_cursor_in_client = 1;
                if (g_fs_menu_visible == 1) {
                    ShowCursor(FALSE);
                    SetCursor(LoadCursorA(NULL, "MAX_CURSOR"));
                    g_fs_menu_visible = 0;
                    DrawMenuBar(g_hwnd);
                    return HTCLIENT;
                }
            } else {
                g_input_flags = 0;
                g_cursor_in_client = 0;
                if (!g_fs_menu_visible) {
                    ShowCursor(TRUE);
                    g_fs_menu_visible = 1;
                    DrawMenuBar(g_hwnd);
                    return hit;
                }
            }
        } else {
            if (hit == HTCLIENT) {
                g_cursor_in_client = 1;
                return HTCLIENT;
            }
            g_input_flags = 0;
            g_cursor_in_client = 0;
        }
        return hit;
    }

    case WM_NCPAINT:
        if (g_window_mode != 40000 || g_fs_menu_visible)
            return DefWindowProcA(hwnd, msg, wParam, lParam);
        /* Fullscreen with hidden menu bar: paint the top g_menu_height scanlines
         * of the DIB directly over the menu bar strip. */
        {
            HDC hdc = GetWindowDC(hwnd);
            SelectPalette(hdc, g_hpal, FALSE);
            RealizePalette(hdc);
            SetDIBitsToDevice(hdc, g_frame_w, g_frame_h + g_caption_h,
                              LVNS3_WIDTH, g_menu_height,
                              0, LVNS3_HEIGHT - g_menu_height, 0, LVNS3_HEIGHT,
                              g_front_pixels, g_front_bmi, DIB_PAL_COLORS);
            ReleaseDC(g_hwnd, hdc);
        }
        return 0;

    case WM_COMMAND:
        switch (LOWORD(wParam)) {
        case 40000: /* Fullscreen 640x480 */
            if (g_window_mode != 40000) {
                dm.dmSize        = sizeof(DEVMODEA); /* 156 */
                dm.dmDriverExtra = 0;
                dm.dmFields      = DM_PELSWIDTH | DM_PELSHEIGHT; /* 0x180000 */
                dm.dmPelsWidth   = LVNS3_WIDTH;
                dm.dmPelsHeight  = LVNS3_HEIGHT;
                g_prev_window_mode = g_window_mode;
                g_window_mode = 40000;
                if (ChangeDisplaySettingsA(&dm, 0) == DISP_CHANGE_SUCCESSFUL) {
                    int fx, fy, cap, w, h;
                    WINNLSEnableIME(NULL, FALSE);
                    if (IsZoomed(g_hwnd))
                        ShowWindow(g_hwnd, SW_SHOWNORMAL);
                    SetWindowPos(g_hwnd, HWND_TOPMOST, 0, 0, 0, 0,
                                 SWP_NOSIZE | SWP_NOMOVE);
                    w = GetSystemMetrics(SM_CXFIXEDFRAME) * 2 + LVNS3_WIDTH;
                    h = GetSystemMetrics(SM_CYFIXEDFRAME) * 2 + LVNS3_HEIGHT
                        + GetSystemMetrics(SM_CYCAPTION)
                        + GetSystemMetrics(SM_CYMENU);
                    rect_set(&rc, 0, 0, w, h);
                    g_client_w = LVNS3_WIDTH;
                    g_client_h = LVNS3_HEIGHT;
                    cap = GetSystemMetrics(SM_CYCAPTION);
                    fy  = GetSystemMetrics(SM_CYFIXEDFRAME);
                    fx  = GetSystemMetrics(SM_CXFIXEDFRAME);
                    MoveWindow(g_hwnd, -fx, -(cap + fy), w, h, TRUE);
                    InvalidateRect(g_hwnd, NULL, FALSE);
                    g_fs_menu_visible = 0;
                    update_window_menu_checks(GetMenu(g_hwnd));
                    reg_save_config();
                    ShowCursor(FALSE);
                } else {
                    g_window_mode = g_prev_window_mode;
                }
                g_prev_window_mode = 40009;
            }
            break;

        case 40001: case 40002: case 40003: case 40004:
        case 40005: case 40006: case 40007: case 40008: {
            WORD cmd = LOWORD(wParam);
            if (g_window_mode != cmd) {
                HMENU hmenu = GetMenu(hwnd);
                int target_w, target_h, win_w, win_h;

                if (g_window_mode == 40000) {
                    WINNLSEnableIME(NULL, TRUE);
                    CheckMenuItem(hmenu, 40000, MF_UNCHECKED);
                    g_prev_window_mode = cmd;
                    g_window_mode = 40009;
                    SetWindowPos(g_hwnd, HWND_NOTOPMOST, 0, 0, 0, 0,
                                 SWP_NOSIZE | SWP_NOMOVE);
                    ChangeDisplaySettingsA(NULL, 0);
                    g_window_mode = 40003;
                    g_prev_window_mode = 40009;
                    ShowCursor(TRUE);
                }

                target_w = g_wnd_sizes_short[cmd - 40001].w;
                target_h = g_wnd_sizes_short[cmd - 40001].h;
                if ((int)g_screen_w >= target_w && (int)g_screen_h >= target_h) {
                    if (g_window_mode != cmd) {
                        g_client_w = 0;
                        g_client_h = 0;
                        g_window_mode = cmd;
                        update_window_menu_checks(hmenu);
                        rect_set(&rc, 0, 0, target_w, target_h);
                        AdjustWindowRect(&rc, g_wnd_style, TRUE);
                        win_w = rc.right - rc.left;
                        win_h = rc.bottom - rc.top;
                        MoveWindow(g_hwnd,
                                   (int)(g_screen_w - win_w) / 2,
                                   (int)(g_screen_h - win_h) / 2,
                                   win_w, win_h, TRUE);
                        while (!g_client_w && !g_client_h)
                            ;
                        if (g_client_w != target_w || g_client_h != target_h) {
                            g_window_mode = cmd;
                            win_w = win_w - g_client_w + target_w;
                            win_h = win_h - g_client_h + target_h;
                            MoveWindow(g_hwnd,
                                       (int)(g_screen_w - win_w) / 2,
                                       (int)(g_screen_h - win_h) / 2,
                                       win_w, win_h, TRUE);
                        }
                        DrawMenuBar(g_hwnd);
                        InvalidateRect(g_hwnd, NULL, FALSE);
                        reg_save_config();
                        break;
                    } else {
                        update_window_menu_checks(hmenu);
                        rect_set(&rc, 0, 0, target_w, target_h);
                        AdjustWindowRect(&rc, g_wnd_style, TRUE);
                        win_w = rc.right - rc.left;
                        win_h = rc.bottom - rc.top;
                        MoveWindow(g_hwnd,
                                   (int)(g_screen_w - win_w) / 2,
                                   (int)(g_screen_h - win_h) / 2,
                                   win_w, win_h, TRUE);
                        if (g_client_w != target_w || g_client_h != target_h) {
                            g_window_mode = cmd;
                            win_w = win_w - g_client_w + target_w;
                            win_h = win_h - g_client_h + target_h;
                            MoveWindow(g_hwnd,
                                       (int)(g_screen_w - win_w) / 2,
                                       (int)(g_screen_h - win_h) / 2,
                                       win_w, win_h, TRUE);
                        }
                        DrawMenuBar(g_hwnd);
                        InvalidateRect(g_hwnd, NULL, FALSE);
                    }
                }
                reg_save_config();
            }
            break;
        }

        case 40021: /* Toggle CD audio */
            if (!g_audio_toggle_lock) {
                WORD prev = g_cd_present;
                WORD cur;
                HMENU hmenu;
                g_audio_toggle_lock++;
                hmenu = GetMenu(hwnd);
                g_cd_present = g_cd_present ? 0 : 1;
                CheckMenuItem(hmenu, 40021, g_cd_present ? MF_CHECKED : MF_UNCHECKED);
                cur = g_cd_present;
                reg_save_config();
                if (g_cd_present != prev) {
                    BYTE track = g_cd_current; /* cd_stop() clears it */
                    g_cd_present = prev;
                    cd_stop();
                    g_cd_present = cur;
                    cd_play(track, 1);
                }
                g_audio_toggle_lock--;
            }
            break;

        case 40022: /* Toggle sound effects */
            if (!g_audio_toggle_lock) {
                WORD prev = g_se_enabled;
                WORD cur;
                HMENU hmenu;
                g_audio_toggle_lock++;
                hmenu = GetMenu(hwnd);
                g_se_enabled = g_se_enabled ? 0 : 1;
                CheckMenuItem(hmenu, 40022, g_se_enabled ? MF_CHECKED : MF_UNCHECKED);
                cur = g_se_enabled;
                reg_save_config();
                if (g_se_enabled != prev) {
                    g_se_enabled = prev;
                    se_stop();
                    g_se_enabled = cur;
                    if (g_se_loops != 1)
                        se_play(g_se_loops, g_se_param);
                }
                g_audio_toggle_lock--;
            }
            break;

        case 40023: /* Toggle auto-skip read text */
            g_auto_skip = g_auto_skip ? 0 : 1;
            CheckMenuItem(GetMenu(hwnd), 40023, g_auto_skip ? MF_CHECKED : MF_UNCHECKED);
            reg_save_config();
            break;

        case 40024: /* Toggle auto-cursor */
            g_auto_cursor = g_auto_cursor ? 0 : 1;
            CheckMenuItem(GetMenu(hwnd), 40024, g_auto_cursor ? MF_CHECKED : MF_UNCHECKED);
            reg_save_config();
            break;

        case 40025: /* Toggle weather animation */
            if (!g_in_transition) {
                HMENU hmenu = GetMenu(hwnd);
                if (g_weather_enable) {
                    BYTE kind = g_weather; /* kept for when it is switched on again */
                    weather_stop();
                    g_weather = kind;
                    g_weather_enable = 0;
                    CheckMenuItem(hmenu, 40025, MF_UNCHECKED);
                } else {
                    g_weather_enable = 1;
                    CheckMenuItem(hmenu, 40025, MF_CHECKED);
                }
                reg_save_config();
            }
            break;

        case 40026: /* Toggle fast date/time */
            g_fast_datetime = g_fast_datetime ? 0 : 1;
            CheckMenuItem(GetMenu(hwnd), 40026, g_fast_datetime ? MF_CHECKED : MF_UNCHECKED);
            reg_save_config();
            break;

        case 40030: /* Skip seen text */
            if (g_game_mode == 4 && g_can_skip == 1)
                g_skip = 1;
            break;

        case 40040: /* Help topics */
            WinHelpA(hwnd, "LVNS3HLP.HLP", HELP_KEY /* 0x101 */, 0);
            break;

        case 40041: /* Using Help */
            WinHelpA(hwnd, NULL, HELP_HELPONHELP /* 4 */, 0);
            break;

        case 40042: /* About */
            g_modal_active = 1;
            ShowCursor(TRUE);
            MessageBoxA(g_hwnd, s_about_text, s_about_title, MB_ICONINFORMATION);
            ShowCursor(FALSE);
            g_modal_active = 0;
            break;

        case 40050: { /* Exit */
            int res;
            g_modal_active = 1;
            ShowCursor(TRUE);
            res = MessageBoxA(g_hwnd, s_exit_prompt, s_msg_title,
                              MB_OKCANCEL | MB_ICONQUESTION);
            ShowCursor(FALSE);
            g_modal_active = 0;
            if (res == IDOK) {
                g_modal_active = 1;
                game_exit(NULL);
            } else if (res == IDCANCEL) {
                g_modal_active = 0;
            }
            break;
        }
        }
        return 0;

    case WM_SYSCOMMAND:
        if (wParam != SC_CLOSE)
            return DefWindowProcA(hwnd, msg, wParam, lParam);
        {
            int res;
            g_modal_active = 1;
            ShowCursor(TRUE);
            res = MessageBoxA(g_hwnd, s_exit_prompt, s_msg_title,
                              MB_OKCANCEL | MB_ICONQUESTION);
            ShowCursor(FALSE);
            g_modal_active = 0;
            if (res == IDOK) {
                g_modal_active = 1;
                game_exit(NULL);
            } else if (res == IDCANCEL) {
                g_modal_active = 0;
            }
        }
        return 0;

    case WM_TIMER:
        g_timer_ticks++;
        if (g_cd_holdoff > 0)
            g_cd_holdoff--;
        if (g_timer_cd1 > 0)
            g_timer_cd1--;
        if (g_timer_cd2 > 0)
            g_timer_cd2--;
        if (g_weather && !g_in_transition && !g_modal_active)
            weather_redraw();
        return 0;

    case WM_MENUSELECT:
        if (g_window_mode == 40000 && !g_fs_menu_visible) {
            g_fs_menu_visible = 1;
            ShowCursor(TRUE);
            DrawMenuBar(g_hwnd);
        }
        return DefWindowProcA(g_hwnd, msg, wParam, lParam);

    case WM_MOUSEMOVE:
        g_mouse_x = LOWORD(lParam);
        g_mouse_y = HIWORD(lParam);
        if (g_window_mode == 40000)
            g_mouse_y = (WORD)(g_mouse_y + g_menu_height);
        return 0;

    case WM_LBUTTONDOWN:
        if (g_key_suppress == 1)
            g_key_suppress = 0;
        else if (g_cursor_in_client)
            g_mouse_down |= INP_OK;
        return 0;

    case WM_LBUTTONUP:
        if (g_key_suppress == 1) {
            g_key_suppress = 0;
        } else if (g_cursor_in_client) {
            g_click_x = LOWORD(lParam);
            g_click_y = HIWORD(lParam);
            if (g_window_mode == 40000)
                g_click_y = (WORD)(g_click_y + g_menu_height);
            if (g_mouse_down & INP_OK)
                g_input_flags |= INP_OK;
            g_mouse_down &= (WORD)~INP_OK;
        }
        return 0;

    case WM_RBUTTONDOWN:
        if (g_key_suppress == 1)
            g_key_suppress = 0;
        else if (g_cursor_in_client)
            g_mouse_down |= INP_CANCEL;
        return 0;

    case WM_RBUTTONUP:
        if (g_key_suppress == 1) {
            g_key_suppress = 0;
        } else if (g_cursor_in_client) {
            g_click_x = LOWORD(lParam);
            g_click_y = HIWORD(lParam);
            if (g_window_mode == 40000)
                g_click_y = (WORD)(g_click_y + g_menu_height);
            if (g_mouse_down & INP_CANCEL)
                g_input_flags |= INP_CANCEL;
            g_mouse_down &= (WORD)~INP_CANCEL;
        }
        return 0;

    case WM_QUERYNEWPALETTE: {
        HDC hdc = GetDC(hwnd);
        SelectPalette(hdc, g_hpal, FALSE);
        if (RealizePalette(hdc))
            InvalidateRect(g_hwnd, NULL, FALSE);
        ReleaseDC(g_hwnd, hdc);
        return 0;
    }

    case WM_PALETTECHANGED:
        if ((WORD)(UINT_PTR)wParam != (WORD)(UINT_PTR)hwnd) {
            HDC hdc = GetDC(hwnd);
            SelectPalette(hdc, g_hpal, FALSE);
            if (RealizePalette(hdc))
                UpdateColors(hdc);
            ReleaseDC(g_hwnd, hdc);
        }
        return 0;

    case MM_WOM_DONE:
        g_se_done = 1;
        if (g_se_state)
            se_wave_close();
        return 0;

    case WM_USER:
        g_key_suppress = 0;
        if (game_init() == 1)
            game_main(); /* does not return */
        game_exit(NULL); /* initialization failed */
        return 0;

    default:
        return DefWindowProcA(hwnd, msg, wParam, lParam);
    }
}

/* ============================================================================
 * Engine Initialization, Shutdown & Display Check (0x402E90 - 0x403650, 0x408260)
 * ============================================================================ */

/* 0x402E90: initialize data dir, CD audio, PAK archives, font & character palettes,
 * 80 ms timer, album, menu checkmarks, weather buffer/semaphore, and saved window size. */
int game_init(void)
{
    HKEY key;
    DWORD cb = 256;
    DWORD type;
    LONG err;
    int pak_len;
    HMENU hmenu;
    DWORD wnd_idx;
    WORD cmd;

    err = RegOpenKeyExA(HKEY_CURRENT_USER, s_reg_key, 0, KEY_ALL_ACCESS, &key);
    if (err == ERROR_SUCCESS) {
        type = REG_SZ;
        err = RegQueryValueExA(key, s_reg_dir, NULL, &type, (BYTE *)g_game_dir, &cb);
        RegCloseKey(key);
    }
    if (err != ERROR_SUCCESS)
        GetCurrentDirectoryA(cb, g_game_dir);

    cd_open(0);
    if (!pak_init())
        return 0;

    g_font = pak_load("KNJ_ALL.KNJ", &pak_len, 0);
    if (!g_font)
        return 0;
    g_chr_pal = pak_load("CHR_PAL.DAT", &pak_len, 0);
    if (!g_chr_pal)
        return 0;

    SetTimer(g_hwnd, 1, 80, NULL);
    album_load();

    hmenu = GetMenu(g_hwnd);
    CheckMenuItem(hmenu, 40021, (g_cd_present == 1)     ? MF_CHECKED : MF_UNCHECKED);
    CheckMenuItem(hmenu, 40022, (g_se_enabled == 1)     ? MF_CHECKED : MF_UNCHECKED);
    CheckMenuItem(hmenu, 40023, (g_auto_skip == 1)      ? MF_CHECKED : MF_UNCHECKED);
    CheckMenuItem(hmenu, 40024, (g_auto_cursor == 1)    ? MF_CHECKED : MF_UNCHECKED);
    CheckMenuItem(hmenu, 40025, (g_weather_enable == 1) ? MF_CHECKED : MF_UNCHECKED);
    CheckMenuItem(hmenu, 40026, (g_fast_datetime == 1)  ? MF_CHECKED : MF_UNCHECKED);

    font_select();
    g_weather_buf = mem_alloc(0x3C00, "WEATHER BUF");
    g_weather_sem = CreateSemaphoreA(NULL, 1, 1, "sWtr");
    g_43B658 = (DWORD)stub_ret0();

    /* Restore saved window size (0 = fullscreen, 1..8 = presets; default 3 = 640x480) */
    if (RegOpenKeyExA(HKEY_CURRENT_USER, s_reg_key, 0, KEY_ALL_ACCESS, &key) == ERROR_SUCCESS) {
        type = REG_DWORD;
        cb = 4;
        err = RegQueryValueExA(key, s_reg_wndsize, NULL, &type, (BYTE *)&wnd_idx, &cb);
        RegCloseKey(key);
        if (err != ERROR_SUCCESS)
            wnd_idx = 3;
    } else {
        wnd_idx = 3;
    }

    cmd = (WORD)(wnd_idx + 40000);
    if (cmd >= 40000 && cmd <= 40008 && cmd != 40003) {
        SendMessageA(g_hwnd, WM_COMMAND, cmd, 0);
        wait_ticks(100);
    }
    return 1;
}

/* 0x403150: stop timer, free resource handles, close semaphore/PAKs/CD, free tracker. */
void game_shutdown(void)
{
    KillTimer(g_hwnd, 1);
    handle_free(&g_font);
    handle_free(&g_bg_buf);
    handle_free(&g_event_data);
    handle_free(&g_msg_data);
    handle_free(&g_se_buf);
    handle_free(&g_43C64C);
    CloseHandle(g_weather_sem);
    handle_free(&g_weather_buf);
    handle_free(&g_chr_pal);
    pak_close();
    cd_close();
    mem_free_all();
}

/* 0x4031F0: reset all engine globals, character slots, vars/seen flags, default
 * palette (+ text colors), and load user settings from registry. */
void game_init_globals(void)
{
    int i;

    g_audio_toggle_lock = 0;
    g_43C250            = 1;
    g_modal_active      = 0;
    g_auto_skip         = 0;
    g_se_enabled        = 1;
    g_cd_present        = 1;
    g_fast_datetime     = 1;
    g_weather_enable    = 1;
    g_43B658            = 0;
    g_auto_cursor       = 1;
    g_force_fade        = 0;
    g_mouse_down        = 0;
    g_input_flags       = 0;
    g_key_edge          = 0;
    g_script_stop       = 0;
    g_key_state         = 0;
    g_fb_width          = LVNS3_WIDTH;
    g_432364            = 0;
    g_client_w          = LVNS3_WIDTH;
    g_43B664            = 0;
    g_timer_ticks       = 0;
    g_fb_height         = LVNS3_HEIGHT;
    g_client_h          = LVNS3_HEIGHT;
    g_game_mode         = 0;
    g_disp_state        = DISP_BLACK;
    g_skip              = 0;
    g_43C636            = 0;
    g_can_skip          = 0;
    g_43238C            = 0;
    g_timer_cd2         = 0;
    g_bg_buf            = NULL;
    g_timer_cd1         = 0;
    g_font              = NULL;
    g_text_speed        = 1;
    g_dat_pak_index     = NULL;
    g_in_transition     = 0;
    g_43C64C            = NULL;
    g_se_buf            = NULL;
    g_msg_data          = NULL;
    g_event_data        = NULL;
    g_chr_pal           = NULL;
    g_weather_buf       = NULL;
    g_43B654            = 0;
    g_43B64C            = 0;
    g_font_choice       = 0;
    g_43BA34            = 0;

    g_434D4D    = 0xFF;
    g_434D4C    = 0xFF;
    g_bg_stored = 0xFF;
    g_bg_shown  = 0xFF;

    for (i = 0; i < 6; i++) {
        g_chr_order[i] = 0xFFFF;
        g_chr_id[i]    = 0xFFFF;
    }

    g_chr_pal_slot[1]   = 0xFFFFFFFF;
    g_chr_pal_slot[0]   = 0xFFFFFFFF;
    g_chr_pal_locked[1] = 0xFFFFFFFF;
    g_chr_pal_locked[0] = 0xFFFFFFFF;

    g_se_current = 0xFF;
    g_435040     = 0;
    g_hist_count = 0;
    g_have_prev  = 0;
    g_se_state   = 0;

    /* Clear script variables (210 bytes: 52 DWORDs + 1 WORD) and 512-byte seen bitset
     * in both active game state (0x434C40) and save output buffer (0x436F90). */
    memset(g_vars, 0, 210);
    memset(g_gs_save + 0x120, 0, 210);
    memset(g_seen_flags, 0, 512);
    memset(g_gs_save + 0x1FE, 0, 512);

    /* Fill default palette with white (PC_RESERVED), then apply text colors */
    for (i = 0; i < PAL_COUNT; i++) {
        g_pal_default[i].peRed   = 0xFF;
        g_pal_default[i].peGreen = 0xFF;
        g_pal_default[i].peBlue  = 0xFF;
        g_pal_default[i].peFlags = PC_RESERVED;
    }
    pal_set_text_colors();
    pal_copy_all(g_pal_cur, g_pal_default);
    pal_copy_all(g_pal_backup, g_pal_cur);
    pal_copy_all(g_pal_bg, g_pal_cur);

    reg_load_config();
}

/* 0x403500: unlock, free, and NULL a tracked HGLOBAL handle if non-NULL. */
void handle_free(HGLOBAL *h)
{
    if (*h) {
        mem_unlock(*h);
        mem_free(*h);
        *h = NULL;
    }
}

/* 0x403530: optional fatal MessageBoxA, blank screen, restore display mode if
 * fullscreen, release GDI/DIB resources, run game_shutdown(), and exit(1). */
void game_exit(const char *msg)
{
    if (msg) {
        ShowCursor(TRUE);
        MessageBoxA(g_hwnd, msg, s_fatal_title, MB_ICONSTOP);
        ShowCursor(FALSE);
    }
    buf_clear_show(g_front_buffer);
    blit_back_to_front(NULL);
    if (g_window_mode == 40000)
        ChangeDisplaySettingsA(NULL, 0);
    DeleteObject(g_hpal);
    mem_free(g_back_buffer);
    mem_free(g_front_buffer);
    PostQuitMessage(0);
    game_shutdown();
    exit(1);
}

/* 0x4035D0: process at most one pending Win32 message (exiting on WM_QUIT),
 * then advance the LFSR RNG, poll keyboard state, and poll CD track looping. */
void pump_messages(void)
{
    MSG msg;

    if (PeekMessageA(&msg, NULL, 0, 0, PM_NOREMOVE)) {
        if (msg.message == WM_QUIT) {
            game_exit(NULL);
        } else {
            PeekMessageA(&msg, NULL, 0, 0, PM_REMOVE);
            TranslateMessage(&msg);
            DispatchMessageA(&msg);
        }
    }
    random_byte(2);
    input_poll_keys();
    cd_poll_loop();
}

/* 0x403650: verify 8-bpp (256-color) desktop mode at startup; offer to switch via
 * ChangeDisplaySettingsA (rebooting if required) or exit if < 8 bpp is refused. */
void check_display_mode(void)
{
    HDC hdc = GetDC(g_hwnd);
    DEVMODEA dm;
    LONG res;

    if (GetDeviceCaps(hdc, BITSPIXEL) > 8) {
        dm.dmSize       = sizeof(DEVMODEA); /* 156 */
        dm.dmDriverExtra = 0;
        dm.dmFields     = DM_BITSPERPEL;    /* 0x40000 */
        dm.dmBitsPerPel = 8;
        res = ChangeDisplaySettingsA(&dm, CDS_TEST);
        if (res == DISP_CHANGE_SUCCESSFUL || res == DISP_CHANGE_RESTART) {
            ShowCursor(TRUE);
            if (MessageBoxA(g_hwnd, s_disp_gt8_prompt, s_msg_title,
                            MB_OKCANCEL | MB_ICONQUESTION) == IDOK) {
                if (res == DISP_CHANGE_RESTART &&
                    MessageBoxA(g_hwnd, s_disp_reboot_prompt, s_msg_title,
                                MB_OKCANCEL | MB_ICONQUESTION) == IDOK)
                    res = DISP_CHANGE_SUCCESSFUL;
                if (res == DISP_CHANGE_SUCCESSFUL &&
                    ChangeDisplaySettingsA(&dm, CDS_UPDATEREGISTRY) == DISP_CHANGE_RESTART) {
                    ExitWindowsEx(EWX_REBOOT, 0);
                }
            }
            ShowCursor(FALSE);
        }
    } else if (GetDeviceCaps(hdc, BITSPIXEL) < 8) {
        dm.dmSize       = sizeof(DEVMODEA); /* 156 */
        dm.dmDriverExtra = 0;
        dm.dmFields     = DM_BITSPERPEL;    /* 0x40000 */
        dm.dmBitsPerPel = 8;
        res = ChangeDisplaySettingsA(&dm, CDS_TEST);
        if (res != DISP_CHANGE_SUCCESSFUL && res != DISP_CHANGE_RESTART) {
            ShowCursor(TRUE);
            MessageBoxA(g_hwnd, s_disp_cant_8bpp, s_msg_title, MB_ICONINFORMATION);
            ShowCursor(FALSE);
            game_exit(NULL);
        } else {
            ShowCursor(TRUE);
            if (MessageBoxA(g_hwnd, s_disp_lt8_prompt, s_msg_title,
                            MB_OKCANCEL | MB_ICONQUESTION) == IDOK) {
                if (res == DISP_CHANGE_RESTART &&
                    MessageBoxA(g_hwnd, s_disp_reboot_prompt, s_msg_title,
                                MB_OKCANCEL | MB_ICONQUESTION) == IDOK)
                    res = DISP_CHANGE_SUCCESSFUL;
                if (res == DISP_CHANGE_SUCCESSFUL &&
                    ChangeDisplaySettingsA(&dm, CDS_UPDATEREGISTRY) == DISP_CHANGE_RESTART)
                    ExitWindowsEx(EWX_REBOOT, 0);
            } else {
                MessageBoxA(g_hwnd, s_disp_need_256, s_msg_title, MB_ICONINFORMATION);
                game_exit(NULL);
            }
            ShowCursor(FALSE);
        }
    }

    ReleaseDC(g_hwnd, hdc);
}

/* 0x408260: stub returning 0 (called once during game_init). */
int stub_ret0(void)
{
    return 0;
}

/* ============================================================================
 * RNG, Input, Timing & String Helpers (0x403860 - 0x4042C0)
 * ============================================================================ */

/* 0x403860: 16-bit LFSR random byte generator.
 *   mode == 2: advance LFSR (taps at bits 15 and 4; bit 7 set to !feedback)
 *   mode == 1: reseed with GetTickCount() ^ g_rng_state
 *   else:      reseed with GetTickCount()
 * Callers compute (random_byte(2) * n) >> 8 to pick 0..n-1. */
int random_byte(int mode)
{
    WORD next;

    if ((WORD)mode == 2) {
        WORD b15 = (g_rng_state & 0x8000) ? 1 : 0;
        WORD b4  = (g_rng_state & 0x0010) ? 1 : 0;
        WORD bit = (WORD)(b15 ^ b4);
        WORD shifted = (WORD)((g_rng_state << 1) + bit);
        next = (bit & 1) ? (WORD)(shifted & 0xFF7F) : (WORD)(shifted | 0x0080);
    } else {
        next = (WORD)GetTickCount();
        if ((WORD)mode == 1)
            next ^= g_rng_state;
    }
    g_rng_state = next;
    return ((next >> 8) ^ next) & 0xFF;
}

/* 0x4038E0: poll keyboard via GetAsyncKeyState when g_hwnd has focus;
 * update held g_key_state, rising-edge g_key_edge, and latched g_input_flags. */
void input_poll_keys(void)
{
    BYTE cur = 0;

    if (GetFocus() != g_hwnd)
        return;

    if (GetAsyncKeyState(VK_UP) & 0x8000)     cur |= INP_UP;
    if (GetAsyncKeyState(VK_RIGHT) & 0x8000)  cur |= INP_RIGHT;
    if (GetAsyncKeyState(VK_DOWN) & 0x8000)   cur |= INP_DOWN;
    if (GetAsyncKeyState(VK_LEFT) & 0x8000)   cur |= INP_LEFT;
    if (GetAsyncKeyState(VK_SPACE) & 0x8000)  cur |= INP_SPACE;
    if (GetAsyncKeyState(VK_RETURN) & 0x8000) cur |= INP_OK;
    if (GetAsyncKeyState(VK_ESCAPE) & 0x8000) cur |= INP_CANCEL;
    if (GetAsyncKeyState(VK_HOME) & 0x8000)   cur |= INP_CANCEL;

    g_key_state = cur;
    g_key_edge  = (BYTE)(~g_key_prev & cur);
    g_key_prev  = cur;
    if (g_key_suppress == 1)
        g_key_suppress = 0;
    else
        g_input_flags |= g_key_edge;
}

/* Signed absolute difference of GetTickCount() - t0 (matches MSVC abs() inline). */
static int elapsed_ms(DWORD t0)
{
    int diff = (int)(GetTickCount() - t0);
    return (diff < 0) ? -diff : diff;
}

/* 0x403FA0: busy-wait n x 10 ms while pumping messages; returns early on g_skip == 1. */
void wait_ticks(int n)
{
    DWORD t0;
    short count = (short)n;

    if (!count)
        return;
    t0 = GetTickCount();
    for (;;) {
        pump_messages();
        if (elapsed_ms(t0) > count * 10 || g_skip == 1)
            return;
    }
}

/* 0x403FF0: GetTickCount wrapper. */
DWORD tick(void)
{
    return GetTickCount();
}

/* 0x404000: wait until |GetTickCount() - t0| > n x 10 ms or g_skip == 1. */
void wait_since(DWORD t0, int n)
{
    short count = (short)n;

    for (;;) {
        pump_messages();
        if (elapsed_ms(t0) > count * 10 || g_skip == 1)
            return;
    }
}

/* 0x404040: wait for left-click/Enter (INP_OK) or Space (INP_SPACE),
 * clearing both bits before and after. */
void wait_confirm(void)
{
    g_input_flags &= (WORD)~(INP_OK | INP_SPACE); /* 0xFF9F */
    while (!(g_input_flags & (INP_OK | INP_SPACE)))
        pump_messages();
    g_input_flags &= (WORD)~(INP_OK | INP_SPACE);
}

/* 0x404070: wait for cancel, confirm, or space (0x70); clears before but not after. */
int wait_click(void)
{
    g_input_flags &= (WORD)~(INP_CANCEL | INP_OK | INP_SPACE); /* 0xFF8F */
    while (!(g_input_flags & (INP_CANCEL | INP_OK | INP_SPACE)))
        pump_messages();
    return g_input_flags & (INP_CANCEL | INP_OK | INP_SPACE);
}

/* 0x4040A0: wait up to n x 10 ms pumping messages; returns 1 on left-click/Enter/Space,
 * 0 on timeout or g_skip == 1. */
int wait_ticks_or_click(int n)
{
    DWORD t0 = tick();

    g_input_flags &= (WORD)~(INP_OK | INP_SPACE); /* 0xFF9F */
    for (;;) {
        if (g_input_flags & (INP_OK | INP_SPACE))
            return 1;
        pump_messages();
        if (elapsed_ms(t0) > n * 10 || g_skip == 1)
            return 0;
    }
}

/* 0x404110: warp mouse cursor to client (x, y) (accounting for fullscreen menu strip)
 * and update g_mouse_x / g_mouse_y. */
void cursor_set_pos(int x, int y)
{
    POINT pt;

    pt.x = (WORD)x;
    pt.y = (WORD)y;
    if (g_window_mode == 40000)
        pt.y -= g_menu_height;
    ClientToScreen(g_hwnd, &pt);
    SetCursorPos(pt.x, pt.y);
    g_mouse_x = (WORD)x;
    g_mouse_y = (WORD)y;
}

/* 0x404180: clear all latched input bits. */
void input_clear(void)
{
    g_input_flags = 0;
}

/* 0x4042C0: return byte length of NUL-terminated Shift-JIS string (called by
 * enum_find_instance). Advances 1 byte for <0x80 and 2 bytes for >=0x80. */
WORD sjis_strlen(const char *s)
{
    WORD len = 0;
    const BYTE *p = (const BYTE *)s;

    while (*p) {
        if (*p < 0x80) {
            len += 1;
            p += 1;
        } else {
            len += 2;
            p += 2;
        }
    }
    return len;
}

/* ============================================================================
 * Registry Configuration (0x406E50 - 0x407210)
 * ============================================================================ */

/* 0x406E50: read HKCU\SoftWare\Leaf\ToHeart\Ninomae (non-zero unlocks right-click
 * menu items 8 & 9: return to previous choice and affection viewer). */
BYTE check_ninomae(void)
{
    HKEY key;
    DWORD type = REG_DWORD;
    DWORD cb = 4;
    DWORD val = 0;
    LONG err;

    if (RegOpenKeyExA(HKEY_CURRENT_USER, s_reg_key, 0, KEY_ALL_ACCESS, &key) != ERROR_SUCCESS)
        return 0;
    err = RegQueryValueExA(key, s_reg_ninomae, NULL, &type, (BYTE *)&val, &cb);
    RegCloseKey(key);
    if (err != ERROR_SUCCESS)
        return 0;
    return (BYTE)val;
}

/* 0x406FA0: load user settings from HKCU\SoftWare\Leaf\ToHeart. */
void reg_load_config(void)
{
    HKEY key;
    DWORD type, cb, val;

    if (RegOpenKeyExA(HKEY_CURRENT_USER, s_reg_key, 0, KEY_ALL_ACCESS, &key) != ERROR_SUCCESS)
        return;

    type = REG_DWORD; cb = 4;
    g_cd_present = (RegQueryValueExA(key, s_reg_cd, NULL, &type, (BYTE *)&val, &cb) == ERROR_SUCCESS)
                   ? (WORD)val : 1;

    type = REG_DWORD; cb = 4;
    g_se_enabled = (RegQueryValueExA(key, s_reg_se, NULL, &type, (BYTE *)&val, &cb) == ERROR_SUCCESS)
                   ? (WORD)val : 1;

    type = REG_DWORD; cb = 4;
    g_auto_skip = (RegQueryValueExA(key, s_reg_skip, NULL, &type, (BYTE *)&val, &cb) == ERROR_SUCCESS)
                  ? (WORD)val : 0;

    type = REG_DWORD; cb = 4;
    g_auto_cursor = (RegQueryValueExA(key, s_reg_cursor, NULL, &type, (BYTE *)&val, &cb) == ERROR_SUCCESS)
                    ? (WORD)val : 1;

    type = REG_DWORD; cb = 4;
    g_weather_enable = (RegQueryValueExA(key, s_reg_weather, NULL, &type, (BYTE *)&val, &cb) == ERROR_SUCCESS)
                       ? (WORD)val : 1;

    type = REG_DWORD; cb = 4;
    g_fast_datetime = (RegQueryValueExA(key, s_reg_datetime, NULL, &type, (BYTE *)&val, &cb) == ERROR_SUCCESS)
                      ? (WORD)val : 0;

    type = REG_DWORD; cb = 4;
    g_force_fade = (RegQueryValueExA(key, s_reg_fade, NULL, &type, (BYTE *)&val, &cb) == ERROR_SUCCESS)
                   ? (WORD)val : 0;

    type = REG_DWORD; cb = 4;
    g_font_choice = (RegQueryValueExA(key, s_reg_font, NULL, &type, (BYTE *)&val, &cb) == ERROR_SUCCESS)
                    ? val : 0;

    RegCloseKey(key);
}

/* 0x407210: save user settings and window size index (g_window_mode - 40000) to HKCU. */
void reg_save_config(void)
{
    HKEY key;
    DWORD val;

    if (RegCreateKeyA(HKEY_CURRENT_USER, s_reg_key, &key) != ERROR_SUCCESS)
        return;

    val = g_cd_present;
    RegSetValueExA(key, s_reg_cd,       0, REG_DWORD, (const BYTE *)&val, 4);
    val = g_se_enabled;
    RegSetValueExA(key, s_reg_se,       0, REG_DWORD, (const BYTE *)&val, 4);
    val = g_auto_skip;
    RegSetValueExA(key, s_reg_skip,     0, REG_DWORD, (const BYTE *)&val, 4);
    val = g_auto_cursor;
    RegSetValueExA(key, s_reg_cursor,   0, REG_DWORD, (const BYTE *)&val, 4);
    val = g_weather_enable;
    RegSetValueExA(key, s_reg_weather,  0, REG_DWORD, (const BYTE *)&val, 4);
    val = g_fast_datetime;
    RegSetValueExA(key, s_reg_datetime, 0, REG_DWORD, (const BYTE *)&val, 4);
    val = g_font_choice;
    RegSetValueExA(key, s_reg_font,     0, REG_DWORD, (const BYTE *)&val, 4);
    val = (WORD)(g_window_mode - 40000);
    RegSetValueExA(key, s_reg_wndsize,  0, REG_DWORD, (const BYTE *)&val, 4);

    RegCloseKey(key);
}

/* ============================================================================
 * Tracked Memory Allocator (0x41CB60 - 0x41CE70)
 * ============================================================================ */

/* 0x41CB60: initialize the 256-slot GlobalAlloc tracking table. */
void mem_init(void)
{
    int i;

    g_mem_count = 0;
    for (i = 0; i < 256; i++) {
        g_mem_table[i].h    = NULL;
        g_mem_table[i].size = 0;
        memset(g_mem_table[i].tag, ' ', 16);
        ((char *)&g_mem_table[i].pad)[0] = '\0';
    }
}

/* 0x41CBC0: allocate size bytes with GlobalAlloc(GMEM_MOVEABLE | GMEM_SHARE) and
 * record handle, size, and space-padded 16-char tag in g_mem_table. Exits on error. */
HGLOBAL mem_alloc(DWORD size, const char *tag)
{
    HGLOBAL h;
    char msg[80];
    int i;
    int copying;
    MemSlot *slot;

    if ((short)g_mem_count >= 256) {
        str_format(msg, s_mem_full);
        game_exit(msg);
        return NULL;
    }

    h = GlobalAlloc(GMEM_MOVEABLE | GMEM_SHARE /* 0x2002 */, size);
    if (!h) {
        str_format(msg, s_mem_oom);
        game_exit(msg);
        return NULL;
    }

    slot = &g_mem_table[g_mem_count];
    slot->h    = h;
    slot->size = size;
    copying = 1;
    for (i = 0; i < 16; i++) {
        if (copying && tag[i] != '\0') {
            slot->tag[i] = tag[i];
        } else {
            slot->tag[i] = ' ';
            copying = 0;
        }
    }
    g_mem_count++;
    return h;
}

/* 0x41CCB0: remove handle from g_mem_table (compacting tail), fully unlock, and GlobalFree. */
void mem_free(HGLOBAL h)
{
    int i, j;

    for (i = 0; i < (short)g_mem_count; i++) {
        if (g_mem_table[i].h == h) {
            int last = g_mem_count - 1;
            for (; i < last; i++) {
                g_mem_table[i].h    = g_mem_table[i + 1].h;
                g_mem_table[i].size = g_mem_table[i + 1].size;
                for (j = 0; j < 16; j++)
                    g_mem_table[i].tag[j] = g_mem_table[i + 1].tag[j];
            }
            g_mem_table[i].h    = NULL;
            g_mem_table[i].size = 0;
            memset(g_mem_table[i].tag, ' ', 16);
            g_mem_count--;
            break;
        }
    }
    while (GlobalUnlock(h))
        ;
    GlobalFree(h);
}

/* 0x41CDB0: GlobalLock wrapper. */
void *mem_lock(HGLOBAL h)
{
    return GlobalLock(h);
}

/* 0x41CDC0: GlobalWire wrapper. */
void *mem_wire(HGLOBAL h)
{
    return GlobalWire(h);
}

/* 0x41CDD0: GlobalUnlock wrapper. */
void mem_unlock(HGLOBAL h)
{
    GlobalUnlock(h);
}

/* 0x41CDE0: GlobalUnWire wrapper. */
void mem_unwire(HGLOBAL h)
{
    GlobalUnWire(h);
}

/* 0x41CDF0: return GlobalLock pointer without increasing lock count if already locked. */
void *mem_lock_once(HGLOBAL h)
{
    void *p = GlobalLock(h);
    if (GlobalUnlock(h))
        return p;
    return GlobalLock(h);
}

/* 0x41CE20: look up tracked allocation byte size by HGLOBAL (0 if not found). */
DWORD mem_size(HGLOBAL h)
{
    WORD i;

    for (i = 0; (short)i < (short)g_mem_count; i++) {
        if (g_mem_table[i].h == h)
            return g_mem_table[i].size;
    }
    return 0;
}

/* 0x41CE70: release remaining tracked allocations (called on shutdown / WinMain exit).
 * Note: faithfully mirrors the original loop, where mem_free() compacts g_mem_table
 * and decrements g_mem_count while i advances. */
void mem_free_all(void)
{
    WORD i;

    for (i = 0; (short)i < (short)g_mem_count; i++) {
        mem_free(g_mem_table[i].h);
        g_mem_table[i].h    = NULL;
        g_mem_table[i].size = 0;
        memset(g_mem_table[i].tag, ' ', 16);
    }
}
