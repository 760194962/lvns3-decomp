/* random_byte @ 0x403860 -- random number; (r*n)>>8 picks 0..n-1 (opening CG shuffle) */
extern unsigned short g_rng_state;

unsigned short random_byte(unsigned short a0)
{
    unsigned int v0;  // 4183
    unsigned int v1;  // 4185
    unsigned short v2;  // dx
    unsigned short v3;  // cx
    unsigned short v4;  // cx

    if (a0 == 2)
    {
        v0 = _ccall(5, g_rng_state & 0x8000, 1, 0);
        v1 = _ccall(5, g_rng_state & 16, 1, 0);
        v2 = (unsigned short)(-(v0 & 1) + 1) ^ (unsigned short)((-(v1 & 1) & 0xffff) + 1);
        v3 = v2 + g_rng_state * 2;
        v4 = (!((char)v2 & 1) ? v3 | 128 : v3 & 0xff7f);
    }
    else
    {
        v4 = GetTickCount();
        if (a0 == 1)
            v4 ^= g_rng_state;
    }
    g_rng_state = v4;
    return (v4 >> 8 ^ v4) & 0xff;
}
