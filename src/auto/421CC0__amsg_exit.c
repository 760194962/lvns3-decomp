/* _amsg_exit @ 0x421CC0 -- MSVC 4.2 CRT (crt0dat.c): print runtime error banner/message and _exit(255) */
extern unsigned int g_42e5bc;

void _amsg_exit(int a0)
{
    if (g_42e5bc == 1)
        _FF_MSGBANNER();
    _NMSG_WRITE(a0);
    _exit(0xff);
    return;
}
