/* sub_410a90 @ 0x410A90 */
typedef struct ustruct_3 {
    int field_0;
    unsigned int field_4;
    int field_8;
    unsigned int field_c;
} ustruct_3;

extern int g_427840;
extern int g_429028;
extern int g_429548;
extern unsigned short g_434e34;
extern unsigned short g_434e36;
extern struct_g_43ca40 g_43ca40;

unsigned int sub_410a90(void)
{
    unsigned int v2;  // esi
    int v3;  // esi
    unsigned int v4;  // edi
    unsigned int v0;  // [bp-0x14]

    v3 = _INSERT(v2, 0, 0);
    v0 = 1;
    v4 = 0;
    cd_play(29);
    while (1)
    {
        if (!v4)
        {
            v4 = 1;
            bg_load(49);
            trans_in(0);
            sub_4040a0(30);
            pal_dim();
        }
        sub_4121a0(232, 128, &g_429028, 229, 228, 0, 0);
        blit_back_to_front(&g_43ca40.field_0);
        g_434e34 = 240;
        g_434e36 = 180;
        *(unsigned short *)&v3 = sub_4157d0(&g_429548, 6, &g_427840, v3, 1, 0, 1);
        if ((unsigned short)v3 == 5 || (unsigned short)v3 == -0x1)
            break;
        switch ((unsigned short)v3)
        {
        case 0:
            v4 = 0;
            sub_4114f0();
            break;
        case 1:
            sub_410bc0();
            break;
        case 2:
            sub_410770();
            break;
        case 3:
            sub_411110();
            break;
        case 4:
            sub_411f10();
            break;
        }
    }
    trans_out(0);
    cd_fade_out();
    return 1;
}
