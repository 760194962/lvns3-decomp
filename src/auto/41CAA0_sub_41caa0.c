/* sub_41caa0 @ 0x41CAA0 */
extern unsigned short g_42a050[];

unsigned int sub_41caa0(unsigned short a0)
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
    v4 = _INSERT((short)v3, 0, g_42a050[2 * (unsigned short)v3]);
    if ((short)v1 > 360)
        *(unsigned short *)&v4 = -(unsigned short)v4;
    return v4;
}
