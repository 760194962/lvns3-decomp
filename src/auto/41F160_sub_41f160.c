/* sub_41f160 @ 0x41F160 */
typedef struct ustruct_3 {
    int field_0;
    unsigned int field_4;
    int field_8;
    unsigned int field_c;
} ustruct_3;

extern char g_4285b8;
extern unsigned int g_42a898;
extern char g_42aa98;
extern unsigned int g_42aae0;
extern unsigned int g_42aae8[];
extern unsigned int g_42ab84[2];
extern unsigned int g_42ab88;
extern char *g_42f710;
extern unsigned int g_42f714;
extern unsigned int g_42f718;
extern void g_43487c;
extern char g_434890;
extern char g_434c30;
extern char g_434c34;
extern char g_434c38;
extern char g_434d30;
extern char g_434d4c;
extern char g_436f87;
extern unsigned short g_43b62e;
extern void g_43b630;
extern unsigned short g_43b652;
extern unsigned short g_43bdfc;
extern unsigned short g_43be70;
extern HGLOBAL g_43be74;
extern unsigned short g_43be84;
extern unsigned short g_43ca08;

void sub_41f160(unsigned int a0)
{
    unsigned int v12;  // 4141
    unsigned int count;  // eax
    unsigned int *v22;  // ebp
    void* v23;  // eax
    unsigned int v14;  // 4110
    void* v15;  // eax
    unsigned int v16;  // ebx
    unsigned int v17;  // edi
    unsigned int i;  // esi
    int v19;  // ebp
    unsigned int v20;  // ebx
    unsigned int v21;  // esi
    unsigned int v0;  // [bp-0x40]
    unsigned short v1;  // [bp-0x2a]
    unsigned int count1;  // [bp-0x28]
    void* v3;  // [bp-0x24]
    int v4;  // [bp-0x20]
    int v5;  // [bp-0x1c]
    void* v6;  // [bp-0x18]
    unsigned int v7;  // [bp-0x14]
    unsigned int v8;  // [bp-0x10]
    unsigned int v9;  // [bp-0xc]
    unsigned int v10;  // [bp-0x8]
    unsigned int v11;  // [bp-0x4]

    v1 = g_43be84;
    g_43be84 = 6;
    v12 = g_436f87;
    g_43be70 = 0;
    g_43bdfc = 0;
    if ((char)v12 == 3)
        pal_undim();
    wait_ticks(120);
    cd_mark_finish();
    cd_fade_out();
    wait_ticks(60);
    v0 = 0;
    cd_play(31);
    count = GetTickCount();
    v14 = g_434d4c;
    g_42f718 = count;
    if (!(char)v14)
    {
        cg_load_v(152);
        trans_in(0);
    }
    v3 = sub_41cdb0(*(int *)&g_43b630) + 1064;
    v15 = sub_41cdb0(*(int *)&g_43487c);
    v3 += 306560;
    g_43b62e = 1;
    v16 = g_434d30;
    v6 = v15 + 307624;
    if (v16)
    {
        g_43b652 = 1;
        sub_4165d0();
    }
    sub_40e770(&g_434c30, 0xff, 0xff, 0xff);
    sub_40e770(&g_434c38, 0xff, 10, 127);
    sub_40e770(&g_434c34, 0xff, 194, 229);
    pal_restore();
    v17 = sub_41e4c0(g_42aae0);
    if (!v17)
    {
        i = 1;
        v4 = 1000;
        count1 = GetTickCount();
        do
        {
            v19 = 1000 - (unsigned int)((GetTickCount() - count1) * 300 / 2000);
            if (v19 <= 700)
            {
                i = 0;
                v19 = 700;
            }
            if (v4 != v19)
            {
                v4 = v19;
                sub_403b60(*(int *)&g_43487c, 0, 0, 639, 479, 232);
                sub_41ee10(v6, v3, v19 * 640 / 1000, v19 * 480 / 1000);
                if (v16)
                {
                    g_434d30 = v16;
                    g_43ca08 = 1;
                    sub_4165d0();
                    blit_back_to_front(NULL);
                    g_43b652 = 1;
                    g_434d30 = v16;
                    sub_4165d0();
                }
                else
                {
                    blit_back_to_front(NULL);
                }
            }
            sub_4035d0();
        } while (i);
        sub_41cdd0(*(int *)&g_43487c);
        sub_41cdd0(*(int *)&g_43b630);
    }
    if (v16)
    {
        g_43ca08 = 1;
        g_434d30 = v16;
        sub_4165d0();
    }
    v20 = 0;
    g_43b62e = 0;
    v7 = 0;
    v8 = 420;
    v9 = 640;
    v10 = 450;
    if (!v17)
    {
        v21 = &g_42a898;
        v22 = &g_42aae8[0];
        g_42f714 = 0;
        while (1)
        {
            if (v17)
                break;
            v21 = sub_41f770(v21, *v22);
            if (v21)
            {
                if (v22 == &g_42ab84[0])
                    goto LABEL_41f56e;
                v17 = sub_41e4c0(*v22);
                if (v17)
                    break;
                sub_41eff0(1);
                bg_load((&g_42aa98)[v20]);
                v3 = sub_41cdb0(g_43be74);
                v23 = sub_41cdb0(*(int *)&g_43b630);
                sub_403b60(*(int *)&g_43b630, 0, 0, 639, 479, 232);
                sub_41ee10(v23 + 307624, v3 + 306560, 448, 336);
                sub_41cdd0(*(int *)&g_43b630);
                sub_41cdd0(g_43be74);
                sub_403d70(*(int *)&g_43b630, *(int *)&g_43487c, &v7);
                sub_415f70(4);
                sub_416690();
                v21 = sub_41f770(v21, v22[1]);
                if (!v21)
                    goto LABEL_41f569;
                v17 = sub_41e4c0(v22[1]);
                if (v17)
                    break;
                v22 += 3;
                v20 += 1;
                sub_41ee80(2);
                if (v22 >= ".lf2")
                    goto LABEL_41f56e;
            }
            else
            {
LABEL_41f569:
                v17 = 1;
LABEL_41f56e:
                if (v17)
                    goto LABEL_41f6c3;
                v17 = sub_41e4c0(g_42aae8[3 * v20]);
                break;
            }
        }
    }
    else
    {
        v21 = v7;
    }
    if (v17)
        goto LABEL_41f6e8;
    sub_41eff0(2);
    sub_40e770(&g_434890, 0xff, 0xff, 0xff);
    sub_403b60(*(int *)&g_43b630, 0, 0, 639, 479, 0);
    v5 = sub_40c6b0("leaf.lf2", &v11, 0);
    sub_40bcc0(*(int *)&g_43b630, v5, 0, 0, 124);
    sub_403500(&v5);
    g_43b62e = 1;
    count1 = g_434d30;
    sub_403d00(*(int *)&g_43487c, *(int *)&g_43b630);
    sub_4121a0(0, 420, g_42f710, 234, 233, 0, 0);
    sub_403d70(*(int *)&g_43b630, *(int *)&g_43487c, &v7);
    if (count1)
    {
        g_43ca08 = 1;
        g_434d30 = count1;
        sub_4165d0();
    }
    blit_back_to_front(NULL);
    g_43b62e = 0;
    v17 = sub_41e4c0(g_42ab88);
LABEL_41f6c3:
    if (v17)
        goto LABEL_41f6fb;
    sub_41ee80(2);
    if (!sub_41f770(v21, 9999999))
        v17 = 1;
LABEL_41f6e8:
    if (v17)
        goto LABEL_41f6ff;
    sub_404040();
    sub_40e6d0(1);
LABEL_41f6fb:
    if (!v17)
        goto LABEL_41f709;
LABEL_41f6ff:
    sub_40e6d0(1);
LABEL_41f709:
    sub_416570();
    sub_403c40(*(int *)&g_43487c);
    sub_403cb0(*(int *)&g_43b630);
    pal_set_text_colors();
    sub_4039e0(&g_434890, &g_4285b8);
    pal_restore();
    cd_mark_finish();
    cd_fade_out();
    g_43be84 = v1;
    return;
}
