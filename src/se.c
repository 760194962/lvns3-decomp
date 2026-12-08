/* WaveOut PCM sound effect engine (0x4016B0-0x401D20).
 *
 * Hand-cleaned from src/auto/. Sound effects are raw 22050 Hz, 16-bit mono
 * PCM files named TH_VD%02d.P16 stored in LVNS3DAT.PAK and played directly
 * through WinMM waveOut with CALLBACK_WINDOW (MM_WOM_DONE handled in WndProc).
 */
#include <stdlib.h>
#include "lvns3.h"

extern DWORD        g_se_saved_vol; /* 0x4250B4 saved waveOut volume for fade-in/out */
extern WAVEFORMATEX g_se_wavefmt;   /* 0x432370 waveOut PCM format (22050 Hz 16-bit mono) */
extern WORD         g_se_param;     /* 0x434D48 second SE playback parameter */
extern BYTE         g_se_done;      /* 0x43B644 set by WndProc on MM_WOM_DONE */
extern HWAVEOUT     g_waveout;      /* 0x43BE78 active waveOut device handle */
extern HGLOBAL      g_se_buf;       /* 0x43C620 loaded sound-effect PCM buffer handle */
extern DWORD        g_se_size;      /* 0x43C644 loaded PCM byte length (even-aligned) */
extern WAVEHDR      g_se_wavehdr;   /* 0x43CA10 waveOut buffer header */

HGLOBAL pak_load(const char *name, DWORD *len, int pak); /* 0x40C6B0 */
void    str_format(char *dst, const char *fmt, ...);     /* 0x41DD20 */

void se_play_ex(WORD loops, WORD param, int fade_in);
void se_stop(void);
void se_wave_close(void);
void se_unload(void);
void se_wait_end(void);

/* 0x4016B0: bytecode A2 - play the loaded sound effect without fade-in */
void se_play(WORD loops, WORD param)
{
    se_play_ex(loops, param, 0);
}

/* 0x4016D0: play loaded 22050 Hz 16-bit mono PCM via waveOutOpen/waveOutWrite.
 * loops == 0 selects infinite looping (dwLoops = 0xFFFFFFFF).
 * When fade_in != 0 and volume control is non-zero, ramps over 32 x 30 ms steps. */
void se_play_ex(WORD loops, WORD param, int fade_in)
{
    DWORD vol_l = 0, vol_r = 0;
    int i;

    g_se_saved_vol = 0;
    if (g_se_current == 0xFF)
        return;
    if (g_se_state)
        se_stop();
    if (g_se_enabled == 1) {
        g_se_wavehdr.lpData          = (LPSTR)mem_wire(g_se_buf);
        g_se_wavehdr.dwFlags         = WHDR_BEGINLOOP | WHDR_ENDLOOP; /* 12 */
        g_se_wavehdr.dwBufferLength  = g_se_size;
        g_se_wavehdr.dwBytesRecorded = g_se_size;
        g_se_wavehdr.dwLoops         = loops ? (DWORD)loops : 0xFFFFFFFFu;
        g_se_wavehdr.lpNext          = NULL;
        g_se_wavehdr.reserved        = 0;

        g_se_wavefmt.wFormatTag      = WAVE_FORMAT_PCM; /* 1 */
        g_se_wavefmt.nChannels       = 1;
        g_se_wavefmt.nSamplesPerSec  = 22050;
        g_se_wavefmt.nAvgBytesPerSec = 44100;
        g_se_wavefmt.nBlockAlign     = 2;
        g_se_wavefmt.wBitsPerSample  = 16;
        g_se_wavefmt.cbSize          = 0;

        if (waveOutOpen(&g_waveout, 0, &g_se_wavefmt, (DWORD_PTR)g_hwnd, 0, CALLBACK_WINDOW))
            return;
        waveOutPrepareHeader(g_waveout, &g_se_wavehdr, sizeof(WAVEHDR));

        if (fade_in) {
            waveOutGetVolume(g_waveout, &g_se_saved_vol);
            if (g_se_saved_vol) {
                vol_l = LOWORD(g_se_saved_vol);
                vol_r = HIWORD(g_se_saved_vol);
                waveOutSetVolume(g_waveout, 0);
            }
        }

        if (waveOutWrite(g_waveout, &g_se_wavehdr, sizeof(WAVEHDR))) {
            if (fade_in && g_se_saved_vol)
                waveOutSetVolume(g_waveout, (vol_r << 16) + vol_l);
            waveOutUnprepareHeader(g_waveout, &g_se_wavehdr, sizeof(WAVEHDR));
            waveOutClose(g_waveout);
            return;
        }

        if (fade_in && g_se_saved_vol) {
            if (g_skip != 1 && (g_auto_skip != 1 || g_can_skip != 1)) {
                for (i = 0; i < 32; i++) {
                    waveOutSetVolume(g_waveout,
                                     (((vol_r * i) & ~31u) << 11) | ((vol_l * i) >> 5));
                    wait_ticks(3);
                }
            }
            waveOutSetVolume(g_waveout, (vol_r << 16) + vol_l);
        }
    }
    g_se_state = 1;
    g_se_loops = loops;
    g_se_param = param;
}

/* 0x401930: bytecode A3 - stop SE and pump messages until MM_WOM_DONE or 2000 ms timeout */
void se_stop(void)
{
    DWORD t0;

    if (!g_se_state)
        return;
    if (g_se_enabled == 1) {
        g_se_done = 0;
        se_wave_close();
        t0 = GetTickCount();
        while (!g_se_done) {
            pump_messages();
            if (abs((int)(GetTickCount() - t0)) > 2000)
                return;
            if (!g_se_enabled)
                return;
        }
        return;
    }
    se_wave_close();
}

/* 0x4019A0: reset waveOut, restore saved volume, unprepare/close device, unwire buffer */
void se_wave_close(void)
{
    if (!g_se_state)
        return;
    if (g_se_enabled == 1) {
        waveOutReset(g_waveout);
        if (g_se_saved_vol)
            waveOutSetVolume(g_waveout, g_se_saved_vol);
        waveOutUnprepareHeader(g_waveout, &g_se_wavehdr, sizeof(WAVEHDR));
        waveOutClose(g_waveout);
        mem_unwire(g_se_buf);
    }
    g_se_state = 0;
}

/* 0x401A20: bytecode A0 - load TH_VD%02d.P16 from LVNS3DAT.PAK into g_se_buf */
void se_load(BYTE id)
{
    char name[64];

    if (g_se_state)
        se_stop();
    if (g_se_current != 0xFF)
        se_unload();
    g_se_current = id;
    str_format(name, "TH_VD%02d.P16", id);
    g_se_buf = pak_load(name, &g_se_size, 0);
    g_se_size &= ~1u; /* even-align to whole 16-bit PCM samples */
}

/* 0x401A90: bytecode A1 - stop SE if playing, free g_se_buf, clear state */
void se_unload(void)
{
    if (g_se_state)
        se_stop();
    if (g_se_buf) {
        handle_free(&g_se_buf);
        g_se_size = 0;
    }
    g_se_state = 0;
    g_se_current = 0xFF;
}

/* 0x401AD0: bytecode A4 - unused no-op stub */
void se_nop_a4(DWORD arg)
{
    (void)arg;
}

/* 0x401AE0: bytecode A5 - unused no-op stub */
void se_nop_a5(DWORD arg)
{
    (void)arg;
}

/* 0x401AF0: bytecode A6 - wait for finite SE (32-step fade-out on click),
 * or immediately 32-step fade-out and stop a looping SE (g_se_loops == 0). */
void se_wait_end(void)
{
    int i;

    if (g_se_enabled != 1 || g_se_state != 1)
        return;
    if (g_skip == 1 || (g_auto_skip == 1 && g_can_skip == 1)) {
        se_stop();
        return;
    }

    if (!g_se_loops) {
        waveOutGetVolume(g_waveout, &g_se_saved_vol);
        if (g_se_saved_vol) {
            for (i = 31; i >= 0; i--) {
                DWORD l = LOWORD(g_se_saved_vol), r = HIWORD(g_se_saved_vol);
                waveOutSetVolume(g_waveout, (((r * i) & ~31u) << 11) | ((l * i) >> 5));
                wait_ticks(3);
            }
        }
        waveOutReset(g_waveout);
        if (g_se_saved_vol)
            waveOutSetVolume(g_waveout, g_se_saved_vol);
        se_stop();
        return;
    }

    input_clear();
    g_se_state = 3;
    waveOutGetVolume(g_waveout, &g_se_saved_vol);
    do {
        if (!g_se_state)
            return;
        pump_messages();
        if (g_skip == 1) {
            se_stop();
            return;
        }
    } while (!(g_input_flags & (INP_OK | INP_CANCEL))); /* 0x30 */

    waveOutGetVolume(g_waveout, &g_se_saved_vol);
    if (g_se_saved_vol) {
        for (i = 31; i >= 0; i--) {
            DWORD l, r;
            if (!g_se_state || g_skip == 1)
                break;
            l = LOWORD(g_se_saved_vol);
            r = HIWORD(g_se_saved_vol);
            waveOutSetVolume(g_waveout, (((r * i) & ~31u) << 11) | ((l * i) >> 5));
            wait_ticks(3);
        }
    }
    waveOutReset(g_waveout);
    if (g_se_saved_vol)
        waveOutSetVolume(g_waveout, g_se_saved_vol);
    se_stop();
    input_clear();
}

/* 0x401D00: bytecode A7 - play loaded SE with 32-step volume fade-in */
void se_fade_in(WORD loops, WORD param)
{
    se_play_ex(loops, param, 1);
}

/* 0x401D20: bytecode A8 - fade out and stop SE via se_wait_end looping path */
void se_fade_out(void)
{
    g_se_loops = 0;
    se_wait_end();
}
