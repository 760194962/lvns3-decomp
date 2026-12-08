/* weather_stop @ 0x416570 -- stop active weather overlay and wait for its final erase pass */
extern char g_weather;
extern unsigned short g_weather_erase;
extern unsigned short g_weather_enable;
extern unsigned short g_weather_draw_only;

unsigned int weather_stop(void)
{
    unsigned short i;  // cx
    unsigned int v2;  // eax
    unsigned int v3;  // 4109

    i = g_weather_enable;
    v2 = 0;
    if (!g_weather_enable)
    {
        g_weather_erase = 0;
        g_weather_draw_only = 0;
        g_weather = 0;
        return 0;
    }
    v3 = g_weather;
    g_weather_erase = 1;
    if (!(char)v3)
        return 0;
    while (i)
    {
        v2 = pump_messages();
        i = g_weather_enable;
        if (!g_weather)
            return v2;
    }
    return v2;
}
