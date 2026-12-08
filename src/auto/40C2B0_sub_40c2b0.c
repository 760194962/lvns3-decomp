/* sub_40c2b0 @ 0x40C2B0 */
typedef struct OFSTRUCT {
    Byte cBytes;
    Byte fFixedDisk;
    unsigned short nErrCode;
    unsigned short Reserved1;
    unsigned short Reserved2;
    CHAR szPathName[128];
} OFSTRUCT;

extern int g_4323f0;

int sub_40c2b0(int a0)
{
    Byte v0[256];  // [bp-0x188]
    OFSTRUCT v1;  // [bp-0x88]

    sub_41dd20(v0, "%s\\%s", &g_4323f0, a0);
    return -((unsigned int)(OpenFile(v0, &v1, 0x4000) + 1) < 1) + 1;
}
