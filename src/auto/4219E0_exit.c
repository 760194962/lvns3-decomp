/* exit @ 0x4219E0 -- MSVC 4.2 CRT exit(code): calls doexit(code, 0, 0) */
void exit(int a0)
{
    doexit(a0, 0, 0);
    return;
}
