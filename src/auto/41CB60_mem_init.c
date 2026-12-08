/* mem_init @ 0x41CB60 -- clear 256-entry tracked GlobalAlloc table (g_mem_count, g_mem_table) */
extern unsigned short g_mem_count;
extern unsigned int g_mem_table[];
extern unsigned int g_430754[];
extern char g_430758;
extern char g_430768[];

unsigned int mem_init(void)
{
    unsigned int v1;  // esi
    unsigned int v2;  // esi
    unsigned int idx;  // eax

    v1 = 0;
    g_mem_count = 0;
    do
    {
        v2 = _INSERT(v1, 0, (unsigned short)v1 + 1);
        idx = (short)v1 * 28;
        *(unsigned int *)(idx + (char *)&g_mem_table[0]) = 0;
        *(unsigned int *)(idx + (char *)&g_430754[0]) = 0;
        memset(&(&g_430758)[idx], 32, 16);
        g_430768[idx] = 0;
        v1 = v2;
    } while ((short)v1 < 0x100);
    return 1;
}
