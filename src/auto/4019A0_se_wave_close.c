/* se_wave_close @ 0x4019A0 -- low-level waveOutReset, restore g_se_saved_vol, waveOutUnprepareHeader, waveOutClose, mem_unwire(g_se_buf) */
typedef struct WAVEHDR {
    PSTR lpData;
    unsigned int dwBufferLength;
    unsigned int dwBytesRecorded;
    UIntPtr dwUser;
    unsigned int dwFlags;
    unsigned int dwLoops;
    struct WAVEHDR *lpNext;
    UIntPtr reserved;
} WAVEHDR;

extern unsigned int g_se_saved_vol;
extern char g_se_state;
extern unsigned short g_se_enabled;
extern HWAVEOUT g_waveout;
extern int g_se_buf;
extern struct_g_43ca10 g_se_wavehdr;

void se_wave_close(void)
{
    if (!g_se_state)
        return;
    if (g_se_enabled == 1)
    {
        waveOutReset(g_waveout);
        if (g_se_saved_vol)
            waveOutSetVolume(g_waveout, g_se_saved_vol);
        waveOutUnprepareHeader(g_waveout, &g_se_wavehdr.lpData, 32);
        waveOutClose(g_waveout);
        mem_unwire(g_se_buf);
    }
    g_se_state = 0;
    return;
}
