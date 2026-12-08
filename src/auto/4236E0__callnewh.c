/* _callnewh @ 0x4236E0 -- MSVC 4.2 CRT (handler.cpp): invoke _pnhHeap new-handler callback if installed */
typedef struct st_4236e0_0 {
    unsigned int field_0;
} st_4236e0_0;

extern st_4236e0_0 *g_42f534;

unsigned int _callnewh(unsigned int a0)
{
    if (!g_42f534)
    {
        return 0;
    }
    else if (g_42f534(a0))
    {
        return 1;
    }
    else
    {
        return 0;
    }
}
