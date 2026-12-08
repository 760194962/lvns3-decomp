/* se_fade_out @ 0x401D20 -- bytecode A8: set g_se_loops = 0 and call se_wait_end to fade out and stop SE */
extern unsigned short g_se_loops;

int se_fade_out(void)
{
    g_se_loops = 0;
    return se_wait_end();
}
