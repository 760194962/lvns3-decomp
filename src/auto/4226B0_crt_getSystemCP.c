/* crt_getSystemCP @ 0x4226B0 -- MSVC 4.2 CRT static getSystemCP (mbctype.c): resolve _MB_CP_OEM, _MB_CP_ANSI, _MB_CP_LOCALE */
extern unsigned int g_42e78c;
extern unsigned int g_42eb58;

unsigned int crt_getSystemCP(unsigned int a0)
{
    unsigned int v0;  // eax

    g_42e78c = 0;
    v0 = a0;
    if (v0 == 0xfffffffe)
    {
        g_42e78c = 1;
        return GetOEMCP();
    }
    else if (v0 == 0xfffffffd)
    {
        g_42e78c = 1;
        return GetACP();
    }
    else
    {
        if (v0 == 0xfffffffc)
        {
            g_42e78c = 1;
            v0 = g_42eb58;
        }
        return v0;
    }
}
