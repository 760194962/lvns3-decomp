/* sub_422da0 @ 0x422DA0 */
extern char g_42f37c;
extern HANDLE g_43fdb0;

void sub_422da0(unsigned int a0)
{
    unsigned int v0;  // esi

    v0 = a0 + 15 & 0xfffffff0;
    if (v0 <= (unsigned int)*(int *)&g_42f37c && sub_423140(v0 >> 4))
        return;
    HeapAlloc(g_43fdb0, HEAP_NONE, v0);
    return;
}
