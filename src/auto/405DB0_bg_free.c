/* bg_free @ 0x405DB0 -- bytecode 3E: free cached raw background handle g_bg_buf (BACK GRP) and set g_bg_stored = 0xFF */
extern char g_bg_stored;
extern int g_bg_buf;

void bg_free(void)
{
    handle_free(&g_bg_buf);
    g_bg_stored = 0xff;
    return;
}
