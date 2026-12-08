/* crt_start_seh_filter @ 0x421C73 -- MSVC 4.2 CRT WinMainCRTStartup __except filter entry (crt0.c): extracts GetExceptionCode() */
void crt_start_seh_filter(void)
{
    void* v1;  // ebp

    *(int *)((char *)v1 - 32) = *(int *)*(int *)*(int *)((char *)v1 - 20);
    crt_start_seh_filter_xcpt();
    return;
}
