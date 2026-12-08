/* date_set @ 0x404650 -- bytecode 32: date (var 0xAB) */
typedef struct st_404190_0 {
    int field_0;
    unsigned int field_4;
    int field_8;
    unsigned int field_c;
} st_404190_0;

typedef struct ustruct_3 {
    int field_0;
    unsigned int field_4;
    int field_8;
    unsigned int field_c;
} ustruct_3;

typedef struct st_404650_0 {
    char padding_0[3];
    int field_3;
} st_404650_0;

extern int g_4252fc;
extern unsigned int g_425300;
extern char g_425318;
extern unsigned int g_432384;
extern unsigned int g_43487c;
extern char g_434d43;
extern char g_434d44;
extern char g_434e0b;
extern char g_434e0c;
extern char g_434e0d;
extern unsigned int g_43b630;
extern unsigned short g_43bdfc;
extern unsigned short g_43be70;
extern unsigned short g_43c638;
extern struct_g_43ca40 g_43ca40;

void date_set(int i)
{
    unsigned short v8;  // si
    HMENU v9;  // edi
    unsigned int v18;  // edi
    int v19;  // eax
    int v20;  // edx
    int *v21;  // esi
    int v10;  // ebx
    int v11;  // edi
    unsigned int v12;  // eax
    int idx;  // edi
    int v14;  // eax
    int j;  // ebp
    int v16;  // ebx
    int v17;  // esi
    unsigned int v0;  // [bp-0xc4]
    int v1;  // [bp-0xc0]
    st_404650_0 v2;  // [bp-0xaf], Other Possible Types: uint56_t
    unsigned int v5;  // [bp-0xa4]
    int v6[8];  // [bp-0xa0]
    int v7[8];  // [bp-0x80]

    if (i == 240)
    {
        g_434e0b = 3;
        g_434e0c = 0;
        g_434e0d = 1;
        return;
    }
    else if (!i)
    {
        v8 = g_43bdfc;
        g_43bdfc = 1;
        v9 = GetMenu(g_432384);
        EnableMenuItem(v9, 40030, MF_UNHILITE);
        DrawMenuBar(g_432384);
        sub_40fb80(v1);
        sub_403c40(g_43487c);
        sub_403cb0(g_43b630);
        sub_404c80(g_434e0b, 0);
        sub_41dd20(v7, g_4252fc, 0);
        *(uint32_t *)(v2.padding_0)[1] = sub_40c6b0(v7, (char *)&v2.field_3 + 3, 0);
        sub_40bcc0(g_43487c, *(uint32_t *)(v2.padding_0)[1], 0, 0, 0);
        sub_403500((v2.padding_0)[1]);
        sub_41dd20(v7, g_425300, 0);
        v6 = (int (32 bits)[8])sub_40c6b0(v7, (char *)&v2.field_3 + 3, 0);
        sub_404bb0(v6, 0);
        sub_403500(v6);
        blit_back_to_front(NULL);
        sub_403d00(g_43b630, g_43487c);
        trans_in(30);
        sub_4040a0(120);
        trans_out(30);
        sub_403c40(g_43487c);
        sub_403cb0(g_43b630);
        pal_restore();
        g_43bdfc = v8;
        if (v8)
            return;
        g_43be70 = 0;
        EnableMenuItem(v9, 40030, 3);
        DrawMenuBar(g_432384);
        return;
    }
    else
    {
        v10 = g_434e0b;
        if (i == 241)
            i = v10 + 1;
        g_434e0b = i;
        g_434e0d = (i + 5) % 7;
        if (v10 >= i)
        {
            sub_403c40(g_43487c);
            sub_403cb0(g_43b630);
            pal_restore();
            return;
        }
        *(unsigned short *)((char *)&v2 + 1) = g_43bdfc;
        v0 = g_432384;
        g_43bdfc = 1;
        v5 = GetMenu(v0);
        EnableMenuItem(v5, 40030, MF_UNHILITE);
        DrawMenuBar(g_432384);
        sub_40fb80(v1);
        sub_403c40(g_43487c);
        v11 = 0;
        sub_403cb0(g_43b630);
        v12 = g_425300;
        do
        {
            idx = v11 + 1;
            sub_41dd20(v7, v12, v11);
            (&v5)[idx] = sub_40c6b0(v7, (char *)&v2.field_3 + 3, 0);
            v12 = g_425300;
            v11 = idx;
        } while (v11 < 8);
        if (g_43c638)
            v10 = g_434e0b;
        sub_404c80(v10, 0);
        sub_41dd20(v7, g_4252fc, 0);
        v14 = sub_40c6b0(v7, (char *)&v2.field_3 + 3, 0);
        *(int *)(v2.padding_0)[1] = v14;
        sub_40bcc0(g_43487c, v14, 0, 0, 0);
        sub_403500((v2.padding_0)[1]);
        sub_404bb0(*(unsigned int *)v6, 0);
        blit_back_to_front(NULL);
        sub_403d00(g_43b630, g_43487c);
        trans_in(30);
        sub_403cb0(g_43b630);
        if (!g_43c638)
        {
            v2.padding_0[0] = 0xff;
            if (!g_434d44)
            {
                v2.padding_0[0] = g_434d43;
                se_load(5);
            }
            if (v10 < i)
            {
                do
                {
                    j = 0;
                    v16 = v10 + 1;
                    sub_404c80(v10, 0);
                    v17 = 0;
                    sub_404c80(v16, 1);
                    do
                    {
                        if (j == 12)
                            se_play(1, 0);
                        v18 = sub_403ff0();
                        if (j < 24)
                        {
                            sub_404bb0(*(int *)((char *)v6 + j), v17);
                        }
                        else
                        {
                            v19 = _INSERT(v18, 0, *(short *)(j + 4346650));
                            *(short *)&v20 = *(short *)&(&g_425318)[j];
                            sub_40bcc0(g_43487c, *(int *)((char *)v6 + j), v20, v19, 0);
                        }
                        j += 4;
                        v17 += 1;
                        blit_back_to_front(&g_43ca40.field_0);
                        wait_since(v18, 10);
                    } while (j < 32);
                    v10 = v16;
                } while (i > v10);
            }
            if (g_434d43 != 0xff)
            {
                sub_401af0();
                sub_401a90();
            }
            if (*(char *)&*(uint56_t *)v2.padding_0 != 0xff)
                se_load(*(char *)&*(uint56_t *)v2.padding_0);
        }
        sub_4040a0(120);
        sub_403d00(g_43b630, g_43487c);
        trans_out(30);
        sub_403c40(g_43487c);
        sub_403cb0(g_43b630);
        v21 = &v6[0];
        do
        {
            sub_403500(v21);
            v21 += 1;
        } while (v21 < v7);
        pal_restore();
        g_43bdfc = *(unsigned short *)((void*)&*(uint56_t *)v2.padding_0 + 1);
        if (g_43bdfc)
            return;
        g_43be70 = 0;
        EnableMenuItem(v5, 40030, 3);
        DrawMenuBar(g_432384);
        return;
    }
}
