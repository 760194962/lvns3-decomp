/* _heap_alloc @ 0x422DA0 -- MSVC 4.2 CRT (malloc.c): round size to 16 bytes; try __sbh_alloc_block if <= __sbh_threshold else HeapAlloc */
extern char g_42f37c;
extern HANDLE g_43fdb0;

void _heap_alloc(unsigned int a0)
{
    unsigned int v0;  // esi

    v0 = a0 + 15 & 0xfffffff0;
    if (v0 <= (unsigned int)*(int *)&g_42f37c && __sbh_alloc_block(v0 >> 4))
        return;
    HeapAlloc(g_43fdb0, HEAP_NONE, v0);
    return;
}
