/* file_exists @ 0x40C2B0 -- check whether a file exists in the game directory (OpenFile OF_EXIST) */
typedef struct OFSTRUCT {
    Byte cBytes;
    Byte fFixedDisk;
    unsigned short nErrCode;
    unsigned short Reserved1;
    unsigned short Reserved2;
    CHAR szPathName[128];
} OFSTRUCT;

extern int g_game_dir;

int file_exists(int a0)
{
    Byte v0[256];  // [bp-0x188]
    OFSTRUCT v1;  // [bp-0x88]

    str_format(v0, "%s\\%s", &g_game_dir, a0);
    return -((unsigned int)(OpenFile(v0, &v1, 0x4000) + 1) < 1) + 1;
}
