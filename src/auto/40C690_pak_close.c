/* pak_close @ 0x40C690 -- free LVNS3DAT.PAK and LVNS3SCN.PAK index handles */
extern int g_scn_pak_index;
extern int g_dat_pak_index;

void pak_close(void)
{
    handle_free(&g_dat_pak_index);
    handle_free(&g_scn_pak_index);
    return;
}
