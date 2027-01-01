/* The port's own menus: the settings with the controls (PC: F1, Switch: +) and
 * the debug / jump menu (PC: F9, Switch: ZL+ZR+Plus).
 *
 * Both are drawn onto the 640x480 ARGB frame without touching the game's 8bpp
 * DIBs or palette. The settings look like a menu of the game: its own font with
 * the shadow, white for the chosen entry and grey for the rest, over the
 * darkened picture. The debug menu is a tool and keeps its plain 2x bitmap
 * font. Jumps, effects and staff rolls are carried out at the safe VM boundary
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
enum {                      /* the entries of the settings, from the top */
    SET_ITEM_BGM, SET_ITEM_SE, SET_ITEM_AUTO, SET_ITEM_AUTO_MS, SET_ITEM_SKIP,
    SET_ITEM_SEEN, SET_ITEM_DATE, SET_ITEM_SCALE, SET_ITEM_STICK, SET_ITEM_TOUCH,
    SET_ITEM_LANG, SET_ITEM_CONTROLS, SET_ITEM_RESET, SET_ITEM_BACK, SET_ITEM_COUNT
};
#define CTRL_ITEM_COUNT     (PORT_ACT_COUNT + 2)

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
static char s_status_msg[96] = "";

/* The settings come in Japanese (0) and English (1). The Japanese follows the
 * wording of the original's menu bar where that has the same setting. */
static const char *tr(const char *ja, const char *en)
{
    return port_get_lang() ? en : ja;
}

static const char *const s_scale_names[2][3] = {
    { "4:3 なめらか", "4:3 くっきり", "整数倍" },
    { "4:3 Smooth", "4:3 Sharp", "Whole Pixels" }
};

static const char *const s_act_names[2][PORT_ACT_COUNT] = {
    { "決定", "キャンセル／文字を消す", "メニュー", "履歴／しおり管理", "自動送り", "押している間早送り",
      "スキップ切り替え" },
    { "OK", "Cancel / Hide Text", "Game Menu",
#ifdef __SWITCH__
      "Backlog / Save Management",
#else
      "Backlog / Saves",        /* the desktop's two columns leave no room for the long one */
#endif
      "Auto Read", "Hold Skip", "Skip On, Off" }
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
    if (s_view == DBG_VIEW_SETTINGS)      s_settings_cur = (s_cur == SET_ITEM_BACK) ? 0 : s_cur;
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
        snprintf(s_status_msg, sizeof s_status_msg, "%s", tr("変更なし", "Not changed"));
        return 1;
    }
    if (s_cur >= 0 && s_cur < PORT_ACT_COUNT) {
        port_set_pad_bind(s_cur, sdl_btn);
        snprintf(s_status_msg, sizeof s_status_msg, "%s: Pad %s",
                 s_act_names[port_get_lang()][s_cur], port_pad_btn_name(sdl_btn));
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
        snprintf(s_status_msg, sizeof s_status_msg, "%s", tr("変更なし", "Not changed"));
        return 1;
    }
    if (s_cur >= 0 && s_cur < PORT_ACT_COUNT) {
        port_set_key_bind(s_cur, sdl_scancode);
        snprintf(s_status_msg, sizeof s_status_msg, "%s: %s",
                 s_act_names[port_get_lang()][s_cur], port_key_name(sdl_scancode));
    }
    return 1;
}

/* the chosen entry of the settings, if it has just two values, takes the other */
static void settings_toggle(void)
{
    switch (s_cur) {
    case SET_ITEM_AUTO:     /* not kept: off at every start, and only while a story runs */
        if (g_game_mode == 4)
            port_auto_set_active(!port_auto_is_active());
        break;
    case SET_ITEM_SKIP:  port_set_force_skip(!port_get_force_skip()); break;
    case SET_ITEM_SEEN:  port_set_auto_skip(!port_get_auto_skip()); break;
    case SET_ITEM_DATE:  port_set_fast_datetime(!port_get_fast_datetime()); break;
    case SET_ITEM_STICK: port_set_stick_pointer(!port_get_stick_pointer()); break;
    case SET_ITEM_TOUCH: port_set_touch(!port_get_touch()); break;
    case SET_ITEM_LANG:  port_set_lang(!port_get_lang()); break;
    }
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
            if (s_cur == SET_ITEM_BGM) {
                port_set_bgm_vol(port_get_bgm_vol() + step * 5);
            } else if (s_cur == SET_ITEM_SE) {
                port_set_se_vol(port_get_se_vol() + step * 5);
            } else if (s_cur == SET_ITEM_AUTO_MS) {
                int ms = port_auto_speed_ms() + ((action == 2 || action == 6) ? -500 : 500);
                port_auto_set_speed_ms(ms);
            } else if (s_cur == SET_ITEM_SCALE) {
                int m = (port_get_scale_mode() + (step > 0 ? 1 : 2)) % 3;
                port_set_scale_mode(m);
            } else {
                settings_toggle();
            }
        }
        break;
    }
    case 4:
        if (s_view == DBG_VIEW_SETTINGS) {
            if (s_cur == SET_ITEM_SCALE) {
                port_set_scale_mode((port_get_scale_mode() + 1) % 3);
            } else if (s_cur == SET_ITEM_CONTROLS) {
                s_view = DBG_VIEW_CONTROLS;
                s_cur = 0;
                s_capturing = 0;
                s_status_msg[0] = '\0';
            } else if (s_cur == SET_ITEM_RESET) {
                port_reset_settings();
                snprintf(s_status_msg, sizeof s_status_msg, "%s", tr("初期設定に戻しました", "Settings reset"));
            } else if (s_cur == SET_ITEM_BACK) {
                menu_close();
            } else {
                settings_toggle();
            }
        } else if (s_view == DBG_VIEW_CONTROLS) {
            if (s_cur < PORT_ACT_COUNT) {
                s_capturing = 1;
                s_status_msg[0] = '\0';
            } else if (s_cur == PORT_ACT_COUNT) {
                port_reset_binds();
                snprintf(s_status_msg, sizeof s_status_msg, "%s", tr("初期設定に戻しました", "Controls reset"));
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


/* ---- The settings, drawn like a menu of the game ---- */

#define UI_WHITE 0xFFFFFFFFu
#define UI_GREY  0xFF969696u
#define UI_LABEL_X 52
#define UI_VALUE_X 330
#define UI_KEY_X   380     /* the controls have longer names */
#define UI_PAD_X   512
#define UI_PITCH   26      /* from one value of the settings to the next */

/* Characters of the game's font that follow each other, with the number of the
 * first. The kanji stand in the order of JIS, but only some 2500 of them. */
static const struct { const char *chars; int first; } s_ui_runs[] = {
    { "あいうえおかきくけこさしすせそたちつてとなにぬねのはひふへほまみむめもやゆよらりるれろわをん", 63 },
    { "がぎぐげござじずぜぞだぢづでどばびぶべぼぱぴぷぺぽ", 109 },
    { "ぁぃぅぇぉゃゅょっ", 134 },
    { "アイウエオカキクケコサシスセソタチツテトナニヌネノハヒフヘホマミムメモヤユヨラリルレロワヲン", 144 },
    { "ガギグゲゴザジズゼゾダヂヅデドバビブベボパピプペポ", 190 },
    { "ァィゥェォャュョッ", 215 },
    { "ー", 235 }, { "。、", 238 }, { "／", 2711 }
};
static const char s_ui_kanji[] =
    "移植版設定効果音量速秒既読文章高通常日付表示画面整数倍左十字操作本語決消履歴押初期戻変更言見待時自動送間拡大早切替管理";
static const short s_ui_kanji_no[] = {
    290, 1231, 1822, 1350, 1612, 819, 400, 385, 2195, 1449, 1877, 550, 1717, 1932, 1197,
    871, 1596, 1218, 1740, 1886, 1873, 1031, 418, 2069, 1311, 1292, 1784, 904, 1116, 1022,
    1416, 944, 2023, 810, 736, 1187, 2164, 2221, 367, 1147, 551, 2081, 1948, 841, 781,
    765, 1476, 1026, 1033, 1700, 1431, 522, 455, 1489, 1417, 1345, 1480, 514, 2165
};

/* the next character of a UTF-8 text */
static int ui_next(const char **s)
{
    const unsigned char *p = (const unsigned char *)*s;
    int c = *p++, more = c >= 0xF0 ? 3 : c >= 0xE0 ? 2 : c >= 0xC0 ? 1 : 0;
    if (more)
        c &= 0x3F >> more;
    while (more-- > 0 && (*p & 0xC0) == 0x80)
        c = (c << 6) | (*p++ & 0x3F);
    *s = (const char *)p;
    return c;
}

/* Number of the glyph in the game's font, -1 for a space or a character it lacks.
 * The font starts with A-Z, a-z and 0-9; < and > stand for its two arrowheads. */
static int ui_glyph(int ch)
{
    const char *p;
    int i, n;
    if (ch >= 'A' && ch <= 'Z') return 1 + ch - 'A';
    if (ch >= 'a' && ch <= 'z') return 27 + ch - 'a';
    if (ch >= '0' && ch <= '9') return 53 + ch - '0';
    switch (ch) {
    case '(': return 230;
    case ')': return 231;
    case '?': return 232;
    case '!': return 233;
    case ':': return 234;
    case '-': return 235;
    case '.': return 240;
    case '/': return 2711;
    case '%': return 2713;
    case ',': return 241;
    case '<': return 248;
    case '>': return 249;
    }
    if (ch < 0x80)
        return -1;
    for (i = 0; i < (int)(sizeof s_ui_runs / sizeof s_ui_runs[0]); i++)
        for (p = s_ui_runs[i].chars, n = 0; *p; n++)
            if (ui_next(&p) == ch)
                return s_ui_runs[i].first + n;
    for (p = s_ui_kanji, n = 0; *p; n++)
        if (ui_next(&p) == ch)
            return s_ui_kanji_no[n];
    return -1;
}

/* first and last column of a glyph that has a dot; 0 if it has none */
static int ui_glyph_span(const BYTE *bits, int *first, int *last)
{
    int r, c, lo = 24, hi = -1;
    for (r = 0; r < 24; r++)
        for (c = 0; c < 24; c++)
            if (bits[r * 3 + c / 8] & (0x80 >> (c % 8))) {
                if (c < lo) lo = c;
                if (c > hi) hi = c;
            }
    *first = lo; *last = hi;
    return hi >= 0;
}

/* The game sets every character in a 24-dot cell, which leaves Latin letters far
 * apart, so here each of those takes its own width; kana and kanji keep the cell.
 * With argb == NULL nothing is drawn.
 * Returns the x after the text. As in the game (0x414540) the shadow lies 2 dots
 * down and to the right, under the text. */
static int ui_text(uint32_t *argb, int w, int h, int x, int y, const char *s, uint32_t col)
{
    const BYTE *font = g_font ? (const BYTE *)mem_lock(g_font) : NULL;
    if (!font)
        return x;
    while (*s) {
        int ch = ui_next(&s);
        int g = ui_glyph(ch);
        int first, last, r, c, pass;
        const BYTE *bits;
        if (g < 0) { x += ch < 0x80 ? 10 : 24; continue; }
        bits = font + g * 72;
        if (ch >= 0x80) { first = 0; last = 23; }
        else if (!ui_glyph_span(bits, &first, &last)) { x += 10; continue; }
        for (pass = 0; argb && pass < 2; pass++) {
            int d = pass ? 0 : 2;
            for (r = 0; r < 24; r++) {
                int py = y + r + d;
                if (py < 0 || py >= h) continue;
                for (c = first; c <= last; c++) {
                    int px = x + c - first + d;
                    if (px < 0 || px >= w) continue;
                    if (bits[r * 3 + c / 8] & (0x80 >> (c % 8)))
                        argb[py * w + px] = pass ? col : 0xFF000000u;
                }
            }
        }
        x += ch >= 0x80 ? 24 : last - first + 4;
    }
    mem_unlock(g_font);
    return x;
}

/* a white line with its shadow, as in the name entry */
static void ui_rule(uint32_t *argb, int w, int h, int y)
{
    draw_rect_blend(argb, w, h, 18, y + 2, w - 14, y + 4, 0x00000000u, 256);
    draw_rect_blend(argb, w, h, 16, y, w - 16, y + 2, 0x00FFFFFFu, 256);
}

/* The game darkens the picture under its menus. Here the story text can still be
 * on it, so it is blurred as well, or it would show through between the lines. */
static void ui_backdrop(uint32_t *argb, int w, int h)
{
    static uint32_t tmp[LVNS3_WIDTH * LVNS3_HEIGHT];
    enum { R = 8, N = 2 * R + 1 };
    int x, y, k, pass;

    if (w != LVNS3_WIDTH || h != LVNS3_HEIGHT) {
        draw_rect_blend(argb, w, h, 0, 0, w, h, 0x00000000u, 160);
        return;
    }
    for (pass = 0; pass < 2; pass++) {              /* across into tmp, then down and darker */
        const uint32_t *src = pass ? tmp : argb;
        uint32_t *dst = pass ? argb : tmp;
        int len = pass ? h : w, lines = pass ? w : h, step = pass ? w : 1;
        for (y = 0; y < lines; y++) {
            const uint32_t *in = src + (pass ? y : y * w);
            uint32_t *out = dst + (pass ? y : y * w);
            unsigned sr = 0, sg = 0, sb = 0;
            for (k = -R; k <= R; k++) {
                uint32_t p = in[(k < 0 ? 0 : k) * step];
                sr += (p >> 16) & 0xFF; sg += (p >> 8) & 0xFF; sb += p & 0xFF;
            }
            for (x = 0; x < len; x++) {
                uint32_t add = in[(x + R + 1 < len ? x + R + 1 : len - 1) * step];
                uint32_t sub = in[(x - R > 0 ? x - R : 0) * step];
                unsigned cr = sr / N, cg = sg / N, cb = sb / N;
                if (pass) { cr = cr * 115 >> 8; cg = cg * 115 >> 8; cb = cb * 115 >> 8; }
                out[x * step] = 0xFF000000u | (cr << 16) | (cg << 8) | cb;
                sr += ((add >> 16) & 0xFF) - ((sub >> 16) & 0xFF);
                sg += ((add >> 8) & 0xFF) - ((sub >> 8) & 0xFF);
                sb += (add & 0xFF) - (sub & 0xFF);
            }
        }
    }
}

/* One entry: the pointer of the game's menus before the chosen one, and the two
 * arrowheads around a value that left and right change. */
static void ui_row(uint32_t *argb, int w, int h, int y, const char *label, const char *value,
                   int chosen, int adjust)
{
    uint32_t col = chosen ? UI_WHITE : UI_GREY;
    if (chosen)
        ui_text(argb, w, h, 26, y, ">", col);
    ui_text(argb, w, h, UI_LABEL_X, y, label, col);
    if (value && value[0]) {
        int end = ui_text(argb, w, h, UI_VALUE_X, y, value, col);
        if (chosen && adjust) {
            ui_text(argb, w, h, UI_VALUE_X - ui_text(NULL, w, h, 0, y, "<", col) - 2, y, "<", col);
            ui_text(argb, w, h, end + 2, y, ">", col);
        }
    }
}

static void ui_draw_settings(uint32_t *argb, int w, int h)
{
    static const char *const labels[2][SET_ITEM_COUNT] = {
        { "BGMの音量", "効果音の音量", "自動送り", "自動送りの待ち時間", "スキップする文章",
          "見た文章は速く", "日時表示速く", "画面の拡大", "左スティック", "タッチ操作", "言語",
          "ボタンの設定", "初期設定に戻す", "戻る" },
        { "BGM Volume", "SE Volume", "Auto Read", "Auto Speed", "Skip", "Seen Text",
          "Date Display", "Screen", "Left Stick", "Touch Screen", "Language", "Controls",
          "Reset to Defaults", "Back" }
    };
    char val[SET_ITEM_COUNT][40];
    int lang = port_get_lang();
    int ms = port_auto_speed_ms();
    int sm = port_get_scale_mode();
    int i, y;

    if (sm < 0 || sm > 2) sm = 0;
    memset(val, 0, sizeof val);
    snprintf(val[SET_ITEM_BGM], sizeof val[0], "%d%%", port_get_bgm_vol());
    snprintf(val[SET_ITEM_SE], sizeof val[0], "%d%%", port_get_se_vol());
    snprintf(val[SET_ITEM_AUTO], sizeof val[0], "%s", port_auto_is_active() ? tr("する", "On") : tr("しない", "Off"));
    snprintf(val[SET_ITEM_AUTO_MS], sizeof val[0], "%d.%d%s", ms / 1000, (ms % 1000) / 100, tr("秒", " sec"));
    snprintf(val[SET_ITEM_SKIP], sizeof val[0], "%s", port_get_force_skip() ? tr("すべて", "All Text") : tr("見た文章だけ", "Seen Only"));
    snprintf(val[SET_ITEM_SEEN], sizeof val[0], "%s", port_get_auto_skip() ? tr("する", "Fast") : tr("しない", "Normal"));
    snprintf(val[SET_ITEM_DATE], sizeof val[0], "%s", port_get_fast_datetime() ? tr("する", "Fast") : tr("しない", "Normal"));
    snprintf(val[SET_ITEM_SCALE], sizeof val[0], "%s", s_scale_names[lang][sm]);
    snprintf(val[SET_ITEM_STICK], sizeof val[0], "%s", port_get_stick_pointer() ? tr("ポインター", "Pointer") : tr("十字キー", "D-Pad"));
    snprintf(val[SET_ITEM_TOUCH], sizeof val[0], "%s", port_get_touch() ? tr("する", "On") : tr("しない", "Off"));
    snprintf(val[SET_ITEM_LANG], sizeof val[0], "%s", tr("日本語", "English"));

    /* the values, then under a line each the way into the controls and the way out */
    ui_text(argb, w, h, 32, 24, tr("設定", "Settings"), UI_WHITE);
    ui_rule(argb, w, h, 58);
    for (i = 0; i < SET_ITEM_CONTROLS; i++)
        ui_row(argb, w, h, 74 + i * UI_PITCH, labels[lang][i], val[i], i == s_cur, 1);
    y = 74 + (SET_ITEM_CONTROLS - 1) * UI_PITCH + 28;
    ui_rule(argb, w, h, y + 2);
    ui_row(argb, w, h, y + 14, labels[lang][SET_ITEM_CONTROLS], "", s_cur == SET_ITEM_CONTROLS, 0);
    ui_rule(argb, w, h, y + 44);
    ui_row(argb, w, h, y + 56, labels[lang][SET_ITEM_RESET], "", s_cur == SET_ITEM_RESET, 0);
    ui_row(argb, w, h, y + 56 + UI_PITCH, labels[lang][SET_ITEM_BACK], "", s_cur == SET_ITEM_BACK, 0);
    if (s_status_msg[0])            /* no room is left below: at the right of the title */
        ui_text(argb, w, h, w - 32 - ui_text(NULL, w, h, 0, 24, s_status_msg, UI_WHITE), 24, s_status_msg, UI_WHITE);
}

static void ui_draw_controls(uint32_t *argb, int w, int h)
{
    int lang = port_get_lang();
    int i;

    ui_text(argb, w, h, 32, 24, tr("ボタンの設定", "Controls"), UI_WHITE);
    ui_rule(argb, w, h, 58);
    for (i = 0; i < PORT_ACT_COUNT; i++) {
        int y = 74 + i * 28;
        int chosen = i == s_cur;
        uint32_t col = chosen ? UI_WHITE : UI_GREY;
        ui_row(argb, w, h, y, s_act_names[lang][i], "", chosen, 0);
        if (s_capturing && chosen) {
#ifdef __SWITCH__
            if (lang)           /* too long for the line: under the page */
                ui_text(argb, w, h, UI_LABEL_X, 74 + PORT_ACT_COUNT * 28 + 100, "Press one now", col);
            else
#endif
            ui_text(argb, w, h, UI_KEY_X, y, tr("押してください", "Press one now"), col);
        } else {
#ifdef __SWITCH__
            /* the English names are longer */
            ui_text(argb, w, h, lang ? 560 : UI_KEY_X, y, port_pad_btn_name(port_get_pad_bind(i)), col);
#else
            char pad[24];
            snprintf(pad, sizeof pad, "Pad %s", port_pad_btn_name(port_get_pad_bind(i)));
            ui_text(argb, w, h, UI_KEY_X, y, port_key_name(port_get_key_bind(i)), col);
            ui_text(argb, w, h, UI_PAD_X, y, pad, col);
#endif
        }
    }
    ui_rule(argb, w, h, 74 + PORT_ACT_COUNT * 28 + 12);
    ui_row(argb, w, h, 74 + PORT_ACT_COUNT * 28 + 28, tr("初期設定に戻す", "Reset to Defaults"), "", s_cur == PORT_ACT_COUNT, 0);
    ui_row(argb, w, h, 74 + PORT_ACT_COUNT * 28 + 56, tr("戻る", "Back"), "", s_cur == PORT_ACT_COUNT + 1, 0);
    if (s_status_msg[0])
        ui_text(argb, w, h, UI_LABEL_X, 74 + PORT_ACT_COUNT * 28 + 100, s_status_msg, UI_WHITE);
}

void debug_menu_draw(uint32_t *argb, int w, int h)
{
    char hdr[80];
    char scn_desc[48];
    char lines[DBG_ITEM_COUNT][80];
    int i;

    if (!s_open || !argb)
        return;

    if (s_view != DBG_VIEW_DEBUG) {
        ui_backdrop(argb, w, h);
        if (s_view == DBG_VIEW_SETTINGS) ui_draw_settings(argb, w, h);
        else                             ui_draw_controls(argb, w, h);
        return;
    }

    /* Translucent dark backdrop + crisp border */
    draw_rect_blend(argb, w, h, 24, 24, w - 24, h - 24, 0x00101828u, 228);
    draw_rect_blend(argb, w, h, 24, 24, w - 24, 26, 0x0066CCFFu, 256);
    draw_rect_blend(argb, w, h, 24, h - 26, w - 24, h - 24, 0x0066CCFFu, 256);
    draw_rect_blend(argb, w, h, 24, 24, 26, h - 24, 0x0066CCFFu, 256);
    draw_rect_blend(argb, w, h, w - 26, 24, w - 24, h - 24, 0x0066CCFFu, 256);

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
