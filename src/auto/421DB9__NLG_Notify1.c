/* _NLG_Notify1 @ 0x421DB9 -- MSVC 4.2 CRT SEH debugger hook (exsup.asm): populates _NLG_Destination */
extern unsigned int g_42e5c8;
extern unsigned int g_42e5cc;
extern unsigned int g_42e5d0;

int _NLG_Notify1(void)
{
    unsigned int v1;  // ecx
    unsigned int v2;  // eax
    unsigned int v3;  // ebp

    g_42e5cc = v1;
    g_42e5c8 = v2;
    g_42e5d0 = v3;
    return v2;
}
