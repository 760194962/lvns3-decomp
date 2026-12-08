/* sub_405220 @ 0x405220 */
typedef struct SYSTEMTIME {
    unsigned short wYear;
    unsigned short wMonth;
    unsigned short wDayOfWeek;
    unsigned short wDay;
    unsigned short wHour;
    unsigned short wMinute;
    unsigned short wSecond;
    unsigned short wMilliseconds;
} SYSTEMTIME;

typedef struct st_405220_0 {
    char field_0;
} st_405220_0;

extern st_405220_0 *g_428570;

void sub_405220(short a0)
{
    short i;  // dx
    char *v5;  // esi
    short v6;  // dx
    int v0;  // [bp-0x58]
    int v1;  // [bp-0x54]
    SYSTEMTIME v2;  // [bp-0x50]
    char v3;  // [bp-0x40]

    v1 = sub_41cbc0(9043, "save tmp", v0);
    i = 0;
    v5 = sub_41cdb0(v1);
    do
    {
        v6 = i + 1;
        v5[i] = *(char *)&g_428570[i];
        i = v6;
    } while ((unsigned short)i < 9028);
    GetLocalTime(&v2);
    v5[434] = *(char *)&v2;
    v5[435] = *(char *)((void*)&v2.wYear + 1);
    v5[436] = *(char *)((void*)&v2 + 2);
    v5[437] = *(char *)((void*)&v2 + 6);
    v5[438] = *(char *)((void*)&v2 + 8);
    v5[439] = *(char *)((void*)&v2 + 10);
    v5[440] = *(char *)((void*)&v2 + 12);
    sub_405300(v5);
    sub_41dd20(&v3, "LVNS3_%02d.SAV", a0);
    sub_40c210(&v3, v5, 9028);
    sub_403500(&v1);
    return;
}
