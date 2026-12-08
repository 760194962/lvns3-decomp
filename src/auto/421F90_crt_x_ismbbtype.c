/* crt_x_ismbbtype @ 0x421F90 -- MSVC 4.2 CRT static x_ismbbtype (ismbbyte.c): test byte against _mbctype and _pctype masks */
extern char g_42e671;

unsigned int crt_x_ismbbtype(char a0, unsigned int a1, unsigned int a2)
{
    unsigned int v0;  // edx
    unsigned int v1;  // ecx

    v0 = a0;
    if ((&g_42e671)[v0] & a2)
        return 1;
    v1 = 0;
    if (a1)
        v1 = *(short *)(2 * v0 + 4385082) & a1;
    if (v1)
        return 1;
    return 0;
}
