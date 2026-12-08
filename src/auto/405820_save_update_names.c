/* save_update_names @ 0x405820 -- read LVNS3_%02d.SAV, overwrite 5x6 hero name glyphs (+0xB4..+0xEF) from g_hero_names, re-encode and write back */
typedef struct ustruct_4 {
    char field_0;
    char field_1;
    char padding_2[282];
    unsigned int field_11c;
    char padding_120[8739];
    char field_2343;
} ustruct_4;

extern unsigned short g_hero_names[];
extern unsigned short g_434d00[];
extern unsigned short g_434d0c[];
extern unsigned short g_434d18[];
extern unsigned short g_434d24[];

unsigned int save_update_names(int a0)
{
    short v5;  // si
    ustruct_4 *v6;  // edi
    short i;  // cx
    short v8;  // cx
    unsigned int idx;  // esi
    unsigned short *v10;  // edx
    int v0;  // [bp-0x50]
    int v1;  // [bp-0x4c]
    int v2;  // [bp-0x48]
    char v3;  // [bp-0x44], Other Possible Types: unsigned int
    char v4;  // [bp-0x40]

    v5 = 0;
    str_format(&v4, "LVNS3_%02d.SAV", a0, v0, v1);
    v2 = file_load(&v4, &v3);
    v6 = mem_lock(v2);
    if (v3 != 9028)
    {
        handle_free(&v2);
        return 0;
    }
    if ((short)save_decode(v6))
    {
        i = 0;
        do
        {
            v8 = i + 1;
            idx = i * 2;
            v10 = &(&v6->field_0)[idx];
            v10[90] = *(short *)(idx + (char *)&g_hero_names[0]);
            v10[96] = *(short *)(idx + (char *)&g_434d00[0]);
            v10[0x66] = *(short *)(idx + (char *)&g_434d0c[0]);
            v10[108] = *(short *)(idx + (char *)&g_434d18[0]);
            v10[114] = *(short *)(idx + (char *)&g_434d24[0]);
            i = v8;
        } while (i < 6);
        save_encode(v6);
        v5 = 1;
        file_save(&v4, v6, 9028);
    }
    handle_free(&v2);
    return v5;
}
