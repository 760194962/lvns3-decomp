/* mem_free_all @ 0x41CE70 -- free all remaining tracked allocations in g_mem_table (called on exit from WinMain) */
extern unsigned short g_mem_count;
extern HGLOBAL g_mem_table[];
extern unsigned int g_430754[];
extern char g_430758;

unsigned int mem_free_all(void)
{
    unsigned int v1;  // edi
    unsigned int v2;  // edi
    unsigned int v3;  // eax
    unsigned int idx;  // ebp

    v1 = 0;
    if ((short)g_mem_count <= 0)
        return 1;
    do
    {
        v2 = _INSERT(v1, 0, (unsigned short)v1 + 1);
        v3 = (short)v1 * 7;
        idx = v3 * 4;
        mem_free(g_mem_table[v3]);
        *(unsigned int *)(idx + (char *)&g_mem_table[0]) = 0;
        *(unsigned int *)(idx + (char *)&g_430754[0]) = 0;
        memset(&(&g_430758)[idx], 32, 16);
        v1 = v2;
    } while ((unsigned short)v1 < g_mem_count);
    return 1;
}
