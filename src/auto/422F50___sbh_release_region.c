/* __sbh_release_region @ 0x422F50 -- MSVC 4.2 CRT SBH (sbheap.c): VirtualFree(MEM_RELEASE) region, unlink and free descriptor */
typedef struct st_422f50_2 {
    struct st_422f50_0 *field_0;
    struct st_422f50_1 *field_4;
    char padding_8[2056];
    void* field_810;
} st_422f50_2;

typedef struct ustruct_11 {
    void* field_0;
    void* field_4;
    unsigned int field_8;
    unsigned int field_c;
    char field_10;
    char padding_11[1023];
    char field_410;
    char padding_411[1023];
    void* field_810;
} ustruct_11;

typedef struct st_422f50_1 {
    struct st_422f50_0 *field_0;
} st_422f50_1;

typedef struct st_422f50_0 {
    char padding_0[4];
    struct st_422f50_1 *field_4;
} st_422f50_0;

typedef struct st_422f50_3 {
    struct st_422f50_0 *field_0;
    struct st_422f50_1 *field_4;
    char padding_8[2056];
    unsigned int field_810;
} st_422f50_3;

extern ustruct_11 g_42eb60;
extern unsigned int g_42f370;
extern st_422f50_3 *g_42f374;
extern HANDLE g_43fdb0;

void __sbh_release_region(st_422f50_2 *a0)
{
    VirtualFree(a0->field_810, NULL, MEM_RELEASE);
    if (g_42f374 == a0)
        g_42f374 = a0->field_4;
    if (a0 != &g_42eb60.field_0)
    {
        *(struct st_422f50_0 **)a0->field_4 = a0->field_0;
        a0->field_0->field_4 = a0->field_4;
        HeapFree(g_43fdb0, HEAP_NONE, a0);
    }
    else
    {
        g_42f370 = 0;
    }
    return;
}
