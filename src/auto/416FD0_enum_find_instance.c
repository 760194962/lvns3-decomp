/* enum_find_instance @ 0x416FD0 -- EnumWindows callback: find an already-running game window by title */
typedef struct st_416fd0_0 {
    char field_0;
} st_416fd0_0;

extern st_416fd0_0 *g_window_title;
extern unsigned short g_429dc4;
extern unsigned short g_429dc8;
extern Byte g_432390;
extern unsigned int g_existing_hwnd;
extern unsigned short g_instance_found;

unsigned int enum_find_instance(unsigned int a0)
{
    unsigned int v0;  // ebx
    unsigned short v1;  // di
    int v2;  // eax
    unsigned int v3;  // 4108
    unsigned int v4;  // 4124

    v0 = 0;
    v1 = 1;
    GetWindowTextA(a0, &g_432390, 80);
    v2 = GetWindowTextLengthA(a0);
    g_429dc8 = g_429dc8 + 1;
    (&g_432390)[v2] = 0;
    v3 = _ccall(14, 14, sjis_strlen(g_window_title), 0, 0);
    if (!(v3 & 1))
    {
        do
        {
            if (*(char *)&g_window_title[(unsigned short)v0] != *&(&g_432390)[v0])
            {
                v1 = 0;
                break;
            }
            *(unsigned short *)&v0 = (unsigned short)v0 + 1;
        } while ((short)sjis_strlen(g_window_title) > (short)v0);
    }
    if (v1 == 1)
    {
        g_429dc4 = g_429dc4 + 1;
        g_existing_hwnd = a0;
        g_instance_found = 1;
    }
    v4 = _ccall(5, g_instance_found, 1, 0);
    return -(-(v4 & 1));
}
