/* sub_41cb00 @ 0x41CB00 */
extern unsigned short g_42a050[];

unsigned int sub_41cb00(unsigned short a0)
{
    unsigned int v0;  // esi
    unsigned short v1;  // ax
    unsigned int v2;  // eax
    unsigned int v3;  // eax

    v0 = _INSERT(CONCAT(a0, 0), 0, a0 + 180);
    if ((short)v0 > 720)
    {
        v1 = (unsigned short)((unsigned short)(v0 - 1) / 720) * 64816;
        *(unsigned short *)&v0 = (unsigned short)v0 + v1;
    }
    v2 = _INSERT(CONCAT(v1, 0), 0, v0);
    if ((short)v0 > 360)
        v2 = v0 - 360;
    if ((short)v2 > 180)
        *(unsigned short *)&v2 = 360 - (unsigned short)v2;
    v3 = _INSERT((short)v2, 0, g_42a050[2 * (unsigned short)v2]);
    if ((short)v0 > 360)
        *(unsigned short *)&v3 = -(unsigned short)v3;
    return v3;
}
