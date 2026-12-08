/* _heap_init @ 0x422980 -- MSVC 4.2 CRT (heapinit.c): create CRT Win32 heap and initialize small-block heap */
extern HANDLE g_43fdb0;

unsigned int _heap_init(void)
{
    g_43fdb0 = HeapCreate(HEAP_NO_SERIALIZE, 0x1000, NULL);
    if (!g_43fdb0)
    {
        return 0;
    }
    else if (!__sbh_new_region())
    {
        HeapDestroy(g_43fdb0);
        return 0;
    }
    else
    {
        return 1;
    }
}
