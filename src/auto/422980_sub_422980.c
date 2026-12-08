/* sub_422980 @ 0x422980 */
extern HANDLE g_43fdb0;

unsigned int sub_422980(void)
{
    g_43fdb0 = HeapCreate(HEAP_NO_SERIALIZE, 0x1000, NULL);
    if (!g_43fdb0)
    {
        return 0;
    }
    else if (!sub_422de0())
    {
        HeapDestroy(g_43fdb0);
        return 0;
    }
    else
    {
        return 1;
    }
}
