/* _exit @ 0x421A00 -- MSVC 4.2 CRT _exit(code): calls doexit(code, 1, 0) */
void _exit(int a0)
{
    doexit(a0, 1, 0);
    return;
}
