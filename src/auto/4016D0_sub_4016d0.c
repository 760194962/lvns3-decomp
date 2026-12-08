/* sub_4016d0 @ 0x4016D0 */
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

extern void g_4250b4;
extern struct_g_432370 g_432370;
extern unsigned short g_432372;
extern unsigned int g_432374;
extern unsigned int g_432378;
extern unsigned short g_43237c;
extern unsigned short g_43237e;
extern unsigned short g_432380;
extern UIntPtr g_432384;
extern char g_434d43;
extern char g_434d44;
extern unsigned short g_434d46;
extern unsigned short g_434d48;
extern unsigned short g_43b65c;
extern unsigned short g_43bdfc;
extern unsigned short g_43be70;
extern HWAVEOUT g_43be78;
extern unsigned short g_43c264;
extern int g_43c620;
extern unsigned int g_43c644;
extern struct_g_43ca10 g_43ca10;
extern unsigned int g_43ca14;
extern unsigned int g_43ca18;
extern unsigned int g_43ca20;
extern unsigned int g_43ca24;
extern unsigned int g_43ca28;
extern unsigned int g_43ca2c;

void sub_4016d0(unsigned short a0, unsigned short a1)
{
    unsigned int v2;  // ebp
    unsigned int v3;  // ebx
    unsigned int i;  // edi
    unsigned int v5;  // edi
    unsigned int v0;  // [bp-0x4]
    unsigned int v1;  // [bp+0xc]

    *(unsigned int *)&g_4250b4 = 0;
    if (g_434d43 == 0xff)
        return;
    if (g_434d44)
        sub_401930();
    if (g_43b65c == 1)
    {
        g_43ca10.lpData = sub_41cdc0(g_43c620);
        g_43ca20 = 12;
        g_43ca14 = g_43c644;
        g_43ca18 = g_43c644;
        if (a0)
            g_43ca24 = a0;
        else
            g_43ca24 = 0xffffffff;
        g_432370.wFormatTag = 1;
        g_43ca28 = 0;
        g_432372 = 1;
        g_43ca2c = 0;
        g_432374 = 22050;
        g_432380 = 0;
        g_432378 = 44100;
        g_43237c = 2;
        g_43237e = 16;
        if (waveOutOpen(&g_43be78, 0, &g_432370.wFormatTag, g_432384, NULL, CALLBACK_WINDOW))
            return;
        waveOutPrepareHeader(g_43be78, &g_43ca10.lpData, 32);
        if (v1 && !(waveOutGetVolume(g_43be78, &g_4250b4), !*(int *)&g_4250b4))
        {
            v2 = *(short *)&g_4250b4;
            v3 = (unsigned short)((unsigned int)(*(int *)&g_4250b4) >> 16);
            waveOutSetVolume(g_43be78, 0);
        }
        else
        {
            v3 = v0;
            v2 = v0;
        }
        if (waveOutWrite(g_43be78, &g_43ca10.lpData, 32))
        {
            if (v1 && *(int *)&g_4250b4)
                waveOutSetVolume(g_43be78, v3 * 0x10000 + v2);
            waveOutUnprepareHeader(g_43be78, &g_43ca10.lpData, 32);
            waveOutClose(g_43be78);
            return;
        }
        else if (v1)
        {
            if (g_43be70 != 1 && (g_43c264 != 1 || g_43bdfc != 1))
            {
                if (*(int *)&g_4250b4)
                {
                    i = 0;
                    do
                    {
                        v5 = i + 1;
                        waveOutSetVolume(g_43be78, (i * v3 & 0xffffffe0) * 0x800 + (i * v2 >> 5));
                        wait_ticks(3);
                        i = v5;
                    } while ((int)i < 32);
LABEL_4018f2:
                    waveOutSetVolume(g_43be78, v3 * 0x10000 + v2);
                }
            }
            else
            {
                if (*(int *)&g_4250b4)
                    goto LABEL_4018f2;
            }
        }
    }
    g_434d44 = 1;
    g_434d46 = a0;
    g_434d48 = a1;
    return;
}
