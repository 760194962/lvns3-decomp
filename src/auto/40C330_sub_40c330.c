/* sub_40c330 @ 0x40C330 */
typedef struct OFSTRUCT {
    Byte cBytes;
    Byte fFixedDisk;
    unsigned short nErrCode;
    unsigned short Reserved1;
    unsigned short Reserved2;
    CHAR szPathName[128];
} OFSTRUCT;

typedef struct st_40c330_0 {
    char padding_0[11];
    char field_b;
} st_40c330_0;

extern char g_427660;
extern int g_42766c;
extern int g_427680;
extern int g_4276c4;
extern unsigned short g_432350;
extern int g_4323f0;
extern void g_434874;
extern void g_43b648;
extern unsigned short g_43bdf4;

unsigned int sub_40c330(void)
{
    int v8;  // edi
    int v9;  // eax
    unsigned int count;  // ebp
    st_40c330_0 *v19;  // ebx
    unsigned int k;  // ecx
    unsigned int v21;  // ecx
    unsigned int l;  // eax
    st_40c330_0 *iter;  // ebx
    unsigned int count1;  // ebp
    st_40c330_0 *v11;  // ebx
    unsigned int i;  // ecx
    unsigned int v13;  // ecx
    int j;  // eax
    st_40c330_0 *node;  // ebx
    int v16;  // edi
    int v17;  // eax
    int v0;  // [bp-0x1e8]
    int v1;  // [bp-0x1e4]
    int v2;  // [bp-0x1e0]
    int v3;  // [bp-0x1dc]
    Byte v4[80];  // [bp-0x1d8]
    Byte v5[256];  // [bp-0x188]
    OFSTRUCT v6;  // [bp-0x88]

    sub_41dd20(v5, "%s\\%s", &g_4323f0, "LVNS3DAT.PAK", v0, v1, v2, v3);
    v8 = OpenFile(v5, &v6, 0);
    if (v8 == -0x1)
    {
        sub_41dd20(v4, &g_427680, v5);
        sub_403530(v4);
        return 0;
    }
    _lread(v8, v4, 8);
    v9 = 0;
    do
    {
        if (*(char *)(v9 + 4355672) != v4[v9])
        {
            sub_41dd20(v4, &g_4276c4, v5);
            sub_403530(v4);
            return 0;
        }
        v9 += 1;
    } while (v9 < 8);
    _lread(v8, &g_43bdf4, 2);
    count1 = g_43bdf4 * 24;
    *(unsigned int *)&g_43b648 = sub_41cbc0(count1, "PACK FILE INDEX");
    if (!*(int *)&g_43b648)
    {
        _lclose(v8);
        sub_41dd20(v4, &g_42766c, "LVNS3DAT.PAK");
        sub_403530(v4);
        return 0;
    }
    v11 = GlobalLock(*(int *)&g_43b648);
    _llseek(v8, -count1, 2);
    _lread(v8, v11, count1);
    _lclose(v8);
    i = 0;
    if ((int)count1 > 0)
    {
        do
        {
            v13 = i + 1;
            *(&v11->padding_0[v13] - 1) = *(&v11->padding_0[v13] - 1) - (&g_427660)[i % 11];
            i = v13;
        } while ((int)i < (int)count1);
    }
    j = 0;
    if (g_43bdf4 > 0)
    {
        node = &v11->field_b;
        do
        {
            node->padding_0[0] = 0;
            node += 2;
            j += 1;
        } while (g_43bdf4 > j);
    }
    sub_41cdd0(*(int *)&g_43b648);
    sub_41dd20(v5, "%s\\%s", &g_4323f0, "LVNS3SCN.PAK");
    v16 = OpenFile(v5, &v6, 0);
    if (v16 == -0x1)
    {
        sub_41dd20(v4, &g_427680, v5);
        sub_403530(v4);
        return 0;
    }
    _lread(v16, v4, 8);
    v17 = 0;
    do
    {
        if (*(char *)(v17 + 4355672) != v4[v17])
        {
            sub_41dd20(v4, &g_4276c4, v5);
            sub_403530(v4);
            return 0;
        }
        v17 += 1;
    } while (v17 < 8);
    _lread(v16, &g_432350, 2);
    count = g_432350 * 24;
    *(unsigned int *)&g_434874 = sub_41cbc0(count, "SCN FILE INDEX");
    if (!*(int *)&g_434874)
    {
        _lclose(v16);
        sub_41dd20(v4, &g_42766c, "LVNS3SCN.PAK");
        sub_403530(v4);
        return 0;
    }
    v19 = GlobalLock(*(int *)&g_434874);
    _llseek(v16, -count, 2);
    _lread(v16, v19, count);
    _lclose(v16);
    k = 0;
    if ((int)count > 0)
    {
        do
        {
            v21 = k + 1;
            *(&v19->padding_0[v21] - 1) = *(&v19->padding_0[v21] - 1) - (&g_427660)[k % 11];
            k = v21;
        } while ((int)k < (int)count);
    }
    l = 0;
    if (g_432350 > 0)
    {
        iter = &v19->field_b;
        do
        {
            iter->padding_0[0] = 0;
            iter += 2;
            l += 1;
        } while (g_432350 > (int)l);
    }
    sub_41cdd0(*(int *)&g_434874);
    return 1;
}
