/* name_load_default @ 0x41FC10 -- decode 6 big-endian glyph codes from default hero name table g_default_names[idx] (0x0102 -> 0xFFFF) */
extern unsigned int g_default_names[];

unsigned int name_load_default(unsigned short *a0, unsigned int idx)
{
    unsigned short *iter;  // edx
    int v1;  // ecx
    char *v2;  // edi
    unsigned int v3;  // eax

    iter = a0;
    v1 = 0;
    do
    {
        v2 = g_default_names[idx] + v1;
        v3 = *v2 * 0x100 + v2[1];
        if (v3 == 258)
            v3 = 0xffff;
        *iter = v3;
        iter += 1;
        v1 += 2;
    } while (v1 < 12);
    return v3;
}
