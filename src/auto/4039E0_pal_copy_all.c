/* pal_copy_all @ 0x4039E0 -- copy all 236 PALETTEENTRY entries from a1 to a0 with peFlags = PC_RESERVED (1) */
unsigned int pal_copy_all(char *iter, char *a1)
{
    unsigned int v0;  // eax
    unsigned int i;  // eax
    char *v2;  // ecx
    unsigned int v3;  // eax

    v0 = 236;
    do
    {
        i = v0;
        iter += 4;
        v2 = a1 + 4;
        v3 = i - 1;
        *(iter - 4) = *a1;
        *(iter - 3) = *(v2 - 3);
        *(iter - 2) = *(v2 - 2);
        *(v2 - 1) = 1;
        *(iter - 1) = 1;
        a1 = v2;
        v0 = v3;
    } while (i != 1);
    return i - 1;
}
