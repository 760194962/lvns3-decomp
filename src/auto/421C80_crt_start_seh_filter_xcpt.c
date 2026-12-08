/* crt_start_seh_filter_xcpt @ 0x421C80 -- MSVC 4.2 CRT WinMainCRTStartup __except filter call (crt0.c): invokes _XcptFilter(code, info) */
int crt_start_seh_filter_xcpt(void)
{
    int *v1;  // ebp
    int v2;  // eax

    return _XcptFilter(*(int *)((char *)v1 - 32), v2);
}
