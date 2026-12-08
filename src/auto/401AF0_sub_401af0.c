/* sub_401af0 @ 0x401AF0 */
extern void g_4250b4;
extern unsigned short g_43236c;
extern char g_434d44;
extern unsigned short g_434d46;
extern unsigned short g_43b65c;
extern unsigned short g_43bdfc;
extern unsigned short g_43be70;
extern unsigned int g_43be78;
extern unsigned short g_43c264;

int sub_401af0(void)
{
    unsigned int v2;  // ebp
    unsigned int v3;  // ebp
    unsigned int v4;  // ebp
    unsigned short v5;  // ax
    unsigned int v6;  // ebp
    unsigned int v7;  // eax
    unsigned int v8;  // eax
    unsigned int v9;  // eax
    unsigned int v0;  // [bp-0x18]

    if (g_43b65c != 1)
    {
        return v9;
    }
    else if (g_434d44 == 1)
    {
        if (g_43be70 == 1 || g_43c264 == 1 && g_43bdfc == 1)
            return (unsigned int)sub_401930();
        if (!g_434d46)
        {
            waveOutGetVolume(g_43be78, &g_4250b4);
            if (*(int *)&g_4250b4)
            {
                v2 = 31;
                do
                {
                    v3 = v2;
                    waveOutSetVolume(g_43be78, (v3 * (unsigned short)((unsigned int)(*(int *)&g_4250b4) >> 16) & 0xffffffe0) * 0x800 + (v3 * *(short *)&g_4250b4 >> 5));
                    wait_ticks(3);
                    v2 = v3 - 1;
                } while ((int)(v3 - 1) >= 0);
            }
            waveOutReset(g_43be78);
            if (!*(int *)&g_4250b4)
                return (unsigned int)sub_401930();
            waveOutSetVolume(g_43be78, *(int *)&g_4250b4);
            return (unsigned int)sub_401930();
        }
        else
        {
            sub_404180();
            v0 = g_43be78;
            g_434d44 = 3;
            waveOutGetVolume(v0, &g_4250b4);
            do
            {
                if (!g_434d44)
                    return v7;
                sub_4035d0();
                if (g_43be70 == 1)
                    return (unsigned int)sub_401930();
            } while (!((char)g_43236c & 48));
            waveOutGetVolume(g_43be78, &g_4250b4);
            if (*(int *)&g_4250b4)
            {
                v4 = 31;
                v5 = g_43be70;
                do
                {
                    v6 = v4;
                    if (!g_434d44 || v5 == 1)
                        break;
                    waveOutSetVolume(g_43be78, (v6 * (unsigned short)((unsigned int)(*(int *)&g_4250b4) >> 16) & 0xffffffe0) * 0x800 + (v6 * *(short *)&g_4250b4 >> 5));
                    wait_ticks(3);
                    v5 = g_43be70;
                    v4 = v6 - 1;
                } while ((int)(v6 - 1) >= 0);
            }
            waveOutReset(g_43be78);
            if (*(int *)&g_4250b4)
                waveOutSetVolume(g_43be78, *(int *)&g_4250b4);
            sub_401930();
            return sub_404180();
        }
        return (unsigned int)sub_401930();
    }
    else
    {
        return v8;
    }
}
