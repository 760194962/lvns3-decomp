/* malloc @ 0x422D30 -- MSVC 4.2 CRT (malloc.c): calls _nh_malloc(size, _newmode) */
extern int g_42f390;

int malloc(int a0)
{
    return _nh_malloc(a0, g_42f390);
}
