/* cd_mark_finish @ 0x401510 -- state 2: current track will not loop again */
extern unsigned int g_cd_state;

void cd_mark_finish(void)
{
    g_cd_state = 2;
    return;
}
