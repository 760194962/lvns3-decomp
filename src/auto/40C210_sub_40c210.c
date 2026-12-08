/* sub_40c210 @ 0x40C210 */
typedef struct OFSTRUCT {
    Byte cBytes;
    Byte fFixedDisk;
    unsigned short nErrCode;
    unsigned short Reserved1;
    unsigned short Reserved2;
    CHAR szPathName[128];
} OFSTRUCT;

extern int g_427680;
extern int g_4323f0;

unsigned int sub_40c210(int a0)
{
    int v7;  // esi
    int v0;  // [bp-0x1e0]
    int v1;  // [bp-0x1dc]
    Byte v2[80];  // [bp-0x1d8]
    Byte v3[256];  // [bp-0x188]
    OFSTRUCT v4;  // [bp-0x88]
    PSTR v5;  // [bp+0x8]
    unsigned int count;  // [bp+0xc]

    sub_41dd20(v3, "%s\\%s", &g_4323f0, a0, v0, v1);
    v7 = OpenFile(v3, &v4, 0x1000);
    if (v7 != -0x1)
    {
        _lwrite(v7, v5, count);
        _lclose(v7);
        return 1;
    }
    sub_41dd20(v2, &g_427680, a0);
    sub_403530(v2);
    return 0;
}
