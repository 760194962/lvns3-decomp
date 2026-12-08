/* sub_40c6b0 @ 0x40C6B0 */
typedef struct OFSTRUCT {
    Byte cBytes;
    Byte fFixedDisk;
    unsigned short nErrCode;
    unsigned short Reserved1;
    unsigned short Reserved2;
    CHAR szPathName[128];
} OFSTRUCT;

extern char g_427660;
extern int g_42766c;
extern int g_427680;
extern int g_4276e4;
extern unsigned short g_432350;
extern int g_4323f0;
extern unsigned int g_434874;
extern unsigned int g_43b648;
extern unsigned short g_43bdf4;

unsigned int sub_40c6b0(int a0, unsigned int *a1, unsigned int a2)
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
        v0 = g_43b648;
        v2 = g_43bdf4;
    }
    else
    {
        v4 = "LVNS3SCN.PAK";
        v0 = g_434874;
        v2 = g_432350;
    }
    sub_41dd20(v7, "%s\\%s", &g_4323f0, a0);
    v9 = OpenFile(v7, &v8, 0);
    if (v9 != -0x1)
    {
        count = sub_40c300(v9);
        v11 = sub_41cbc0(count, a0);
        if (!v11)
        {
            _lclose(v9);
            sub_41dd20(v6, &g_42766c, a0);
            sub_403530(v6);
            return 0;
        }
        _lread(v9, sub_41cdb0(v11), count);
        _lclose(v9);
        v0 = v11;
    }
    else
    {
        v13 = sub_41cdb0(v0);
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
                sub_41cdd0(v0);
                sub_41dd20(v6, &g_4276e4, a0);
                sub_403530(v6);
                return 0;
            }
        }
        v26 = v1 * 3;
        count = *(int *)(v13 + v26 * 8 + 16);
        v5 = *(int *)(v13 + v26 * 8 + 12);
        sub_41dd20(v6, "pk:%s", a0);
        v11 = sub_41cbc0(count, v6);
        if (!v11)
        {
            sub_41cdd0(v0);
            sub_41dd20(v6, &g_42766c, a0);
            sub_403530(v6);
            return 0;
        }
        v27 = sub_41cdb0(v11);
        sub_41dd20(v7, "%s\\%s", &g_4323f0, v4);
        v28 = OpenFile(v7, &v8, 0);
        if (v28 == -0x1)
        {
            sub_41cdd0(v11);
            sub_41ccb0(v11);
            sub_41cdd0(v0);
            sub_41dd20(v6, &g_427680, v4);
            sub_403530(v6);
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
                *(v30 + (char *)v27 - 1) = *(v30 + (char *)v27 - 1) - (&g_427660)[v29 % 11];
                v29 = v30;
            } while ((int)count > (int)v29);
        }
        sub_41cdd0(v11);
        v0 = v0;
    }
    sub_41cdd0(v0);
    *a1 = count;
    return v11;
}
