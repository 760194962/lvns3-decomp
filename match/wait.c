#include "match.h"

// FUNCTION 0x403FA0
void wait_ticks(short n)
{
    DWORD t0;

    if (n) {
        t0 = GetTickCount();
        do {
            pump_messages();
        } while (abs(GetTickCount() - t0) <= n * 10 && g_skip != 1);
    }
}

// FUNCTION 0x403FF0
DWORD tick(void)
{
    return GetTickCount();
}

CTX(2, 0, wait_since)

// FUNCTION 0x404000
void wait_since(DWORD t0, short n)
{
    do {
        pump_messages();
    } while (abs(GetTickCount() - t0) <= n * 10 && g_skip != 1);
}

// FUNCTION 0x404040
void wait_confirm(void)
{
    g_input_flags &= ~0x60;
    while (!(g_input_flags & 0x60))
        pump_messages();
    g_input_flags &= ~0x60;
}

// FUNCTION 0x404070
void wait_click(void)
{
    g_input_flags &= ~0x70;
    while (!(g_input_flags & 0x70))
        pump_messages();
}
