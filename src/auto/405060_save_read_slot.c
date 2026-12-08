/* save_read_slot @ 0x405060 -- read LVNS3_nn.SAV into the game state; 0 if missing */
typedef struct st_405060_0 {
    char field_0;
    char padding_1[191];
    unsigned short field_c0;
    char padding_c2[10];
    unsigned short field_cc;
    char padding_ce[10];
    unsigned short field_d8;
    char padding_da[10];
    unsigned short field_e4;
    char padding_e6[212];
    char field_1ba;
} st_405060_0;

typedef struct st_405060_1 {
    char field_0;
} st_405060_1;

extern st_405060_1 *g_gs_prev;
extern st_405060_1 *g_gs_save;
extern unsigned short g_hero_names[];
extern unsigned short g_434d00[];
extern unsigned short g_434d0c[];
extern unsigned short g_434d18[];
extern unsigned short g_434d24[];
extern char g_cd_current;
extern char g_color_filter;
extern void g_vars;
extern unsigned int g_seen_flags;
extern unsigned short g_hist_count;
extern unsigned short g_435040;
extern char g_have_prev;
extern unsigned short g_437044[];
extern unsigned short g_437050[];
extern unsigned short g_43705c[];
extern unsigned short g_437068[];
extern unsigned short g_437074[];
extern unsigned short g_439394[];
extern unsigned short g_4393a0[];
extern unsigned short g_4393ac[];
extern unsigned short g_4393b8[];
extern unsigned short g_4393c4[];

unsigned short save_read_slot(short a0)
{
    unsigned short v7;  // bx
    void* iter;  // edi
    st_405060_0 *v17;  // edi
    unsigned short v18;  // ax
    unsigned short v19;  // ax
    unsigned short v20;  // ax
    unsigned short v21;  // ax
    short l;  // si
    unsigned int v23;  // ecx
    st_405060_0 *v9;  // ebp
    unsigned int v10;  // ecx
    unsigned int *node;  // edi
    unsigned int v12;  // ecx
    short k;  // cx
    short v14;  // cx
    unsigned int idx;  // edx
    unsigned short v16;  // ax
    int v0;  // [bp-0x58]
    int v1;  // [bp-0x54]
    int v2;  // [bp-0x50]
    int v3;  // [bp-0x4c]
    int v4;  // [bp-0x48]
    char v5;  // [bp-0x44], Other Possible Types: unsigned int
    char v6;  // [bp-0x40]

    str_format(&v6, "LVNS3_%02d.SAV", a0, v0, v1, v2, v3);
    v4 = file_load(&v6, &v5);
    v7 = 0;
    iter = &g_vars;
    v9 = mem_lock(v4);
    v10 = 52;
    for (g_have_prev = 0; v10; iter += 4)
    {
        v10 -= 1;
        *(unsigned int *)iter = 0;
    }
    *(unsigned short *)iter = 0;
    node = &g_seen_flags;
    for (v12 = 128; v12; node += 1)
    {
        v12 -= 1;
        *node = 0;
    }
    g_hist_count = 0;
    g_color_filter = 0;
    g_435040 = 0;
    g_cd_current = 0xff;
    if (v5 != 9028)
    {
        handle_free(&v4);
        return 0;
    }
    if ((unsigned short)save_decode(v9))
    {
        k = 0;
        do
        {
            v14 = k + 1;
            idx = k * 2;
            v16 = *(short *)&v9->padding_1[179 + idx];
            v17 = &(&v9->field_0)[idx];
            *(unsigned short *)(idx + (char *)&g_439394[0]) = v16;
            *(unsigned short *)(idx + (char *)&g_hero_names[0]) = v16;
            *(unsigned short *)(idx + (char *)&g_437044[0]) = v16;
            v18 = v17->field_c0;
            *(unsigned short *)(idx + (char *)&g_4393a0[0]) = v18;
            *(unsigned short *)(idx + (char *)&g_434d00[0]) = v18;
            *(unsigned short *)(idx + (char *)&g_437050[0]) = v18;
            v19 = v17->field_cc;
            *(unsigned short *)(idx + (char *)&g_4393ac[0]) = v19;
            *(unsigned short *)(idx + (char *)&g_434d0c[0]) = v19;
            *(unsigned short *)(idx + (char *)&g_43705c[0]) = v19;
            v20 = v17->field_d8;
            *(unsigned short *)(idx + (char *)&g_4393b8[0]) = v20;
            *(unsigned short *)(idx + (char *)&g_434d18[0]) = v20;
            *(unsigned short *)(idx + (char *)&g_437068[0]) = v20;
            v21 = v17->field_e4;
            *(unsigned short *)(idx + (char *)&g_4393c4[0]) = v21;
            *(unsigned short *)(idx + (char *)&g_434d24[0]) = v21;
            *(unsigned short *)(idx + (char *)&g_437074[0]) = v21;
            k = v14;
        } while (k < 6);
        if (!v9->field_1ba || a0 == 99)
        {
            l = 0;
            do
            {
                v23 = l;
                l += 1;
                *(char *)&g_gs_prev[v23] = (&v9->field_0)[v23];
                *(char *)&g_gs_save[v23] = *(char *)&g_gs_prev[v23];
            } while ((unsigned short)l < 9028);
            v7 = 1;
        }
    }
    handle_free(&v4);
    return v7;
}
