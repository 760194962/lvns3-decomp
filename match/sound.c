#include "match.h"
#include <mmsystem.h>

// SYMBOL 0x4250B8 g_str_cd_err
// SYMBOL 0x4250BC g_str_cd_busy
// SYMBOL 0x4250C0 g_str_cd_title
// SYMBOL 0x41DD20 str_format
// SYMBOL 0x4324F8 g_cd_previous
// SYMBOL 0x43C648 g_cd_present
// SYMBOL 0x43C634 g_cd_holdoff
// SYMBOL 0x43C630 g_cd_device
// SYMBOL 0x434880 g_cd_state
// SYMBOL 0x434D42 g_cd_current
// SYMBOL 0x434D43 g_se_current
// SYMBOL 0x434D44 g_se_state
// SYMBOL 0x434D46 g_se_loops
// SYMBOL 0x434D48 g_se_param
// SYMBOL 0x43B65C g_se_enabled
// SYMBOL 0x43B644 g_se_done
// SYMBOL 0x43C620 g_se_buf
// SYMBOL 0x43C644 g_se_size
// SYMBOL 0x43BDFC g_can_skip

extern HWND         g_hwnd;
extern char        *g_str_cd_err, *g_str_cd_busy;
extern char         g_str_cd_title[];
extern BYTE         g_music_to_track[];
extern WORD         g_cd_loop, g_cd_holdoff, g_cd_present;
extern int          g_cd_status, g_cd_state;
extern MCIDEVICEID  g_cd_device;
extern BYTE         g_cd_current, g_cd_previous;
extern DWORD        g_se_saved_vol;
extern BYTE         g_se_current, g_se_state, g_se_done;
extern WORD         g_se_loops, g_se_param, g_se_enabled;
extern HGLOBAL      g_se_buf;
extern DWORD        g_se_size;
extern HWAVEOUT     g_waveout;
extern WAVEHDR      g_se_wavehdr;
extern WAVEFORMATEX g_se_wavefmt;
extern WORD         g_can_skip, g_auto_skip;
extern DWORD        g_op21_clock;

int     str_format(char *buf, char *fmt, ...);
void    wait_ticks(short n);
void    input_clear(void);
void   *mem_wire(HGLOBAL h);
void    mem_unwire(HGLOBAL h);
HGLOBAL pak_load(char *name, DWORD *size, int which);

void cd_play(BYTE n, int loop);
void cd_stop(void);
void se_stop(void);
void se_unload(void);
void se_wave_close(void);

// FUNCTION 0x401000
void cd_open(int quiet)
{
    MCI_OPEN_PARMS op;
    MCI_SET_PARMS  set;
    char           buf[256];
    DWORD          err;

    auxGetNumDevs();
    if (!quiet)
        g_cd_current = 0xFF;
    g_cd_status = 4;
    g_cd_state = 0;
    op.lpstrDeviceType = "cdaudio";
    g_cd_loop = 1;
    op.dwCallback = (DWORD)g_hwnd;
    err = mciSendCommand(0, MCI_OPEN, MCI_OPEN_TYPE | MCI_NOTIFY, (DWORD)&op);
    if (err) {
        g_cd_device = 0;
        g_cd_status = 0;
        if (!quiet) {
            if (err == 265 || err == 291)
                str_format(buf, "%s%s", g_str_cd_err, g_str_cd_busy);
            else
                str_format(buf, g_str_cd_err);
            ShowCursor(TRUE);
            MessageBox(g_hwnd, buf, g_str_cd_title, MB_ICONHAND);
            ShowCursor(FALSE);
        }
        return;
    }
    g_cd_device = op.wDeviceID;
    if (g_cd_status == 4) {
        set.dwTimeFormat = MCI_FORMAT_TMSF;
        set.dwCallback = (DWORD)g_hwnd;
        mciSendCommand(g_cd_device, MCI_SET, MCI_SET_TIME_FORMAT, (DWORD)&set);
    }
}

// FUNCTION 0x401140
void cd_close(void)
{
    MCI_GENERIC_PARMS gp;

    if (g_cd_status == 4) {
        gp.dwCallback = (DWORD)g_hwnd;
        mciSendCommand(g_cd_device, MCI_STOP, MCI_NOTIFY, (DWORD)&gp);
        mciSendCommand(g_cd_device, MCI_CLOSE, MCI_NOTIFY, (DWORD)&gp);
    }
}

// FUNCTION 0x401190
void cd_poll_loop(void)
{
    MCI_STATUS_PARMS st;
    BYTE             n;

    if (g_cd_present && g_cd_status == 4 && g_cd_current != 0xFF && g_cd_loop == 1 && g_cd_state == 1
        && g_cd_holdoff == 0) {
        st.dwItem = MCI_STATUS_MODE;
        st.dwCallback = (DWORD)g_hwnd;
        mciSendCommand(g_cd_device, MCI_STATUS, MCI_STATUS_ITEM, (DWORD)&st);
        if (st.dwReturn == MCI_MODE_STOP) {
            n = g_cd_current;
            cd_stop();
            cd_play(n, 1);
        }
        g_cd_holdoff = 10;
    }
}

// FUNCTION 0x401230
void cd_play(BYTE n, int loop)
{
    MCI_SET_PARMS    set;
    MCI_PLAY_PARMS   play;
    MCI_STATUS_PARMS st;
    MCI_SEEK_PARMS   seek;
    BYTE             track, min, sec, frame;

    if (n == 0xFF)
        return;
    if (n == g_cd_current && g_cd_state == 1)
        return;
    if (!g_cd_present) {
        g_cd_current = n;
        g_cd_state = 1;
        g_cd_loop = 1;
        return;
    }
    if (g_cd_status == 0)
        cd_open(1);
    if (g_cd_status != 4) {
        g_cd_current = n;
        g_cd_state = 1;
        g_cd_loop = 1;
        return;
    }
    if (g_cd_state == 1)
        cd_stop();
    g_cd_current = n;
    track = g_music_to_track[n] + 1;
    set.dwCallback = (DWORD)g_hwnd;
    set.dwTimeFormat = MCI_FORMAT_TMSF;
    mciSendCommand(g_cd_device, MCI_SET, MCI_SET_TIME_FORMAT, (DWORD)&set);
    set.dwCallback = (DWORD)g_hwnd;
    seek.dwTo = track + 1;
    mciSendCommand(g_cd_device, MCI_SEEK, MCI_TO, (DWORD)&seek);
    set.dwCallback = (DWORD)g_hwnd;
    set.dwTimeFormat = MCI_FORMAT_MSF;
    mciSendCommand(g_cd_device, MCI_SET, MCI_SET_TIME_FORMAT, (DWORD)&set);
    st.dwItem = MCI_STATUS_LENGTH;
    st.dwTrack = track + 1;
    mciSendCommand(g_cd_device, MCI_STATUS, MCI_STATUS_ITEM | MCI_TRACK, (DWORD)&st);
    track = track + 1;
    min = MCI_MSF_MINUTE(st.dwReturn);
    sec = MCI_MSF_SECOND(st.dwReturn);
    frame = MCI_MSF_FRAME(st.dwReturn);
    if (loop) {
        if (sec >= 2) {
            sec -= 2;
        } else if (min) {
            sec += 58;
            min--;
        }
    }
    if (loop) {
        if (frame >= 37) {
            frame -= 37;
        } else if (sec) {
            sec--;
            frame += 37;
        } else if (min) {
            sec += 59;
            min--;
            frame += 37;
        }
    }
    set.dwCallback = (DWORD)g_hwnd;
    set.dwTimeFormat = MCI_FORMAT_TMSF;
    mciSendCommand(g_cd_device, MCI_SET, MCI_SET_TIME_FORMAT, (DWORD)&set);
    play.dwCallback = (DWORD)g_hwnd;
    play.dwFrom = track;
    play.dwTo = (((frame << 16) | min) << 8) | (sec << 16) | track;
    if (!mciSendCommand(g_cd_device, MCI_PLAY, MCI_NOTIFY | MCI_FROM | MCI_TO, (DWORD)&play))
        g_cd_state = 1;
    g_cd_holdoff = 10;
    g_cd_loop = (WORD)loop;
}

// FUNCTION 0x401490
void cd_stop(void)
{
    MCI_GENERIC_PARMS gp;
    int               cur;

    if (g_cd_state) {
        if (g_cd_status == 4 && g_cd_present) {
            gp.dwCallback = (DWORD)g_hwnd;
            mciSendCommand(g_cd_device, MCI_STOP, MCI_NOTIFY, (DWORD)&gp);
            g_cd_state = 0;
            cur = g_cd_current;
            g_cd_current = 0xFF;
            g_cd_previous = cur;
        } else {
            g_cd_state = 0;
            cur = g_cd_current;
            g_cd_current = 0xFF;
            g_cd_previous = cur;
        }
    }
}
CTX(0, 7, cd_fade_out)

// FUNCTION 0x401520
void cd_fade_out(void)
{
    DWORD l;
    AUXCAPS caps;
    int i;
    DWORD r;
    DWORD vol;

    if (g_cd_state) {
        if (g_cd_status == 4 && g_cd_present && g_cd_current != 0xFF) {
            auxGetDevCaps(0, &caps, sizeof(caps));
            if (caps.dwSupport & AUXCAPS_VOLUME) {
                if (caps.dwSupport & AUXCAPS_LRVOLUME) {
                    auxGetVolume(0, &vol);
                    r = HIWORD(vol);
                    l = LOWORD(vol);
                    for (i = 31; i >= 0; i--) {
                        auxSetVolume(0, ((r * i / 32) << 16) + l * i / 32);
                        wait_ticks(3);
                    }
                    cd_stop();
                    auxSetVolume(0, vol);
                } else {
                    cd_stop();
                }
            } else {
                cd_stop();
            }
        } else {
            cd_stop();
        }
    }
}

// FUNCTION 0x401610
void cd_wait_end(void)
{
    MCI_STATUS_PARMS st;

    if (g_cd_state == 1) {
        if (g_cd_status == 4 && g_cd_present == 1 && g_cd_current != 0xFF && g_cd_loop == 0) {
            while (1) {
                st.dwCallback = (DWORD)g_hwnd;
                st.dwItem = MCI_STATUS_MODE;
                mciSendCommand(g_cd_device, MCI_STATUS, MCI_STATUS_ITEM, (DWORD)&st);
                if (st.dwReturn == MCI_MODE_STOP)
                    break;
                wait_ticks(60);
            }
        }
        cd_stop();
    }
}

// FUNCTION 0x4016D0
void se_play_ex(WORD loops, WORD param, int fade)
{
    DWORD l, r;
    int   i;

    g_se_saved_vol = 0;
    if (g_se_current == 0xFF)
        return;
    if (g_se_state)
        se_stop();
    if (g_se_enabled == 1) {
        g_se_wavehdr.lpData = mem_wire(g_se_buf);
        g_se_wavehdr.dwBufferLength = g_se_size;
        g_se_wavehdr.dwBytesRecorded = g_se_size;
        g_se_wavehdr.dwFlags = WHDR_BEGINLOOP | WHDR_ENDLOOP;
        if (loops)
            g_se_wavehdr.dwLoops = loops;
        else
            g_se_wavehdr.dwLoops = 0xFFFFFFFF;
        g_se_wavehdr.lpNext = NULL;
        g_se_wavehdr.reserved = 0;
        g_se_wavefmt.wFormatTag = WAVE_FORMAT_PCM;
        g_se_wavefmt.nChannels = 1;
        g_se_wavefmt.nSamplesPerSec = 22050;
        g_se_wavefmt.nAvgBytesPerSec = 44100;
        g_se_wavefmt.nBlockAlign = 2;
        g_se_wavefmt.wBitsPerSample = 16;
        g_se_wavefmt.cbSize = 0;
        if (waveOutOpen(&g_waveout, 0, &g_se_wavefmt, (DWORD)g_hwnd, 0, CALLBACK_WINDOW))
            return;
        waveOutPrepareHeader(g_waveout, &g_se_wavehdr, sizeof(WAVEHDR));
        if (fade) {
            waveOutGetVolume(g_waveout, &g_se_saved_vol);
            if (g_se_saved_vol) {
                l = LOWORD(g_se_saved_vol);
                r = HIWORD(g_se_saved_vol);
                waveOutSetVolume(g_waveout, 0);
            }
        }
        if (waveOutWrite(g_waveout, &g_se_wavehdr, sizeof(WAVEHDR))) {
            if (fade && g_se_saved_vol)
                waveOutSetVolume(g_waveout, (r << 16) + l);
            waveOutUnprepareHeader(g_waveout, &g_se_wavehdr, sizeof(WAVEHDR));
            waveOutClose(g_waveout);
            return;
        }
        if (fade) {
            if (g_skip == 1 || (g_auto_skip == 1 && g_can_skip == 1)) {
                if (g_se_saved_vol)
                    waveOutSetVolume(g_waveout, (r << 16) + l);
            } else if (g_se_saved_vol) {
                for (i = 0; i < 32; i++) {
                    waveOutSetVolume(g_waveout, ((r * i / 32) << 16) + l * i / 32);
                    wait_ticks(3);
                }
                waveOutSetVolume(g_waveout, (r << 16) + l);
            }
        }
    }
    g_se_state = 1;
    g_se_loops = loops;
    g_se_param = param;
}
CTX(2, 1, se_stop)

// FUNCTION 0x401930
void se_stop(void)
{
    DWORD t0;

    if (g_se_state) {
        if (g_se_enabled == 1) {
            g_se_done = 0;
            se_wave_close();
            t0 = GetTickCount();
            while (!g_se_done) {
                pump_messages();
                if (abs(GetTickCount() - t0) > 2000 || !g_se_enabled)
                    break;
            }
        } else {
            se_wave_close();
        }
    }
}

// FUNCTION 0x4019A0
void se_wave_close(void)
{
    if (g_se_state) {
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
}

// FUNCTION 0x401A20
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
    g_se_size &= ~1;
}

// FUNCTION 0x401D00
void se_fade_in(WORD loops, WORD param)
{
    se_play_ex(loops, param, 1);
}
CTX(1, 3, op21_wait_ms)

// FUNCTION 0x401E60
DWORD *op21_wait_ms(DWORD *pc)
{
    DWORD ms;
    DWORD now;

    now = GetTickCount();
    ms = *pc++;
    if (ms == 0xFFFFFFFF) {
        g_op21_clock = now;
    } else {
        do {
            pump_messages();
            now = GetTickCount();
            if ((DWORD)abs(now - g_op21_clock) >= ms)
                break;
            if (g_skip == 1) {
                if (g_op21_clock > now - ms)
                    g_op21_clock = now - ms;
                break;
            }
        } while (1);
    }
    return pc;
}
