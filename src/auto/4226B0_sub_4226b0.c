/* sub_4226b0 @ 0x4226B0 */
extern unsigned int g_42e78c;
extern unsigned int g_42eb58;

unsigned int sub_4226b0(unsigned int a0)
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
