#include "match.h"

// SYMBOL 0x42A050 g_sin_table

extern short g_sin_table[];

// FUNCTION 0x41C9E0
short sin_deg(short a)
{
    short b, r;

    if (a > 360)
        a -= (WORD)(a - 1) / (WORD)360 * 360;
    b = a;
    if (a > 180)
        b = a - 180;
    if (b > 90)
        b = 180 - b;
    r = g_sin_table[b * 4];
    if (a > 180)
        r = -r;
    return r;
}

// FUNCTION 0x41CA40
short cos_deg(short a)
{
    short b, r;

    a += 90;
    if (a > 360)
        a -= (WORD)(a - 1) / (WORD)360 * 360;
    b = a;
    if (a > 180)
        b = a - 180;
    if (b > 90)
        b = 180 - b;
    r = g_sin_table[b * 4];
    if (a > 180)
        r = -r;
    return r;
}

// FUNCTION 0x41CAA0
short sin_half_deg(short a)
{
    short b, r;

    if (a > 720)
        a -= (WORD)(a - 1) / (WORD)720 * 720;
    b = a;
    if (a > 360)
        b = a - 360;
    if (b > 180)
        b = 360 - b;
    r = g_sin_table[b * 2];
    if (a > 360)
        r = -r;
    return r;
}

// FUNCTION 0x41CB00
short cos_half_deg(short a)
{
    short b, r;

    a += 180;
    if (a > 720)
        a -= (WORD)(a - 1) / (WORD)720 * 720;
    b = a;
    if (a > 360)
        b = a - 360;
    if (b > 180)
        b = 360 - b;
    r = g_sin_table[b * 2];
    if (a > 360)
        r = -r;
    return r;
}
