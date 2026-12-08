/* show_back @ 0x418BB0 -- bytecode 44 00 00: copy back to front at once */
typedef struct ustruct_3 {
    int field_0;
    unsigned int field_4;
    int field_8;
    unsigned int field_c;
} ustruct_3;

extern int g_front_buffer;
extern char g_weather;
extern unsigned short g_in_transition;
extern unsigned int g_back_buffer;
extern unsigned short g_weather_draw_only;

int show_back(void)
{
    unsigned int v2;  // eax
    unsigned int v0;  // [bp-0x8]

    v0 = g_back_buffer;
    g_in_transition = 1;
    buf_copy(g_front_buffer, v0);
    if (g_weather)
    {
        g_weather_draw_only = 1;
        g_weather = g_weather;
        weather_redraw();
    }
    v2 = (unsigned int)blit_back_to_front(NULL);
    g_in_transition = 0;
    return v2;
}
