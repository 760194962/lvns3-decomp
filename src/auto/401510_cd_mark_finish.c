/* cd_mark_finish @ 0x401510 -- state 2: current track will not loop again */
extern unsigned int g_434880;

void cd_mark_finish(void)
{
    g_434880 = 2;
    return;
}
