/* pal_fade_from_white @ 0x40F830 -- bytecode 78: fade palette from white to normal over n x 800 ms */
extern char g_weather;
extern char g_disp_state;
extern unsigned short g_bpp;
extern unsigned short g_in_transition;
extern unsigned short g_weather_erase;
extern unsigned short g_can_skip;
extern unsigned short g_skip;
extern unsigned short g_auto_skip;
extern unsigned short g_pal_steps;
extern unsigned short g_weather_draw_only;

void pal_fade_from_white(short a0)
{
    unsigned int v2;  // ebx
    unsigned int i;  // esi
    unsigned int v4;  // edi
    unsigned int v5;  // eax
    unsigned int v6;  // ebp
    unsigned int v0;  // [bp-0x8]
    unsigned int count;  // [bp-0x4]

    if (g_disp_state == 1)
        return;
    if (g_skip != 1 && a0 && (g_auto_skip != 1 || g_can_skip != 1))
    {
        if (g_bpp > 8)
        {
            g_in_transition = 1;
            v2 = g_weather;
            if (g_weather)
            {
                g_weather_erase = 1;
                weather_redraw();
            }
        }
        else
        {
            v2 = 0;
        }
        i = 1;
        v0 = 0;
        v4 = a0 * 800;
        *(unsigned short *)&v0 = g_pal_steps;
        count = GetTickCount();
        do
        {
            v5 = GetTickCount() - count;
            if (g_skip)
                v5 = v4;
            if ((int)v4 <= (int)v5)
            {
                v5 = v4;
                i = 0;
            }
            v6 = (int)(g_pal_steps * (v4 - v5)) / (int)v4;
            if (v0 != v6 || !i)
            {
                if (v2)
                {
                    g_weather_draw_only = 1;
                    g_weather = v2;
                    weather_redraw();
                    pal_scale_all(g_pal_steps, v6);
                    g_weather = v2;
                    g_weather_erase = 1;
                    weather_redraw();
                }
                else
                {
                    pal_scale_all(g_pal_steps, v6);
                }
            }
            v0 = v6;
            pump_messages();
        } while (i);
        if (v2)
        {
            g_weather_draw_only = 1;
            g_weather = v2;
            weather_redraw();
        }
        g_in_transition = 0;
    }
    else
    {
        pal_restore();
    }
    g_disp_state = 1;
    return;
}
