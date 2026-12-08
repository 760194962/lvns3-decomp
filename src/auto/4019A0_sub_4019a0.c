/* sub_4019a0 @ 0x4019A0 */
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

extern unsigned int g_4250b4;
extern char g_434d44;
extern unsigned short g_43b65c;
extern HWAVEOUT g_43be78;
extern int g_43c620;
extern struct_g_43ca10 g_43ca10;

void sub_4019a0(void)
{
    if (!g_434d44)
        return;
    if (g_43b65c == 1)
    {
        waveOutReset(g_43be78);
        if (g_4250b4)
            waveOutSetVolume(g_43be78, g_4250b4);
        waveOutUnprepareHeader(g_43be78, &g_43ca10.lpData, 32);
        waveOutClose(g_43be78);
        sub_41cde0(g_43c620);
    }
    g_434d44 = 0;
    return;
}
