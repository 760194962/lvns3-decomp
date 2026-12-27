/* Built-in Debug / Jump Menu for lvns3-port (PC: F9, Switch: ZL+ZR).
 *
 * Draws a crisp 2x bitmap-font overlay directly onto the 640x480 ARGB
 * framebuffer without disturbing the game's 8bpp DIBs or palette, and
 * dispatches scenario jumps / FX / staff rolls at the safe VM boundary
 * in game_start_menu() (g_script_stop == 2).
 */
#include "debug_menu.h"
#include "lvns3.h"

#include <stdio.h>
#include <string.h>

/* Cross-module game prototypes */
void script_load(WORD scn_num, int reset_pos);
void weather_set(BYTE mode);
void trans_out(short fx);
void trans_in(short fx);
void screen_quake(BYTE mode);
void blood_drip(int mode);
void blood_slash(int mode);
void claw_effect(void);
void zoom_punch(BYTE mode);
void staff_roll_credits(void);
void staff_roll_lyrics(void);
void bg_load(BYTE id);
void show_back(void);
void pal_dim(void);
void pal_undim(void);

/* PAK index globals from src/pak_img.c for validating scenario IDs */
typedef struct DebugPakEntry {
    char  name[12];
    DWORD offset;
    DWORD size;
    DWORD pad;
} DebugPakEntry;

extern HGLOBAL g_scn_pak_index;
extern WORD    g_scn_pak_count;

/* Debug menu state */
enum {
    DBG_ACT_NONE = 0,
    DBG_ACT_JUMP_SCN,
    DBG_ACT_TRANS,
    DBG_ACT_FX,
    DBG_ACT_STAFF_CREDITS,
    DBG_ACT_STAFF_LYRICS
};

enum {
    DBG_VIEW_DEBUG = 0,
    DBG_VIEW_SETTINGS,
    DBG_VIEW_CONTROLS
};

#define DBG_ITEM_COUNT      8
#define SET_ITEM_COUNT      10
#define SET_ITEM_CONTROLS   9
#define CTRL_ITEM_COUNT     8

static int  s_open           = 0;
static int  s_view           = DBG_VIEW_DEBUG;
static int  s_cur            = 0;
static int  s_settings_cur   = 0;
static int  s_capturing      = 0;
static int  s_bookmark_sel   = 0;
static WORD s_jump_scn       = 0x0001;
static int  s_weather_sel    = 0;
static int  s_trans_sel      = 21;
static int  s_fx_sel         = 0;
static int  s_pending_action = DBG_ACT_NONE;
static char s_status_msg[64] = "";

static const char *const s_scale_names[3] = {
    "4:3 FIT (SMOOTH)",
    "4:3 FIT (SHARP)",
    "INTEGER (PIXEL)"
};

static const char *const s_act_names[PORT_ACT_COUNT] = {
    "CONFIRM / OK",
    "HIDE TEXT / BACK",
    "GAME MENU",
    "BACKLOG / LOG",
    "AUTO-READ",
    "SKIP (ZR=HOLD)"
};

typedef struct DbgBookmark {
    WORD        scn;
    const char *label;
} DbgBookmark;

static const DbgBookmark s_bookmarks[] = {
    { 0x0001, "0001: 3/3 PROLOGUE + AKARI" },
    { 0x0002, "0002: 3/3 SCHOOL INTRO" },
    { 0x0033, "0033: 3/3 DAILY HUB" },
    { 0x003A, "003A: 3/10 DAILY HUB" },
    { 0x0041, "0041: 3/17 DAILY HUB" },
    { 0x0057, "0057: 4/7 NEW TERM HUB" },
    { 0x0072, "0072: OMAKE (OFFICIAL BONUS)" },
    { 0x00F1, "00F1: UNUSED DEMO 1 (OMAKE)" },
    { 0x00F2, "00F2: UNUSED DEMO 2 (OMAKE)" },
    { 0x00F3, "00F3: UNUSED DEMO 3 (OMAKE)" },
    { 0x0100, "0100: AKARI (KAMIGISHI)" },
    { 0x0181, "0181: AKARI MAIN EVENT" },
    { 0x0200, "0200: SERIKA (KURUSUGAWA)" },
    { 0x0281, "0281: SERIKA MAIN EVENT" },
    { 0x0300, "0300: TOMOKO (HOSHINA)" },
    { 0x0381, "0381: TOMOKO MAIN EVENT" },
    { 0x0400, "0400: SHIHO (NAGAOKA)" },
    { 0x0481, "0481: SHIHO MAIN EVENT" },
    { 0x0500, "0500: AOI (MATSUBARA)" },
    { 0x0581, "0581: AOI MAIN EVENT" },
    { 0x0600, "0600: MULTI (HMX-12)" },
    { 0x0681, "0681: MULTI MAIN EVENT" },
    { 0x0700, "0700: KOTONE (HIMEKAWA)" },
    { 0x0781, "0781: KOTONE MAIN EVENT" },
    { 0x0800, "0800: LEMMY (MIYAUCHI)" },
    { 0x0881, "0881: LEMMY MAIN EVENT" },
    { 0x0981, "0981: AYAKA (HIDDEN)" },
    { 0x0A00, "0A00: EXTRA / OMAKE" }
};
#define DBG_BOOKMARK_COUNT ((int)(sizeof(s_bookmarks) / sizeof(s_bookmarks[0])))

static void describe_scn(WORD id, char *out, size_t n)
{
    static const char *const heroines[11] = {
        "COMMON", "AKARI", "SERIKA", "TOMOKO", "SHIHO",
        "AOI", "MULTI", "KOTONE", "LEMMY", "AYAKA", "EXTRA"
    };
    int hi = (id >> 8) & 0xFF;
    int lo = id & 0xFF;

    if (id == 0x0000) { snprintf(out, n, "INIT / NEW GAME ENTRY"); return; }
    if (id == 0x0001) { snprintf(out, n, "3/3 PROLOGUE + PARK AKARI"); return; }
    if (id == 0x0002) { snprintf(out, n, "3/3 SCHOOL + CLASSROOM"); return; }
    if (id <= 0x0005) { snprintf(out, n, "3/3 DAY 1 COMMON #%d", lo); return; }
    if (id == 0x0072) { snprintf(out, n, "OMAKE (OFFICIAL BONUS)"); return; }
    if (id == 0x00F1) { snprintf(out, n, "UNUSED DEMO PART 1"); return; }
    if (id == 0x00F2) { snprintf(out, n, "UNUSED DEMO PART 2"); return; }
    if (id == 0x00F3) { snprintf(out, n, "UNUSED DEMO PART 3"); return; }
    if (id >= 0x0032 && id <= 0x0071) {
        int day_idx = (int)id - 49; /* opcode 0x2A: g_vars[0xAB] + 49 */
        int d = day_idx - 1;
        int mon = 3, day = 1;
        if (d < 31)            { mon = 3; day = d + 1; }
        else if (d - 31 < 30)  { mon = 4; day = d - 30; }
        else                   { mon = 5; day = d - 60; }
        snprintf(out, n, "DAILY HUB %d/%d (DAY %d)", mon, day, day_idx);
        return;
    }
    if (hi == 0) {
        if (lo >= 0x80 && lo <= 0xDD) snprintf(out, n, "COMMON EVENT %02X", lo);
        else if (lo >= 0xF0)          snprintf(out, n, "COMMON ENDING/SYS %02X", lo);
        else                          snprintf(out, n, "COMMON SCENE %02X", lo);
        return;
    }
    if (hi <= 10) {
        const char *tag = (lo < 0x10) ? "INTRO" :
                          (lo < 0x20) ? "ROUTE" :
                          (lo < 0x40) ? "SUB" :
                          (lo < 0x80) ? "MID" : "MAIN/END";
        snprintf(out, n, "%s %s (%02X)", heroines[hi], tag, lo);
        return;
    }
    snprintf(out, n, "SCENARIO %04X", (unsigned)id);
}

static const char *const s_fx_names[5] = {
    "Screen Quake",
    "Blood Drip",
    "Blood Slash",
    "Claw Effect",
    "Zoom Punch"
};

static const char *const s_weather_names[10] = {
    "0:OFF", "1:Rain", "2:RainIn", "3:RainOut",
    "4:Sakura30", "5:SakuraIn", "6:SakuraOut",
    "7:Sakura10", "8:Sak10In", "9:Sak10Out"
};

/* Minimal 5x7 uppercase/digit/punctuation bitmap font (ASCII 32..95). */
static const uint8_t s_font5x7[64][7] = {
    {0x00,0x00,0x00,0x00,0x00,0x00,0x00}, /* ' ' */
    {0x04,0x04,0x04,0x04,0x04,0x00,0x04}, /* '!' */
    {0x0A,0x0A,0x00,0x00,0x00,0x00,0x00}, /* '"' */
    {0x0A,0x1F,0x0A,0x0A,0x1F,0x0A,0x00}, /* '#' */
    {0x04,0x0F,0x14,0x0E,0x05,0x1E,0x04}, /* '$' */
    {0x18,0x19,0x02,0x04,0x08,0x13,0x03}, /* '%' */
    {0x08,0x14,0x14,0x08,0x15,0x12,0x0D}, /* '&' */
    {0x04,0x04,0x00,0x00,0x00,0x00,0x00}, /* ''' */
    {0x02,0x04,0x08,0x08,0x08,0x04,0x02}, /* '(' */
    {0x08,0x04,0x02,0x02,0x02,0x04,0x08}, /* ')' */
    {0x00,0x0A,0x04,0x1F,0x04,0x0A,0x00}, /* '*' */
    {0x00,0x04,0x04,0x1F,0x04,0x04,0x00}, /* '+' */
    {0x00,0x00,0x00,0x00,0x00,0x04,0x08}, /* ',' */
    {0x00,0x00,0x00,0x1F,0x00,0x00,0x00}, /* '-' */
    {0x00,0x00,0x00,0x00,0x00,0x04,0x00}, /* '.' */
    {0x01,0x02,0x02,0x04,0x08,0x08,0x10}, /* '/' */
    {0x0E,0x11,0x13,0x15,0x19,0x11,0x0E}, /* '0' */
    {0x04,0x0C,0x04,0x04,0x04,0x04,0x0E}, /* '1' */
    {0x0E,0x11,0x01,0x06,0x08,0x10,0x1F}, /* '2' */
    {0x1E,0x01,0x01,0x0E,0x01,0x01,0x1E}, /* '3' */
    {0x02,0x06,0x0A,0x12,0x1F,0x02,0x02}, /* '4' */
    {0x1F,0x10,0x1E,0x01,0x01,0x11,0x0E}, /* '5' */
    {0x06,0x08,0x10,0x1E,0x11,0x11,0x0E}, /* '6' */
    {0x1F,0x01,0x02,0x04,0x08,0x08,0x08}, /* '7' */
    {0x0E,0x11,0x11,0x0E,0x11,0x11,0x0E}, /* '8' */
    {0x0E,0x11,0x11,0x0F,0x01,0x02,0x0C}, /* '9' */
    {0x00,0x04,0x00,0x00,0x00,0x04,0x00}, /* ':' */
    {0x00,0x04,0x00,0x00,0x00,0x04,0x08}, /* ';' */
    {0x02,0x04,0x08,0x10,0x08,0x04,0x02}, /* '<' */
    {0x00,0x00,0x1F,0x00,0x1F,0x00,0x00}, /* '=' */
    {0x08,0x04,0x02,0x01,0x02,0x04,0x08}, /* '>' */
    {0x0E,0x11,0x01,0x06,0x04,0x00,0x04}, /* '?' */
    {0x0E,0x11,0x17,0x15,0x17,0x10,0x0E}, /* '@' */
    {0x0E,0x11,0x11,0x1F,0x11,0x11,0x11}, /* 'A' */
    {0x1E,0x11,0x11,0x1E,0x11,0x11,0x1E}, /* 'B' */
    {0x0E,0x11,0x10,0x10,0x10,0x11,0x0E}, /* 'C' */
    {0x1C,0x12,0x11,0x11,0x11,0x12,0x1C}, /* 'D' */
    {0x1F,0x10,0x10,0x1E,0x10,0x10,0x1F}, /* 'E' */
    {0x1F,0x10,0x10,0x1E,0x10,0x10,0x10}, /* 'F' */
    {0x0E,0x11,0x10,0x17,0x11,0x11,0x0F}, /* 'G' */
    {0x11,0x11,0x11,0x1F,0x11,0x11,0x11}, /* 'H' */
    {0x0E,0x04,0x04,0x04,0x04,0x04,0x0E}, /* 'I' */
    {0x07,0x02,0x02,0x02,0x12,0x12,0x0C}, /* 'J' */
    {0x11,0x12,0x14,0x18,0x14,0x12,0x11}, /* 'K' */
    {0x10,0x10,0x10,0x10,0x10,0x10,0x1F}, /* 'L' */
    {0x11,0x1B,0x15,0x15,0x11,0x11,0x11}, /* 'M' */
    {0x11,0x19,0x15,0x13,0x11,0x11,0x11}, /* 'N' */
    {0x0E,0x11,0x11,0x11,0x11,0x11,0x0E}, /* 'O' */
    {0x1E,0x11,0x11,0x1E,0x10,0x10,0x10}, /* 'P' */
    {0x0E,0x11,0x11,0x11,0x15,0x12,0x0D}, /* 'Q' */
    {0x1E,0x11,0x11,0x1E,0x14,0x12,0x11}, /* 'R' */
    {0x0F,0x10,0x10,0x0E,0x01,0x01,0x1E}, /* 'S' */
    {0x1F,0x04,0x04,0x04,0x04,0x04,0x04}, /* 'T' */
    {0x11,0x11,0x11,0x11,0x11,0x11,0x0E}, /* 'U' */
    {0x11,0x11,0x11,0x11,0x11,0x0A,0x04}, /* 'V' */
    {0x11,0x11,0x11,0x15,0x15,0x1B,0x11}, /* 'W' */
    {0x11,0x11,0x0A,0x04,0x0A,0x11,0x11}, /* 'X' */
    {0x11,0x11,0x0A,0x04,0x04,0x04,0x04}, /* 'Y' */
    {0x1F,0x01,0x02,0x04,0x08,0x10,0x1F}, /* 'Z' */
    {0x0E,0x08,0x08,0x08,0x08,0x08,0x0E}, /* '[' */
    {0x10,0x08,0x08,0x04,0x02,0x02,0x01}, /* '\' */
    {0x0E,0x02,0x02,0x02,0x02,0x02,0x0E}, /* ']' */
    {0x04,0x0A,0x11,0x00,0x00,0x00,0x00}, /* '^' */
    {0x00,0x00,0x00,0x00,0x00,0x00,0x1F}  /* '_' */
};

static int scn_exists_in_pak(WORD id)
{
    char key[12];
    const DebugPakEntry *entries;
    int i;

    if (!g_scn_pak_index || !g_scn_pak_count)
        return 1;
    snprintf(key, sizeof key, "%04X    SCN", (unsigned)id);
    entries = (const DebugPakEntry *)mem_lock(g_scn_pak_index);
    for (i = 0; i < (int)g_scn_pak_count; i++) {
        if (memcmp(entries[i].name, key, 11) == 0)
            return 1;
    }
    return 0;
}

static WORD step_valid_scn(WORD cur, int delta)
{
    int v = (int)cur + delta;
    int tries;
    for (tries = 0; tries < 0xB00; tries++) {
        if (v < 0) v = 0x0AFF;
        if (v > 0x0AFF) v = 0;
        if (scn_exists_in_pak((WORD)v))
            return (WORD)v;
        v += (delta >= 0) ? 1 : -1;
    }
    return cur;
}

static int current_item_count(void)
{
    if (s_view == DBG_VIEW_SETTINGS) return SET_ITEM_COUNT;
    if (s_view == DBG_VIEW_CONTROLS) return CTRL_ITEM_COUNT;
    return DBG_ITEM_COUNT;
}

int debug_menu_is_open(void)          { return s_open; }
int debug_menu_is_capturing(void)     { return s_open && s_view == DBG_VIEW_CONTROLS && s_capturing; }
int debug_force_skip_enabled(void)    { return port_get_force_skip(); }

/* The settings open where they were left, until the program ends; left from the
 * controls, at the entry that leads there. The debug menu starts at the top. */
static void menu_close(void)
{
    if (s_view == DBG_VIEW_SETTINGS)      s_settings_cur = s_cur;
    else if (s_view == DBG_VIEW_CONTROLS) s_settings_cur = SET_ITEM_CONTROLS;
    s_open = 0;
    s_capturing = 0;
}

void debug_menu_open_settings(void)
{
    if (s_open) {
        menu_close();
        return;
    }
    s_open = 1;
    s_view = DBG_VIEW_SETTINGS;
    s_cur = s_settings_cur;
    s_capturing = 0;
    s_status_msg[0] = '\0';
}

void debug_menu_toggle(void)
{
    if (s_open) {
        menu_close();
        return;
    }
    s_open = 1;
    s_view = DBG_VIEW_DEBUG;
    s_cur = 0;
    s_capturing = 0;
    if (g_script_num != 0xFFFF && g_script_num <= 0x0AFF && scn_exists_in_pak(g_script_num))
        s_jump_scn = g_script_num;
    s_weather_sel = g_weather < 10 ? g_weather : 0;
    s_status_msg[0] = '\0';
}

static void queue_ingame_action(int act, const char *label)
{
    if (g_game_mode != 4) {
        snprintf(s_status_msg, sizeof s_status_msg, "ENTER GAME FIRST (MODE=%u)", (unsigned)g_game_mode);
        return;
    }
    s_pending_action = act;
    g_script_stop = 2; /* cleanly unwinds msg_run / script_run to game_start_menu */
    g_skip = 0;
    s_open = 0;
    s_capturing = 0;
    snprintf(s_status_msg, sizeof s_status_msg, "%s", label);
}

int debug_menu_capture_pad(int sdl_btn)
{
    if (!debug_menu_is_capturing())
        return 0;
    s_capturing = 0;
    /* Keep menu/navigation buttons reserved so the user cannot lock themselves out */
    if (sdl_btn < 0 || sdl_btn == 4 || sdl_btn == 6 ||
        (sdl_btn >= 11 && sdl_btn <= 14)) { /* BACK, START, DPAD_* */
        snprintf(s_status_msg, sizeof s_status_msg, "REBIND CANCELLED");
        return 1;
    }
    if (s_cur >= 0 && s_cur < PORT_ACT_COUNT) {
        port_set_pad_bind(s_cur, sdl_btn);
        snprintf(s_status_msg, sizeof s_status_msg, "%s -> PAD:%s",
                 s_act_names[s_cur], port_pad_btn_name(sdl_btn));
    }
    return 1;
}

int debug_menu_capture_key(int sdl_scancode)
{
    if (!debug_menu_is_capturing())
        return 0;
    s_capturing = 0;
    if (sdl_scancode == 41 || sdl_scancode == 58 || sdl_scancode == 66 ||
        (sdl_scancode >= 79 && sdl_scancode <= 82)) { /* ESC, F1, F9, arrows */
        snprintf(s_status_msg, sizeof s_status_msg, "REBIND CANCELLED");
        return 1;
    }
    if (s_cur >= 0 && s_cur < PORT_ACT_COUNT) {
        port_set_key_bind(s_cur, sdl_scancode);
        snprintf(s_status_msg, sizeof s_status_msg, "%s -> KEY:%s",
                 s_act_names[s_cur], port_key_name(sdl_scancode));
    }
    return 1;
}

static void settings_input(int action)
{
    int n = current_item_count();
    switch (action) {
    case 0: s_cur = (s_cur + n - 1) % n; break;
    case 1: s_cur = (s_cur + 1) % n; break;
    case 2:
    case 3:
    case 6:
    case 7: {
        int step = (action == 2) ? -1 : (action == 3) ? 1 : (action == 6) ? -4 : 4;
        if (s_view == DBG_VIEW_SETTINGS) {
            if (s_cur == 0) {
                port_set_bgm_vol(port_get_bgm_vol() + step * 5);
            } else if (s_cur == 1) {
                port_set_se_vol(port_get_se_vol() + step * 5);
            } else if (s_cur == 2) {
                int ms = port_auto_speed_ms() + ((action == 2 || action == 6) ? -500 : 500);
                port_auto_set_speed_ms(ms);
            } else if (s_cur == 3) {
                port_set_force_skip(!port_get_force_skip());
            } else if (s_cur == 4) {
                port_set_auto_skip(!port_get_auto_skip());
            } else if (s_cur == 5) {
                port_set_fast_datetime(!port_get_fast_datetime());
            } else if (s_cur == 6) {
                int m = (port_get_scale_mode() + (step > 0 ? 1 : 2)) % 3;
                port_set_scale_mode(m);
            } else if (s_cur == 7) {
                port_set_stick_pointer(!port_get_stick_pointer());
            } else if (s_cur == 8) {
                port_set_touch(!port_get_touch());
            }
        }
        break;
    }
    case 4:
        if (s_view == DBG_VIEW_SETTINGS) {
            if (s_cur == 3) {
                port_set_force_skip(!port_get_force_skip());
            } else if (s_cur == 4) {
                port_set_auto_skip(!port_get_auto_skip());
            } else if (s_cur == 5) {
                port_set_fast_datetime(!port_get_fast_datetime());
            } else if (s_cur == 6) {
                port_set_scale_mode((port_get_scale_mode() + 1) % 3);
            } else if (s_cur == 7) {
                port_set_stick_pointer(!port_get_stick_pointer());
            } else if (s_cur == 8) {
                port_set_touch(!port_get_touch());
            } else if (s_cur == SET_ITEM_CONTROLS) {
                s_view = DBG_VIEW_CONTROLS;
                s_cur = 0;
                s_capturing = 0;
                s_status_msg[0] = '\0';
            }
        } else if (s_view == DBG_VIEW_CONTROLS) {
            if (s_cur < PORT_ACT_COUNT) {
                s_capturing = 1;
                snprintf(s_status_msg, sizeof s_status_msg, "PRESS NEW BUTTON/KEY (+ OR ESC=CANCEL)");
            } else if (s_cur == PORT_ACT_COUNT) {
                port_reset_binds();
                snprintf(s_status_msg, sizeof s_status_msg, "CONTROLS RESET TO DEFAULTS");
            } else {
                s_view = DBG_VIEW_SETTINGS;
                s_cur = SET_ITEM_CONTROLS;
                s_status_msg[0] = '\0';
            }
        }
        break;
    case 5:
        if (s_view == DBG_VIEW_CONTROLS) {
            s_capturing = 0;
            s_view = DBG_VIEW_SETTINGS;
            s_cur = SET_ITEM_CONTROLS;
            s_status_msg[0] = '\0';
        } else {
            menu_close();
        }
        break;
    }
}

void debug_menu_input(int action)
{
    if (!s_open) return;

    if (s_view != DBG_VIEW_DEBUG) {
        settings_input(action);
        return;
    }

    switch (action) {
    case 0: /* up */
        s_cur = (s_cur + DBG_ITEM_COUNT - 1) % DBG_ITEM_COUNT;
        break;
    case 1: /* down */
        s_cur = (s_cur + 1) % DBG_ITEM_COUNT;
        break;
    case 2: /* left */
    case 3: /* right */
    case 6: /* page -16 */
    case 7: /* page +16 */ {
        int dir = (action == 2) ? -1 : (action == 3) ? 1 : (action == 6) ? -16 : 16;
        if (s_cur == 0) {
            int nv = !port_get_ninomae();
            port_set_ninomae(nv);
            g_ninomae = (BYTE)nv;
        } else if (s_cur == 1) {
            s_bookmark_sel = (s_bookmark_sel + (dir > 0 ? 1 : DBG_BOOKMARK_COUNT - 1)) % DBG_BOOKMARK_COUNT;
            s_jump_scn = s_bookmarks[s_bookmark_sel].scn;
        } else if (s_cur == 2) {
            s_jump_scn = step_valid_scn(s_jump_scn, dir);
        } else if (s_cur == 3) {
            s_weather_sel = (s_weather_sel + (dir > 0 ? 1 : 9)) % 10;
        } else if (s_cur == 4) {
            s_trans_sel = (s_trans_sel + (dir > 0 ? 1 : 31)) % 32;
        } else if (s_cur == 5) {
            s_fx_sel = (s_fx_sel + (dir > 0 ? 1 : 4)) % 5;
        }
        break;
    }
    case 4: /* ok / execute */
        switch (s_cur) {
        case 0: {
            int nv = !port_get_ninomae();
            port_set_ninomae(nv);
            g_ninomae = (BYTE)nv;
            break;
        }
        case 1:
            s_jump_scn = s_bookmarks[s_bookmark_sel].scn;
            queue_ingame_action(DBG_ACT_JUMP_SCN, "JUMPING BOOKMARK");
            break;
        case 2:
            if (!scn_exists_in_pak(s_jump_scn)) {
                snprintf(s_status_msg, sizeof s_status_msg, "SCN %04X NOT IN PAK", (unsigned)s_jump_scn);
            } else {
                queue_ingame_action(DBG_ACT_JUMP_SCN, "JUMPING SCENARIO");
            }
            break;
        case 3:
            weather_set((BYTE)s_weather_sel);
            snprintf(s_status_msg, sizeof s_status_msg, "WEATHER SET TO %s", s_weather_names[s_weather_sel]);
            break;
        case 4:
            queue_ingame_action(DBG_ACT_TRANS, "RUNNING TRANSITION");
            break;
        case 5:
            queue_ingame_action(DBG_ACT_FX, "RUNNING FX");
            break;
        case 6:
            queue_ingame_action(DBG_ACT_STAFF_CREDITS, "STAFF CREDITS");
            break;
        case 7:
            queue_ingame_action(DBG_ACT_STAFF_LYRICS, "STAFF LYRICS");
            break;
        }
        break;
    case 5: /* cancel / close */
        s_open = 0;
        break;
    }
}

/* Headless test hook: queue a scenario jump exactly like the debug menu does. */
void debug_menu_test_jump(int scn)
{
    s_jump_scn = (WORD)scn;
    queue_ingame_action(DBG_ACT_JUMP_SCN, "TEST JUMP");
}

void lvns3_port_debug_dispatch(void)
{
    int act = s_pending_action;
    if (act == DBG_ACT_NONE)
        return;
    s_pending_action = DBG_ACT_NONE;

    if (act == DBG_ACT_JUMP_SCN) {
        if (scn_exists_in_pak(s_jump_scn)) {
            const BYTE *eb;
            const WORD *ev;
            WORD cnt;
            g_skip = 0;
            g_script_num = 0xFFFF;
            script_load(s_jump_scn, 1);
            eb = (const BYTE *)mem_lock(g_event_data);
            ev = (const WORD *)eb;
            cnt = ev[0];
            /* Entry 0 (ev[1]) is normally a 0x20 stop stub; actual scenario starts at Entry 1 (ev[2]). */
            if (cnt >= 2 && eb[ev[1]] == 0x20)
                g_script_pos = ev[2];
            else
                g_script_pos = ev[1];
            mem_unlock(g_event_data);
            show_back();
        }
    } else if (act == DBG_ACT_TRANS) {
        BYTE saved_bg = g_bg_shown;
        g_skip = 0;
        trans_out((short)s_trans_sel);
        if (saved_bg != 0xFF) bg_load(saved_bg);
        else                  bg_load(1);
        trans_in((short)s_trans_sel);
        pal_dim();
    } else if (act == DBG_ACT_FX) {
        g_skip = 0;
        switch (s_fx_sel) {
        case 0: screen_quake(0); break;
        case 1: blood_drip(1);   break;
        case 2: blood_slash(1);  break;
        case 3: claw_effect();   break;
        case 4: zoom_punch(0);   break;
        }
    } else if (act == DBG_ACT_STAFF_CREDITS) {
        g_skip = 0;
        staff_roll_credits();
    } else if (act == DBG_ACT_STAFF_LYRICS) {
        g_skip = 0;
        staff_roll_lyrics();
    }
}

/* ---- Software ARGB overlay drawing ---- */

static void draw_rect_blend(uint32_t *argb, int w, int h, int x0, int y0, int x1, int y1, uint32_t col, int alpha)
{
    int y, x;
    uint32_t sr = (col >> 16) & 0xFF, sg = (col >> 8) & 0xFF, sb = col & 0xFF;
    int inv = 256 - alpha;
    if (x0 < 0) x0 = 0;
    if (y0 < 0) y0 = 0;
    if (x1 > w) x1 = w;
    if (y1 > h) y1 = h;
    for (y = y0; y < y1; y++) {
        uint32_t *row = argb + y * w;
        for (x = x0; x < x1; x++) {
            uint32_t d = row[x];
            uint32_t dr = (d >> 16) & 0xFF, dg = (d >> 8) & 0xFF, db = d & 0xFF;
            uint32_t rr = (sr * (uint32_t)alpha + dr * (uint32_t)inv) >> 8;
            uint32_t rg = (sg * (uint32_t)alpha + dg * (uint32_t)inv) >> 8;
            uint32_t rb = (sb * (uint32_t)alpha + db * (uint32_t)inv) >> 8;
            row[x] = 0xFF000000u | (rr << 16) | (rg << 8) | rb;
        }
    }
}

static void draw_str_2x(uint32_t *argb, int w, int h, int x, int y, const char *s, uint32_t col)
{
    while (*s) {
        int ch = (unsigned char)*s++;
        int r, c;
        if (ch >= 'a' && ch <= 'z') ch -= 32;
        if (ch < 32 || ch > 95) ch = '?';
        for (r = 0; r < 7; r++) {
            uint8_t bits = s_font5x7[ch - 32][r];
            for (c = 0; c < 5; c++) {
                if (bits & (0x10 >> c)) {
                    int px = x + c * 2;
                    int py = y + r * 2;
                    if (px >= 0 && px + 1 < w && py >= 0 && py + 1 < h) {
                        argb[py * w + px]           = col;
                        argb[py * w + px + 1]       = col;
                        argb[(py + 1) * w + px]     = col;
                        argb[(py + 1) * w + px + 1] = col;
                    }
                }
            }
        }
        x += 12;
    }
}

void debug_menu_draw_auto_badge(uint32_t *argb, int w, int h)
{
    if (!argb || w < 80 || h < 32)
        return;
    draw_rect_blend(argb, w, h, w - 76, 8, w - 10, 28, 0x00101828u, 192);
    draw_rect_blend(argb, w, h, w - 76, 8, w - 10, 9, 0x00FF88AAu, 220);
    draw_rect_blend(argb, w, h, w - 76, 27, w - 10, 28, 0x00FF88AAu, 220);
    draw_str_2x(argb, w, h, w - 67, 11, "AUTO", 0xFFFFB8D0u);
}

void debug_menu_draw(uint32_t *argb, int w, int h)
{
    char hdr[80];
    char scn_desc[48];
    char lines[SET_ITEM_COUNT][80];     /* the longest of the three lists */
    int count, i;

    if (!s_open || !argb)
        return;

    /* Translucent dark backdrop + crisp border */
    draw_rect_blend(argb, w, h, 24, 24, w - 24, h - 24, 0x00101828u, 228);
    draw_rect_blend(argb, w, h, 24, 24, w - 24, 26, 0x0066CCFFu, 256);
    draw_rect_blend(argb, w, h, 24, h - 26, w - 24, h - 24, 0x0066CCFFu, 256);
    draw_rect_blend(argb, w, h, 24, 24, 26, h - 24, 0x0066CCFFu, 256);
    draw_rect_blend(argb, w, h, w - 26, 24, w - 24, h - 24, 0x0066CCFFu, 256);

    if (s_view == DBG_VIEW_SETTINGS) {
        int ms = port_auto_speed_ms();
        int sm = port_get_scale_mode();
        if (sm < 0 || sm > 2) sm = 0;

        draw_str_2x(argb, w, h, 40, 36, "PORT SETTINGS (+ / F1)", 0xFF66DDFFu);
        snprintf(hdr, sizeof hdr, "BGM:%3d%%  SE:%3d%%  AUTO:%s (%d.%dS)",
                 port_get_bgm_vol(), port_get_se_vol(),
                 port_auto_is_active() ? "ON" : "OFF", ms / 1000, (ms % 1000) / 100);
        draw_str_2x(argb, w, h, 40, 58, hdr, 0xFFCCCCCCu);

        snprintf(lines[0], sizeof lines[0], "BGM VOLUME  : <%3d%%>", port_get_bgm_vol());
        snprintf(lines[1], sizeof lines[1], "SE VOLUME   : <%3d%%>", port_get_se_vol());
        snprintf(lines[2], sizeof lines[2], "AUTO SPEED  : <%d.%d SEC>", ms / 1000, (ms % 1000) / 100);
        snprintf(lines[3], sizeof lines[3], "SKIP MODE   : <%s>", port_get_force_skip() ? "ALL (UNREAD OK)" : "SEEN ONLY");
        snprintf(lines[4], sizeof lines[4], "SEEN TEXT   : <%s>", port_get_auto_skip() ? "FAST" : "NORMAL");
        snprintf(lines[5], sizeof lines[5], "DATE/TIME   : <%s>", port_get_fast_datetime() ? "FAST" : "NORMAL");
        snprintf(lines[6], sizeof lines[6], "SCALE MODE  : <%s>", s_scale_names[sm]);
        snprintf(lines[7], sizeof lines[7], "LEFT STICK  : <%s>", port_get_stick_pointer() ? "POINTER" : "D-PAD");
        snprintf(lines[8], sizeof lines[8], "TOUCH SCREEN: <%s>", port_get_touch() ? "ON" : "OFF");
        snprintf(lines[9], sizeof lines[9], "CONTROLS    : [CONFIGURE]");
        count = SET_ITEM_COUNT;

        for (i = 0; i < count; i++) {
            int y = 96 + i * 32;
            if (i == s_cur) {
                draw_rect_blend(argb, w, h, 34, y - 4, w - 34, y + 18, 0x00225588u, 220);
                draw_str_2x(argb, w, h, 40, y, ">", 0xFFFFFF66u);
            }
            draw_str_2x(argb, w, h, 56, y, lines[i], (i == s_cur) ? 0xFFFFFFFFu : 0xFFAAAAAAu);
        }
        if (s_status_msg[0])
            draw_str_2x(argb, w, h, 40, h - 72, s_status_msg, 0xFFFFCC44u);
        draw_str_2x(argb, w, h, 40, h - 48, "UP/DOWN:SEL LEFT/RIGHT:ADJ OK:GO B/+:CLOSE", 0xFF88AABBu);
        return;
    }

    if (s_view == DBG_VIEW_CONTROLS) {
        draw_str_2x(argb, w, h, 40, 36, "CONTROLS CONFIG", 0xFF66DDFFu);
        draw_str_2x(argb, w, h, 40, 58,
                    s_capturing ? "PRESS BUTTON OR KEY (+ / ESC=CANCEL)" : "PRESS A/ENTER TO REBIND SELECTED ACTION",
                    s_capturing ? 0xFFFFDD66u : 0xFFCCCCCCu);

        for (i = 0; i < PORT_ACT_COUNT; i++) {
            if (s_capturing && i == s_cur) {
                snprintf(lines[i], sizeof lines[i], "%-16s : [PRESS INPUT...]", s_act_names[i]);
            } else {
#ifdef __SWITCH__
                snprintf(lines[i], sizeof lines[i], "%-16s : [PAD: %-4s]",
                         s_act_names[i], port_pad_btn_name(port_get_pad_bind(i)));
#else
                snprintf(lines[i], sizeof lines[i], "%-16s : [%-6s / PAD:%-3s]",
                         s_act_names[i], port_key_name(port_get_key_bind(i)),
                         port_pad_btn_name(port_get_pad_bind(i)));
#endif
            }
        }
        snprintf(lines[6], sizeof lines[6], "RESET DEFAULTS   : [PRESS OK]");
        snprintf(lines[7], sizeof lines[7], "BACK TO SETTINGS");
        count = CTRL_ITEM_COUNT;

        for (i = 0; i < count; i++) {
            int y = 90 + i * 30;
            if (i == s_cur) {
                uint32_t bgcol = s_capturing ? 0x00663355u : 0x00225588u;
                draw_rect_blend(argb, w, h, 34, y - 4, w - 34, y + 18, bgcol, 220);
                draw_str_2x(argb, w, h, 40, y, ">", 0xFFFFFF66u);
            }
            draw_str_2x(argb, w, h, 56, y, lines[i], (i == s_cur) ? 0xFFFFFFFFu : 0xFFAAAAAAu);
        }
        if (s_status_msg[0])
            draw_str_2x(argb, w, h, 40, h - 72, s_status_msg, 0xFFFFCC44u);
        draw_str_2x(argb, w, h, 40, h - 48, "OK:REBIND  B:BACK  + OR F1:CLOSE", 0xFF88AABBu);
        return;
    }

    draw_str_2x(argb, w, h, 40, 36, "LVNS3 DEBUG MENU (F9 / ZL+ZR+PLUS)", 0xFF66DDFFu);

    snprintf(hdr, sizeof hdr, "MODE:%u SCN:%04X POS:%04X BG:%02X BGM:%02X",
             (unsigned)g_game_mode, (unsigned)g_script_num, (unsigned)g_script_pos,
             (unsigned)g_bg_shown, (unsigned)g_cd_current);
    draw_str_2x(argb, w, h, 40, 58, hdr, 0xFFCCCCCCu);

    describe_scn(s_jump_scn, scn_desc, sizeof scn_desc);

    snprintf(lines[0], sizeof lines[0], "NINOMAE RCLICK+    : %s", port_get_ninomae() ? "ON" : "OFF");
    snprintf(lines[1], sizeof lines[1], "BOOKMARK : <%s>", s_bookmarks[s_bookmark_sel].label);
    snprintf(lines[2], sizeof lines[2], "JUMP SCN : <%04X> %s", (unsigned)s_jump_scn, scn_desc);
    snprintf(lines[3], sizeof lines[3], "WEATHER  : <%s> [GO]", s_weather_names[s_weather_sel]);
    snprintf(lines[4], sizeof lines[4], "TRANS FX : <FX %02d> [GO]", s_trans_sel);
    snprintf(lines[5], sizeof lines[5], "SPEC FX  : <%s> [GO]", s_fx_names[s_fx_sel]);
    snprintf(lines[6], sizeof lines[6], "STAFF    : CREDITS [GO]");
    snprintf(lines[7], sizeof lines[7], "STAFF    : LYRICS  [GO]");

    for (i = 0; i < DBG_ITEM_COUNT; i++) {
        int y = 90 + i * 28;
        if (i == s_cur) {
            draw_rect_blend(argb, w, h, 34, y - 4, w - 34, y + 18, 0x00225588u, 220);
            draw_str_2x(argb, w, h, 40, y, ">", 0xFFFFFF66u);
        }
        draw_str_2x(argb, w, h, 56, y, lines[i], (i == s_cur) ? 0xFFFFFFFFu : 0xFFAAAAAAu);
    }

    if (s_status_msg[0])
        draw_str_2x(argb, w, h, 40, h - 72, s_status_msg, 0xFFFFCC44u);

    draw_str_2x(argb, w, h, 40, h - 48, "UP/DOWN:SEL LEFT/RIGHT:VAL L/R:+-16 OK:GO", 0xFF88AABBu);
}
