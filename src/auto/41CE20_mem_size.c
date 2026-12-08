/* mem_size @ 0x41CE20 -- look up tracked allocation byte size by HGLOBAL in g_mem_table (0 if missing) */
extern unsigned short g_mem_count;
extern unsigned int g_mem_table[];
extern unsigned int g_430754[];

unsigned int mem_size(unsigned int i)
{
    unsigned short v0;  // si

    v0 = 0;
    if ((short)g_mem_count <= 0)
        return 0;
    while (g_mem_table[7 * v0] != i)
    {
        v0 += 1;
        if (v0 >= g_mem_count)
            return 0;
    }
    return g_430754[7 * v0];
}
