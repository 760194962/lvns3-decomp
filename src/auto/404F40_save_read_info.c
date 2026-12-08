/* save_read_info @ 0x404F40 -- read and decrypt LVNS3_%02d.SAV header into 22-byte bookmark summary struct (name, timestamp, furthest day) for save_slot_menu */
typedef struct st_404f40_1 {
    unsigned short field_0;
    char field_2;
    char padding_3[9];
    unsigned short field_c;
    char field_e;
    char field_f;
    char field_10;
    char field_11;
    char field_12;
    char field_13;
    char field_14;
} st_404f40_1;

typedef struct st_404f40_0 {
    char padding_0[204];
    unsigned short field_cc;
    char field_ce;
    char padding_cf[227];
    char field_1b2;
    char field_1b3;
    char field_1b4;
    char field_1b5;
    char field_1b6;
    char field_1b7;
    char field_1b8;
    char field_1b9;
    char field_1ba;
} st_404f40_0;

void save_read_info(short a0, st_404f40_1 *a1)
{
    st_404f40_0 *v6;  // esi
    unsigned short *v7;  // edx
    st_404f40_1 *v8;  // edi
    unsigned int i;  // eax
    st_404f40_1 *iter;  // ecx
    unsigned int v11;  // eax
    unsigned short *v12;  // edx
    char v14;  // 4180
    int v0;  // [bp-0x54]
    int v1;  // [bp-0x50]
    int v2;  // [bp-0x4c]
    int v3;  // [bp-0x48]
    char v4;  // [bp-0x44], Other Possible Types: unsigned int
    char v5;  // [bp-0x40]

    str_format(&v5, "LVNS3_%02d.SAV", a0, v0, v1, v2);
    v3 = file_load(&v5, &v4);
    v6 = mem_lock(v3);
    if (v4 != 9028 || !(unsigned short)save_decode(v6))
    {
        goto LABEL_40502c;
    }
    else if (v6->field_1ba)
    {
LABEL_40502c:
        memset(&a1->field_c, 0, 9);
    }
    else
    {
        v7 = &v6->field_cc;
        v8 = a1;
        i = 6;
        iter = v8;
        do
        {
            v11 = i;
            v12 = v7 + 1;
            iter->field_0 = *v7;
            iter = &iter->field_2;
            i = v11 - 1;
            v7 = v12;
        } while (i);
        v8->field_c = v6->field_1b3 * 0x100 + v6->field_1b2;
        v8->field_e = v6->field_1b4;
        v8->field_f = v6->field_1b5;
        v8->field_10 = v6->field_1b6;
        v8->field_11 = v6->field_1b7;
        v8->field_12 = v6->field_1b8;
        v14 = v6->field_1b9;
        v8->field_14 = 1;
        v8->field_13 = v14;
    }
    handle_free(&v3);
    return;
}
