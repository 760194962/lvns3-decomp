/* se_unload @ 0x401A90 -- bytecode A1: stop SE if playing, free g_se_buf, clear g_se_size and set g_se_current = 0xFF */
extern char g_se_current;
extern char g_se_state;
extern unsigned int g_se_buf;
extern unsigned int g_se_size;

void se_unload(void)
{
    if (g_se_state)
        se_stop();
    if (g_se_buf)
    {
        handle_free(&g_se_buf);
        g_se_size = 0;
    }
    g_se_state = 0;
    g_se_current = 0xff;
    return;
}
