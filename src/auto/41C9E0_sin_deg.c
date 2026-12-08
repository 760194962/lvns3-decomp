/* sin_deg @ 0x41C9E0 -- Q15 fixed-point sine for degrees (0..360) using quarter-wave table g_sin_table (step 4) */
extern unsigned short g_sin_table[];

unsigned int sin_deg(unsigned short a0)
{
    unsigned int v0;  // esi
    unsigned int v1;  // esi
    unsigned short v2;  // ax
    unsigned int v3;  // eax
    unsigned int v4;  // eax

    v1 = _INSERT(v0, 0, a0);
    if ((short)v1 > 360)
    {
        v2 = (unsigned short)((unsigned short)(v1 - 1) / 360) * 65176;
        *(unsigned short *)&v1 = (unsigned short)v1 + v2;
    }
    v3 = _INSERT(CONCAT(v2, 0), 0, v1);
    if ((short)v1 > 180)
        v3 = v1 - 180;
    if ((short)v3 > 90)
        *(unsigned short *)&v3 = 180 - (unsigned short)v3;
    v4 = _INSERT((short)v3, 0, g_sin_table[4 * (unsigned short)v3]);
    if ((short)v1 > 180)
        *(unsigned short *)&v4 = -(unsigned short)v4;
    return v4;
}
