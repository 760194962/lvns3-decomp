/* Portable Win32 compatibility layer for lvns3-decomp (-DLVNS3_PORT).
 *
 * Provides exact-width Win32 types (LP64-safe for Linux x86_64 and Nintendo
 * Switch aarch64), classic GDI/MM/File structs, constants, and prototypes for
 * the 30 Win32 APIs referenced by the 13 decompiled game modules.
 */
#ifndef LVNS3_PORT_COMPAT_H
#define LVNS3_PORT_COMPAT_H

#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <stdarg.h>

/* Exact-width Win32 scalar types (LP64-safe: DWORD/LONG/BOOL are 32-bit) */
typedef uint8_t   BYTE;
typedef uint16_t  WORD;
typedef uint32_t  DWORD;
typedef int32_t   LONG;
typedef int32_t   BOOL;
typedef uint32_t  UINT;
typedef int32_t   INT;
typedef uint16_t  USHORT;
typedef uint32_t  ULONG;
typedef int64_t   LONGLONG;

typedef void     *HANDLE;
typedef void     *HGLOBAL;
typedef void     *HWND;
typedef void     *HINSTANCE;
typedef void     *HPALETTE;
typedef void     *HDC;
typedef void     *HMENU;
typedef void     *HKEY;
typedef int       HFILE;

typedef const char *LPCSTR;
typedef char       *LPSTR;
typedef const void *LPCVOID;
typedef void       *LPVOID;
typedef BYTE       *LPBYTE;
typedef DWORD      *LPDWORD;

#ifndef TRUE
#define TRUE  1
#endif
#ifndef FALSE
#define FALSE 0
#endif

#ifndef CALLBACK
#define CALLBACK
#endif
#ifndef WINAPI
#define WINAPI
#endif
#ifndef APIENTRY
#define APIENTRY
#endif
#ifndef FAR
#define FAR
#endif

/* Classic Win32 structures with exact binary layouts */
typedef struct tagRECT {
    LONG left;
    LONG top;
    LONG right;
    LONG bottom;
} RECT, *LPRECT;

typedef struct tagPALETTEENTRY {
    BYTE peRed;
    BYTE peGreen;
    BYTE peBlue;
    BYTE peFlags;
} PALETTEENTRY, *LPPALETTEENTRY;

typedef struct tagRGBQUAD {
    BYTE rgbBlue;
    BYTE rgbGreen;
    BYTE rgbRed;
    BYTE rgbReserved;
} RGBQUAD;

typedef struct tagBITMAPINFOHEADER {
    DWORD biSize;
    LONG  biWidth;
    LONG  biHeight;
    WORD  biPlanes;
    WORD  biBitCount;
    DWORD biCompression;
    DWORD biSizeImage;
    LONG  biXPelsPerMeter;
    LONG  biYPelsPerMeter;
    DWORD biClrUsed;
    DWORD biClrImportant;
} BITMAPINFOHEADER;

typedef struct tagBITMAPINFO {
    BITMAPINFOHEADER bmiHeader;
    RGBQUAD          bmiColors[1];
} BITMAPINFO;

typedef struct _SYSTEMTIME {
    WORD wYear;
    WORD wMonth;
    WORD wDayOfWeek;
    WORD wDay;
    WORD wHour;
    WORD wMinute;
    WORD wSecond;
    WORD wMilliseconds;
} SYSTEMTIME, *LPSYSTEMTIME;

typedef struct _OFSTRUCT {
    BYTE cBytes;
    BYTE fFixedDisk;
    WORD nErrCode;
    WORD Reserved1;
    WORD Reserved2;
    char szPathName[128];
} OFSTRUCT, *LPOFSTRUCT;

/* File I/O constants */
#define HFILE_ERROR       (-1)
#define FILE_BEGIN        0
#define FILE_CURRENT      1
#define FILE_END          2
#define OF_READ           0x0000
#define OF_WRITE          0x0001
#define OF_READWRITE      0x0002
#define OF_CREATE         0x1000
#define OF_EXIST          0x4000
#define DRIVE_UNKNOWN     0
#define DRIVE_NO_ROOT_DIR 1
#define DRIVE_REMOVABLE   2
#define DRIVE_FIXED       3
#define DRIVE_REMOTE      4
#define DRIVE_CDROM       5
#define DRIVE_RAMDISK     6

/* GDI / DIB constants */
#define BI_RGB            0
#define DIB_RGB_COLORS    0
#define DIB_PAL_COLORS    1
#define SRCCOPY           0x00CC0020u
#define PC_RESERVED       0x01

/* MessageBox / Menu / Sync / Registry constants */
#define MB_OK              0x00000000u
#define MB_OKCANCEL        0x00000001u
#define MB_ICONHAND        0x00000010u
#define MB_ICONSTOP        0x00000010u
#define MB_ICONERROR       0x00000010u
#define MB_ICONEXCLAMATION 0x00000030u
#define MB_ICONWARNING     0x00000030u
#define MB_ICONASTERISK    0x00000040u
#define IDOK               1
#define IDCANCEL           2

#define MF_BYCOMMAND       0x00000000u
#define MF_ENABLED         0x00000000u
#define MF_GRAYED          0x00000001u
#define MF_DISABLED        0x00000002u
#define MF_UNCHECKED       0x00000000u
#define MF_CHECKED         0x00000008u

#define INFINITE           0xFFFFFFFFu
#define WAIT_OBJECT_0      0u

#define HKEY_CURRENT_USER  ((HKEY)(uintptr_t)0x80000001u)
#define ERROR_SUCCESS      0L
#define REG_DWORD          4u

/* Shimmed Win32 APIs (implemented in port/platform_sdl.c) */
HFILE lvns3_OpenFile(LPCSTR lpFileName, LPOFSTRUCT lpReOpenBuff, UINT uStyle);
UINT  lvns3_lread(HFILE hFile, LPVOID lpBuffer, UINT uBytes);
UINT  lvns3_lwrite(HFILE hFile, LPCSTR lpBuffer, UINT uBytes);
LONG  lvns3_llseek(HFILE hFile, LONG lOffset, int iOrigin);
HFILE lvns3_lclose(HFILE hFile);
UINT  lvns3_GetDriveTypeA(LPCSTR lpRootPathName);

BOOL  lvns3_AnimatePalette(HPALETTE hPal, UINT iStartIndex, UINT cEntries,
                           const PALETTEENTRY *ppe);
UINT  lvns3_SetPaletteEntries(HPALETTE hPal, UINT iStart, UINT cEntries,
                              const PALETTEENTRY *lppe);
int   lvns3_StretchDIBits(HDC hdc, int xDest, int yDest, int DestWidth, int DestHeight,
                          int xSrc, int ySrc, int SrcWidth, int SrcHeight,
                          const void *lpBits, const BITMAPINFO *lpbmi,
                          UINT iUsage, DWORD rop);
BOOL  lvns3_InvalidateRect(HWND hWnd, const RECT *lpRect, BOOL bErase);
BOOL  lvns3_UpdateWindow(HWND hWnd);
HDC   lvns3_GetDC(HWND hWnd);
HDC   lvns3_GetWindowDC(HWND hWnd);
int   lvns3_ReleaseDC(HWND hWnd, HDC hDC);
HPALETTE lvns3_SelectPalette(HDC hdc, HPALETTE hPal, BOOL bForceBkgd);
UINT  lvns3_RealizePalette(HDC hdc);

DWORD lvns3_GetTickCount(void);
void  lvns3_GetLocalTime(LPSYSTEMTIME lpSystemTime);
int   lvns3_ShowCursor(BOOL bShow);
HWND  lvns3_GetFocus(void);
BOOL  lvns3_DrawMenuBar(HWND hWnd);
HMENU lvns3_GetMenu(HWND hWnd);
BOOL  lvns3_EnableMenuItem(HMENU hMenu, UINT uIDEnableItem, UINT uEnable);
int   lvns3_MessageBoxA(HWND hWnd, LPCSTR lpText, LPCSTR lpCaption, UINT uType);
DWORD lvns3_WaitForSingleObject(HANDLE hHandle, DWORD dwMilliseconds);
BOOL  lvns3_ReleaseSemaphore(HANDLE hSemaphore, LONG lReleaseCount, LONG *lpPreviousCount);
LONG  lvns3_RegCreateKeyA(HKEY hKey, LPCSTR lpSubKey, HKEY *phkResult);
LONG  lvns3_RegSetValueExA(HKEY hKey, LPCSTR lpValueName, DWORD Reserved,
                           DWORD dwType, const BYTE *lpData, DWORD cbData);
LONG  lvns3_RegCloseKey(HKEY hKey);
int   lvns3_wsprintfA(LPSTR lpOut, LPCSTR lpFmt, ...);

/* Map Win32 symbol names cleanly to lvns3_* so linking on Windows never
 * collides with user32/gdi32/kernel32/advapi32 import libraries! */
#define OpenFile            lvns3_OpenFile
#define _lread              lvns3_lread
#define _lwrite             lvns3_lwrite
#define _llseek             lvns3_llseek
#define _lclose             lvns3_lclose
#define GetDriveTypeA       lvns3_GetDriveTypeA

#define AnimatePalette      lvns3_AnimatePalette
#define SetPaletteEntries   lvns3_SetPaletteEntries
#define StretchDIBits       lvns3_StretchDIBits
#define InvalidateRect      lvns3_InvalidateRect
#define UpdateWindow        lvns3_UpdateWindow
#define GetDC               lvns3_GetDC
#define GetWindowDC         lvns3_GetWindowDC
#define ReleaseDC           lvns3_ReleaseDC
#define SelectPalette       lvns3_SelectPalette
#define RealizePalette      lvns3_RealizePalette

#define GetTickCount        lvns3_GetTickCount
#define GetLocalTime        lvns3_GetLocalTime
#define ShowCursor          lvns3_ShowCursor
#define GetFocus            lvns3_GetFocus
#define DrawMenuBar         lvns3_DrawMenuBar
#define GetMenu             lvns3_GetMenu
#define EnableMenuItem      lvns3_EnableMenuItem
#define MessageBoxA         lvns3_MessageBoxA
#define WaitForSingleObject lvns3_WaitForSingleObject
#define ReleaseSemaphore    lvns3_ReleaseSemaphore
#define RegCreateKeyA       lvns3_RegCreateKeyA
#define RegSetValueExA      lvns3_RegSetValueExA
#define RegCloseKey         lvns3_RegCloseKey
#define wsprintfA           lvns3_wsprintfA

#endif /* LVNS3_PORT_COMPAT_H */
