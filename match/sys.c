/* Start-up, shutdown, font files, keyboard polling, WinMain */
#include "match.h"
#include <commctrl.h>
extern WORD g_mouse_down;
#include "state.h"
extern short g_frame_w;
extern WORD g_instance_found;
extern PALETTEENTRY g_pal_default[236];
extern WORD g_force_fade;
extern WORD g_fast_datetime;
extern WORD g_text_speed;
extern char g_game_dir[];
extern WORD g_unk_43C250;
extern int g_unk_43B658;
extern GameState g_state_save;
extern char * g_reg_size;
extern WORD g_game_mode;
extern WORD g_enum_matches;
extern WORD g_screen_h;
extern WORD g_can_skip;
extern DWORD g_wnd_style;
extern int g_unk_43B664;
extern WORD g_client_h;
extern BYTE g_key_prev;
extern char * g_reg_key;
extern HANDLE g_weather_sem;
extern short g_caption_h;
extern char * g_reg_dir;
extern short g_frame_h;
extern WORD g_screen_w;
extern HINSTANCE g_hinst;
extern HGLOBAL g_se_buf;
extern HGLOBAL g_bg_buf;
extern short g_menu_height;
extern WORD g_window_mode;
extern int g_cd_drive;
extern WORD g_se_enabled;
extern BYTE g_have_prev;
extern WNDENUMPROC g_enum_proc;
extern WORD g_timer_ticks;
extern HPALETTE g_hpal;
extern WORD g_enum_count;
extern HGLOBAL g_weather_buf;
extern char * g_window_title;
extern PALETTEENTRY g_pal_bg[236];
extern PALETTEENTRY g_pal_backup[236];
extern BYTE g_key_edge;
extern char g_chr_pal_name[];
extern WORD g_timer_cd2;
extern int g_unk_43B64C;
extern char * g_reg_font;
extern int g_cd_unk;
extern WORD g_in_transition;
extern DWORD g_chr_pal_slot[2];
extern HGLOBAL g_msg_data;
extern PALETTEENTRY g_pal_cur[236];
extern WORD g_cd_present;
extern DWORD g_key_suppress;
extern int g_unk_43B654;
extern WORD g_auto_skip;
extern HGLOBAL g_dat_pak_index;
extern WORD g_script_stop;
extern WORD g_fb_height;
extern int g_modal_active;
extern HGLOBAL g_script_scn;
extern HWND g_hwnd;
extern HGLOBAL g_chr_pal;
extern HGLOBAL g_event_data;
extern WORD g_fb_width;
extern WORD g_weather_enable;
extern WORD g_audio_lock;
extern int g_font_choice;
extern char g_font_name[];
extern HGLOBAL g_font;
extern BYTE g_key_state;
extern BYTE g_font_present[7];
extern char g_class_name[];
extern BYTE g_disp_state;
extern char * g_default_names[];
extern int g_unk_43BA34;
extern char g_enum_title[80];
extern WORD g_timer_cd1;
extern BYTE g_unk_43C636;
extern char g_font_default[];
extern WORD g_client_w;
extern DWORD g_chr_pal_locked[2];
extern WORD g_auto_cursor;
extern HWND g_existing_hwnd;

// SYMBOL 0x434C40 g_state
// SYMBOL 0x436F90 g_state_save
// SYMBOL 0x436F86 g_have_prev
// SYMBOL 0x4172F0 WndProc
// SYMBOL 0x428DE8 g_font_name
// SYMBOL 0x428E08 g_font_default
// SYMBOL 0x428E68 g_chr_pal_name
// SYMBOL 0x428D68 g_reg_key
// SYMBOL 0x428D6C g_reg_dir
// SYMBOL 0x428D8C g_reg_font
// SYMBOL 0x428D90 g_reg_size
// SYMBOL 0x432384 g_hwnd
// SYMBOL 0x4285A8 g_class_name
// SYMBOL 0x43C64C g_script_scn
// SYMBOL 0x43CA0A g_audio_lock
// SYMBOL 0x43C250 g_unk_43C250
// SYMBOL 0x43CA38 g_modal_active
// SYMBOL 0x43B658 g_unk_43B658
// SYMBOL 0x436F84 g_force_fade
// SYMBOL 0x43B65E g_key_edge
// SYMBOL 0x432364 g_cd_unk
// SYMBOL 0x43B664 g_unk_43B664
// SYMBOL 0x43B660 g_timer_ticks
// SYMBOL 0x43C636 g_unk_43C636
// SYMBOL 0x43238C g_cd_drive
// SYMBOL 0x43CA00 g_timer_cd2
// SYMBOL 0x43235C g_timer_cd1
// SYMBOL 0x43B654 g_unk_43B654
// SYMBOL 0x43B64C g_unk_43B64C
// SYMBOL 0x43BA34 g_unk_43BA34
// SYMBOL 0x43BDF0 g_enum_proc
// SYMBOL 0x432390 g_enum_title
// SYMBOL 0x429DC8 g_enum_count
// SYMBOL 0x429DC4 g_enum_matches
// SYMBOL 0x43B642 g_frame_w
// SYMBOL 0x43B640 g_frame_h
// SYMBOL 0x43BE90 g_caption_h
// SYMBOL 0x432358 g_wnd_style


int     str_format(char *buf, char *fmt, ...);
int     file_exists(char *name);
HGLOBAL file_load(char *name, DWORD *size);
HGLOBAL pak_load(char *name, DWORD *size, int which);
void    handle_free(HGLOBAL *h);
HGLOBAL mem_alloc(DWORD size, char *tag);
void    mem_free(HGLOBAL h);
void    mem_init(void);
void    mem_free_all(void);
void    buf_clear_show(HGLOBAL h);
void    blit_back_to_front(RECT *r);
void    pak_close(void);
int     pak_init(void);
void    cd_close(void);
int     cd_open(int n);
void    album_load(void);
int     stub_ret0(void);
void    wait_ticks(int n);
void    reg_load_config(void);
void    pal_set_text_colors(void);
void    pal_copy_all(PALETTEENTRY *dst, PALETTEENTRY *src);
void    rect_set(RECT *r, int x0, int y0, int x1, int y1);
void    check_display_mode(void);
short   sjis_strlen(char *s);
void    game_shutdown(void);
void    font_select(void);
BOOL CALLBACK enum_find_instance(HWND w, LPARAM lp);
void    text_draw_glyph(short x, short y, WORD c, WORD fg, WORD shadow);
LRESULT CALLBACK WndProc(HWND w, UINT msg, WPARAM wp, LPARAM lp);

CTX(2, 9, game_init)


// FUNCTION 0x402E90
int game_init(void)
{
    HKEY  key;
    DWORD type, size, value, len;
    LONG  r;
    HMENU menu;

    size = 256;
    r = RegOpenKeyEx(HKEY_CURRENT_USER, g_reg_key, 0, KEY_ALL_ACCESS, &key);
    if (r == 0) {
        type = REG_SZ;
        r = RegQueryValueEx(key, g_reg_dir, NULL, &type, (BYTE *)g_game_dir, &size);
        RegCloseKey(key);
    }
    if (r != 0)
        GetCurrentDirectory(size, g_game_dir);
    cd_open(0);
    if (!pak_init())
        return 0;
    g_font = pak_load(g_font_default, &len, 0);
    if (!g_font)
        return 0;
    g_chr_pal = pak_load(g_chr_pal_name, &len, 0);
    if (!g_chr_pal)
        return 0;
    SetTimer(g_hwnd, 1, 80, NULL);
    album_load();
    menu = GetMenu(g_hwnd);
    CheckMenuItem(menu, 40021, g_cd_present ? MF_CHECKED : MF_UNCHECKED);
    CheckMenuItem(menu, 40022, g_se_enabled ? MF_CHECKED : MF_UNCHECKED);
    CheckMenuItem(menu, 40023, g_auto_skip ? MF_CHECKED : MF_UNCHECKED);
    CheckMenuItem(menu, 40024, g_auto_cursor ? MF_CHECKED : MF_UNCHECKED);
    CheckMenuItem(menu, 40025, g_weather_enable ? MF_CHECKED : MF_UNCHECKED);
    CheckMenuItem(menu, 40026, g_fast_datetime ? MF_CHECKED : MF_UNCHECKED);
    font_select();
    g_weather_buf = mem_alloc(60 * 256, "WEATHER BUF");
    g_weather_sem = CreateSemaphore(NULL, 1, 1, "sWtr");
    g_unk_43B658 = stub_ret0();
    r = RegOpenKeyEx(HKEY_CURRENT_USER, g_reg_key, 0, KEY_ALL_ACCESS, &key);
    if (r == 0) {
        size = type = 4;
        r = RegQueryValueEx(key, g_reg_size, NULL, &type, (BYTE *)&value, &size);
        RegCloseKey(key);
    }
    if (r == 0)
        r = value;
    else
        r = 3;
    r += 40000;
    if (r >= 40000 && r <= 40008 && r != 40003) {
        SendMessage(g_hwnd, WM_COMMAND, (WORD)r, 0);
        wait_ticks(100);
    }
    return 1;
}


// FUNCTION 0x403150
void game_shutdown(void)
{
    KillTimer(g_hwnd, 1);
    handle_free(&g_font);
    handle_free(&g_bg_buf);
    handle_free(&g_event_data);
    handle_free(&g_msg_data);
    handle_free(&g_se_buf);
    handle_free(&g_script_scn);
    CloseHandle(g_weather_sem);
    handle_free(&g_weather_buf);
    handle_free(&g_chr_pal);
    pak_close();
    cd_close();
    mem_free_all();
}

CTX(3, 1, game_init_globals)

CTX(2, 5, game_init_globals)


// FUNCTION 0x4031F0
void game_init_globals(void)
{
    int i;

    g_audio_lock = 0;
    g_unk_43C250 = 1;
    g_modal_active = 0;
    g_auto_skip = 0;
    g_se_enabled = 1;
    g_cd_present = 1;
    g_fast_datetime = 1;
    g_weather_enable = 1;
    g_unk_43B658 = 0;
    g_auto_cursor = 1;
    g_force_fade = 0;
    g_mouse_down = 0;
    g_input_flags = 0;
    g_key_edge = 0;
    g_script_stop = 0;
    g_key_state = 0;
    g_fb_width = 640;
    g_cd_unk = 0;
    g_client_w = 640;
    g_unk_43B664 = 0;
    g_timer_ticks = 0;
    g_fb_height = 480;
    g_client_h = 480;
    g_game_mode = 0;
    g_disp_state = 0;
    g_skip = 0;
    g_unk_43C636 = 0;
    g_can_skip = 0;
    g_cd_drive = 0;
    g_timer_cd2 = 0;
    g_bg_buf = 0;
    g_timer_cd1 = 0;
    g_font = 0;
    g_text_speed = 1;
    g_dat_pak_index = 0;
    g_in_transition = 0;
    g_script_scn = 0;
    g_se_buf = 0;
    g_msg_data = 0;
    g_event_data = 0;
    g_chr_pal = 0;
    g_weather_buf = 0;
    g_unk_43B654 = 0;
    g_unk_43B64C = 0;
    g_font_choice = 0;
    g_unk_43BA34 = 0;
    g_state.bg_shown = g_state.bg_stored = g_state.cg_v = g_state.cg_h = 0xFF;
    for (i = 0; i < 6; i++)
        g_state.chr_order[i] = g_state.chr_id[i] = 0xFFFF;
    g_chr_pal_slot[0] = g_chr_pal_slot[1] = -1;
    g_chr_pal_locked[0] = g_chr_pal_locked[1] = -1;
    g_state.se_current = 0xFF;
    g_state.hist_count = g_state.hist_pos = 0;
    g_have_prev = 0;
    g_state.se_state = 0;
    memset(g_state.vars, 0, 210);
    memset(g_state_save.vars, 0, 210);
    memset(g_state.seen, 0, sizeof(g_state.seen));
    memset(g_state_save.seen, 0, sizeof(g_state_save.seen));
    for (i = 0; i < 236; i++) {
        g_pal_default[i].peRed = 0xFF;
        g_pal_default[i].peGreen = 0xFF;
        g_pal_default[i].peBlue = 0xFF;
        g_pal_default[i].peFlags = PC_RESERVED;
    }
    pal_set_text_colors();
    pal_copy_all(g_pal_cur, g_pal_default);
    pal_copy_all(g_pal_backup, g_pal_cur);
    pal_copy_all(g_pal_bg, g_pal_cur);
    reg_load_config();
}


// FUNCTION 0x403530
void game_exit(char *msg)
{
    if (msg) {
        ShowCursor(TRUE);
        MessageBox(g_hwnd, msg, "\217I\227\271\202\265\202\334\202\267", MB_ICONHAND);  /* 終了します */
        ShowCursor(FALSE);
    }
    buf_clear_show(g_front_buffer);
    blit_back_to_front(NULL);
    if (g_window_mode == 40000)
        ChangeDisplaySettings(NULL, 0);
    DeleteObject(g_hpal);
    mem_free(g_back_buffer);
    mem_free(g_front_buffer);
    PostQuitMessage(0);
    game_shutdown();
    exit(1);
}


// FUNCTION 0x4038E0
void input_poll_keys(void)
{
    BYTE k;

    if (GetFocus() != g_hwnd)
        return;
    k = 0;
    if ((WORD)((DWORD)(int)GetAsyncKeyState(VK_UP) >> 16))
        k |= 0x01;
    if ((WORD)((DWORD)(int)GetAsyncKeyState(VK_RIGHT) >> 16))
        k |= 0x02;
    if ((WORD)((DWORD)(int)GetAsyncKeyState(VK_DOWN) >> 16))
        k |= 0x04;
    if ((WORD)((DWORD)(int)GetAsyncKeyState(VK_LEFT) >> 16))
        k |= 0x08;
    if ((WORD)((DWORD)(int)GetAsyncKeyState(VK_SPACE) >> 16))
        k |= 0x40;
    if ((WORD)((DWORD)(int)GetAsyncKeyState(VK_RETURN) >> 16))
        k |= 0x20;
    if ((WORD)((DWORD)(int)GetAsyncKeyState(VK_ESCAPE) >> 16))
        k |= 0x10;
    if ((WORD)((DWORD)(int)GetAsyncKeyState(VK_HOME) >> 16))
        k |= 0x10;
    g_key_state = k;
    g_key_edge = ~g_key_prev & k;
    if (g_key_suppress == 1) {
        g_key_suppress = 0;
        g_key_prev = k;
        return;
    }
    g_input_flags |= g_key_edge;
    g_key_prev = k;
}


// FUNCTION 0x4147F0
void font_select(void)
{
    char  name[128];
    DWORD len, value;
    HKEY  key;
    int   n;

    n = g_font_choice;
    if (n != 0) {
        if (n > 7) {
            n = 0;
        } else {
            str_format(name, g_font_name, n);
            if (!file_exists(name))
                n = 0;
        }
    }
    if (n == 0) {
        handle_free(&g_font);
        g_font = pak_load(g_font_default, &len, 0);
    } else {
        handle_free(&g_font);
        str_format(name, g_font_name, n);
        g_font = file_load(name, &len);
    }
    g_font_choice = n;
    if (RegCreateKey(HKEY_CURRENT_USER, g_reg_key, &key) == 0) {
        value = g_font_choice;
        RegSetValueEx(key, g_reg_font, 0, REG_DWORD, (BYTE *)&value, 4);
        RegCloseKey(key);
    }
}


// FUNCTION 0x4148F0
void font_next(void)
{
    int i;

    i = g_font_choice;
    do {
        i++;
        if (i > 7) {
            i = 0;
            break;
        }
    } while (g_font_present[i - 1] != 1);
    if (i != g_font_choice) {
        g_font_choice = i;
        font_select();
    }
}


// FUNCTION 0x414920
void font_scan(void)
{
    char name[260];
    int  i;

    memset(g_font_present, 0, 7);
    for (i = 0; i < 7; i++) {
        str_format(name, g_font_name, i + 1);
        g_font_present[i] = file_exists(name);
    }
}

CTX(6, 6, enum_find_instance)

CTX(11, 1, enum_find_instance)


// FUNCTION 0x416FD0
BOOL CALLBACK enum_find_instance(HWND w, LPARAM lp)
{
    WORD same;
    short i;

    GetWindowText(w, g_enum_title, 80);
    g_enum_title[GetWindowTextLength(w)] = 0;
    g_enum_count++;
    same = 1;
    for (i = 0; sjis_strlen(g_window_title) > i; i++) {
        if (g_window_title[i] != g_enum_title[i]) {
            same = 0;
            break;
        }
    }
    if (same == 1) {
        g_enum_matches++;
        g_existing_hwnd = w;
        g_instance_found = 1;
    }
    return g_instance_found == 0;
}

CTX(13, 5, WinMain)

CTX(6, 7, WinMain)


// FUNCTION 0x417070
int WINAPI WinMain(HINSTANCE inst, HINSTANCE prev, LPSTR cmd, int show)
{
    MSG msg;
    int cx;
    int cy;
    RECT rc;
    WNDCLASSEX wc;
    HWND w;

    g_enum_proc = enum_find_instance;
    g_instance_found = 0;
    EnumWindows(enum_find_instance, 0);
    if (g_instance_found == 1) {
        if (IsIconic(g_existing_hwnd))
            ShowWindow(g_existing_hwnd, SW_RESTORE);
        SetForegroundWindow(g_existing_hwnd);
        return 0;
    }
    if (prev)
        return 0;
    mem_init();
    game_init_globals();
    wc.style = 0;
    wc.lpfnWndProc = WndProc;
    wc.cbClsExtra = 0;
    wc.cbWndExtra = 4;
    wc.hInstance = inst;
    wc.hIcon = LoadIcon(inst, "MAX_ICON");
    wc.hIconSm = LoadIcon(inst, "MAX_ICON");
    wc.hCursor = LoadCursor(inst, "MAX_CURSOR");
    wc.hbrBackground = GetStockObject(NULL_BRUSH);
    wc.lpszClassName = g_class_name;
    wc.lpszMenuName = "MAX_MENU";
    wc.cbSize = sizeof(wc);
    if (!RegisterClassEx(&wc))
        return 0;
    g_frame_w = GetSystemMetrics(SM_CXFIXEDFRAME);
    g_frame_h = GetSystemMetrics(SM_CYFIXEDFRAME);
    g_menu_height = GetSystemMetrics(SM_CYMENU);
    g_caption_h = GetSystemMetrics(SM_CYCAPTION);
    g_screen_h = GetSystemMetrics(SM_CYSCREEN);
    g_screen_w = GetSystemMetrics(SM_CXSCREEN);
    g_wnd_style = WS_POPUP | WS_VISIBLE | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX;
    rect_set(&rc, 0, 0, 640, 480);
    AdjustWindowRect(&rc, g_wnd_style, TRUE);
    cx = rc.right - rc.left;
    cy = rc.bottom - rc.top;
    w = g_hwnd = CreateWindow(g_class_name, g_window_title, g_wnd_style, (g_screen_w - cx) / 2,
                              (g_screen_h - cy) / 2, cx, cy, NULL, NULL, inst, NULL);
    g_hinst = inst;
    InitCommonControls();
    check_display_mode();
    ShowWindow(w, show);
    UpdateWindow(w);
    SendMessage(w, WM_USER, 0, 0);
    while (GetMessage(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
        input_poll_keys();
    }
    mem_free_all();
    return msg.wParam;
}


// FUNCTION 0x41FC10
void name_load_default(WORD *name, int which)
{
    int i, c;

    for (i = 0; i < 6; i++) {
        c = (((BYTE *)g_default_names[which])[i * 2] << 8) + ((BYTE *)g_default_names[which])[i * 2 + 1];
        if (c == 0x102)
            c = 0xFFFF;
        name[i] = c;
    }
}

CTX(13, 7, name_draw)


// FUNCTION 0x420ED0
void name_draw(WORD *name, int cur)
{
    int  i;
    WORD fg;

    for (i = 0; i < 6; i++) {
        fg = i == cur ? 0xE8 : 0xE5;
        text_draw_glyph(176 + i * 24, 24, name[i], fg, 0xE4);
    }
}
