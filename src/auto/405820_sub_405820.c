/* sub_405820 @ 0x405820 */
typedef struct ustruct_4 {
    char field_0;
    char field_1;
    char padding_2[282];
    unsigned int field_11c;
    char padding_120[8739];
    char field_2343;
} ustruct_4;

extern unsigned short g_434cf4[];
extern unsigned short g_434d00[];
extern unsigned short g_434d0c[];
extern unsigned short g_434d18[];
extern unsigned short g_434d24[];

unsigned int sub_405820(int a0)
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
    sub_41dd20(&v4, "LVNS3_%02d.SAV", a0, v0, v1);
    v2 = sub_40c110(&v4, &v3);
    v6 = sub_41cdb0(v2);
    if (v3 != 9028)
    {
        sub_403500(&v2);
        return 0;
    }
    if ((short)sub_405390(v6))
    {
        i = 0;
        do
        {
            v8 = i + 1;
            idx = i * 2;
            v10 = &(&v6->field_0)[idx];
            v10[90] = *(short *)(idx + (char *)&g_434cf4[0]);
            v10[96] = *(short *)(idx + (char *)&g_434d00[0]);
            v10[0x66] = *(short *)(idx + (char *)&g_434d0c[0]);
            v10[108] = *(short *)(idx + (char *)&g_434d18[0]);
            v10[114] = *(short *)(idx + (char *)&g_434d24[0]);
            i = v8;
        } while (i < 6);
        sub_405300(v6);
        v5 = 1;
        sub_40c210(&v4, v6, 9028);
    }
    sub_403500(&v2);
    return v5;
}
