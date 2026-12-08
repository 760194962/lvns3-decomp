/* pal_copy_range @ 0x403A20 -- copy a3 PALETTEENTRY entries starting at index a2 from a1 to a0 with peFlags = 1 */
unsigned int pal_copy_range(unsigned int a0, unsigned int a1, unsigned int a2, int a3)
{
    int v0;  // esi
    char *iter;  // ecx
    char *v2;  // edi
    int i;  // esi
    char *v4;  // edi
    int v5;  // esi
    unsigned int v6;  // eax

    v0 = a3;
    if (v0 <= 0)
        return v6;
    iter = a0 + a2 * 4;
    v2 = a1 + a2 * 4;
    do
    {
        i = v0;
        iter += 4;
        v4 = v2 + 4;
        v5 = i - 1;
        *(iter - 4) = *v2;
        *(iter - 3) = *(v4 - 3);
        *(iter - 2) = *(v4 - 2);
        *(v4 - 1) = 1;
        *(iter - 1) = 1;
        v0 = v5;
        v2 = v4;
    } while (i != 1);
    return 1;
}
