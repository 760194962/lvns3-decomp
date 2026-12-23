/* Save files, system-wide flags, bookmarks, settings in the registry */
#include "match.h"
#include "state.h"

// SYMBOL 0x434C40 g_state
// SYMBOL 0x4392E0 g_state_prev
// SYMBOL 0x436F90 g_state_save
// SYMBOL 0x436F86 g_have_prev
// SYMBOL 0x43B670 g_save_slot
// SYMBOL 0x432354 g_font_choice
// SYMBOL 0x436F84 g_force_fade
// SYMBOL 0x43B650 g_auto_cursor
// SYMBOL 0x43B65C g_se_enabled
// SYMBOL 0x43B668 g_weather_enable
// SYMBOL 0x43C264 g_auto_skip
// SYMBOL 0x43C638 g_fast_datetime
// SYMBOL 0x43C648 g_cd_present
// SYMBOL 0x43BA30 g_window_mode
// SYMBOL 0x43BE74 g_bg_buf
// SYMBOL 0x428D68 g_reg_key
// SYMBOL 0x428D70 g_reg_music
// SYMBOL 0x428D74 g_reg_wave
// SYMBOL 0x428D78 g_reg_skip
// SYMBOL 0x428D7C g_reg_mouse
// SYMBOL 0x428D80 g_reg_weather
// SYMBOL 0x428D84 g_reg_calendar
// SYMBOL 0x428D88 g_reg_low_spec
// SYMBOL 0x428D8C g_reg_font
// SYMBOL 0x428D90 g_reg_size
// SYMBOL 0x428D94 g_reg_ninomae
// SYMBOL 0x429478 g_msg_clear_all
// SYMBOL 0x4294A0 g_msg_cleared
// SYMBOL 0x429200 g_msg_affection
// SYMBOL 0x429CB0 g_affection_names
// SYMBOL 0x425BF0 g_affection_format

typedef struct {
    BYTE b[sizeof(GameState)];
} GsBytes;

typedef struct {
    WORD name[6];
    WORD year;
    BYTE month, day, hour, minute, second;
    BYTE font;
    BYTE valid;
} SaveInfo;

#define VAR_DATE     0x92       /* real time of the save: year (word), month ... */
#define VAR_FONT     0x99
#define VAR_SYSTEM   0x9A       /* set in LVNS3_99.SAV, which only carries flags */

extern char *g_reg_music;
extern WORD g_fast_datetime;
extern WORD g_auto_cursor;
extern char *g_reg_font;
extern char *g_reg_skip;
extern WORD g_se_enabled;
extern char *g_reg_calendar;
extern HGLOBAL g_bg_buf;
extern char *g_reg_mouse;
extern WORD g_window_mode;
extern BYTE g_have_prev;
extern GsBytes *g_gs_now;
extern int g_font_choice;
extern char *g_reg_key;
extern BYTE g_msg_cleared[];
extern WORD g_cd_present;
extern WORD g_force_fade;
extern char *g_reg_ninomae;
extern char *g_reg_wave;
extern WORD g_weather_enable;
extern BYTE g_msg_affection[];
extern char *g_reg_low_spec;
extern GameState g_state_save;
extern WORD g_auto_skip;
extern BYTE g_save_slot;
extern GsBytes *g_gs_save;
extern GsBytes *g_gs_prev;
extern char *g_reg_weather;
extern char *g_reg_size;
extern char g_affection_format[];
extern GameState g_state_prev;
extern BYTE g_msg_clear_all[];
extern BYTE *g_affection_names[8];

int     str_format(char *buf, char *fmt, ...);
HGLOBAL file_load(char *name, DWORD *size);
int     file_save(char *name, void *data, DWORD size);
HGLOBAL mem_alloc(DWORD size, char *tag);
void    handle_free(HGLOBAL *h);
void    save_encode(BYTE *s);
short   save_decode(BYTE *s);
void    gs_prev_to_tmp(void);
void    gs_save_bookmark(void);
void    cd_mark_finish(void);
void    cd_fade_out(void);
void    cd_play(BYTE track, int loop);
void    se_stop(void);
void    se_unload(void);
void    se_load(BYTE n);
void    se_play(WORD loops, WORD param);
void    trans_out(short n);
void    trans_in(short n);
void    fill_buffer(HGLOBAL h);
void    buf_clear_show(HGLOBAL h);
void    script_load(WORD n, int keep);
void    bg_load(BYTE n);
void    cg_load_v(WORD n);
void    cg_load_h(WORD n);
void    chr_load(short slot, WORD id);
void    pal_save(void);
void    pal_apply_filter(BYTE filter, int show);
void    weather_set(int kind);
void    weather_stop(void);
void    input_clear(void);
void    wait_ticks(int n);
void    show_back(void);
char    confirm_dialog(BYTE *msg);
void    name_load_default(WORD *name, int which);
void    msg_run(short x, short y, BYTE *msg, WORD fg, WORD shadow, int a, int b);
void    blit_back_to_front(RECT *r);
void    wait_confirm(void);
void    wait_click(void);


// FUNCTION 0x404F40
void save_read_info(short slot, SaveInfo *out)
{
    HGLOBAL    h;
    DWORD      size;
    char       name[64];
    GameState *s;
    int        i;

    str_format(name, "LVNS3_%02d.SAV", slot);
    h = file_load(name, &size);
    s = mem_lock(h);
    if (size == sizeof(GameState) && save_decode((BYTE *)s)) {
        if (s->vars[VAR_SYSTEM]) {
            out->year = 0;
            out->month = 0;
            out->day = 0;
            out->hour = 0;
            out->minute = 0;
            out->second = 0;
            out->font = 0;
            out->valid = 0;
        } else {
            for (i = 0; i < 6; i++)
                out->name[i] = s->names[2][i];
            out->year = (s->vars[VAR_DATE + 1] << 8) + s->vars[VAR_DATE];
            out->month = s->vars[VAR_DATE + 2];
            out->day = s->vars[VAR_DATE + 3];
            out->hour = s->vars[VAR_DATE + 4];
            out->minute = s->vars[VAR_DATE + 5];
            out->second = s->vars[VAR_DATE + 6];
            out->font = s->vars[VAR_FONT];
            out->valid = 1;
        }
    } else {
        out->year = 0;
        out->month = 0;
        out->day = 0;
        out->hour = 0;
        out->minute = 0;
        out->second = 0;
        out->font = 0;
        out->valid = 0;
    }
    handle_free(&h);
}


// FUNCTION 0x405060
short save_read_slot(short slot)
{
    HGLOBAL    h;
    DWORD      size;
    char       name[64];
    GameState *s;
    short      i, ok;

    str_format(name, "LVNS3_%02d.SAV", slot);
    h = file_load(name, &size);
    s = mem_lock(h);
    ok = 0;
    g_have_prev = 0;
    memset(g_state.vars, 0, 210);
    memset(g_state.seen, 0, sizeof(g_state.seen));
    g_state.hist_count = 0;
    g_state.hist_pos = 0;
    g_state.color_filter = 0;
    g_state.cd_current = 0xFF;
    if (size != sizeof(GameState)) {
        handle_free(&h);
        return 0;
    }
    if (save_decode((BYTE *)s)) {
        for (i = 0; i < 6; i++) {
            g_state_save.names[0][i] = g_state.names[0][i] = g_state_prev.names[0][i] = s->names[0][i];
            g_state_save.names[1][i] = g_state.names[1][i] = g_state_prev.names[1][i] = s->names[1][i];
            g_state_save.names[2][i] = g_state.names[2][i] = g_state_prev.names[2][i] = s->names[2][i];
            g_state_save.names[3][i] = g_state.names[3][i] = g_state_prev.names[3][i] = s->names[3][i];
            g_state_save.names[4][i] = g_state.names[4][i] = g_state_prev.names[4][i] = s->names[4][i];
        }
        if (s->vars[VAR_SYSTEM] == 0 || slot == 99) {
            for (i = 0; i < sizeof(GameState); i++) {
                g_gs_prev->b[i] = ((GsBytes *)s)->b[i];
                g_gs_save->b[i] = g_gs_prev->b[i];
            }
            ok = 1;
        }
    }
    handle_free(&h);
    return ok;
}


// FUNCTION 0x405220
void save_write_slot(short slot)
{
    HGLOBAL    h;
    SYSTEMTIME t;
    char       name[64];
    GameState *s;
    short      i;

    h = mem_alloc(sizeof(GameState) + 15, "save tmp");
    s = mem_lock(h);
    for (i = 0; i < sizeof(GameState); i++)
        ((GsBytes *)s)->b[i] = g_gs_save->b[i];
    GetLocalTime(&t);
    s->vars[VAR_DATE] = (BYTE)t.wYear;
    s->vars[VAR_DATE + 1] = t.wYear >> 8;
    s->vars[VAR_DATE + 2] = (BYTE)t.wMonth;
    s->vars[VAR_DATE + 3] = (BYTE)t.wDay;
    s->vars[VAR_DATE + 4] = (BYTE)t.wHour;
    s->vars[VAR_DATE + 5] = (BYTE)t.wMinute;
    s->vars[VAR_DATE + 6] = (BYTE)t.wSecond;
    save_encode((BYTE *)s);
    str_format(name, "LVNS3_%02d.SAV", slot);
    file_save(name, s, sizeof(GameState));
    handle_free(&h);
}

CTX(1, 6, sys_load_merge)


// FUNCTION 0x405430
void sys_load_merge(void)
{
    HGLOBAL    h_now, h_prev, h_save;
    GameState *now, *prev, *save;
    int        i;
    BYTE       font;
    short      r;

    h_now = mem_alloc(sizeof(GameState), "load99 nowp");
    h_prev = mem_alloc(sizeof(GameState), "load99 prep");
    h_save = mem_alloc(sizeof(GameState), "load99 savp");
    now = mem_lock(h_now);
    prev = mem_lock(h_prev);
    save = mem_lock(h_save);
    for (i = 0; i < sizeof(GameState); i++) {
        ((GsBytes *)now)->b[i] = g_gs_now->b[i];
        ((GsBytes *)prev)->b[i] = g_gs_prev->b[i];
        ((GsBytes *)save)->b[i] = g_gs_save->b[i];
    }
    r = save_read_slot(99);
    if (r == 1) {
        for (i = 80; i < 140; i++) {
            now->vars[i] |= ((GameState *)g_gs_save)->vars[i];
            prev->vars[i] |= ((GameState *)g_gs_save)->vars[i];
            save->vars[i] |= ((GameState *)g_gs_save)->vars[i];
        }
        for (i = 0; i < 512; i++) {
            now->seen[i] |= ((GameState *)g_gs_save)->seen[i];
            prev->seen[i] |= ((GameState *)g_gs_save)->seen[i];
            save->seen[i] |= ((GameState *)g_gs_save)->seen[i];
        }
        font = now->vars[VAR_FONT];
        if (font < prev->vars[VAR_FONT])
            font = prev->vars[VAR_FONT];
        if (font < save->vars[VAR_FONT])
            font = save->vars[VAR_FONT];
        if (font < ((GameState *)g_gs_save)->vars[VAR_FONT])
            font = ((GameState *)g_gs_save)->vars[VAR_FONT];
        now->vars[VAR_FONT] = font;
        prev->vars[VAR_FONT] = font;
        save->vars[VAR_FONT] = font;
        ((GameState *)g_gs_save)->vars[VAR_FONT] = font;
    }
    for (i = 0; i < sizeof(GameState); i++) {
        g_gs_now->b[i] = ((GsBytes *)now)->b[i];
        g_gs_prev->b[i] = ((GsBytes *)prev)->b[i];
        g_gs_save->b[i] = ((GsBytes *)save)->b[i];
    }
    handle_free(&h_now);
    handle_free(&h_prev);
    handle_free(&h_save);
}

CTX(12, 4, sys_save_merge)


// FUNCTION 0x405630
void sys_save_merge(void)
{
    HGLOBAL h_now;
    GameState *save;
    int i;
    BYTE have_prev;
    GameState *now;
    short r;
    HGLOBAL h_prev;
    GameState *prev;
    BYTE font;
    HGLOBAL h_save;

    have_prev = g_have_prev;
    h_now = mem_alloc(sizeof(GameState), "save99 nowp");
    h_prev = mem_alloc(sizeof(GameState), "save99 prep");
    h_save = mem_alloc(sizeof(GameState), "save99 savp");
    now = mem_lock(h_now);
    prev = mem_lock(h_prev);
    save = mem_lock(h_save);
    for (i = 0; i < sizeof(GameState); i++) {
        ((GsBytes *)now)->b[i] = g_gs_now->b[i];
        ((GsBytes *)prev)->b[i] = g_gs_prev->b[i];
        ((GsBytes *)save)->b[i] = g_gs_save->b[i];
    }
    r = save_read_slot(99);
    if (r == 1) {
        for (i = 80; i < 140; i++)
            ((GameState *)g_gs_save)->vars[i] |= save->vars[i];
        for (i = 0; i < 512; i++)
            ((GameState *)g_gs_save)->seen[i] |= save->seen[i];
        ((GameState *)g_gs_save)->vars[143] = 1;
        ((GameState *)g_gs_save)->vars[VAR_SYSTEM] = 1;
        font = now->vars[VAR_FONT];
        if (font < prev->vars[VAR_FONT])
            font = prev->vars[VAR_FONT];
        if (font < save->vars[VAR_FONT])
            font = save->vars[VAR_FONT];
        if (font < ((GameState *)g_gs_save)->vars[VAR_FONT])
            font = ((GameState *)g_gs_save)->vars[VAR_FONT];
        now->vars[VAR_FONT] = font;
        prev->vars[VAR_FONT] = font;
        save->vars[VAR_FONT] = font;
        ((GameState *)g_gs_save)->vars[VAR_FONT] = font;
        save_write_slot(99);
    }
    for (i = 0; i < sizeof(GameState); i++) {
        g_gs_now->b[i] = ((GsBytes *)now)->b[i];
        g_gs_prev->b[i] = ((GsBytes *)prev)->b[i];
        g_gs_save->b[i] = ((GsBytes *)save)->b[i];
    }
    g_have_prev = have_prev;
    handle_free(&h_now);
    handle_free(&h_prev);
    handle_free(&h_save);
}

CTX(5, 9, bookmark_clear)


// FUNCTION 0x406A40
void bookmark_clear(void)
{
    int i;

    g_save_slot = 0;
    show_back();
    if (confirm_dialog(g_msg_clear_all)) {
        gs_save_bookmark();
        memset(g_state_save.vars, 0, 210);
        memset(g_state_save.seen, 0, sizeof(g_state_save.seen));
        g_state_save.vars[143] = 1;
        g_state_save.vars[VAR_SYSTEM] = 1;
        name_load_default(g_state_save.names[0], 0);
        name_load_default(g_state_save.names[1], 1);
        name_load_default(g_state_save.names[2], 2);
        name_load_default(g_state_save.names[3], 3);
        name_load_default(g_state_save.names[4], 4);
        for (i = 0; i < 5; i++)
            save_write_slot(i);
        save_write_slot(99);
        show_back();
        *(WORD *)&g_state.vars[212] = 216;
        *(WORD *)&g_state.vars[214] = 300;
        msg_run(216, 300, g_msg_cleared, 0xE5, 0xE4, 0, 0);
        blit_back_to_front(&g_dirty_rect);
        wait_confirm();
    }
    *(WORD *)&g_state.vars[212] = 16;
    *(WORD *)&g_state.vars[214] = 10;
    show_back();
}

CTX(4, 4, check_ninomae)


// FUNCTION 0x406E50
DWORD check_ninomae(void)
{
    HKEY  key;
    DWORD value, type, size;
    LONG  r;

    r = RegOpenKeyEx(HKEY_CURRENT_USER, g_reg_key, 0, KEY_ALL_ACCESS, &key);
    if (r == 0) {
        size = type = 4;
        r = RegQueryValueEx(key, g_reg_ninomae, NULL, &type, (BYTE *)&value, &size);
        RegCloseKey(key);
    }
    if (r == 0)
        return value;
    return 0;
}

CTX(2, 7, affection_check)

CTX(13, 4, affection_check)

CTX(12, 4, affection_check)


// FUNCTION 0x406ED0
void affection_check(void)
{
    short y;
    int i;
    char buf[80];

    msg_run(232, 60, g_msg_affection, 0xE5, 0xE4, 0, 0);
    for (i = 0; i < 8; i++) {
        y = 120 + i * 36;
        msg_run(208, y, g_affection_names[i], 0xE5, 0xE4, 0, 0);
        str_format(buf, g_affection_format, 0xB6, 0, g_state.vars[20 + i], 0xAF);
        msg_run(352, y, buf, 0xE5, 0xE4, 0, 0);
    }
    blit_back_to_front(&g_dirty_rect);
    wait_click();
}


// FUNCTION 0x406FA0
void reg_load_config(void)
{
    HKEY  key;
    DWORD value, type, size;

    if (RegOpenKeyEx(HKEY_CURRENT_USER, g_reg_key, 0, KEY_ALL_ACCESS, &key) == 0) {
        size = type = 4;
        if (RegQueryValueEx(key, g_reg_music, NULL, &type, (BYTE *)&value, &size) == 0)
            g_cd_present = (WORD)value;
        else
            g_cd_present = 1;
        size = type = 4;
        if (RegQueryValueEx(key, g_reg_wave, NULL, &type, (BYTE *)&value, &size) == 0)
            g_se_enabled = (WORD)value;
        else
            g_se_enabled = 1;
        size = type = 4;
        if (RegQueryValueEx(key, g_reg_skip, NULL, &type, (BYTE *)&value, &size) == 0)
            g_auto_skip = (WORD)value;
        else
            g_auto_skip = 0;
        size = type = 4;
        if (RegQueryValueEx(key, g_reg_mouse, NULL, &type, (BYTE *)&value, &size) == 0)
            g_auto_cursor = (WORD)value;
        else
            g_auto_cursor = 1;
        size = type = 4;
        if (RegQueryValueEx(key, g_reg_weather, NULL, &type, (BYTE *)&value, &size) == 0)
            g_weather_enable = (WORD)value;
        else
            g_weather_enable = 1;
        size = type = 4;
        if (RegQueryValueEx(key, g_reg_calendar, NULL, &type, (BYTE *)&value, &size) == 0)
            g_fast_datetime = (WORD)value;
        else
            g_fast_datetime = 0;
        size = type = 4;
        if (RegQueryValueEx(key, g_reg_low_spec, NULL, &type, (BYTE *)&value, &size) == 0)
            g_force_fade = (WORD)value;
        else
            g_force_fade = 0;
        size = type = 4;
        if (RegQueryValueEx(key, g_reg_font, NULL, &type, (BYTE *)&value, &size) == 0)
            g_font_choice = value;
        else
            g_font_choice = 0;
        RegCloseKey(key);
    }
}


// FUNCTION 0x407210
void reg_save_config(void)
{
    HKEY  key;
    DWORD value;

    if (RegCreateKey(HKEY_CURRENT_USER, g_reg_key, &key) == 0) {
        value = g_cd_present;
        RegSetValueEx(key, g_reg_music, 0, REG_DWORD, (BYTE *)&value, 4);
        value = g_se_enabled;
        RegSetValueEx(key, g_reg_wave, 0, REG_DWORD, (BYTE *)&value, 4);
        value = g_auto_skip;
        RegSetValueEx(key, g_reg_skip, 0, REG_DWORD, (BYTE *)&value, 4);
        value = g_auto_cursor;
        RegSetValueEx(key, g_reg_mouse, 0, REG_DWORD, (BYTE *)&value, 4);
        value = g_weather_enable;
        RegSetValueEx(key, g_reg_weather, 0, REG_DWORD, (BYTE *)&value, 4);
        value = g_fast_datetime;
        RegSetValueEx(key, g_reg_calendar, 0, REG_DWORD, (BYTE *)&value, 4);
        value = g_font_choice;
        RegSetValueEx(key, g_reg_font, 0, REG_DWORD, (BYTE *)&value, 4);
        value = g_window_mode - 40000;
        RegSetValueEx(key, g_reg_size, 0, REG_DWORD, (BYTE *)&value, 4);
        RegCloseKey(key);
    }
}


// FUNCTION 0x40E620
void history_push(BYTE msg)
{
    int i;

    if (g_state.hist_count && g_state.hist[g_state.hist_count - 1].script == g_state.script_num &&
        g_state.hist[g_state.hist_count - 1].msg == msg)
        return;
    if (g_state.hist_count >= 2000) {
        for (i = 0; i < 1500; i++) {
            g_state.hist[i].script = g_state.hist[i + 500].script;
            g_state.hist[i].msg = g_state.hist[i + 500].msg;
        }
        g_state.hist_count = 1500;
    }
    g_state.hist[g_state.hist_count].script = g_state.script_num;
    g_state.hist[g_state.hist_count].msg = msg;
    g_state.hist_count++;
}

CTX(2, 0, game_load)


// FUNCTION 0x40FD10
void game_load(short fade)
{
    short i, j;

    gs_prev_to_tmp();
    g_have_prev = 0;
    cd_mark_finish();
    if (fade)
        trans_out(6);
    cd_fade_out();
    weather_stop();
    fill_buffer(g_back_buffer);
    buf_clear_show(g_front_buffer);
    se_stop();
    se_unload();
    handle_free(&g_bg_buf);
    memcpy(g_state.vars, g_state_prev.vars, 210);
    memcpy(g_state.seen, g_state_prev.seen, sizeof(g_state.seen));
    g_state.hist_count = g_state_prev.hist_count;
    g_state.hist_pos = g_state_prev.hist_pos;
    for (i = 0; i < 2000; i++) {
        g_state.hist[i].script = g_state_prev.hist[i].script;
        g_state.hist[i].msg = g_state_prev.hist[i].msg;
    }
    g_state.script_num = 0xFFFF;
    g_state.bg_shown = 0xFF;
    g_state.bg_stored = 0xFF;
    g_state.cg_v = 0xFF;
    g_state.cg_h = 0xFF;
    script_load(g_state_prev.script_num, 0);
    g_state.script_pos = g_state_prev.script_pos;
    cd_play(g_state_prev.cd_current, 1);
    if (g_state_prev.bg_shown != 0xFF) {
        bg_load(g_state_prev.bg_stored);
    } else {
        g_state.bg_shown = 0xFF;
        g_state.bg_stored = 0xFF;
        if (g_state_prev.cg_v != 0xFF)
            cg_load_v(g_state_prev.cg_v);
        else if (g_state_prev.cg_h != 0xFF)
            cg_load_h(g_state_prev.cg_h);
    }
    for (j = 0; j < 6; j++) {
        for (i = 0; i < 6; i++) {
            if (g_state_prev.chr_order[i] == (BYTE)j && g_state_prev.chr_id[i] != 0xFFFF)
                chr_load(i, g_state_prev.chr_id[i]);
        }
    }
    if (g_state_prev.se_current != 0xFF) {
        se_load(g_state_prev.se_current);
        if (g_state_prev.se_state == 1)
            se_play(g_state_prev.se_loops, g_state_prev.se_param);
    } else {
        se_unload();
    }
    pal_save();
    if (g_state_prev.color_filter)
        pal_apply_filter(g_state_prev.color_filter, 0);
    weather_set(g_state_prev.weather);
    g_state.vars[201] = 0;
    trans_in(0);
    gs_save_bookmark();
    input_clear();
    wait_ticks(30);
}
