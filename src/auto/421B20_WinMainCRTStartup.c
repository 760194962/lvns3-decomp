/* WinMainCRTStartup @ 0x421B20 -- MSVC 4.2 CRT GUI entry point (crt0.c): init OS version, heap, io, mbc, env, argv, cinit, parse cmdline, call WinMain -> exit */
typedef struct STARTUPINFOA {
    unsigned int cb;
    PSTR lpReserved;
    PSTR lpDesktop;
    PSTR lpTitle;
    unsigned int dwX;
    unsigned int dwY;
    unsigned int dwXSize;
    unsigned int dwYSize;
    unsigned int dwXCountChars;
    unsigned int dwYCountChars;
    unsigned int dwFillAttribute;
    enum STARTUPINFOW_FLAGS dwFlags;
    unsigned short wShowWindow;
    unsigned short cbReserved2;
    Byte *lpReserved2;
    HANDLE hStdInput;
    HANDLE hStdOutput;
    HANDLE hStdError;
} STARTUPINFOA;

typedef struct st_421b20_0 {
    char field_0;
} st_421b20_0;

extern unsigned int g_4229c4;
extern unsigned int g_424000;
extern unsigned int g_42e568;
extern char g_42e569;
extern unsigned int g_42e56c;
extern unsigned int g_42e570;
extern unsigned int g_42e574;
extern unsigned int g_42e5b0;
extern st_421b20_0 *g_43fec4;

int WinMainCRTStartup(void)
{
    char v11;  // al
    int v12;  // edi
    int v13;  // esi
    int v14;  // ebx
    char *iter;  // esi
    unsigned int v16;  // eax
    unsigned int v0;  // [bp-0x8c]
    char *v1;  // [bp-0x88]
    unsigned int v2;  // [bp-0x84]
    STARTUPINFOA v3;  // [bp-0x74]
    unsigned int v5;  // [bp-0x1c]
    unsigned int v6;  // [bp-0x14]
    unsigned int v7;  // [bp-0x10]
    unsigned int v8;  // [bp-0xc]
    unsigned int v9;  // [bp-0x8]

    v9 = 0xffffffff;
    v8 = &g_424000;
    v7 = &g_4229c4;
    v6 = NtGetCurrentTeb()->Reserved1[0];
    NtGetCurrentTeb()->Reserved1[0] = &v6;
    v5 = &v12;
    g_42e568 = GetVersion();
    g_42e574 = g_42e569;
    v11 = g_42e568;
    g_42e568 = g_42e568 >> 16;
    g_42e570 = v11;
    g_42e56c = g_42e570 * 0x100 + g_42e574;
    if (!_heap_init(v12, v13, v14))
        _amsg_exit(28);
    v9 = 0;
    _ioinit();
    __initmbctable();
    g_43fec4 = GetCommandLineA();
    g_42e5b0 = __crtGetEnvironmentStringsA();
    if (!g_42e5b0 || !g_43fec4)
        exit(-0x1);
    _setargv();
    _setenvp();
    _cinit();
    iter = g_43fec4;
    if (*(char *)g_43fec4 == 0x22)
    {
        iter = g_43fec4 + 1;
        if (*iter != 0x22)
        {
            do
            {
                if (!*iter)
                    break;
                if (_ismbblead(*iter))
                    iter += 1;
                iter += 1;
            } while (*iter != 0x22);
            if (*iter == 0x22)
                iter += 1;
        }
        else
        {
            iter += 1;
        }
    }
    else if ((char)*(char *)g_43fec4 > 32)
    {
        do
        {
            iter += 1;
        } while (*iter > 32);
    }
    if (*iter)
    {
        do
        {
            if (*iter > 32)
                break;
            iter += 1;
        } while (*iter);
    }
    *(uint32_t *)&v3.dwFlags = 0;
    GetStartupInfoA(&v3);
    v16 = 10;
    if (*(char *)((void*)&v3 + 44) & 1)
        v16 = *(unsigned int *)((void*)&v3 + 48) & 0xffff;
    v2 = v16;
    v1 = iter;
    v0 = 0;
    exit(WinMain(GetModuleHandleA(NULL)));
    NtGetCurrentTeb()->Reserved1[0] = v6;
    return v6;
}
