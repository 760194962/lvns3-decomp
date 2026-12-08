/* se_wait_end @ 0x401AF0 -- bytecode A6: wait for finite SE (fading out on click) or 32-step waveOutSetVolume fade-out + stop if looping */
extern void g_se_saved_vol;
extern unsigned short g_input_flags;
extern char g_se_state;
extern unsigned short g_se_loops;
extern unsigned short g_se_enabled;
extern unsigned short g_can_skip;
extern unsigned short g_skip;
extern unsigned int g_waveout;
extern unsigned short g_auto_skip;

int se_wait_end(void)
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

    if (g_se_enabled != 1)
    {
        return v9;
    }
    else if (g_se_state == 1)
    {
        if (g_skip == 1 || g_auto_skip == 1 && g_can_skip == 1)
            return (unsigned int)se_stop();
        if (!g_se_loops)
        {
            waveOutGetVolume(g_waveout, &g_se_saved_vol);
            if (*(int *)&g_se_saved_vol)
            {
                v2 = 31;
                do
                {
                    v3 = v2;
                    waveOutSetVolume(g_waveout, (v3 * (unsigned short)((unsigned int)(*(int *)&g_se_saved_vol) >> 16) & 0xffffffe0) * 0x800 + (v3 * *(short *)&g_se_saved_vol >> 5));
                    wait_ticks(3);
                    v2 = v3 - 1;
                } while ((int)(v3 - 1) >= 0);
            }
            waveOutReset(g_waveout);
            if (!*(int *)&g_se_saved_vol)
                return (unsigned int)se_stop();
            waveOutSetVolume(g_waveout, *(int *)&g_se_saved_vol);
            return (unsigned int)se_stop();
        }
        else
        {
            input_clear();
            v0 = g_waveout;
            g_se_state = 3;
            waveOutGetVolume(v0, &g_se_saved_vol);
            do
            {
                if (!g_se_state)
                    return v7;
                pump_messages();
                if (g_skip == 1)
                    return (unsigned int)se_stop();
            } while (!((char)g_input_flags & 48));
            waveOutGetVolume(g_waveout, &g_se_saved_vol);
            if (*(int *)&g_se_saved_vol)
            {
                v4 = 31;
                v5 = g_skip;
                do
                {
                    v6 = v4;
                    if (!g_se_state || v5 == 1)
                        break;
                    waveOutSetVolume(g_waveout, (v6 * (unsigned short)((unsigned int)(*(int *)&g_se_saved_vol) >> 16) & 0xffffffe0) * 0x800 + (v6 * *(short *)&g_se_saved_vol >> 5));
                    wait_ticks(3);
                    v5 = g_skip;
                    v4 = v6 - 1;
                } while ((int)(v6 - 1) >= 0);
            }
            waveOutReset(g_waveout);
            if (*(int *)&g_se_saved_vol)
                waveOutSetVolume(g_waveout, *(int *)&g_se_saved_vol);
            se_stop();
            return input_clear();
        }
        return (unsigned int)se_stop();
    }
    else
    {
        return v8;
    }
}
