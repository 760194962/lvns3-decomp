/* sub_403530 @ 0x403530 */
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
extern HWND g_432384;
extern int g_43487c;
extern int g_43b630;
extern unsigned short g_43ba30;
extern HGDIOBJ g_43bdf8;

void sub_403530(PSTR a0)
{
    if (a0)
    {
        ShowCursor(1);
        MessageBoxA(g_432384, a0, &g_425140, MB_ICONSTOP);
        ShowCursor(0);
    }
    sub_403c40(g_43487c);
    blit_back_to_front(0);
    if (g_43ba30 == 40000)
        ChangeDisplaySettingsA(NULL, 0);
    DeleteObject(g_43bdf8);
    sub_41ccb0(g_43b630);
    sub_41ccb0(g_43487c);
    PostQuitMessage(0);
    sub_403150();
    sub_4219e0(1);
    return;
}
