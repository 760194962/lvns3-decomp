/* crt_start_seh_handler @ 0x421C8E -- MSVC 4.2 CRT WinMainCRTStartup __except handler (crt0.c): restores ESP and calls _exit(GetExceptionCode()) */
void crt_start_seh_handler(unsigned int a0, unsigned int a1, unsigned int a2, unsigned int a3)
{
    void* v1;  // ebp
    int v0;  // [bp+0x0]

    *(int *)(*(int *)((char *)v1 - 24) - 4) = *(int *)((char *)v1 - 32);
    _exit(v0);
}
