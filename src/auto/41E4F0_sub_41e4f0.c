/* sub_41e4f0 @ 0x41E4F0 */
typedef struct ustruct_3 {
    int field_0;
    unsigned int field_4;
    int field_8;
    unsigned int field_c;
} ustruct_3;

typedef struct PALETTEENTRY {
    Byte peRed;
    Byte peGreen;
    Byte peBlue;
    Byte peFlags;
} PALETTEENTRY;

extern char g_4285b8;
extern char g_42a528;
extern char g_42aa98;
extern unsigned int g_42aae0;
extern unsigned int g_42aae4;
extern unsigned int g_42aae8[];
extern unsigned int g_42ab80;
extern unsigned int g_42ab88;
extern unsigned int g_42f718;
extern void g_43487c;
extern char g_434890;
extern char g_434c30;
extern char g_434c34;
extern char g_434c38;
extern char g_434d30;
extern char g_434d4c;
extern char g_436f87;
extern unsigned short g_43b628;
extern unsigned short g_43b62e;
extern void g_43b630;
extern unsigned short g_43b652;
extern HPALETTE g_43bdf8;
extern unsigned short g_43bdfc;
extern unsigned short g_43be70;
extern HGLOBAL g_43be74;
extern unsigned short g_43be84;
extern unsigned short g_43c624;
extern struct_g_43c650 g_43c650;
extern char g_43c9f4;
extern char g_43c9f8;
extern unsigned short g_43ca08;
extern struct_g_43ca40 g_43ca40;

void sub_41e4f0(unsigned int a0)
{
    unsigned int v11;  // 4141
    unsigned int count;  // eax
    int v21;  // esi
    char v22;  // bl
    char v23;  // bl
    char v24;  // bl
    char v25;  // bl
    unsigned int v26;  // eax
    unsigned int v27;  // ebx
    unsigned int v13;  // 4110
    unsigned int v14;  // esi
    unsigned int v15;  // ebx
    unsigned int i;  // edi
    int v17;  // ebp
    char *v18;  // edi
    unsigned int *v19;  // ebp
    int v20;  // eax
    unsigned int v0;  // [bp-0x3c]
    unsigned short v1;  // [bp-0x26]
    int v2;  // [bp-0x24], Other Possible Types: unsigned int
    unsigned int j;  // [bp-0x20]
    void* v4;  // [bp-0x1c], Other Possible Types: unsigned int
    unsigned int v5;  // [bp-0x18]
    unsigned int count1;  // [bp-0x14]
    unsigned int k;  // [bp-0x10]
    unsigned int v8;  // [bp-0xc]
    int v9;  // [bp-0x8]
    unsigned int v10;  // [bp-0x4]

    v1 = g_43be84;
    g_43be84 = 6;
    v11 = g_436f87;
    g_43be70 = 0;
    g_43bdfc = 0;
    if ((char)v11 == 3)
        pal_undim();
    wait_ticks(120);
    cd_mark_finish();
    cd_fade_out();
    wait_ticks(60);
    v0 = 0;
    cd_play(31);
    count = GetTickCount();
    v13 = g_434d4c;
    g_42f718 = count;
    if (!(char)v13)
    {
        cg_load_v(147);
        trans_in(0);
    }
    v14 = sub_41cdb0(*(int *)&g_43b630) + 307624;
    v4 = sub_41cdb0(*(int *)&g_43487c) + 1064;
    v15 = g_434d30;
    v4 += 306560;
    g_43b62e = 1;
    if (v15)
    {
        g_43b652 = 1;
        sub_4165d0();
    }
    sub_40e770(&g_434c30, 0xff, 0xff, 0xff);
    sub_40e770(&g_434c38, 0xff, 0xff, 0xff);
    sub_40e770(&g_434c34, 0xff, 0xff, 0xff);
    pal_restore();
    j = sub_41e4c0(g_42aae0);
    if (!j)
    {
        i = 1;
        v2 = 1000;
        count1 = GetTickCount();
        do
        {
            v17 = 1000 - (unsigned int)((GetTickCount() - count1) * 300 / 2000);
            if (v17 <= 700)
            {
                i = 0;
                v17 = 700;
            }
            if (v2 != v17)
            {
                v2 = v17;
                sub_403b60(*(int *)&g_43487c, 0, 0, 639, 479, 232);
                sub_41ee10(v4, v14, v17 * 640 / 1000, v17 * 480 / 1000);
                if (v15)
                {
                    g_43ca08 = 1;
                    g_434d30 = v15;
                    sub_4165d0();
                    blit_back_to_front(NULL);
                    g_434d30 = v15;
                    g_43b652 = 1;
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
    if (v15)
    {
        g_43ca08 = 1;
        g_434d30 = v15;
        sub_4165d0();
    }
    g_43b62e = 0;
    if (!j)
    {
        v18 = &g_42a528;
        v19 = &g_42aae4;
        v8 = 0;
        while (!j)
        {
            sub_40e770(&g_434c38, 0xff, 0xff, 0xff);
            sub_40e770(&g_434c34, 0xff, 0xff, 0xff);
            if (*v18 != 175)
            {
                do
                {
                    v18 = sub_4121a0(0, 0, v18, 234, 233, 0, 0);
                    blit_back_to_front(&g_43ca40.field_0);
                } while (*v18 != 175);
            }
            v18 += 1;
            j = sub_41e470(*v19);
            if (!j)
            {
                if (g_43b628 > 8)
                {
                    g_43b62e = 1;
                    v5 = g_434d30;
                    if (g_434d30)
                    {
                        g_43b652 = 1;
                        sub_4165d0();
                    }
                }
                else
                {
                    v5 = 0;
                }
                k = 1;
                count1 = GetTickCount();
                do
                {
                    v20 = GetTickCount() - count1;
                    if (v20 > 800)
                    {
                        k = 0;
                        v20 = 800;
                    }
                    v21 = v20 * g_43c624 / 800;
                    if (v2 != v21 || !k)
                    {
                        if (v5)
                        {
                            g_43ca08 = 1;
                            g_434d30 = v5;
                            sub_4165d0();
                            v4 = (int)(0 / g_43c624) + 0xff;
                            v2 = (int)-(v21 * 245) / g_43c624 + 0xff;
                            v22 = 0xff - v21 * 128 / g_43c624;
                            sub_40e770(&g_434c38, v4, v2, v22);
                            sub_40e770(&g_43c9f8, v4, v2, v22);
                            v4 = (int)(0 / g_43c624) + 0xff;
                            v2 = (int)-(v21 * 61) / g_43c624 + 0xff;
                            v23 = (int)-(v21 * 26) / g_43c624 + 0xff;
                            sub_40e770(&g_434c34, v4, v2, v23);
                            sub_40e770(&g_43c9f4, v4, v2, v23);
                            AnimatePalette(g_43bdf8, 0, 236, &g_43c650.peRed);
                            if (g_43b628 > 8)
                                blit_back_to_front(NULL);
                            g_43b652 = 1;
                            g_434d30 = v5;
                            sub_4165d0();
                        }
                        else
                        {
                            v4 = (int)(0 / g_43c624) + 0xff;
                            v2 = (int)-(v21 * 245) / g_43c624 + 0xff;
                            v24 = 0xff - v21 * 128 / g_43c624;
                            sub_40e770(&g_434c38, v4, v2, v24);
                            sub_40e770(&g_43c9f8, v4, v2, v24);
                            v25 = (char)(0 / g_43c624) + 0xff;
                            v2 = (int)-(v21 * 61) / g_43c624 + 0xff;
                            v4 = (int)-(v21 * 26) / g_43c624 + 0xff;
                            sub_40e770(&g_434c34, v25, v2, v4);
                            sub_40e770(&g_43c9f4, v25, v2, v4);
                            AnimatePalette(g_43bdf8, 0, 236, &g_43c650.peRed);
                            if (g_43b628 > 8)
                                blit_back_to_front(NULL);
                        }
                    }
                    v2 = v21;
                    sub_4035d0();
                } while (k);
                if (v5)
                {
                    g_43ca08 = 1;
                    g_434d30 = v5;
                    sub_4165d0();
                }
                g_43b62e = 0;
                if (v19 == &g_42ab80 || !(j = sub_41e470(v19[1]), !j))
                    goto LABEL_41ec82;
                sub_40f9b0(1);
                bg_load((&g_42aa98)[v8]);
                v26 = sub_41cdb0(g_43be74);
                v27 = sub_41cdb0(*(int *)&g_43b630) + 307624;
                sub_403b60(*(int *)&g_43b630, 0, 0, 639, 479, 232);
                sub_41ee10(v27, v26 + 306560, 448, 336);
                sub_41cdd0(*(int *)&g_43b630);
                sub_41cdd0(g_43be74);
                sub_416690();
                j = sub_41e470(v19[2]);
                if (j)
                    goto LABEL_41ec82;
                sub_40e770(&g_434c38, 0xff, 0xff, 0xff);
                v19 += 3;
                sub_40e770(&g_434c34, 0xff, 0xff, 0xff);
                sub_40f830(2);
                v8 += 1;
                if (v19 >= "leaf.lf2")
                    goto LABEL_41ec82;
            }
            else
            {
LABEL_41ec82:
                if (j)
                    goto LABEL_41ed7c;
                j = sub_41e470(g_42aae8[3 * v8]);
                break;
            }
        }
        if (j)
            goto LABEL_41ed9c;
        sub_40f9b0(2);
        sub_40e770(&g_434890, 0xff, 0xff, 0xff);
        sub_403b60(*(int *)&g_43b630, 0, 0, 639, 479, 0);
        sub_403b60(*(int *)&g_43487c, 0, 0, 639, 479, 0);
        v9 = sub_40c6b0("leaf.lf2", &v10, 0);
        sub_40bcc0(*(int *)&g_43b630, v9, 0, 0, 124);
        sub_403500(&v9);
        show_back();
        blit_back_to_front(NULL);
        j = sub_41e470(g_42ab88);
        sub_415f70(4);
    }
LABEL_41ed7c:
    if (j)
        goto LABEL_41eda3;
    sub_40f830(2);
    sub_404040();
    sub_40e6d0(1);
LABEL_41ed9c:
    if (!j)
        goto LABEL_41edad;
LABEL_41eda3:
    sub_40e6d0(1);
LABEL_41edad:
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
