/* __sbh_find_block @ 0x423090 -- MSVC 4.2 CRT SBH (sbheap.c): locate SBH region, 4 KB page, and alloc_map entry for a pointer */
typedef struct st_423090_0 {
    struct st_423090_0 *field_0;
    char padding_4[2060];
    unsigned int field_810;
} st_423090_0;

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

extern ustruct_11 g_42eb60;

unsigned int __sbh_find_block(unsigned int a0, st_423090_0 **a1, unsigned int *a2)
{
    st_423090_0 *v0;  // ecx
    st_423090_0 *v1;  // ecx
    unsigned int v2;  // eax
    unsigned int v3;  // ecx

    v0 = &g_42eb60.field_0;
    while (1)
    {
        v1 = v0;
        v2 = v1->field_810;
        if (v2 && v2 < a0 && v2 + 0x400000 > a0)
        {
            *a1 = v1;
            v3 = a0 & 0xfffff000;
            *a2 = v3;
            return ((int)(a0 - v3 - 0x100) >> 4) + v3 + 8;
        }
        v0 = v1->field_0;
        if (v1->field_0 == &g_42eb60.field_0)
            return 0;
    }
}
