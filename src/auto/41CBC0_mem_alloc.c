/* mem_alloc @ 0x41CBC0 -- GlobalAlloc(GMEM_MOVEABLE|GMEM_SHARE, size) and record handle, size, and 16-char tag in g_mem_table */
extern int g_42a324;
extern int g_42a334;
extern short g_mem_count;
extern unsigned int g_mem_table[];
extern unsigned int g_430754[];
extern char g_430758;

HGLOBAL mem_alloc(unsigned int a0)
{
    HGLOBAL v2;  // eax
    unsigned int idx;  // edx
    unsigned int v4;  // ecx
    unsigned int v5;  // edi
    short v6;  // si
    unsigned int v7;  // ebp
    Byte v0[80];  // [bp-0x50]
    char *v1;  // [bp+0x8]

    if (g_mem_count >= 0x100)
    {
        str_format(v0, &g_42a334);
        game_exit(v0);
        return NULL;
    }
    v2 = GlobalAlloc(8194, a0);
    if (!v2)
    {
        str_format(v0, &g_42a324);
        game_exit(v0);
        return NULL;
    }
    idx = g_mem_count * 7;
    v4 = 1;
    g_mem_table[idx] = v2;
    v5 = idx * 4;
    *(unsigned int *)(v5 + (char *)&g_430754[0]) = a0;
    v6 = 0;
    do
    {
        if (v4 == 1 && !(v7 = v6, !v1[v7]))
        {
            (&g_430758)[v5 + v7] = v1[v7];
        }
        else
        {
            (&g_430758)[v5 + v6] = 32;
            v4 = 0;
        }
        v6 += 1;
    } while (v6 < 16);
    g_mem_count = g_mem_count + 1;
    return v2;
}
