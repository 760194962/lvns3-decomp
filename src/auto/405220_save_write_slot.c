/* save_write_slot @ 0x405220 -- copy 9028-byte save buffer (*g_gs_save), stamp GetLocalTime at +0x1B2, save_encode, write LVNS3_%02d.SAV */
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

extern st_405220_0 *g_gs_save;

void save_write_slot(short a0)
{
    short i;  // dx
    char *v5;  // esi
    short v6;  // dx
    int v0;  // [bp-0x58]
    int v1;  // [bp-0x54]
    SYSTEMTIME v2;  // [bp-0x50]
    char v3;  // [bp-0x40]

    v1 = mem_alloc(9043, "save tmp", v0);
    i = 0;
    v5 = mem_lock(v1);
    do
    {
        v6 = i + 1;
        v5[i] = *(char *)&g_gs_save[i];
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
    save_encode(v5);
    str_format(&v3, "LVNS3_%02d.SAV", a0);
    file_save(&v3, v5, 9028);
    handle_free(&v1);
    return;
}
