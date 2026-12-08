/* script_unload @ 0x402E50 -- if g_script_num != a0, free g_event_data and g_msg_data and set g_script_num = 0xFFFF (called by game_main) */
extern unsigned short g_script_num;
extern int g_event_data;
extern int g_msg_data;

void script_unload(unsigned short a0)
{
    if (g_script_num != a0)
    {
        handle_free(&g_event_data);
        handle_free(&g_msg_data);
        g_script_num = 0xffff;
    }
    return;
}
