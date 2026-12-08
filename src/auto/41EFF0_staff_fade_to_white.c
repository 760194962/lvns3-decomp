/* staff_fade_to_white @ 0x41EFF0 -- fade palette 0x00-0xE3 from normal to white over a0 x 800 ms via pal_scale, keeping text palette 0xE4-0xEB intact */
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

int staff_fade_to_white(short a0)
{
    unsigned int v2;  // ebx
    unsigned int i;  // edi
    unsigned int v4;  // ebp
    unsigned int v5;  // eax
    unsigned int v6;  // esi
    unsigned int v7;  // eax
    unsigned int v8;  // eax
    unsigned int v0;  // [bp-0x8]
    unsigned int count;  // [bp-0x4]

    if (g_disp_state == 2)
        return v8;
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
        count = GetTickCount();
        do
        {
            v5 = GetTickCount() - count;
            if ((int)v4 < (int)v5)
            {
                v5 = v4;
                i = 0;
            }
            v6 = (int)(v5 * g_pal_steps) / (int)v4;
            if (v0 != v6 || !i)
            {
                if (v2)
                {
                    g_weather_draw_only = 1;
                    g_weather = v2;
                    weather_redraw();
                    pal_scale(g_pal_steps, v6);
                    g_weather = v2;
                    g_weather_erase = 1;
                    weather_redraw();
                }
                else
                {
                    pal_scale(g_pal_steps, v6);
                }
            }
            v0 = v6;
            v7 = pump_messages();
        } while (i);
        if (v2)
        {
            g_weather_draw_only = 1;
            g_weather = v2;
            v7 = (unsigned int)weather_redraw();
        }
        g_in_transition = 0;
    }
    else
    {
        v7 = (unsigned int)pal_scale(0, g_pal_steps);
    }
    g_disp_state = 2;
    return v7;
}
