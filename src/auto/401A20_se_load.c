/* se_load @ 0x401A20 -- load TH_VD%02d.P16 into the sound-effect buffer */
extern char g_se_current;
extern char g_se_state;
extern unsigned int g_se_buf;
extern unsigned int g_se_size;

void se_load(char a0)
{
    char v0;  // [bp-0x40]

    if (g_se_state)
        se_stop();
    if (g_se_current != 0xff)
        se_unload();
    g_se_current = a0;
    str_format(&v0, "TH_VD%02d.P16", a0);
    g_se_buf = pak_load(&v0, &g_se_size, 0);
    g_se_size = g_se_size & 0xfffffffe;
    return;
}
