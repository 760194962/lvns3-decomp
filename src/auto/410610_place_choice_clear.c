/* place_choice_clear @ 0x410610 -- bytecode 2C: clear 12-entry where-to-go choice table (vars 0xB1..0xC8) */
extern unsigned int g_434e11;

unsigned int place_choice_clear(void)
{
    unsigned int *iter;  // edi
    unsigned int v2;  // ecx

    iter = &g_434e11;
    for (v2 = 6; v2; iter += 1)
    {
        v2 -= 1;
        *iter = 0;
    }
    return 0;
}
