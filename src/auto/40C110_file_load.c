/* file_load @ 0x40C110 -- read loose file from game directory into a new HGLOBAL */
typedef struct OFSTRUCT {
    Byte cBytes;
    Byte fFixedDisk;
    unsigned short nErrCode;
    unsigned short Reserved1;
    unsigned short Reserved2;
    CHAR szPathName[128];
} OFSTRUCT;

extern int g_42766c;
extern int g_427680;
extern int g_game_dir;

int file_load(int a0)
{
    int v8;  // ebx
    int v9;  // eax
    int v10;  // edi
    void* v11;  // eax
    int v0;  // [bp-0x1e8]
    int v1;  // [bp-0x1e4]
    int v2;  // [bp-0x1e0]
    int v3;  // [bp-0x1dc]
    Byte v4[80];  // [bp-0x1d8]
    Byte v5[256];  // [bp-0x188]
    OFSTRUCT v6;  // [bp-0x88]
    unsigned int *v7;  // [bp+0x8]

    str_format(v5, "%s\\%s", &g_game_dir, a0, v0, v1, v2, v3);
    v8 = OpenFile(v5, &v6, 0);
    if (v8 == -0x1)
    {
        str_format(v4, &g_427680, a0);
        game_exit(v4);
        return 0;
    }
    v9 = file_size(v8);
    *v7 = v9;
    v10 = mem_alloc(v9, a0);
    if (v10)
    {
        v11 = mem_lock(v10);
        _lread(v8, v11, *v7);
        _lclose(v8);
        mem_unlock(v10);
        return v10;
    }
    _lclose(v8);
    str_format(v4, &g_42766c, a0);
    game_exit(v4);
    return 0;
}
