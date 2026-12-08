/* crt_setSBCS @ 0x422760 -- MSVC 4.2 CRT static setSBCS (mbctype.c): clear _mbctype and MBCS globals for single-byte mode */
extern void g_42e670;
extern unsigned int g_42e774;
extern unsigned int g_42e778;
extern unsigned int g_42e780;
extern unsigned int g_42e784;
extern unsigned int g_42e788;

unsigned int crt_setSBCS(void)
{
    void* iter;  // edi
    unsigned int v2;  // ecx

    iter = &g_42e670;
    for (v2 = 64; v2; iter += 4)
    {
        v2 -= 1;
        *(unsigned int *)iter = 0;
    }
    *(char *)iter = 0;
    g_42e780 = 0;
    g_42e774 = 0;
    g_42e778 = 0;
    g_42e784 = 0;
    g_42e788 = 0;
    return 0;
}
