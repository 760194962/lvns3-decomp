/* msg_show @ 0x4025C0 -- show message n (bytecode 69/6A) */
typedef struct st_4025c0_0 {
    short field_0;
} st_4025c0_0;

extern short g_4250f8;
extern short g_4250fc;
extern int g_43487c;
extern int g_434890;
extern int g_434a80;
extern unsigned short g_436f84;
extern char g_436f87;
extern unsigned short g_43b628;
extern int g_43b630;
extern char g_43b645;
extern unsigned short g_43bdfc;
extern unsigned short g_43be70;
extern int g_43be80;
extern unsigned short g_43c264;
extern unsigned short g_43c624;
extern unsigned int g_43c62c;
extern st_4025c0_0 *g_43c63c;

void msg_show(short a0, unsigned short a1, unsigned short a2)
{
    short i;  // ax
    short v11;  // ax
    short v20;  // bx
    unsigned int v21;  // ebp
    int v22;  // eax
    unsigned short v23;  // ax
    unsigned int v24;  // ebp
    short k;  // ax
    short l;  // ax
    short v27;  // ax
    short j;  // ax
    short v13;  // ax
    unsigned int v14;  // 4121
    unsigned int v15;  // eax
    unsigned int v16;  // eax
    unsigned int v17;  // 4144
    unsigned int v18;  // edi
    int v19;  // edi
    int v0;  // [bp-0x3d0]
    int v1;  // [bp-0x3cc]
    int v2;  // [bp-0x3c8]
    int v3;  // [bp-0x3c4]
    unsigned short v4;  // [bp-0x3be]
    unsigned short v5;  // [bp-0x3bc]
    unsigned short v6;  // [bp-0x3ba]
    unsigned int v7;  // [bp-0x3b8]
    int v8;  // [bp-0x3b4]
    char v9;  // [bp-0x3b0]

    g_43c62c = sub_41cdb0(g_43487c, v0, v1, v2, v3);
    g_43c63c = g_43c62c + 40;
    i = 128;
    do
    {
        v11 = i + 1;
        *(unsigned short *)&g_43c63c[i] = 229;
        i = v11;
    } while (i < 228);
    j = 236;
    do
    {
        v13 = j + 1;
        *(unsigned short *)&g_43c63c[j] = 229;
        j = v13;
    } while (j < 0x100);
    sub_41cdd0(g_43487c);
    sub_4039e0(&v9, &g_434890);
    sub_40e770(&g_434a80, 0, 0, 0);
    if (a1 == 1)
        sub_40fb80();
    else
        pal_scale(g_43c624 * 10 / 15, 0);
    v14 = _ccall(5, g_436f84, 1, 0);
    v4 = -(-(v14 & 1));
    if (g_43b628 > 8)
        v4 = 0;
    v7 = sub_41cdb0(g_43487c) + 1064;
    v15 = sub_41cdb0(g_43b630);
    v16 = sub_41cdc0(g_43be80);
    sub_41cee0(16, 10, v16 + *(short *)(v16 + a0 * 2 + 2), 229, 228);
    v17 = _ccall(5, a1, 1, 0);
    v6 = -(-(v17 & 1));
    v19 = (a1 == 1 ? _INSERT(v18, 0, 0) : _INSERT(v18, 0, g_43c624 * 10 / 15));
    if (a1 == 2)
    {
        g_4250fc = 0;
        g_4250f8 = 0;
    }
    else
    {
        g_4250fc = 128;
    }
    while (1)
    {
        v20 = 0;
        v21 = 0;
        v8 = sub_403ff0();
        v5 = 0;
        do
        {
            v22 = _INSERT(CONCAT(g_4250f8, 0), 0, g_4250f8 + v20);
            v20 += 1;
            v23 = sub_41c9e0(v22);
            v24 = v21 + 640;
            sub_401ed0(v7 + v21, v21 + v15 + 1064, (short)(g_4250fc * v23 >> 15));
            v21 += 640;
        } while (v20 < 480);
        g_4250f8 = g_4250f8 + 2;
        if (g_4250f8 >= 360)
            g_4250f8 = g_4250f8 - 360;
        if (!v6)
        {
            if (a1 == 1)
            {
                if ((short)v19 < g_43c624)
                {
                    v19 = (g_43b628 <= 8 ? _INSERT(v19, 0, (unsigned short)v19 + 3) : _INSERT(v19, 0, (unsigned short)v19 + 6));
                    if ((short)v19 >= g_43c624)
                        *(unsigned short *)&v19 = g_43c624;
                    pal_scale(v19, 0);
                    if (g_43b628 > 8)
                        v5 = 1;
                }
                else
                {
                    v6 = 1;
                }
            }
            else
            {
                if (a1 != 2)
                {
                    v6 = 1;
                }
                else if (g_4250fc >= 128)
                {
                    g_4250fc = 128;
                    v6 = 1;
                }
                else if (v4)
                {
                    g_4250fc = g_4250fc + 1;
                }
                else
                {
                    g_4250fc = g_4250fc + 4;
                }
            }
        }
        else
        {
            if (!g_43b645 && v6 == 1)
            {
                sub_402b50(g_43487c);
                v6 = 2;
            }
            else if (v6 == 2)
            {
                if (a2 == 1)
                {
                    if (!(unsigned short)v19)
                        break;
                    v19 = (g_43b628 <= 8 ? _INSERT(v19, 0, (unsigned short)v19 - 3) : _INSERT(v19, 0, (unsigned short)v19 - 6));
                    if ((short)v19 < 0)
                        *(unsigned short *)&v19 = 0;
                    sub_40f360(v19, 0);
                    if (g_43b628 > 8)
                        v5 = 1;
                }
                else
                {
                    if (a2 != 2)
                        break;
                    if (g_4250fc <= 0)
                    {
                        g_4250fc = 0;
                        break;
                    }
                    else if (v4)
                    {
                        g_4250fc = g_4250fc - 2;
                    }
                    else
                    {
                        g_4250fc = g_4250fc - 8;
                    }
                }
            }
        }
        if (g_43b645)
        {
            sub_41cf80();
        }
        else if (g_43be70 == 1 || g_43c264 == 1 && g_43bdfc == 1)
        {
            break;
        }
        if (!v5)
            blit_back_to_front(0);
        wait_since(v8, 1);
    }
    sub_41cde0(g_43be80);
    sub_41cdd0(g_43487c);
    sub_41cdd0(g_43b630);
    g_43c62c = sub_41cdb0(g_43487c);
    g_43c63c = g_43c62c + 40;
    k = 128;
    do
    {
        *(short *)&g_43c63c[k] = k;
        k += 1;
    } while (k < 228);
    l = 236;
    do
    {
        v27 = l + 1;
        *(unsigned short *)&g_43c63c[l] = 0;
        l = v27;
    } while (l < 0x100);
    sub_41cdd0(g_43487c);
    if (!a2)
    {
        sub_4039e0(&g_434890, &v9);
        sub_402b50(g_43487c);
        g_436f87 = 3;
        blit_back_to_front(0);
        return;
    }
    else if (a2 == 1)
    {
        sub_4039e0(&g_434890, &v9);
        sub_40fb80();
        bg_load(0);
        sub_403c40(g_43487c);
        sub_40eb40(1);
        return;
    }
    else
    {
        if (a2 != 2)
            return;
        sub_403d00(g_43487c, g_43b630);
        sub_4039e0(&g_434890, &v9);
        pal_scale(g_43c624 * 10 / 15, 0);
        g_436f87 = 3;
        blit_back_to_front(0);
        return;
    }
}
