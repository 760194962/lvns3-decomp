/* sub_41dcb0 @ 0x41DCB0 */
extern int g_42a3d8;

HGLOBAL sub_41dcb0(unsigned int *a0, unsigned int a1)
{
    HGLOBAL v2;  // esi
    unsigned int v0;  // [bp-0x5c]
    Byte v1[80];  // [bp-0x50]

    v0 = a1;
    v2 = sub_41cbc0(*a0);
    if (v2)
    {
        sub_41dbd0(sub_41cdb0(v2), a0);
        sub_41cdd0(v2);
        return v2;
    }
    sub_41dd20(v1, &g_42a3d8);
    sub_403530(v1);
    return NULL;
}
