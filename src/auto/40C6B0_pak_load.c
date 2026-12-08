/* pak_load @ 0x40C6B0 -- load file from game dir or LVNS3DAT/LVNS3SCN.PAK (a2: 0=DAT, 1=SCN) and decrypt */
typedef struct OFSTRUCT {
    Byte cBytes;
    Byte fFixedDisk;
    unsigned short nErrCode;
    unsigned short Reserved1;
    unsigned short Reserved2;
    CHAR szPathName[128];
} OFSTRUCT;

extern char g_pak_key;
extern int g_42766c;
extern int g_427680;
extern int g_4276e4;
extern unsigned short g_scn_pak_count;
extern int g_game_dir;
extern unsigned int g_scn_pak_index;
extern unsigned int g_dat_pak_index;
extern unsigned short g_dat_pak_count;

unsigned int pak_load(int a0, unsigned int *a1, unsigned int a2)
{
    int v9;  // ebx
    unsigned int count;  // esi
    int v19;  // ebx
    unsigned int v20;  // eax
    char *v21;  // edx
    unsigned int v22;  // edx
    unsigned int v23;  // esi
    unsigned int v24;  // eax
    int v25;  // edi
    unsigned int v26;  // edx
    void* v27;  // ebx
    int v28;  // ebp
    unsigned int v11;  // edi
    unsigned int v29;  // ecx
    unsigned int v30;  // ecx
    unsigned int v13;  // ecx
    unsigned int v14;  // edx
    int v15;  // eax
    char v16;  // bl
    unsigned int i;  // esi
    unsigned int v18;  // edi
    unsigned int v0;  // [bp-0x20c]
    unsigned int v1;  // [bp-0x1f4]
    unsigned int v2;  // [bp-0x1f0]
    unsigned int v3;  // [bp-0x1ec]
    int v4;  // [bp-0x1e8]
    char v5[12];  // [bp-0x1e4], Other Possible Types: char, unsigned int
    Byte v6[80];  // [bp-0x1d8]
    Byte v7[256];  // [bp-0x188]
    OFSTRUCT v8;  // [bp-0x88]

    if (!a2)
    {
        v4 = "LVNS3DAT.PAK";
        v0 = g_dat_pak_index;
        v2 = g_dat_pak_count;
    }
    else
    {
        v4 = "LVNS3SCN.PAK";
        v0 = g_scn_pak_index;
        v2 = g_scn_pak_count;
    }
    str_format(v7, "%s\\%s", &g_game_dir, a0);
    v9 = OpenFile(v7, &v8, 0);
    if (v9 != -0x1)
    {
        count = file_size(v9);
        v11 = mem_alloc(count, a0);
        if (!v11)
        {
            _lclose(v9);
            str_format(v6, &g_42766c, a0);
            game_exit(v6);
            return 0;
        }
        _lread(v9, mem_lock(v11), count);
        _lclose(v9);
        v0 = v11;
    }
    else
    {
        v13 = mem_lock(v0);
        strncpy(v5, "           ", 11);
        v14 = 0;
        v15 = 0;
        do
        {
            v14 += 1;
            v16 = *(char *)(a0 + v14 - 1);
            if (*(char *)(a0 + v14 - 1) != 46)
            {
                if (v16 >= 97 && v16 <= 122)
                    v16 -= 32;
                (&v5)[v15] = v16;
            }
            else
            {
                v15 = 7;
            }
            v15 += 1;
        } while (v15 < 11);
        i = 0;
        v1 = 0xffffffff;
        v3 = v2;
        while ((int)i < (int)v3)
        {
            v18 = 1;
            v19 = 0;
            v20 = (int)(v3 + i) / 2;
            do
            {
                v21 = v20 * 24 + v19;
                if ((char)v21[v13] > (char)(&v5)[v19])
                {
                    v3 = v20;
                    goto LABEL_40c862;
                }
                else if (v21[v13] < (&v5)[v19])
                {
                    i = v20 + 1;
LABEL_40c862:
                    v18 = 0;
                    break;
                }
                v19 += 1;
            } while (v19 < 11);
            if (v18 == 1)
            {
                v1 = v20;
                break;
            }
        }
        if (v1 == -0x1)
        {
            v22 = 0;
            v23 = 0;
            if ((int)v2 > 0)
            {
                do
                {
                    v24 = 1;
                    v25 = 0;
                    do
                    {
                        if (*(char *)(v22 + v25 + v13) != (&v5)[v25])
                        {
                            v24 = 0;
                            break;
                        }
                        v25 += 1;
                    } while (v25 < 11);
                    if (v24 == 1)
                    {
                        v1 = v23;
                        break;
                    }
                    v22 += 24;
                    v23 += 1;
                } while ((int)v23 < (int)v2);
            }
            if (v1 == -0x1)
            {
                mem_unlock(v0);
                str_format(v6, &g_4276e4, a0);
                game_exit(v6);
                return 0;
            }
        }
        v26 = v1 * 3;
        count = *(int *)(v13 + v26 * 8 + 16);
        v5 = *(int *)(v13 + v26 * 8 + 12);
        str_format(v6, "pk:%s", a0);
        v11 = mem_alloc(count, v6);
        if (!v11)
        {
            mem_unlock(v0);
            str_format(v6, &g_42766c, a0);
            game_exit(v6);
            return 0;
        }
        v27 = mem_lock(v11);
        str_format(v7, "%s\\%s", &g_game_dir, v4);
        v28 = OpenFile(v7, &v8, 0);
        if (v28 == -0x1)
        {
            mem_unlock(v11);
            mem_free(v11);
            mem_unlock(v0);
            str_format(v6, &g_427680, v4);
            game_exit(v6);
            return 0;
        }
        _llseek(v28, v5, 0);
        _lread(v28, v27, count);
        _lclose(v28);
        v29 = 0;
        if ((int)count > 0)
        {
            do
            {
                v30 = v29 + 1;
                *(v30 + (char *)v27 - 1) = *(v30 + (char *)v27 - 1) - (&g_pak_key)[v29 % 11];
                v29 = v30;
            } while ((int)count > (int)v29);
        }
        mem_unlock(v11);
        v0 = v0;
    }
    mem_unlock(v0);
    *a1 = count;
    return v11;
}
