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

extern int ctx_wait_since_0;
extern int ctx_wait_since_1;
extern int ctx_wait_since_2;
extern int ctx_wait_since_3;
extern int ctx_wait_since_4;
extern int ctx_wait_since_5;
extern int ctx_wait_since_6;
extern int ctx_wait_since_7;
extern int ctx_wait_since_8;
extern int ctx_wait_since_9;
extern int ctx_wait_since_10;
extern int ctx_wait_since_11;
extern int ctx_wait_since_12;
extern int ctx_wait_since_13;
extern int ctx_wait_since_14;
extern int ctx_wait_since_15;
extern int ctx_wait_since_16;
extern int ctx_wait_since_17;
extern int ctx_wait_since_18;
extern int ctx_wait_since_19;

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
