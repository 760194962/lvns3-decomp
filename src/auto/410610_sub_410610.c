/* sub_410610 @ 0x410610 */
extern unsigned int g_434e11;

unsigned int sub_410610(void)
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
