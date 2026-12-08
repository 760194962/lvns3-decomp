/* sub_422ce0 @ 0x422CE0 */
extern HANDLE g_43fdb0;

void sub_422ce0(unsigned int a0)
{
    int v2;  // eax
    char v0;  // [bp-0x8], Other Possible Types: int
    char v1;  // [bp-0x4], Other Possible Types: int

    if (!a0)
        return;
    v2 = sub_423090(a0, &v1, &v0);
    if (v2)
        sub_4230f0(v1, v0, v2);
    else
        HeapFree(g_43fdb0, HEAP_NONE, a0);
    return;
}
