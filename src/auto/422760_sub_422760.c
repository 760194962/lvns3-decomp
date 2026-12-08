/* sub_422760 @ 0x422760 */
extern void g_42e670;
extern unsigned int g_42e774;
extern unsigned int g_42e778;
extern unsigned int g_42e780;
extern unsigned int g_42e784;
extern unsigned int g_42e788;

unsigned int sub_422760(void)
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
