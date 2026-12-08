/* se_stop @ 0x401930 -- bytecode A3: stop playing SE (se_wave_close, then pump_messages until MM_WOM_DONE sets g_se_done or 2000 ms timeout) */
extern char g_se_state;
extern char g_se_done;
extern unsigned short g_se_enabled;

void se_stop(void)
{
    unsigned int count;  // eax
    char i;  // cl
    unsigned int count1;  // eax

    if (!g_se_state)
    {
        return;
    }
    else if (g_se_enabled == 1)
    {
        g_se_done = 0;
        se_wave_close();
        count = GetTickCount();
        i = g_se_done;
        while (!i)
        {
            pump_messages();
            count1 = GetTickCount();
            i = g_se_done;
            if ((int)((count1 - count ^ (int)(count1 - count) >> 31) - ((int)(count1 - count) >> 31)) > 2000)
            {
                return;
            }
            else if (!g_se_enabled)
            {
                return;
            }
        }
        return;
    }
    else
    {
        se_wave_close();
        return;
    }
}
