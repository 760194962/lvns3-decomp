/* free @ 0x422CE0 -- MSVC 4.2 CRT (free.c): free block from small-block heap or Win32 HeapFree */
extern HANDLE g_43fdb0;

void free(unsigned int a0)
{
    int v2;  // eax
    char v0;  // [bp-0x8], Other Possible Types: int
    char v1;  // [bp-0x4], Other Possible Types: int

    if (!a0)
        return;
    v2 = __sbh_find_block(a0, &v1, &v0);
    if (v2)
        __sbh_free_block(v1, v0, v2);
    else
        HeapFree(g_43fdb0, HEAP_NONE, a0);
    return;
}
