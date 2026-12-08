/* pal_save @ 0x40FBE0 -- bytecode 74 / out 32: save current palette (g_pal_cur) to backup (g_pal_saved) */
extern char g_pal_cur;
extern char g_pal_saved;

void pal_save(void)
{
    pal_copy_all(&g_pal_saved, &g_pal_cur);
    return;
}
