/* game_shutdown @ 0x403150 -- KillTimer, free font/bg/script/SE/weather/chr_pal handles, CloseHandle(g_weather_sem), pak_close, cd_close */
extern HWND g_hwnd;
extern int g_event_data;
extern HANDLE g_weather_sem;
extern int g_bg_buf;
extern int g_font;
extern int g_msg_data;
extern int g_se_buf;
extern int g_chr_pal;
extern int g_43c64c;
extern int g_weather_buf;

void game_shutdown(void)
{
    KillTimer(g_hwnd, 0x1);
    handle_free(&g_font);
    handle_free(&g_bg_buf);
    handle_free(&g_event_data);
    handle_free(&g_msg_data);
    handle_free(&g_se_buf);
    handle_free(&g_43c64c);
    CloseHandle(g_weather_sem);
    handle_free(&g_weather_buf);
    handle_free(&g_chr_pal);
    pak_close();
    cd_close();
    mem_free_all();
    return;
}
