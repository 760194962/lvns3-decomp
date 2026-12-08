/* pal_set_entry @ 0x40E770 -- set PALETTEENTRY (r, g, b, flags=1) at pointer a0 */
void pal_set_entry(char *a0, char a1, char a2, char a3)
{
    *a0 = a1;
    a0[1] = a2;
    a0[3] = 1;
    a0[2] = a3;
    return;
}
