/* __sbh_free_block @ 0x4230F0 -- MSVC 4.2 CRT SBH (sbheap.c): mark paragraphs free in page alloc_map; decommit at 32 empty pages */
typedef struct st_4230f0_0 {
    char padding_0[16];
    char field_10;
    char padding_11[1023];
    char field_410;
    char padding_411[1023];
    unsigned int field_810;
} st_4230f0_0;

extern unsigned int g_42f378;

void __sbh_free_block(st_4230f0_0 *a0, unsigned int a1, char *a2)
{
    st_4230f0_0 *v0;  // ecx

    v0 = &a0->padding_0[(int)(a1 - a0->field_810) >> 12];
    v0->field_10 = v0->field_10 + *a2;
    *a2 = 0;
    v0->field_410 = 241;
    if (v0->field_10 != 240)
        return;
    g_42f378 = g_42f378 + 1;
    if (g_42f378 != 32)
        return;
    __sbh_decommit_pages(16);
    return;
}
