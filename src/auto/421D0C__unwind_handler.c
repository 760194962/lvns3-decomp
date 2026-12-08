/* _unwind_handler @ 0x421D0C -- MSVC 4.2 CRT SEH (exsup.asm): exception handler installed by _local_unwind2 */
typedef struct st_421d0c_0 {
    char padding_0[4];
    unsigned int field_4;
} st_421d0c_0;

unsigned int _unwind_handler(st_421d0c_0 *a0, unsigned int a1, unsigned int a2, unsigned int *a3)
{
    unsigned int v0;  // eax

    v0 = 1;
    if (a0->field_4 & 6)
    {
        *a3 = a1;
        v0 = 3;
    }
    return v0;
}
