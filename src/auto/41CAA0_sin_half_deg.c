/* sin_half_deg @ 0x41CAA0 -- Q15 fixed-point sine for half-degrees (0..720) using quarter-wave table g_sin_table (step 2) */
extern unsigned short g_sin_table[];

unsigned int sin_half_deg(unsigned short a0)
{
    unsigned int v0;  // esi
    unsigned int v1;  // esi
    unsigned short v2;  // ax
    unsigned int v3;  // eax
    unsigned int v4;  // eax

    v1 = _INSERT(v0, 0, a0);
    if ((short)v1 > 720)
    {
        v2 = (unsigned short)((unsigned short)(v1 - 1) / 720) * 64816;
        *(unsigned short *)&v1 = (unsigned short)v1 + v2;
    }
    v3 = _INSERT(CONCAT(v2, 0), 0, v1);
    if ((short)v1 > 360)
        v3 = v1 - 360;
    if ((short)v3 > 180)
        *(unsigned short *)&v3 = 360 - (unsigned short)v3;
    v4 = _INSERT((short)v3, 0, g_sin_table[2 * (unsigned short)v3]);
    if ((short)v1 > 360)
        *(unsigned short *)&v4 = -(unsigned short)v4;
    return v4;
}
