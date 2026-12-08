/* pal_load_saved @ 0x40FC00 -- bytecode 75: copy saved palette (g_pal_saved) back into current palette (g_pal_cur) */
extern char g_pal_cur;
extern char g_pal_saved;

void pal_load_saved(void)
{
    pal_copy_all(&g_pal_cur, &g_pal_saved);
    return;
}
