/* The port's side of cross.c. platform_sdl.c includes this when it is built with
 * LVNS3_CROSSCHECK (run.py does that); normal builds contain none of it. */
void fill_buffer(HGLOBAL h);
void pal_set_black(void);
void buf_clear_show(HGLOBAL h);
void name_load_default(WORD *name, int which);
void pal_fade_from_black(short n);
void script_load(WORD num, int event);
void script_run(void);
#define X_WORD(a)   a
#define X_BYTE(a)   a
#define X_HANDLE(a) a
#define X_RNG       s_rng_state
#define X_STATE     g_gs_now_buf
#define X_FRONT     g_front_pixels
#define X_SHOWN     s_vram_idx
#define X_PALETTE   s_hw_pal
#define x_fill_buffer         fill_buffer
#define x_buf_clear_show      buf_clear_show
#define x_name_load_default   name_load_default
#define x_pal_set_black       pal_set_black
#define x_script_load         script_load
#define x_script_run          script_run
#define x_mem_lock            mem_lock
#define x_mem_unlock          mem_unlock
#define x_pal_fade_from_black pal_fade_from_black

#include "cross_fns.h"         /* made by run.py: FN(address, name) for the functions it calls */
static void *cross_function(DWORD a)
{
    static const struct { DWORD a; void *f; } t[] = {
#define FN(a, name) { a, (void *)fn_##name },
        CROSS_FNS
    };
    size_t i;
    for (i = 0; i < sizeof t / sizeof t[0]; i++)
        if (t[i].a == a)
            return t[i].f;
    _Exit(4);
}

static void cross_clock(DWORD t) { s_virt_ms = s_last_timer_ms = t; }
#ifdef LVNS3_COVERAGE
void __gcov_dump(void);
static void cross_quit(void)     { __gcov_dump(); _Exit(0); }
#else
static void cross_quit(void)     { _Exit(0); }
#endif

#include "cross.c"
