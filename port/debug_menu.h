#ifndef LVNS3_DEBUG_MENU_H
#define LVNS3_DEBUG_MENU_H

#include <stdint.h>

/* Returns 1 if the debug overlay is currently open (swallows game input). */
int  debug_menu_is_open(void);

/* Toggle the debug overlay open/closed (F9 on PC, ZL+ZR on Switch). */
void debug_menu_toggle(void);

/* Handle one navigation action while open:
 *   0=up, 1=down, 2=left, 3=right, 4=ok, 5=cancel, 6=page_down(-16), 7=page_up(+16). */
void debug_menu_input(int action);

/* Draw the live HUD + debug overlay onto the 640x480 ARGB framebuffer. */
void debug_menu_draw(uint32_t *argb, int w, int h);

/* Force-skip & auto-skip-all query used by poll_keys_and_pad(). */
int  debug_force_skip_enabled(void);
int  debug_auto_skip_all_enabled(void);

/* Called at the safe script boundary in game_start_menu() (src/opening.c)
 * whenever g_script_stop == 2 unwinds the script VM. */
void lvns3_port_debug_dispatch(void);

/* Hook into platform_sdl.c's ninomae flag. */
void port_set_ninomae(int on);
int  port_get_ninomae(void);

#endif /* LVNS3_DEBUG_MENU_H */
