/* CD music (0x401000-0x401610).
 *
 * Hand-cleaned from src/auto/. Behaviour notes: docs/cd-music.md.
 * Music numbers in scripts are not CD tracks: see cd_play().
 */
#include <windows.h>
#include <mmsystem.h>

extern HWND  g_hwnd;                  /* 0x432384 main window, also the MCI callback */
extern UINT  g_cd_device;             /* 0x43C630 MCI device id */
extern DWORD g_cd_status;             /* 0x432360 4 = device opened */
extern WORD  g_cd_present;            /* 0x43C648 CD audio enabled */
extern WORD  g_cd_loop;               /* 0x432352 current track loops */
extern DWORD g_cd_state;              /* 0x434880 0 stopped, 1 playing, 2 finish */
extern BYTE  g_cd_current;            /* 0x434D42 music number, 0xFF = none */
extern BYTE  g_cd_previous;           /* 0x4324F8 last number stopped */
extern WORD  g_cd_holdoff;            /* 0x43C634 ticks before cd_poll_loop may act */
extern const BYTE g_music_to_track[]; /* 0x428540 */

void wait_ticks(int n);               /* 0x403FA0: n x 10 ms */
void cd_stop(void);
void cd_play(BYTE n, int loop);
extern const char s_cd_error[], s_cd_in_use[], s_title[];   /* 0x4250B8, 0x4250BC, 0x4250C0 */

/* 0x401000: open "cdaudio", time format TMSF. quiet = 0 shows an error box on failure. */
void cd_open(int quiet)
{
    MCI_OPEN_PARMSA open;
    MCI_SET_PARMS set;
    MCIERROR err;
    char msg[256];

    auxGetNumDevs();
    if (!quiet)
        g_cd_current = 0xFF;
    g_cd_status = 4;
    g_cd_state = 0;
    g_cd_loop = 1;
    open.dwCallback = (DWORD_PTR)g_hwnd;
    open.lpstrDeviceType = "cdaudio";
    err = mciSendCommandA(0, MCI_OPEN, MCI_OPEN_TYPE | MCI_OPEN_SHAREABLE, (DWORD_PTR)&open);
    if (err) {
        g_cd_device = 0;
        g_cd_status = 0;
        if (quiet)
            return;
        /* messages at 0x4250B8 / 0x4250BC, title at 0x4250C0 */
        if (err != MCIERR_DEVICE_OPEN /* 265 */ && err != 291)
            wsprintfA(msg, s_cd_error);
        else
            wsprintfA(msg, "%s%s", s_cd_error, s_cd_in_use);
        ShowCursor(TRUE);
        MessageBoxA(g_hwnd, msg, s_title, MB_ICONSTOP);
        ShowCursor(FALSE);
        return;
    }
    g_cd_device = open.wDeviceID;
    set.dwCallback = (DWORD_PTR)g_hwnd;
    set.dwTimeFormat = MCI_FORMAT_TMSF;
    mciSendCommandA(g_cd_device, MCI_SET, MCI_SET_TIME_FORMAT, (DWORD_PTR)&set);
}

/* 0x401140: stop and close */
void cd_close(void)
{
    MCI_GENERIC_PARMS p;
    if (g_cd_status == 4) {
        p.dwCallback = (DWORD_PTR)g_hwnd;
        mciSendCommandA(g_cd_device, MCI_STOP, MCI_NOTIFY, (DWORD_PTR)&p);
        mciSendCommandA(g_cd_device, MCI_CLOSE, MCI_NOTIFY, (DWORD_PTR)&p);
    }
}

/* 0x401190: called from the timer. Restarts a looping track once the drive has stopped. */
void cd_poll_loop(void)
{
    MCI_STATUS_PARMS st;

    if (!g_cd_present || g_cd_status != 4 || g_cd_current == 0xFF ||
        g_cd_loop != 1 || g_cd_state != 1 || g_cd_holdoff)
        return;
    st.dwCallback = (DWORD_PTR)g_hwnd;
    st.dwItem = MCI_STATUS_MODE;
    mciSendCommandA(g_cd_device, MCI_STATUS, MCI_STATUS_ITEM, (DWORD_PTR)&st);
    if (st.dwReturn == MCI_MODE_STOP) {
        BYTE n = g_cd_current;
        cd_stop();
        cd_play(n, 1);
    }
    g_cd_holdoff = 10;
}

/* 0x401230: play music n. The CD track is g_music_to_track[n] + 2 (track 1 is data).
 * A looping track is played to 2 s 37 frames before its MCI length. */
void cd_play(BYTE n, int loop)
{
    MCI_SET_PARMS set;
    MCI_SEEK_PARMS seek;
    MCI_STATUS_PARMS st;
    MCI_PLAY_PARMS play;
    BYTE track, min, sec, frm;

    if (n == 0xFF)
        return;
    if (n == g_cd_current && g_cd_state == 1)
        return;
    if (!g_cd_present) {                       /* no CD audio: just remember */
        g_cd_loop = 1;  g_cd_current = n;  g_cd_state = 1;
        return;
    }
    if (g_cd_status == 0)
        cd_open(1);
    if (g_cd_status != 4) {
        g_cd_loop = 1;  g_cd_current = n;  g_cd_state = 1;
        return;
    }
    if (g_cd_state == 1)
        cd_stop();
    g_cd_current = n;

    track = g_music_to_track[n] + 1;           /* 0x4012ED */

    set.dwCallback = (DWORD_PTR)g_hwnd;
    set.dwTimeFormat = MCI_FORMAT_TMSF;
    mciSendCommandA(g_cd_device, MCI_SET, MCI_SET_TIME_FORMAT, (DWORD_PTR)&set);
    seek.dwCallback = (DWORD_PTR)g_hwnd;
    seek.dwTo = track + 1;                     /* TMSF: track only */
    mciSendCommandA(g_cd_device, MCI_SEEK, MCI_TO, (DWORD_PTR)&seek);

    set.dwTimeFormat = MCI_FORMAT_MSF;
    mciSendCommandA(g_cd_device, MCI_SET, MCI_SET_TIME_FORMAT, (DWORD_PTR)&set);
    st.dwCallback = (DWORD_PTR)g_hwnd;
    st.dwItem = MCI_STATUS_LENGTH;
    st.dwTrack = track + 1;
    mciSendCommandA(g_cd_device, MCI_STATUS, MCI_STATUS_ITEM | MCI_TRACK, (DWORD_PTR)&st);

    track += 1;                                /* 0x401392: the track actually played */
    min = MCI_MSF_MINUTE(st.dwReturn);
    sec = MCI_MSF_SECOND(st.dwReturn);
    frm = MCI_MSF_FRAME(st.dwReturn);
    if (loop) {                                /* end 2 s 37 frames early */
        if (sec >= 2) sec -= 2;
        else if (min) { sec += 58; min--; }
        if (frm >= 37) frm -= 37;
        else if (sec) { sec--; frm += 37; }
        else if (min) { sec += 59; min--; frm += 37; }
    }

    set.dwTimeFormat = MCI_FORMAT_TMSF;
    mciSendCommandA(g_cd_device, MCI_SET, MCI_SET_TIME_FORMAT, (DWORD_PTR)&set);
    play.dwCallback = (DWORD_PTR)g_hwnd;
    play.dwFrom = track;
    play.dwTo = MCI_MAKE_TMSF(track, min, sec, frm);
    if (mciSendCommandA(g_cd_device, MCI_PLAY, MCI_NOTIFY | MCI_FROM | MCI_TO, (DWORD_PTR)&play) == 0)
        g_cd_state = 1;
    g_cd_holdoff = 10;
    g_cd_loop = (WORD)loop;
}

/* 0x401490 */
void cd_stop(void)
{
    MCI_GENERIC_PARMS p;

    if (!g_cd_state)
        return;
    if (g_cd_status == 4 && g_cd_present) {
        p.dwCallback = (DWORD_PTR)g_hwnd;
        mciSendCommandA(g_cd_device, MCI_STOP, MCI_NOTIFY, (DWORD_PTR)&p);
    }
    g_cd_state = 0;
    g_cd_previous = g_cd_current;
    g_cd_current = 0xFF;
}

/* 0x401510: the current track will end at its loop point instead of looping */
void cd_mark_finish(void)
{
    g_cd_state = 2;
}

/* 0x401520: fade out over 32 steps of 30 ms using the aux (CD) volume, then stop */
void cd_fade_out(void)
{
    AUXCAPSA caps;
    DWORD vol;
    int i;

    if (!g_cd_state)
        return;
    if (g_cd_status != 4 || !g_cd_present || g_cd_current == 0xFF) {
        cd_stop();
        return;
    }
    auxGetDevCapsA(0, &caps, sizeof caps);
    if (!(caps.dwSupport & AUXCAPS_VOLUME) || !(caps.dwSupport & AUXCAPS_LRVOLUME)) {
        cd_stop();
        return;
    }
    auxGetVolume(0, &vol);
    for (i = 31; i >= 0; i--) {
        DWORD l = LOWORD(vol), r = HIWORD(vol);
        auxSetVolume(0, ((r * i) & ~31u) << 11 | (l * i) >> 5);   /* x i/32 per channel */
        wait_ticks(3);
    }
    cd_stop();
    auxSetVolume(0, vol);
}

/* 0x401610: wait for a one-shot track to finish (polled every 600 ms), then stop */
void cd_wait_end(void)
{
    MCI_STATUS_PARMS st;

    if (g_cd_state != 1)
        return;
    if (g_cd_status == 4 && g_cd_present == 1 && g_cd_current != 0xFF && g_cd_loop == 0) {
        for (;;) {
            st.dwCallback = (DWORD_PTR)g_hwnd;
            st.dwItem = MCI_STATUS_MODE;
            mciSendCommandA(g_cd_device, MCI_STATUS, MCI_STATUS_ITEM, (DWORD_PTR)&st);
            if (st.dwReturn == MCI_MODE_STOP)
                break;
            wait_ticks(60);
        }
    }
    cd_stop();
}
