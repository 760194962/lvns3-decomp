/* sub_401af0 @ 0x401AF0 */
extern void g_4250b4;
extern char g_434d44;
extern unsigned short g_434d46;
extern unsigned short g_43b65c;
extern unsigned short g_43bdfc;
extern unsigned short g_43be70;
extern HWAVEOUT g_43be78;
extern unsigned short g_43c264;

void sub_401af0(void)
{
    unsigned int v1;  // ebp
    unsigned int v2;  // ebp

    if (g_43b65c != 1)
    {
        return;
    }
    else if (g_434d44 == 1)
    {
        if (g_43be70 != 1 && (g_43c264 != 1 || g_43bdfc != 1))
        {
            if (!g_434d46)
            {
                waveOutGetVolume(g_43be78, &g_4250b4);
                if (*(int *)&g_4250b4)
                {
                    v1 = 31;
                    do
                    {
                        v2 = v1;
                        waveOutSetVolume(g_43be78, (v2 * (unsigned short)((unsigned int)(*(int *)&g_4250b4) >> 16) & 0xffffffe0) * 0x800 + (v2 * *(short *)&g_4250b4 >> 5));
                        wait_ticks(3);
                        v1 = v2 - 1;
                    } while ((int)(v2 - 1) >= 0);
                }
                waveOutReset(g_43be78);
                if (*(int *)&g_4250b4)
                    waveOutSetVolume(g_43be78, *(int *)&g_4250b4);
                sub_401930();
                return;
            }
            else
            {
                sub_404180();
                sub_401bed(&g_4250b4);
                return;
            }
        }
        sub_401930();
        return;
    }
    else
    {
        return;
    }
}
