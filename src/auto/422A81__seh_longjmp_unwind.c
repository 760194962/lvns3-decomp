/* _seh_longjmp_unwind @ 0x422A81 -- MSVC 4.2 CRT SEH (exsup3.asm): _seh_longjmp_unwind@4 calling _local_unwind2 */
void _seh_longjmp_unwind(unsigned int *a0)
{
    _local_unwind2(a0[6], a0[7]);
    return;
}
