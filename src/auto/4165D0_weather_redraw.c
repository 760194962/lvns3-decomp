/* weather_redraw @ 0x4165D0 -- weather overlay on/off around blits */
extern char g_weather;
extern unsigned short g_weather_erase;
extern unsigned short g_weather_enable;
extern HANDLE g_weather_sem;
extern unsigned short g_weather_draw_only;
extern unsigned int g_weather_buf;

void weather_redraw(void)
{
    int v0;  // [bp-0x4]

    if (!g_weather_buf)
    {
        return;
    }
    else if (!g_weather)
    {
        return;
    }
    else if (!g_weather_enable)
    {
        if (g_weather == 3 || g_weather == 6)
            g_weather = 0;
        g_weather_erase = 0;
        g_weather_draw_only = 0;
        return;
    }
    else
    {
        WaitForSingleObject(g_weather_sem, 0xffffffff);
        switch (g_weather)
        {
        case 1: case 2: case 3:
            weather_rain_step();
            break;
        case 4: case 5: case 6:
            v0 = 0;
            goto LABEL_416653;
        case 7: case 8: case 9:
            v0 = 1;
LABEL_416653:
            weather_petals_step(v0);
            break;
        }
        ReleaseSemaphore(g_weather_sem, 1, NULL);
        return;
    }
}
