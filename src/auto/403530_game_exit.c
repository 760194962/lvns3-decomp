/* game_exit @ 0x403530 -- optional MB_ICONSTOP MessageBoxA, clear screen, ChangeDisplaySettingsA if fullscreen, DeleteObject(g_hpal), PostQuitMessage, game_shutdown, exit(1) */
typedef struct DEVMODEA {
    Byte dmDeviceName[32];
    unsigned short dmSpecVersion;
    unsigned short dmDriverVersion;
    unsigned short dmSize;
    unsigned short dmDriverExtra;
    enum DEVMODE_FIELD_FLAGS dmFields;
    union {
        _Anonymous1_e__Struct Anonymous1;
        _Anonymous2_e__Struct Anonymous2;
    } Anonymous1;
    enum DEVMODE_COLOR dmColor;
    enum DEVMODE_DUPLEX dmDuplex;
    short dmYResolution;
    enum DEVMODE_TRUETYPE_OPTION dmTTOption;
    enum DEVMODE_COLLATE dmCollate;
    Byte dmFormName[32];
    unsigned short dmLogPixels;
    unsigned int dmBitsPerPel;
    unsigned int dmPelsWidth;
    unsigned int dmPelsHeight;
    union {
        unsigned int dmDisplayFlags;
        unsigned int dmNup;
    } Anonymous2;
    unsigned int dmDisplayFrequency;
    unsigned int dmICMMethod;
    unsigned int dmICMIntent;
    unsigned int dmMediaType;
    unsigned int dmDitherType;
    unsigned int dmReserved1;
    unsigned int dmReserved2;
    unsigned int dmPanningWidth;
    unsigned int dmPanningHeight;
} DEVMODEA;

typedef struct _Anonymous2_e__Struct {
    unsigned int TlNumberOfBuffers;
    unsigned int TlMinimumBuffers;
    unsigned int TlMaximumBuffers;
    unsigned int TlFreeBuffers;
    unsigned int TlBufferSize;
    unsigned int TlEventsLost;
    unsigned int TlLoggerThreadId;
    unsigned int TlBuffersWritten;
    unsigned int TlLogHandle;
    PWSTR TlLogFileName;
} _Anonymous2_e__Struct;

typedef struct _Anonymous1_e__Struct {
    unsigned int PdlAutoNameInterval;
    unsigned int PdlAutoNameUnits;
    PWSTR PdlCommandFilename;
    PWSTR PdlCounterList;
    unsigned int PdlAutoNameFormat;
    unsigned int PdlSampleInterval;
    FILETIME PdlLogStartTime;
    FILETIME PdlLogEndTime;
} _Anonymous1_e__Struct;

typedef struct FILETIME {
    unsigned int dwLowDateTime;
    unsigned int dwHighDateTime;
} FILETIME;

extern Byte g_425140;
extern HWND g_hwnd;
extern int g_front_buffer;
extern int g_back_buffer;
extern unsigned short g_window_mode;
extern HGDIOBJ g_hpal;

void game_exit(PSTR a0)
{
    if (a0)
    {
        ShowCursor(1);
        MessageBoxA(g_hwnd, a0, &g_425140, MB_ICONSTOP);
        ShowCursor(0);
    }
    buf_clear_show(g_front_buffer);
    blit_back_to_front(0);
    if (g_window_mode == 40000)
        ChangeDisplaySettingsA(NULL, 0);
    DeleteObject(g_hpal);
    mem_free(g_back_buffer);
    mem_free(g_front_buffer);
    PostQuitMessage(0);
    game_shutdown();
    exit(1);
    return;
}
