/* Bridge between LVNS3.EXE's cd_* / se_* API and port/audio.c (SDL2 mixer).
 *
 * Implements the exact state-machine semantics of src/cd.c (0x401000-0x401610)
 * and src/se.c (0x4016B0-0x401D20) on top of SDL2 CD-DA / MP3 + 22050 Hz PCM.
 */
#include "lvns3.h"
#include "audio.h"
#include "exe_data.h"
#include <stdlib.h>

extern DWORD g_cd_state; /* 0 stopped, 1 playing, 2 finish */

HGLOBAL pak_load(const char *name, DWORD *len, int pak);
void    str_format(char *dst, const char *fmt, ...);

static WORD s_cd_loop = 1;
static int  s_loop_off;    /* cd_mark_finish() turned the mixer's looping off */

void cd_stop(void);

void cd_open(int quiet)
{
    if (!quiet)
        g_cd_current = 0xFF;
    g_cd_state = 0;
    s_cd_loop  = 1;
}

void cd_close(void)
{
    audio_music_stop();
    g_cd_state   = 0;
    g_cd_current = 0xFF;
}

/* The mixer restarts a looping track by itself. What is left of 0x401190 is the
 * case where a script takes a "finish" back (opcode 0x87 with the current music
 * sets g_cd_state from 2 to 1): the track loops again, or restarts if it has
 * already ended. A track that ends by itself leaves state and number alone. */
void cd_poll_loop(void)
{
    if (s_loop_off && g_cd_present && g_cd_current != 0xFF &&
        s_cd_loop == 1 && g_cd_state == 1) {
        s_loop_off = 0;
        audio_music_set_loop(1);
    }
    if (g_se_state != 0 && g_se_enabled && g_se_loops > 0) {
        if (audio_se_remaining_ms() <= 0)
            g_se_state = 0;
    }
}

void cd_play(BYTE n, int loop)
{
    int track;

    if (n == 0xFF)
        return;
    if (n == g_cd_current && g_cd_state == 1)
        return;
    if (!g_cd_present) {
        s_cd_loop    = (WORD)loop;
        g_cd_current = n;
        g_cd_state   = 1;
        return;
    }

    if (g_cd_state == 1)
        cd_stop();
    g_cd_current = n;
    s_cd_loop    = (WORD)loop;
    s_loop_off   = 0;
    track = (n < sizeof(g_music_to_track)) ? ((int)g_music_to_track[n] + 2) : ((int)n + 2);
    if (audio_music_play(track, loop ? 1 : 0) == 0)
        g_cd_state = 1;
    else
        audio_music_stop();
}

void cd_stop(void)
{
    if (!g_cd_state)
        return;
    if (g_cd_present)
        audio_music_stop();
    g_cd_state   = 0;
    g_cd_current = 0xFF;
}

/* Unconditional, as at 0x401510: with nothing playing, state 2 is what makes the
 * next scene change start the queued music. */
void cd_mark_finish(void)
{
    g_cd_state = 2;
    s_loop_off = 1;
    audio_music_set_loop(0);
}

void cd_fade_out(void)
{
    if (!g_cd_state)
        return;
    if (g_cd_present && g_cd_current != 0xFF) {
        if (g_skip != 1) {
            audio_music_fadeout(960);
            wait_ticks(96);
        }
    }
    cd_stop();
}

void cd_wait_end(void)
{
    if (g_cd_state != 1)
        return;
    if (g_cd_present == 1 && g_cd_current != 0xFF && s_cd_loop == 0) {
        while (audio_music_remaining_ms() > 0 && g_skip != 1)
            wait_ticks(10);
    }
    cd_stop();
}

/* ---- Sound Effects (TH_VD%02d.P16, 22050 Hz 16-bit mono PCM) ---- */

void se_stop(void)
{
    if (!g_se_state)
        return;
    audio_se_stop();
    g_se_state = 0;
}

void se_unload(void)
{
    if (g_se_state)
        se_stop();
    audio_se_unload();
    g_se_state   = 0;
    g_se_current = 0xFF;
}

void se_load(BYTE id)
{
    char    name[64];
    DWORD   size = 0;
    HGLOBAL h;

    if (g_se_state)
        se_stop();
    if (g_se_current != 0xFF)
        se_unload();

    g_se_current = id;
    str_format(name, "TH_VD%02d.P16", id);
    h = pak_load(name, &size, 0);
    if (h) {
        const int16_t *pcm = (const int16_t *)mem_lock(h);
        audio_se_load(pcm, (size & ~1u) / 2u);
        handle_free(&h);
    }
}

void se_play_ex(WORD loops, WORD param, int fade_in)
{
    if (g_se_current == 0xFF)
        return;
    if (g_se_state)
        se_stop();
    if (g_se_enabled == 1) {
        int do_fade = fade_in && g_skip != 1 && (g_auto_skip != 1 || g_can_skip != 1);
        audio_se_play((int)loops, do_fade ? 960 : 0);
        if (do_fade)
            wait_ticks(96);
    }
    g_se_state = 1;
    g_se_loops = loops;
    g_se_param = param;
}

void se_play(WORD loops, WORD param)
{
    se_play_ex(loops, param, 0);
}

void se_fade_in(WORD loops, WORD param)
{
    se_play_ex(loops, param, 1);
}

void se_wait_end(void)
{
    if (g_se_enabled != 1 || g_se_state != 1)
        return;
    if (g_skip == 1 || (g_auto_skip == 1 && g_can_skip == 1)) {
        se_stop();
        return;
    }

    if (!g_se_loops) {
        audio_se_fadeout(960);
        wait_ticks(96);
        se_stop();
        return;
    }

    input_clear();
    g_se_state = 3;
    while (g_se_state && audio_se_remaining_ms() > 0) {
        pump_messages();
        if (g_skip == 1) {
            se_stop();
            return;
        }
        if (g_input_flags & (INP_OK | INP_CANCEL)) {
            audio_se_fadeout(960);
            wait_ticks(96);
            break;
        }
    }
    se_stop();
    input_clear();
}

void se_fade_out(void)
{
    g_se_loops = 0;
    se_wait_end();
}

void se_nop_a4(DWORD arg) { (void)arg; }
void se_nop_a5(DWORD arg) { (void)arg; }
