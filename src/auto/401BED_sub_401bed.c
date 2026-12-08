/* sub_401bed @ 0x401BED */
extern void g_4250b4;
extern unsigned short g_43236c;
extern char g_434d44;
extern unsigned short g_43be70;
extern HWAVEOUT g_43be78;

int sub_401bed(void)
{
    HWAVEOUT v2;  // eax
    unsigned int v3;  // ebp
    unsigned short v4;  // ax
    unsigned int v5;  // ebp
    unsigned int *v0;  // [bp+0x0]

    g_434d44 = 3;
    waveOutGetVolume(v2, v0);
    do
    {
        if (!g_434d44)
            goto LABEL_0x401cee;
        sub_4035d0();
        if (g_43be70 == 1)
            return (unsigned int)sub_401930();
    } while (!((char)g_43236c & 48));
    waveOutGetVolume(g_43be78, &g_4250b4);
    if (*(int *)&g_4250b4)
    {
        v3 = 31;
        v4 = g_43be70;
        do
        {
            v5 = v3;
            if (!g_434d44 || v4 == 1)
                break;
            waveOutSetVolume(g_43be78, (v5 * (unsigned short)((unsigned int)(*(int *)&g_4250b4) >> 16) & 0xffffffe0) * 0x800 + (v5 * *(short *)&g_4250b4 >> 5));
            wait_ticks(3);
            v4 = g_43be70;
            v3 = v5 - 1;
        } while ((int)(v5 - 1) >= 0);
    }
    waveOutReset(g_43be78);
    if (*(int *)&g_4250b4)
        waveOutSetVolume(g_43be78, *(int *)&g_4250b4);
    sub_401930();
    return sub_404180();
}
