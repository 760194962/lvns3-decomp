/* Runs the original program (or the identical one that match/link.py builds) without a
 * window: loads it into this process, answers its Windows calls itself, and lets
 * cross.c take the place of game_main(). Nothing of the desktop is touched: no window,
 * palette, pointer, registry or sound device. Files are read from the game's folder and
 * written to another one.
 *
 *   host <LVNS3.EXE> <game folder> <folder for saves>
 *
 * Built by run.py with Visual C++ 4.2. */
#include <windows.h>
#include <mmsystem.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static DWORD delta;                          /* how far from 0x400000 it was loaded */
#define AT(type, a) (*(type *)((a) + delta))
/* the original's variables, by address (symbols/globals.csv) */
#define g_script_num     0x434D40
#define g_script_pos     0x434D3E
#define g_input_flags    0x43236C
#define g_mouse_x        0x4324F6
#define g_mouse_y        0x4324F0
#define g_disp_state     0x436F87
#define g_game_mode      0x43BE84
#define g_weather        0x434D30
#define g_cd_current     0x434D42
#define g_skip           0x43BE70
#define g_in_transition  0x43B62E
#define g_cd_present     0x43C648
#define g_se_enabled     0x43B65C
#define g_auto_skip      0x43C264
#define g_auto_cursor    0x43B650
#define g_weather_enable 0x43B668
#define g_fast_datetime  0x43C638
#define g_force_fade     0x436F84
#define g_can_skip       0x43BDFC
#define g_script_stop    0x43C64A
#define g_text_speed     0x434878
#define g_front_buffer   0x43487C
#define g_back_buffer    0x43B630
#define g_event_data     0x43BE30
#define X_RNG            0x42F398
#define X_WORD(a)   AT(WORD, a)
#define X_BYTE(a)   AT(BYTE, a)
#define X_HANDLE(a) AT(HGLOBAL, a)
#define X_STATE     ((BYTE *)(0x434C40 + delta))
#define X_FRONT     AT(BYTE *, 0x4324FC)
#define X_SHOWN     (&window[0][0])
#define X_PALETTE   palette
#define x_fill_buffer         ((void (*)(HGLOBAL))(0x403CB0 + delta))
#define x_buf_clear_show      ((void (*)(HGLOBAL))(0x403C40 + delta))
#define x_name_load_default   ((void (*)(WORD *, int))(0x41FC10 + delta))
#define x_pal_set_black       ((void (*)(void))(0x40FB80 + delta))
#define x_script_load         ((void (*)(WORD, int))(0x402C70 + delta))
#define x_script_run          ((void (*)(void))(0x40CA90 + delta))
#define x_mem_lock            ((void *(*)(HGLOBAL))(0x41CDB0 + delta))
#define x_mem_unlock          ((void (*)(HGLOBAL))(0x41CDD0 + delta))
#define x_pal_fade_from_black ((void (*)(short))(0x40F550 + delta))
#define GAME_MAIN             0x40DD80

static BYTE         window[480][640];       /* palette numbers, top line first */
static PALETTEENTRY palette[256];
static DWORD        now, timer_last;
static WNDPROC      wndproc;
static RECT         inval;
static int          has_inval, painting, cursors;
static const char  *exe_path, *data_dir, *save_dir;
#define HWND_ ((HWND)1)

static void *cross_function(DWORD a) { return (void *)(a + delta); }
static void cross_clock(DWORD t) { now = timer_last = t; }
static void cross_quit(void)     { TerminateProcess(GetCurrentProcess(), 0); }

#include "cross.c"

static void die(const char *what, const char *name)
{
    printf("host: %s %s\n", what, name);
    fflush(stdout);
    TerminateProcess(GetCurrentProcess(), 3);
}

/* ---- Windows, as far as the game sees it ---- */

static void paint(void)
{
    if (has_inval && !painting) {
        painting = 1;
        wndproc(HWND_, WM_PAINT, 0, 0);
        painting = has_inval = 0;
    }
}

static BOOL WINAPI h_PeekMessageA(MSG *m, HWND w, UINT a, UINT b, UINT remove)
{
    if (cross_whole() && !cross_log)
        cross_start(), cross_on = 1;
    now += 10;
    cross_pump();
    paint();
    if (now - timer_last >= 80) {
        timer_last = now;
        wndproc(HWND_, WM_TIMER, 1, 0);
        paint();
    }
    return FALSE;
}

static DWORD WINAPI h_GetTickCount(void)
{
    return now += cross_waiting();
}

static void WINAPI h_GetLocalTime(SYSTEMTIME *t)
{
    memset(t, 0, sizeof *t);
    t->wYear = 1997; t->wMonth = 5; t->wDay = 23; t->wDayOfWeek = 5; t->wHour = 12;
}

static BOOL WINAPI h_InvalidateRect(HWND w, const RECT *r, BOOL e)
{
    RECT all, u;
    SetRect(&all, 0, 0, 640, 480);
    if (r)
        IntersectRect(&all, &all, r);
    if (has_inval && !painting) {
        UnionRect(&u, &inval, &all);
        inval = u;
    } else
        inval = all;
    has_inval = 1;
    return TRUE;
}

static BOOL WINAPI h_UpdateWindow(HWND w) { paint(); return TRUE; }

static HDC WINAPI h_BeginPaint(HWND w, PAINTSTRUCT *p)
{
    memset(p, 0, sizeof *p);
    p->hdc = (HDC)1;
    p->rcPaint = inval;
    return p->hdc;
}

static BOOL WINAPI h_GetUpdateRect(HWND w, RECT *r, BOOL e) { *r = inval; return has_inval; }

static int WINAPI h_SetDIBitsToDevice(HDC dc, int xd, int yd, DWORD w, DWORD h, int xs, int ys, UINT start, UINT lines,
                                      const void *bits, const BITMAPINFO *bmi, UINT usage)
{
    const WORD *pal = (const WORD *)((const BYTE *)bmi + 40);
    int x, y;

    if (xd || yd || xs || ys || start || w != 640 || h != 480 || lines != 480)
        die("SetDIBitsToDevice", "with other sizes");
    for (y = 0; y < 480; y++)
        for (x = 0; x < 640; x++)
            if (!painting || (x >= inval.left && x < inval.right && y >= inval.top && y < inval.bottom))
                window[y][x] = (BYTE)pal[((const BYTE *)bits)[(479 - y) * 640 + x]];
    return 480;
}

/* zooming and shaking: the real GDI does it, in memory, on pictures whose colours are just numbers */
static int WINAPI h_StretchDIBits(HDC dc, int xd, int yd, int wd, int hd, int xs, int ys, int ws, int hs,
                                  const void *bits, const BITMAPINFO *bmi, UINT usage, DWORD rop)
{
    static struct { BITMAPINFOHEADER h; RGBQUAD c[256]; } from, to;
    static HDC mem;
    static BYTE *out;
    const WORD *pal = (const WORD *)((const BYTE *)bmi + 40);
    int i, x, y;

    if (!mem) {
        mem = CreateCompatibleDC(NULL);
        for (i = 0; i < 256; i++)
            from.c[i].rgbRed = from.c[i].rgbGreen = from.c[i].rgbBlue = to.c[i].rgbRed = to.c[i].rgbGreen =
                to.c[i].rgbBlue = (BYTE)i;
        to.h.biSize = 40;
        to.h.biWidth = 640;
        to.h.biHeight = -480;
        to.h.biPlanes = 1;
        to.h.biBitCount = 8;
        SelectObject(mem, CreateDIBSection(mem, (BITMAPINFO *)&to, DIB_RGB_COLORS, (void **)&out, NULL, 0));
        SetStretchBltMode(mem, COLORONCOLOR);
        if (!out)
            die("no memory picture", "");
    }
    if (painting || rop != SRCCOPY)
        die("StretchDIBits", "in another way");
    GdiFlush();
    memset(out, 0xFF, 640 * 480);                   /* 255 is no colour of the game's */
    from.h = bmi->bmiHeader;
    from.h.biClrUsed = 256;
    StretchDIBits(mem, xd, yd, wd, hd, xs, ys, ws, hs, bits, (BITMAPINFO *)&from, DIB_RGB_COLORS, rop);
    GdiFlush();
    for (y = 0; y < 480; y++)
        for (x = 0; x < 640; x++)
            if (out[y * 640 + x] != 0xFF)
                window[y][x] = (BYTE)pal[out[y * 640 + x]];
    return hd;
}

static UINT WINAPI h_SetPaletteEntries(HPALETTE p, UINT s, UINT n, const PALETTEENTRY *e)
{
    memcpy(palette + s, e, n * sizeof *e);
    return n;
}
static BOOL WINAPI h_AnimatePalette(HPALETTE p, UINT s, UINT n, const PALETTEENTRY *e)
{
    memcpy(palette + s, e, n * sizeof *e);
    return TRUE;
}

static ATOM WINAPI h_RegisterClassExA(const WNDCLASSEXA *c) { wndproc = c->lpfnWndProc; return 1; }
static HWND WINAPI h_CreateWindowExA(DWORD ex, LPCSTR c, LPCSTR t, DWORD s, int x, int y, int w, int h, HWND p, HMENU m,
                                     HINSTANCE i, void *l)
{
    wndproc(HWND_, WM_CREATE, 0, 0);
    return HWND_;
}
static LRESULT WINAPI h_SendMessageA(HWND w, UINT m, WPARAM a, LPARAM b) { return wndproc(HWND_, m, a, b); }
static int WINAPI h_GetDeviceCaps(HDC dc, int i) { return i == BITSPIXEL ? 8 : i == PLANES ? 1 : 0; }
static int WINAPI h_GetSystemMetrics(int i) { return i == SM_CXSCREEN ? 1024 : i == SM_CYSCREEN ? 768 : 20; }
static int WINAPI h_ShowCursor(BOOL s) { return cursors += s ? 1 : -1; }
static int WINAPI h_MessageBoxA(HWND w, LPCSTR t, LPCSTR c, UINT u)
{
    printf("host: message box: %s\n", t);
    return IDOK;
}
static LONG WINAPI h_RegOpenKeyExA(HKEY k, LPCSTR s, DWORD o, REGSAM a, HKEY *r) { return ERROR_FILE_NOT_FOUND; }
static LONG WINAPI h_RegCreateKeyA(HKEY k, LPCSTR s, HKEY *r) { return ERROR_ACCESS_DENIED; }
static void WINAPI h_ExitProcess(UINT code) { cross_end("the program ended"); }
static HMODULE WINAPI h_GetModuleHandleA(LPCSTR n) { return n ? GetModuleHandleA(n) : (HMODULE)(0x400000 + delta); }
static LPSTR WINAPI h_GetCommandLineA(void) { return "LVNS3.EXE"; }
static DWORD WINAPI h_GetCurrentDirectoryA(DWORD n, LPSTR b) { strcpy(b, data_dir); return strlen(b); }

/* the disc that the program looks for at its start is in drive A: */
static UINT WINAPI h_GetDriveTypeA(LPCSTR root) { return *root == 'A' ? DRIVE_CDROM : DRIVE_FIXED; }

static HFILE WINAPI h_OpenFile(LPCSTR name, OFSTRUCT *of, UINT style)
{
    char path[512];
    const char *base = strrchr(name, '\\'), *ext;

    if (!strncmp(name, "A:\\", 3))
        return OpenFile(exe_path, of, OF_READ);
    base = base ? base + 1 : name;
    ext = strrchr(base, '.');
    if ((style & (OF_CREATE | OF_WRITE | OF_READWRITE | OF_DELETE)) ||
        (ext && (!stricmp(ext, ".SAV") || !stricmp(ext, ".ALB"))))
        sprintf(path, "%s\\%s", save_dir, base);
    else
        sprintf(path, "%s\\%s", data_dir, base);
    return OpenFile(path, of, style);
}

/* the rest is not asked for an answer: one stand-in per number of arguments */
static int WINAPI z0(void) { return 0; }
static int WINAPI z1(int a) { return 0; }
static int WINAPI z2(int a, int b) { return 0; }
static int WINAPI z3(int a, int b, int c) { return 0; }
static int WINAPI z4(int a, int b, int c, int d) { return 0; }
static int WINAPI z6(int a, int b, int c, int d, int e, int f) { return 0; }
static int WINAPI z7(int a, int b, int c, int d, int e, int f, int g) { return 0; }
static int WINAPI o0(void) { return 1; }
static int WINAPI o1(int a) { return 1; }
static int WINAPI o2(int a, int b) { return 1; }
static int WINAPI o3(int a, int b, int c) { return 1; }
static int WINAPI e3(int a, int b, int c) { return 1; }                 /* waveOut..: an error */
static int WINAPI e4(int a, int b, int c, int d) { return 1; }
static int WINAPI e6(int a, int b, int c, int d, int e, int f) { return 1; }

static const struct { const char *name; void *f; } table[] = {
#define H(n) { #n, (void *)h_##n }
    H(PeekMessageA), H(GetTickCount), H(GetLocalTime), H(InvalidateRect), H(UpdateWindow), H(BeginPaint),
    H(GetUpdateRect), H(SetDIBitsToDevice), H(StretchDIBits), H(SetPaletteEntries), H(AnimatePalette), H(RegisterClassExA),
    H(CreateWindowExA), H(SendMessageA), H(GetDeviceCaps), H(GetSystemMetrics), H(ShowCursor), H(MessageBoxA),
    H(RegOpenKeyExA), H(RegCreateKeyA), H(ExitProcess), H(GetModuleHandleA), H(GetCommandLineA),
    H(GetCurrentDirectoryA), H(OpenFile), H(GetDriveTypeA),
    { "GetFocus", (void *)o0 }, { "GetDC", (void *)o1 }, { "GetWindowDC", (void *)o1 }, { "GetMenu", (void *)o1 },
    { "GetStockObject", (void *)o1 }, { "CreatePalette", (void *)o1 }, { "DeleteObject", (void *)o1 },
    { "LoadIconA", (void *)o2 }, { "LoadCursorA", (void *)o2 }, { "EndPaint", (void *)o2 }, { "ReleaseDC", (void *)o2 },
    { "RealizePalette", (void *)o1 }, { "SelectPalette", (void *)o3 }, { "EnumWindows", (void *)o2 },
    { "AdjustWindowRect", (void *)o3 }, { "ShowWindow", (void *)o2 }, 
    { "ChangeDisplaySettingsA", (void *)z2 }, { "CheckMenuItem", (void *)z3 }, { "ClientToScreen", (void *)z2 },
    { "DefWindowProcA", (void *)z4 }, { "DispatchMessageA", (void *)z1 }, { "DrawMenuBar", (void *)z1 },
    { "EnableMenuItem", (void *)z3 }, { "EnumDisplaySettingsA", (void *)z3 }, { "ExitWindowsEx", (void *)z2 },
    { "GetAsyncKeyState", (void *)z1 }, { "GetMessageA", (void *)z4 }, { "GetWindowTextA", (void *)z3 },
    { "GetWindowTextLengthA", (void *)z1 }, { "InitCommonControls", (void *)z0 }, { "IsIconic", (void *)z1 },
    { "IsZoomed", (void *)z1 }, { "KillTimer", (void *)z2 }, { "MoveWindow", (void *)z6 },
    { "PostMessageA", (void *)z4 }, { "PostQuitMessage", (void *)z1 }, { "RegCloseKey", (void *)z1 },
    { "RegQueryValueExA", (void *)e6 }, { "RegSetValueExA", (void *)z6 }, { "SetCursor", (void *)z1 },
    { "SetCursorPos", (void *)z2 }, { "SetForegroundWindow", (void *)z1 }, { "SetStretchBltMode", (void *)z2 },
    { "SetTimer", (void *)z4 }, { "SetWindowPos", (void *)z7 },
    { "TranslateMessage", (void *)z1 }, { "UpdateColors", (void *)z1 }, { "WINNLSEnableIME", (void *)z2 },
    { "WinHelpA", (void *)z4 }, { "auxGetDevCapsA", (void *)e3 }, { "auxGetNumDevs", (void *)z0 },
    { "auxGetVolume", (void *)z2 }, { "auxSetVolume", (void *)z2 }, { "mciSendCommandA", (void *)e4 },
    { "waveOutClose", (void *)z1 }, { "waveOutGetVolume", (void *)z2 }, { "waveOutOpen", (void *)e6 },
    { "waveOutPrepareHeader", (void *)e3 }, { "waveOutReset", (void *)z1 }, { "waveOutSetVolume", (void *)z2 },
    { "waveOutUnprepareHeader", (void *)z3 }, { "waveOutWrite", (void *)e3 },
};

static void *answer(const char *dll, const char *name)
{
    int i;
    void *f = NULL;

    for (i = 0; i < sizeof table / sizeof table[0]; i++)
        if (!strcmp(table[i].name, name))
            return table[i].f;
    if (!stricmp(dll, "KERNEL32.dll"))              /* memory, files, start-up */
        f = (void *)GetProcAddress(GetModuleHandle("KERNEL32"), name);
    if (!f)
        die("no answer for", name);
    return f;
}

int main(int argc, char **argv)
{
    BYTE *base, *file;
    IMAGE_NT_HEADERS *nt;
    IMAGE_SECTION_HEADER *s;
    IMAGE_IMPORT_DESCRIPTOR *d;
    DWORD n, got, *r;
    HANDLE f;
    int i;

    base = (BYTE *)VirtualAlloc(NULL, 0x46000, MEM_RESERVE | MEM_COMMIT, PAGE_EXECUTE_READWRITE);
    if (!base)
        die("no memory", "");
    delta = (DWORD)base - 0x400000;
    if (argc < 4)
        die("usage: host <LVNS3.EXE> <game folder> <save folder>", "");
    exe_path = argv[1];
    data_dir = argv[2];
    save_dir = argv[3];
    f = CreateFile(exe_path, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, 0, NULL);
    n = GetFileSize(f, NULL);
    file = (BYTE *)malloc(n);
    if (f == INVALID_HANDLE_VALUE || !file || !ReadFile(f, file, n, &got, NULL) || got != n)
        die("cannot read", exe_path);
    CloseHandle(f);
    nt = (IMAGE_NT_HEADERS *)(file + ((IMAGE_DOS_HEADER *)file)->e_lfanew);
    memcpy(base, file, nt->OptionalHeader.SizeOfHeaders);
    s = IMAGE_FIRST_SECTION(nt);
    for (i = 0; i < nt->FileHeader.NumberOfSections; i++)
        memcpy(base + s[i].VirtualAddress, file + s[i].PointerToRawData, s[i].SizeOfRawData);
    r = (DWORD *)(base + nt->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_BASERELOC].VirtualAddress);
    for (; r[1]; r = (DWORD *)((BYTE *)r + r[1])) {
        WORD *w = (WORD *)(r + 2);
        for (; w < (WORD *)((BYTE *)r + r[1]); w++)
            if (*w >> 12)
                *(DWORD *)(base + r[0] + (*w & 0xFFF)) += delta;
    }
    d = (IMAGE_IMPORT_DESCRIPTOR *)(base + nt->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_IMPORT].VirtualAddress);
    for (; d->Name; d++) {
        DWORD *t = (DWORD *)(base + (DWORD)d->FirstThunk);
        for (; *t; t++)
            *t = (DWORD)answer((char *)base + d->Name, *t >> 31 ? "InitCommonControls" : (char *)base + *t + 2);
    }
    cross_clock(1000);
    if (!cross_whole()) {
        base[GAME_MAIN - 0x400000] = 0xE9;          /* jmp cross_main */
        AT(DWORD, GAME_MAIN + 1) = (DWORD)cross_main - (GAME_MAIN + delta + 5);
    }
    ((void (*)(void))(base + nt->OptionalHeader.AddressOfEntryPoint))();
    return 0;
}
