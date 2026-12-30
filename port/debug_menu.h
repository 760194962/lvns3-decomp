#ifndef LVNS3_DEBUG_MENU_H
#define LVNS3_DEBUG_MENU_H

#include <stdint.h>

enum {
    PORT_ACT_OK = 0,
    PORT_ACT_HIDE,
    PORT_ACT_MENU,
    PORT_ACT_BACKLOG,
    PORT_ACT_AUTO,
    PORT_ACT_HOLD,      /* skips while held */
    PORT_ACT_SKIP,      /* turns skipping on and off */
    PORT_ACT_COUNT
};

/* The two triggers are axes of the pad; as bindings they have button codes of their own. */
#define PORT_PAD_ZR 64
#define PORT_PAD_ZL 65

/* Returns 1 if any port overlay (Settings / Controls / Debug) is open. */
int  debug_menu_is_open(void);

/* Returns 1 when waiting for a controller button or key press to rebind. */
int  debug_menu_is_capturing(void);

/* Toggle the settings overlay (F1 on PC, + on Switch). */
void debug_menu_open_settings(void);

/* Toggle Debug overlay (F9 on PC, ZL+ZR++ on Switch). */
void debug_menu_toggle(void);

/* Handle one navigation action while open:
 *   0=up, 1=down, 2=left, 3=right, 4=ok, 5=cancel, 6=page_down(-16), 7=page_up(+16). */
void debug_menu_input(int action);

/* Capture next controller button or keyboard scancode when rebinding. Return 1 if consumed. */
int  debug_menu_capture_pad(int sdl_btn);
int  debug_menu_capture_key(int sdl_scancode);

/* Draw the active overlay onto the 640x480 ARGB framebuffer. */
void debug_menu_draw(uint32_t *argb, int w, int h);

/* Force-skip query used by poll_keys_and_pad(). */
int  debug_force_skip_enabled(void);

/* Called at the safe script boundary in game_start_menu() (src/opening.c)
 * whenever g_script_stop == 2 unwinds the script VM. */
void lvns3_port_debug_dispatch(void);
void debug_menu_test_jump(int scn);

/* Hooks implemented in port/platform_sdl.c and persisted in lvns3_port.cfg. */
void port_set_ninomae(int on);
int  port_get_ninomae(void);

int  port_get_bgm_vol(void);
void port_set_bgm_vol(int pct);
int  port_get_se_vol(void);
void port_set_se_vol(int pct);

int  port_auto_is_active(void);
void port_auto_set_active(int on);
int  port_auto_speed_ms(void);
void port_auto_set_speed_ms(int ms);

int  port_get_force_skip(void);
void port_set_force_skip(int on);
int  port_get_auto_skip(void);
void port_set_auto_skip(int on);

int  port_get_fast_datetime(void);
void port_set_fast_datetime(int on);

int  port_get_scale_mode(void);
void port_set_scale_mode(int mode);
int  port_get_stick_pointer(void);
void port_set_stick_pointer(int on);
int  port_get_touch(void);
void port_set_touch(int on);
int  port_get_lang(void);            /* of the settings: 0 Japanese, 1 English */
void port_set_lang(int en);

int  port_get_pad_bind(int act);
void port_set_pad_bind(int act, int sdl_btn);
int  port_get_key_bind(int act);
void port_set_key_bind(int act, int sdl_scancode);
void port_reset_binds(void);
void port_reset_settings(void);      /* the values of the settings page, not language or controls */

const char *port_pad_btn_name(int sdl_btn);
const char *port_key_name(int sdl_scancode);

#endif /* LVNS3_DEBUG_MENU_H */
