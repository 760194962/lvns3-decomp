/* _ismbblead @ 0x421F70 -- MSVC 4.2 CRT (ismbbyte.c): test if byte is MBCS lead byte via crt_x_ismbbtype */
int _ismbblead(int a0)
{
    return crt_x_ismbbtype(a0, 0, 4);
}
