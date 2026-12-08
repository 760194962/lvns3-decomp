/* _initterm @ 0x421AD0 -- MSVC 4.2 CRT function-pointer table walker: invokes non-null callbacks in [a0, a1) */
typedef struct st_421ad0_0 {
    unsigned int field_0;
} st_421ad0_0;

void _initterm(st_421ad0_0 **a0, st_421ad0_0 **a1)
{
    st_421ad0_0 **v0;  // esi

    v0 = a0;
    if (a1 <= v0)
        return;
    do
    {
        if (*v0)
            (*v0)();
        v0 += 1;
    } while (a1 > v0);
    return;
}
