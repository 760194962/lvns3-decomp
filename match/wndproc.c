/* The window procedure */
#include "match.h"

#define MSG_QUIT "\217I\227\271\202\265\202\334\202\267\201B\n\202\346\202\353\202\265\202\242\202\305\202\267\202\251\201H"  /* 終了します。\nよろしいですか？ */

// SYMBOL 0x42859C g_app_title
// SYMBOL 0x4285A0 g_about_title
// SYMBOL 0x429DB8 g_about_text
// SYMBOL 0x43B624 g_fs_menu_visible
// SYMBOL 0x43CA04 g_display_change_pending
// SYMBOL 0x434C40 g_state
// SYMBOL 0x4219A0 WINNLSEnableIME
// SYMBOL 0x43CA0A g_audio_toggle_lock
// SYMBOL 0x43C628 g_back_bmi
// SYMBOL 0x43BE8C g_back_bmi_alt
// SYMBOL 0x43BE00 g_back_bmih
// SYMBOL 0x43BE88 g_back_pal_idx
// SYMBOL 0x43236A g_click_x
// SYMBOL 0x43236E g_click_y
// SYMBOL 0x429DC0 g_cursor_in_client
// SYMBOL 0x43BE90 g_caption_h
// SYMBOL 0x43B640 g_frame_h
// SYMBOL 0x43B642 g_frame_w
// SYMBOL 0x43C62C g_front_bmi
// SYMBOL 0x43C260 g_front_bmi_alt
// SYMBOL 0x43BE40 g_front_bmih
// SYMBOL 0x43C63C g_front_pal_idx
// SYMBOL 0x43CA38 g_modal_active
// SYMBOL 0x43C25C g_paint_done
// SYMBOL 0x43C63A g_prev_window_mode
// SYMBOL 0x43235C g_timer_cd1
// SYMBOL 0x43CA00 g_timer_cd2
// SYMBOL 0x43B660 g_timer_ticks
// SYMBOL 0x432358 g_wnd_style


typedef struct {
    short w, h;
} WndSize;
extern WORD g_audio_toggle_lock;
extern volatile WORD g_client_h;
extern int g_key_suppress;
extern BYTE g_weather;
extern WORD g_se_enabled;
extern WORD g_game_mode;
extern WORD g_se_loops;
extern WORD g_in_transition;
extern WORD g_mouse_y;
void    weather_stop(void);
extern DWORD g_wnd_style;
void    reg_save_config(void);
extern char *g_app_title;
extern WORD g_bpp;
void   *mem_lock(HGLOBAL h);
extern WORD g_mouse_x;
extern WndSize g_wnd_sizes_short[8];
void    mem_unlock(HGLOBAL h);
void    cd_play(BYTE track, int loop);
void    rect_set(RECT *rc, int l, int t, int r, int b);
void    weather_redraw(void);
extern WORD g_timer_cd1;
extern int g_cursor_in_client;
extern BITMAPINFO *g_back_bmi;
extern WORD g_fs_menu_visible;
extern BITMAPINFO *g_front_bmi;
extern WORD g_timer_ticks;
extern PALETTEENTRY g_pal_default[236];
extern WORD g_can_skip;
extern WORD *g_back_pal_idx;
extern short g_caption_h;
void    se_stop(void);
HGLOBAL mem_alloc(DWORD size, char *name);
extern BYTE *g_front_pixels;
extern BITMAPINFO *g_back_bmi_alt;
extern PALETTEENTRY g_pal_cur[236];
extern WORD *g_front_pal_idx;
#include "state.h"
extern WORD g_click_y;
extern volatile WORD g_client_w;
extern WORD g_auto_skip;
extern BITMAPINFOHEADER g_back_bmih;
extern WORD g_click_x;
extern BYTE g_se_state;
void    pal_copy_all(PALETTEENTRY *dst, PALETTEENTRY *src);
extern short g_menu_height;
extern PALETTEENTRY g_pal_disp[236];
extern short g_frame_h;
extern char *g_about_title;
extern WORD g_fast_datetime;
int     game_init(void);
extern HWND g_hwnd;
extern WORD g_auto_cursor;
extern WORD g_pal_steps;
extern BITMAPINFOHEADER g_front_bmih;
extern WORD g_cd_holdoff;
extern BYTE g_se_done;
extern short g_frame_w;
extern WORD g_fb_width;
extern int g_display_change_pending;
void    se_play(WORD loops, WORD param);
extern WORD g_window_mode;
void    se_wave_close(void);
extern WORD g_screen_w;
extern WORD g_prev_window_mode;

extern char *g_about_text;
extern WORD g_screen_h;
void    game_main(void);
extern HPALETTE g_hpal;
extern int g_paint_done;
extern WORD g_fb_height;
extern WORD g_se_param;
extern int g_modal_active;
extern WORD g_weather_enable;
void    game_exit(char *msg);
extern WORD g_mouse_down;
extern BYTE *g_back_pixels;
extern WORD g_timer_cd2;
BOOL WINAPI WINNLSEnableIME(HWND hwnd, BOOL on);
extern WORD g_cd_present;
void    cd_stop(void);
extern BITMAPINFO *g_front_bmi_alt;

CTX(7, 5, WndProc)

// FUNCTION 0x4172F0
LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
    int win_w;
    int h;
    int i;
    RECT rc;
    int w;
    HMENU menu;
    PAINTSTRUCT ps;
    HDC dc;
    DEVMODE dm;
    int win_h;
    RECT upd;

    g_hwnd = hwnd;
    switch (msg) {
    default:
        return DefWindowProc(hwnd, msg, wParam, lParam);

    case WM_CREATE: {
        HMENU menu;
        int h;
        HDC dc;
        LOGPALETTE *lp;
        HLOCAL hlp;

        dc = GetDC(hwnd);
        g_bpp = GetDeviceCaps(dc, BITSPIXEL);
        g_pal_steps = 256;
        hlp = LocalAlloc(LMEM_MOVEABLE, 7584);
        lp = (LOGPALETTE *)LocalLock(hlp);
        lp->palVersion = 0x300;
        lp->palNumEntries = 236;
        pal_copy_all(lp->palPalEntry, g_pal_default);
        pal_copy_all(g_pal_cur, g_pal_default);
        pal_copy_all(g_pal_disp, g_pal_default);
        g_hpal = CreatePalette(lp);
        SetPaletteEntries(g_hpal, 0, 236, g_pal_disp);
        LocalUnlock(hlp);
        LocalFree(hlp);
        g_front_bmih.biSize = sizeof(BITMAPINFOHEADER);
        g_front_bmih.biWidth = g_fb_width;
        g_front_bmih.biHeight = g_fb_height;
        g_front_bmih.biPlanes = 1;
        g_front_bmih.biBitCount = 8;
        g_front_bmih.biCompression = BI_RGB;
        g_front_bmih.biSizeImage = (g_fb_width * 8 / 8 + 3) / 4 * g_fb_height * 4;
        g_front_bmih.biXPelsPerMeter = 0;
        g_front_bmih.biYPelsPerMeter = 0;
        g_front_bmih.biClrUsed = 0;
        g_front_bmih.biClrImportant = 0;
        g_front_buffer = mem_alloc((g_fb_width * 8 / 8 + 3) / 4 * g_fb_height * 4 + 3624, "VmemDIB");
        g_front_bmi = g_front_bmi_alt = (BITMAPINFO *)mem_lock(g_front_buffer);
        g_front_pal_idx = (WORD *)((BYTE *)g_front_bmi_alt + 40);
        g_front_pixels = (BYTE *)g_front_bmi_alt + 40 + 1024;
        g_front_bmi_alt->bmiHeader = g_front_bmih;
        g_back_bmih.biSize = sizeof(BITMAPINFOHEADER);
        g_back_bmih.biWidth = g_fb_width;
        g_back_bmih.biHeight = g_fb_height;
        g_back_bmih.biPlanes = 1;
        g_back_bmih.biBitCount = 8;
        g_back_bmih.biCompression = BI_RGB;
        g_back_bmih.biSizeImage = (g_fb_width * 8 / 8 + 3) / 4 * g_fb_height * 4;
        g_back_bmih.biXPelsPerMeter = 0;
        g_back_bmih.biYPelsPerMeter = 0;
        g_back_bmih.biClrUsed = 0;
        g_back_bmih.biClrImportant = 0;
        g_back_buffer = mem_alloc((g_fb_width * 8 / 8 + 3) / 4 * g_fb_height * 4 + 3624, "VbufDIB");
        g_back_bmi_alt = g_back_bmi = (BITMAPINFO *)mem_lock(g_back_buffer);
        g_back_pal_idx = (WORD *)((BYTE *)g_back_bmi_alt + 40);
        g_back_pixels = (BYTE *)g_back_bmi + 40 + 1024;
        g_back_bmi->bmiHeader = g_back_bmih;
        for (i = 0; i < 236; i++)
            g_front_pal_idx[i] = i;
        for (; i < 256; i++)
            g_front_pal_idx[i] = 0;
        for (i = 0; i < 640 * 480; i++)
            g_front_pixels[i] = 228;
        for (i = 0; i < 236; i++)
            g_back_pal_idx[i] = i;
        for (; i < 256; i++)
            g_back_pal_idx[i] = 0;
        for (i = 0; i < 640 * 480; i++)
            g_back_pixels[i] = 228;
        mem_unlock(g_back_buffer);
        mem_unlock(g_front_buffer);
        menu = GetMenu(g_hwnd);
        for (i = 0;; i++) {
            if (!EnumDisplaySettings(NULL, i, &dm)) {
                EnableMenuItem(menu, 40000, MF_GRAYED | MF_DISABLED);
                break;
            }
            if (dm.dmPelsWidth == 640 && dm.dmPelsHeight == 480) {
                EnableMenuItem(menu, 40000, MF_ENABLED);
                break;
            }
        }
        for (i = 0; i < 8; i++) {
            if (g_wnd_sizes_short[i].w > g_screen_w || g_wnd_sizes_short[i].h > g_screen_h)
                EnableMenuItem(menu, 40001 + i, MF_GRAYED | MF_DISABLED);
        }
        EnableMenuItem(menu, 40030, MF_GRAYED | MF_DISABLED);
        g_window_mode = 40003;
        for (i = 40000; i <= 40008; i++) {
            if (g_window_mode == i)
                CheckMenuItem(menu, i, MF_CHECKED);
            else
                CheckMenuItem(menu, i, MF_UNCHECKED);
        }
        g_display_change_pending = 0;
        ReleaseDC(g_hwnd, dc);
        InvalidateRect(g_hwnd, NULL, FALSE);
        break;
    }

    case WM_MOVE:
        SetPaletteEntries(g_hpal, 0, 236, g_pal_disp);
        InvalidateRect(g_hwnd, NULL, FALSE);
        return DefWindowProc(g_hwnd, msg, wParam, lParam);

    case WM_SIZE: {
        int w;
        int h;

        if (g_window_mode != 40000) {
            g_client_w = LOWORD(lParam);
            g_client_h = HIWORD(lParam);
            g_window_mode = 40009;
            for (i = 0; i < 8; i++) {
                if (g_wnd_sizes_short[i].w == g_client_w && g_wnd_sizes_short[i].h == g_client_h)
                    g_window_mode = 40001 + i;
            }
        }
        InvalidateRect(hwnd, NULL, FALSE);
        break;
    }

    case WM_ACTIVATE:
        if (g_display_change_pending == 1) {
            g_display_change_pending = 0;
            PostMessage(hwnd, WM_DISPLAYCHANGE, 0, 0);
        }
        g_key_suppress = 1;
        g_input_flags = 0;
        SetPaletteEntries(g_hpal, 0, 236, g_pal_disp);
        InvalidateRect(g_hwnd, NULL, FALSE);
        return DefWindowProc(g_hwnd, msg, wParam, lParam);

    case WM_PAINT:
        upd.top = 480;
        GetUpdateRect(hwnd, &upd, FALSE);
        BeginPaint(g_hwnd, &ps);
        if (g_bpp > 8)
            SetPaletteEntries(g_hpal, 0, 236, g_pal_disp);
        SelectPalette(ps.hdc, g_hpal, FALSE);
        RealizePalette(ps.hdc);
        if (g_window_mode == 40000) {
            if (g_fs_menu_visible != 1 && g_menu_height > upd.top)
                DrawMenuBar(g_hwnd);
            g_front_bmi = (BITMAPINFO *)mem_lock(g_front_buffer);
            g_front_pixels = (BYTE *)g_front_bmi + 40 + 1024;
            SetDIBitsToDevice(ps.hdc, 0, 0, 640, 480 - g_menu_height, 0, 0, 0, 480 - g_menu_height, g_front_pixels, g_front_bmi, DIB_PAL_COLORS);
            mem_unlock(g_front_buffer);
            EndPaint(g_hwnd, &ps);
        } else if (g_window_mode == 40003) {
            g_front_bmi = (BITMAPINFO *)mem_lock(g_front_buffer);
            g_front_pixels = (BYTE *)g_front_bmi + 40 + 1024;
            SetDIBitsToDevice(ps.hdc, 0, 0, g_fb_width, g_fb_height, 0, 0, 0, g_fb_height, g_front_pixels, g_front_bmi, DIB_PAL_COLORS);
            mem_unlock(g_front_buffer);
            EndPaint(g_hwnd, &ps);
        } else {
            SetStretchBltMode(ps.hdc, COLORONCOLOR);
            g_front_bmi = (BITMAPINFO *)mem_lock(g_front_buffer);
            g_front_pixels = (BYTE *)g_front_bmi + 40 + 1024;
            StretchDIBits(ps.hdc, 0, 0, g_client_w, g_client_h, 0, 0, g_fb_width, g_fb_height, g_front_pixels, g_front_bmi, DIB_PAL_COLORS, SRCCOPY);
            mem_unlock(g_front_buffer);
            EndPaint(g_hwnd, &ps);
        }
        g_paint_done = 1;
        break;

    case WM_ACTIVATEAPP:
        g_input_flags = 0;
        if (g_window_mode == 40000 && !wParam)
            SendMessage(hwnd, WM_COMMAND, 40003, 0);
        return DefWindowProc(g_hwnd, msg, wParam, lParam);

    case WM_DISPLAYCHANGE: {
        int i;
        HMENU menu;
        int h;
        int w;

        if (IsIconic(hwnd) != 1) {
            g_frame_w = GetSystemMetrics(SM_CXFIXEDFRAME);
            g_frame_h = GetSystemMetrics(SM_CYFIXEDFRAME);
            g_menu_height = GetSystemMetrics(SM_CYMENU);
            g_caption_h = GetSystemMetrics(SM_CYCAPTION);
            g_screen_h = GetSystemMetrics(SM_CYSCREEN);
            g_screen_w = GetSystemMetrics(SM_CXSCREEN);
            if (g_window_mode != 40000) {
                menu = GetMenu(g_hwnd);
                for (i = 0; i < 8; i++) {
                    if (g_wnd_sizes_short[i].w > g_screen_w || g_wnd_sizes_short[i].h > g_screen_h)
                        EnableMenuItem(menu, 40001 + i, MF_GRAYED | MF_DISABLED);
                    else
                        EnableMenuItem(menu, 40001 + i, MF_ENABLED);
                }
                if (g_prev_window_mode == 40009)
                    SendMessage(hwnd, WM_COMMAND, 40003, 0);
            }
        } else {
            g_display_change_pending = 1;
        }
        return DefWindowProc(g_hwnd, msg, wParam, lParam);
    }

    case WM_NCHITTEST: {
        int r;

        r = DefWindowProc(hwnd, msg, wParam, lParam);
        if (g_window_mode == 40000) {
            if (r == HTCLIENT) {
                g_cursor_in_client = 1;
                if (g_fs_menu_visible == 1) {
                    ShowCursor(FALSE);
                    SetCursor(LoadCursor(NULL, "MAX_CURSOR"));
                    g_fs_menu_visible = 0;
                    DrawMenuBar(g_hwnd);
                }
            } else {
                g_input_flags = 0;
                g_cursor_in_client = 0;
                if (g_fs_menu_visible == 0) {
                    ShowCursor(TRUE);
                    g_fs_menu_visible = 1;
                    DrawMenuBar(g_hwnd);
                }
            }
        } else {
            if (r == HTCLIENT) {
                g_cursor_in_client = 1;
            } else {
                g_input_flags = 0;
                g_cursor_in_client = 0;
            }
        }
        return r;
    }

    case WM_NCPAINT: {
        HDC dc;

        if (g_window_mode == 40000 && g_fs_menu_visible == 0) {
            dc = GetWindowDC(hwnd);
            SelectPalette(dc, g_hpal, FALSE);
            RealizePalette(dc);
            SetDIBitsToDevice(dc, g_frame_w, g_frame_h + g_caption_h, 640, g_menu_height, 0, 480 - g_menu_height, 0, 480, g_front_pixels, g_front_bmi, DIB_PAL_COLORS);
            ReleaseDC(g_hwnd, dc);
        } else {
            return DefWindowProc(hwnd, msg, wParam, lParam);
        }
        break;
    }

    case WM_COMMAND:
        switch (LOWORD(wParam)) {
        case 40000: {
            int w;
            int i;
            RECT rc;
            HMENU menu;
            int h;

            if (g_window_mode == 40000)
                break;
            dm.dmSize = sizeof(DEVMODE);
            dm.dmDriverExtra = 0;
            dm.dmPelsWidth = 640;
            dm.dmPelsHeight = 480;
            dm.dmFields = DM_PELSWIDTH | DM_PELSHEIGHT;
            g_prev_window_mode = g_window_mode;
            g_window_mode = 40000;
            if (ChangeDisplaySettings(&dm, 0) == DISP_CHANGE_SUCCESSFUL) {
                WINNLSEnableIME(NULL, FALSE);
                if (IsZoomed(g_hwnd) == 1)
                    ShowWindow(g_hwnd, SW_SHOWNORMAL);
                SetWindowPos(g_hwnd, HWND_TOPMOST, 0, 0, 0, 0, SWP_NOSIZE | SWP_NOMOVE);
                w = GetSystemMetrics(SM_CXFIXEDFRAME) * 2 + 640;
                h = GetSystemMetrics(SM_CYFIXEDFRAME) * 2 + 480 + GetSystemMetrics(SM_CYCAPTION) + GetSystemMetrics(SM_CYMENU);
                rect_set(&rc, 0, 0, w, h);
                g_client_w = 640;
                g_client_h = 480;
                i = -(GetSystemMetrics(SM_CYCAPTION) + GetSystemMetrics(SM_CYFIXEDFRAME));
                MoveWindow(g_hwnd, -GetSystemMetrics(SM_CXFIXEDFRAME), i, w, h, TRUE);
                InvalidateRect(g_hwnd, NULL, FALSE);
                g_fs_menu_visible = 0;
                menu = GetMenu(g_hwnd);
                for (i = 40000; i <= 40008; i++) {
                    if (g_window_mode == i)
                        CheckMenuItem(menu, i, MF_CHECKED);
                    else
                        CheckMenuItem(menu, i, MF_UNCHECKED);
                }
                reg_save_config();
                ShowCursor(FALSE);
            } else {
                g_window_mode = g_prev_window_mode;
            }
            g_prev_window_mode = 40009;
            break;
        }
        case 40001:
        case 40002:
        case 40003:
        case 40004:
        case 40005:
        case 40006:
        case 40007:
        case 40008: {
            int h;
            HMENU menu;
            RECT rc;

            if ((*(WORD *)&wParam) == g_window_mode)
                break;
            menu = GetMenu(hwnd);
            if (g_window_mode == 40000) {
                WINNLSEnableIME(NULL, TRUE);
                CheckMenuItem(menu, 40000, MF_UNCHECKED);
                g_prev_window_mode = LOWORD(wParam);
                g_window_mode = 40009;
                SetWindowPos(g_hwnd, HWND_NOTOPMOST, 0, 0, 0, 0, SWP_NOSIZE | SWP_NOMOVE);
                ChangeDisplaySettings(NULL, 0);
                g_window_mode = 40003;
                g_prev_window_mode = 40009;
                ShowCursor(TRUE);
            }
            w = win_w = g_wnd_sizes_short[LOWORD(wParam) - 40001].w;
            win_h = g_wnd_sizes_short[LOWORD(wParam) - 40001].h;
            h = win_h;
            if (g_screen_w >= w && g_screen_h >= h) {
                if ((*(WORD *)&wParam) != g_window_mode) {
                    g_client_w = 0;
                    g_client_h = 0;
                    g_window_mode = wParam;
                    for (i = 40000; i <= 40008; i++) {
                        if (g_window_mode == i)
                            CheckMenuItem(menu, i, MF_CHECKED);
                        else
                            CheckMenuItem(menu, i, MF_UNCHECKED);
                    }
                    rect_set(&rc, 0, 0, win_w, win_h);
                    AdjustWindowRect(&rc, g_wnd_style, TRUE);
                    win_w = rc.right - rc.left;
                    win_h = rc.bottom - rc.top;
                    MoveWindow(g_hwnd, (g_screen_w - win_w) / 2, (g_screen_h - win_h) / 2, win_w, win_h, TRUE);
                    while (g_client_w == 0 && g_client_h == 0)
                        ;
                    if (g_client_w != w || g_client_h != h) {
                        g_window_mode = (WORD)wParam;
                        win_w = w + win_w - g_client_w;
                        win_h = h + win_h - g_client_h;
                        MoveWindow(g_hwnd, (g_screen_w - win_w) / 2, (g_screen_h - win_h) / 2, win_w, win_h, TRUE);
                    }
                    DrawMenuBar(g_hwnd);
                    InvalidateRect(g_hwnd, NULL, FALSE);
                    reg_save_config();
                    break;
                } else {
                    for (i = 40000; i <= 40008; i++) {
                        if (g_window_mode == i)
                            CheckMenuItem(menu, i, MF_CHECKED);
                        else
                            CheckMenuItem(menu, i, MF_UNCHECKED);
                    }
                    rect_set(&rc, 0, 0, win_w, win_h);
                    AdjustWindowRect(&rc, g_wnd_style, TRUE);
                    win_w = rc.right - rc.left;
                    win_h = rc.bottom - rc.top;
                    MoveWindow(g_hwnd, (g_screen_w - win_w) / 2, (g_screen_h - win_h) / 2, win_w, win_h, TRUE);
                    if (g_client_w != w || g_client_h != h) {
                        g_window_mode = wParam;
                        win_w = w + win_w - g_client_w;
                        win_h = h + win_h - g_client_h;
                        MoveWindow(g_hwnd, (g_screen_w - win_w) / 2, (g_screen_h - win_h) / 2, win_w, win_h, TRUE);
                    }
                    DrawMenuBar(g_hwnd);
                    InvalidateRect(g_hwnd, NULL, FALSE);
                }
            }
            reg_save_config();
            break;
        }
        case 40021: {
            short old, now;
            WORD track;

            if (g_audio_toggle_lock)
                break;
            old = g_cd_present;
            g_audio_toggle_lock++;
            menu = GetMenu(hwnd);
            if (g_cd_present) {
                g_cd_present = 0;
                CheckMenuItem(menu, 40021, MF_UNCHECKED);
            } else {
                g_cd_present = 1;
                CheckMenuItem(menu, 40021, MF_CHECKED);
            }
            now = g_cd_present;
            reg_save_config();
            if (g_cd_present != old) {
                track = g_state.cd_current;
                g_cd_present = old;
                cd_stop();
                g_cd_present = now;
                cd_play(track, 1);
            }
            g_audio_toggle_lock--;
            break;
        }
        case 40022: {
            short old, now;

            if (g_audio_toggle_lock)
                break;
            old = g_se_enabled;
            g_audio_toggle_lock++;
            menu = GetMenu(hwnd);
            if (g_se_enabled) {
                g_se_enabled = 0;
                CheckMenuItem(menu, 40022, MF_UNCHECKED);
            } else {
                g_se_enabled = 1;
                CheckMenuItem(menu, 40022, MF_CHECKED);
            }
            now = g_se_enabled;
            reg_save_config();
            if (g_se_enabled != old) {
                g_se_enabled = old;
                se_stop();
                g_se_enabled = now;
                if (g_se_loops != 1)
                    se_play(g_se_loops, g_se_param);
            }
            g_audio_toggle_lock--;
            break;
        }
        case 40023: {
            menu = GetMenu(hwnd);
            if (g_auto_skip) {
                g_auto_skip = 0;
                CheckMenuItem(menu, 40023, MF_UNCHECKED);
                reg_save_config();
            } else {
                g_auto_skip = 1;
                CheckMenuItem(menu, 40023, MF_CHECKED);
                reg_save_config();
            }
            break;
        }
        case 40024: {
            menu = GetMenu(hwnd);
            if (g_auto_cursor) {
                g_auto_cursor = 0;
                CheckMenuItem(menu, 40024, MF_UNCHECKED);
                reg_save_config();
            } else {
                g_auto_cursor = 1;
                CheckMenuItem(menu, 40024, MF_CHECKED);
                reg_save_config();
            }
            break;
        }
        case 40025: {
            int r;

            if (g_in_transition)
                break;
            menu = GetMenu(hwnd);
            if (g_weather_enable) {
                r = g_weather;
                weather_stop();
                g_weather = r;
                g_weather_enable = 0;
                CheckMenuItem(menu, 40025, MF_UNCHECKED);
                reg_save_config();
            } else {
                g_weather_enable = 1;
                CheckMenuItem(menu, 40025, MF_CHECKED);
                reg_save_config();
            }
            break;
        }
        case 40026: {
            HMENU menu;

            menu = GetMenu(hwnd);
            if (g_fast_datetime) {
                g_fast_datetime = 0;
                CheckMenuItem(menu, 40026, MF_UNCHECKED);
                reg_save_config();
            } else {
                g_fast_datetime = 1;
                CheckMenuItem(menu, 40026, MF_CHECKED);
                reg_save_config();
            }
            break;
        }
        case 40030:
            if (g_game_mode == 4 && g_can_skip == 1)
                g_skip = 1;
            break;
        case 40040:
            WinHelp(hwnd, "LVNS3HLP.HLP", HELP_KEY, 0);
            break;
        case 40041:
            WinHelp(hwnd, NULL, HELP_HELPONHELP, 0);
            break;
        case 40042:
            g_modal_active = 1;
            ShowCursor(TRUE);
            MessageBox(g_hwnd, g_about_text, g_about_title, MB_ICONINFORMATION);
            ShowCursor(FALSE);
            g_modal_active = 0;
            break;
        case 40050: {
            int r;

            g_modal_active = 1;
            ShowCursor(TRUE);
            r = MessageBox(g_hwnd, MSG_QUIT, g_app_title, MB_OKCANCEL | MB_ICONQUESTION);
            ShowCursor(FALSE);
            g_modal_active = 0;
            switch (r) {
            case IDOK:
                g_modal_active = 1;
                game_exit(NULL);
                break;
            case IDCANCEL:
                g_modal_active = 0;
                break;
            }
            break;
        }
        }
        break;

    case WM_SYSCOMMAND: {
        int r;

        if (wParam == SC_CLOSE) {
            g_modal_active = 1;
            ShowCursor(TRUE);
            r = MessageBox(g_hwnd, MSG_QUIT, g_app_title, MB_OKCANCEL | MB_ICONQUESTION);
            ShowCursor(FALSE);
            g_modal_active = 0;
            switch (r) {
            case IDOK:
                g_modal_active = 1;
                game_exit(NULL);
                break;
            case IDCANCEL:
                g_modal_active = 0;
                break;
            }
            break;
        }
        return DefWindowProc(hwnd, msg, wParam, lParam);
    }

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
        break;

    case WM_MENUSELECT:
        if (g_window_mode == 40000 && g_fs_menu_visible == 0) {
            g_fs_menu_visible = 1;
            ShowCursor(TRUE);
            DrawMenuBar(g_hwnd);
        }
        return DefWindowProc(g_hwnd, msg, wParam, lParam);

    case WM_MOUSEMOVE:
        g_mouse_x = LOWORD(lParam);
        g_mouse_y = HIWORD(lParam);
        if (g_window_mode == 40000)
            g_mouse_y += g_menu_height;
        break;

    case WM_LBUTTONDOWN:
        if (g_key_suppress == 1)
            g_key_suppress = 0;
        else if (g_cursor_in_client)
            g_mouse_down |= 0x20;
        break;

    case WM_LBUTTONUP:
        if (g_key_suppress == 1) {
            g_key_suppress = 0;
        } else if (g_cursor_in_client) {
            g_click_x = LOWORD(lParam);
            g_click_y = HIWORD(lParam);
            if (g_window_mode == 40000)
                g_click_y += g_menu_height;
            if (g_mouse_down & 0x20)
                g_input_flags |= 0x20;
            g_mouse_down &= ~0x20;
        }
        break;

    case WM_RBUTTONDOWN:
        if (g_key_suppress == 1)
            g_key_suppress = 0;
        else if (g_cursor_in_client)
            g_mouse_down |= 0x10;
        break;

    case WM_RBUTTONUP:
        if (g_key_suppress == 1) {
            g_key_suppress = 0;
        } else if (g_cursor_in_client) {
            g_click_x = LOWORD(lParam);
            g_click_y = HIWORD(lParam);
            if (g_window_mode == 40000)
                g_click_y += g_menu_height;
            if (g_mouse_down & 0x10)
                g_input_flags |= 0x10;
            g_mouse_down &= ~0x10;
        }
        break;

    case WM_QUERYNEWPALETTE: {
        dc = GetDC(hwnd);
        SelectPalette(dc, g_hpal, FALSE);
        if (RealizePalette(dc))
            InvalidateRect(g_hwnd, NULL, FALSE);
        ReleaseDC(g_hwnd, dc);
        break;
    }

    case WM_PALETTECHANGED: {
        if ((WORD)hwnd == (WORD)wParam)
            break;
        dc = GetDC(hwnd);
        SelectPalette(dc, g_hpal, FALSE);
        if (RealizePalette(dc))
            UpdateColors(dc);
        ReleaseDC(g_hwnd, dc);
        break;
    }
    case MM_WOM_DONE:
        g_se_done = 1;
        if (g_se_state)
            se_wave_close();
        break;

    case WM_USER:
        g_key_suppress = 0;
        if (game_init() == 1)
            game_main();
        /* fall through */

    case WM_DESTROY:
        game_exit(NULL);
        break;
    }
    return 0;
}
