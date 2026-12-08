/* __crtMessageBoxA @ 0x423540 -- MSVC 4.2 CRT (crtmbox.c): dynamically load user32.dll MessageBoxA and display error box */
typedef struct st_423540_0 {
    unsigned int field_0;
} st_423540_0;

extern st_423540_0 *g_42f380;
extern st_423540_0 *g_42f384;
extern st_423540_0 *g_42f388;

unsigned int __crtMessageBoxA(unsigned int a0, unsigned int a1, unsigned int a2)
{
    unsigned int v0;  // esi
    HMODULE v1;  // edi

    v0 = 0;
    if (!g_42f380)
    {
        v1 = LoadLibraryA("user32.dll");
        if (!v1)
            return 0;
        g_42f380 = GetProcAddress(v1, "MessageBoxA");
        if (!g_42f380)
            return 0;
        g_42f384 = GetProcAddress(v1, "GetActiveWindow");
        g_42f388 = GetProcAddress(v1, "GetLastActivePopup");
    }
    if (g_42f384)
        v0 = g_42f384();
    if (v0 && g_42f388)
        v0 = g_42f388(v0);
    return g_42f380(v0, a0, a1, a2);
}
