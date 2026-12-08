/* _nh_malloc @ 0x422D50 -- MSVC 4.2 CRT (malloc.c): allocate via _heap_alloc with _HEAP_MAXREQ check and _callnewh retry */
unsigned int _nh_malloc(int a0, unsigned int a1)
{
    int v0;  // esi
    unsigned int v1;  // eax

    v0 = a0;
    if ((unsigned int)v0 > 0xffffffe0)
        return 0;
    if (!v0)
        v0 = 1;
    while (1)
    {
        v1 = 0;
        if ((unsigned int)v0 <= 0xffffffe0)
            v1 = _heap_alloc(v0);
        if (v1)
        {
            return v1;
        }
        else if (!a1)
        {
            return v1;
        }
        else if (!_callnewh(v0))
        {
            return 0;
        }
    }
}
