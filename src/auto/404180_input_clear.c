/* input_clear @ 0x404180 -- clear latched input bitmask g_input_flags = 0 */
extern unsigned short g_input_flags;

void input_clear(void)
{
    g_input_flags = 0;
    return;
}
