/* sub_406c70 @ 0x406C70 */
typedef struct ustruct_3 {
    int field_0;
    unsigned int field_4;
    int field_8;
    unsigned int field_c;
} ustruct_3;

extern int g_425bec;
extern char g_428518;
extern int g_429768;
extern int g_429788;
extern int g_429798;
extern int g_4297a8;
extern int g_429860;
extern struct_g_43ca40 g_43ca40;

unsigned int sub_406c70(void)
{
    unsigned int v3;  // esi
    unsigned int v4;  // esi
    unsigned short v5;  // ax
    unsigned int v6;  // eax
    unsigned int v7;  // 4103
    unsigned int v8;  // 4110
    unsigned int v0;  // [bp-0xc]
    unsigned int v1;  // [bp-0x8]

    v4 = _INSERT(v3, 0, 0);
    bg_load(11);
    cd_stop();
    v1 = 0;
    cd_play(0);
    sub_415f70(4);
    trans_in(0);
    wait_ticks(30);
    pal_dim();
    sub_4121a0(260, 80, &g_429768, 229, 228, 0, 0);
    blit_back_to_front(&g_43ca40.field_0);
    sub_4121a0(96, 150, &g_429788, 229, 228, 0, 0);
    sub_4121a0(96, 180, &g_4297a8, 229, 228, 0, 0);
    blit_back_to_front(&g_43ca40.field_0);
    sub_406b60(0, 150);
    sub_4121a0(96, 250, &g_429798, 229, 228, 0, 0);
    sub_4121a0(96, 280, &g_4297a8, 229, 228, 0, 0);
    blit_back_to_front(&g_43ca40.field_0);
    v1 = 250;
    v0 = 0;
    while (1)
    {
LABEL_406d99:
        sub_406b60(v0, v1);
LABEL_406d9e:
        while (1)
        {
            v5 = sub_4157d0(&g_429860, 4, &g_425bec, -0x1, 1, 0, 0);
            if (v5 == 0xffff)
            {
                trans_out(0);
                cd_stop();
                sub_416570();
                return 1;
            }
            v6 = v5;
            switch (v6)
            {
            case 0:
                v7 = _ccall(6, v6, 3, 0);
                v0 = _INSERT(v4, 0, (unsigned short)v4 - 1);
                v8 = _ccall(8, 20, (unsigned short)v4 - 1, 0, v7);
                if (v8 & 1)
                    *(unsigned short *)&v0 = 33;
                v1 = 250;
                v4 = v0;
                goto LABEL_406d99;
            case 1:
                sub_406b60(v4, 150);
                cd_stop();
                v1 = 0;
                cd_play(*&(&g_428518)[v4]);
                goto LABEL_406d9e;
            case 2:
                cd_fade_out();
                break;
            case 3:
                v0 = _INSERT(v4, 0, (unsigned short)v4 + 1);
                if ((short)v0 >= 0x22)
                    *(unsigned short *)&v0 = 0;
                v1 = 250;
                v4 = v0;
                goto LABEL_406d99;
            }
        }
    }
}
