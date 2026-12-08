/* se_play_ex @ 0x4016D0 -- play loaded 22050 Hz 16-bit mono PCM via waveOutOpen/waveOutWrite (loops a0, optional 32-step fade-in via waveOutSetVolume) */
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

typedef struct WAVEFORMATEX {
    unsigned short wFormatTag;
    unsigned short nChannels;
    unsigned int nSamplesPerSec;
    unsigned int nAvgBytesPerSec;
    unsigned short nBlockAlign;
    unsigned short wBitsPerSample;
    unsigned short cbSize;
} WAVEFORMATEX;

extern void g_se_saved_vol;
extern struct_g_432370 g_se_wavefmt;
extern unsigned short g_432372;
extern unsigned int g_432374;
extern unsigned int g_432378;
extern unsigned short g_43237c;
extern unsigned short g_43237e;
extern unsigned short g_432380;
extern UIntPtr g_hwnd;
extern char g_se_current;
extern char g_se_state;
extern unsigned short g_se_loops;
extern unsigned short g_se_param;
extern unsigned short g_se_enabled;
extern unsigned short g_can_skip;
extern unsigned short g_skip;
extern HWAVEOUT g_waveout;
extern unsigned short g_auto_skip;
extern int g_se_buf;
extern unsigned int g_se_size;
extern struct_g_43ca10 g_se_wavehdr;
extern unsigned int g_43ca14;
extern unsigned int g_43ca18;
extern unsigned int g_43ca20;
extern unsigned int g_43ca24;
extern unsigned int g_43ca28;
extern unsigned int g_43ca2c;

void se_play_ex(unsigned short a0, unsigned short a1)
{
    unsigned int v2;  // ebp
    unsigned int v3;  // ebx
    unsigned int i;  // edi
    unsigned int v5;  // edi
    unsigned int v0;  // [bp-0x4]
    unsigned int v1;  // [bp+0xc]

    *(unsigned int *)&g_se_saved_vol = 0;
    if (g_se_current == 0xff)
        return;
    if (g_se_state)
        se_stop();
    if (g_se_enabled == 1)
    {
        g_se_wavehdr.lpData = mem_wire(g_se_buf);
        g_43ca20 = 12;
        g_43ca14 = g_se_size;
        g_43ca18 = g_se_size;
        if (a0)
            g_43ca24 = a0;
        else
            g_43ca24 = 0xffffffff;
        g_se_wavefmt.wFormatTag = 1;
        g_43ca28 = 0;
        g_432372 = 1;
        g_43ca2c = 0;
        g_432374 = 22050;
        g_432380 = 0;
        g_432378 = 44100;
        g_43237c = 2;
        g_43237e = 16;
        if (waveOutOpen(&g_waveout, 0, &g_se_wavefmt.wFormatTag, g_hwnd, NULL, CALLBACK_WINDOW))
            return;
        waveOutPrepareHeader(g_waveout, &g_se_wavehdr.lpData, 32);
        if (v1 && !(waveOutGetVolume(g_waveout, &g_se_saved_vol), !*(int *)&g_se_saved_vol))
        {
            v2 = *(short *)&g_se_saved_vol;
            v3 = (unsigned short)((unsigned int)(*(int *)&g_se_saved_vol) >> 16);
            waveOutSetVolume(g_waveout, 0);
        }
        else
        {
            v3 = v0;
            v2 = v0;
        }
        if (waveOutWrite(g_waveout, &g_se_wavehdr.lpData, 32))
        {
            if (v1 && *(int *)&g_se_saved_vol)
                waveOutSetVolume(g_waveout, v3 * 0x10000 + v2);
            waveOutUnprepareHeader(g_waveout, &g_se_wavehdr.lpData, 32);
            waveOutClose(g_waveout);
            return;
        }
        else if (v1)
        {
            if (g_skip != 1 && (g_auto_skip != 1 || g_can_skip != 1))
            {
                if (*(int *)&g_se_saved_vol)
                {
                    i = 0;
                    do
                    {
                        v5 = i + 1;
                        waveOutSetVolume(g_waveout, (i * v3 & 0xffffffe0) * 0x800 + (i * v2 >> 5));
                        wait_ticks(3);
                        i = v5;
                    } while ((int)i < 32);
LABEL_4018f2:
                    waveOutSetVolume(g_waveout, v3 * 0x10000 + v2);
                }
            }
            else
            {
                if (*(int *)&g_se_saved_vol)
                    goto LABEL_4018f2;
            }
        }
    }
    g_se_state = 1;
    g_se_loops = a0;
    g_se_param = a1;
    return;
}
