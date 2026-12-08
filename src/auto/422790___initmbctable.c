/* __initmbctable @ 0x422790 -- MSVC 4.2 CRT (mbctype.c): initialize MBCS table to system ANSI code page via _setmbcp(-3) */
void __initmbctable(void)
{
    _setmbcp(-0x3);
    return;
}
