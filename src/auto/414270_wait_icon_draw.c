/* wait_icon_draw @ 0x414270 -- blinking wait / page icon */
typedef struct ustruct_3 {
    int field_0;
    unsigned int field_4;
    int field_8;
    unsigned int field_c;
} ustruct_3;

extern unsigned short g_43236c;
extern int g_43487c;
extern char g_434d30;
extern unsigned int g_43b630;
extern unsigned short g_43bdfc;
extern unsigned short g_43be70;
extern unsigned short g_43be84;
extern unsigned short g_43c264;
extern struct_g_43ca40 g_43ca40;

unsigned int wait_icon_draw(int a0, int a1, unsigned short a2, int a3, int a4, unsigned int a5)
{
    unsigned int v4;  // esi
    int v5;  // esi
    unsigned short v6;  // di
    unsigned int count;  // eax
    unsigned short v8;  // cx
    unsigned int count1;  // eax
    unsigned int v10;  // 4146
    short v0;  // [bp-0xe]
    unsigned int v1;  // [bp-0xc]
    int v2;  // [bp-0x8]
    int v3;  // [bp-0x4]

    v1 = 0;
    if (g_43be70 == 1)
        return 0;
    if (g_43c264 == 1)
    {
        v5 = _INSERT(v4, 0, a2);
        if (g_43bdfc == 1 && (unsigned short)v5 != 253)
            return 0;
    }
    else
    {
        v5 = _INSERT(v4, 0, a2);
    }
    v2 = sub_41cbc0(676, "cursor buf 1");
    v3 = sub_41cbc0(676, "cursor buf 2");
    sub_403e30(v2, g_43b630, a0, a1, 26, 26);
    text_draw_glyph(a0, a1, v5, a3, a4);
    blit_back_to_front(&g_43ca40.field_0);
    v6 = 0;
    sub_403e30(v3, g_43487c, a0, a1, 26, 26);
    v0 = 0;
    sub_404180();
    if (g_43be70 != 1)
    {
        while (1)
        {
            if ((v6 & 3) == 3)
            {
                if (v6 & 0xfffc)
                    text_draw_glyph(a0, a1, v5, a3, a4);
                else
                    sub_403ed0(g_43487c, v2, a0, a1, 26, 26);
                blit_back_to_front(&g_43ca40.field_0);
            }
            count = GetTickCount();
            do
            {
                sub_4035d0();
                v8 = g_43236c;
                if ((char)g_43236c & 112)
                    break;
                count1 = GetTickCount();
                v8 = g_43236c;
            } while ((int)((GetTickCount() - count ^ (int)(GetTickCount() - count) >> 31) - ((int)(GetTickCount() - count) >> 31)) <= 30 && g_43be70 != 1);
            if (g_43be84 == 8)
            {
                v8 = 0;
                g_43236c = 0;
                v10 = _ccall(5, (unsigned short)(v5 - 253), 1, 0);
                if ((int)((-(v10 & 1) & 12) + 24) <= v0)
                    v8 = 32;
            }
            g_43236c = v8;
            if ((char)v8 & 32)
                break;
            if ((char)v8 & 16)
            {
                if (!a5 || g_43be84 != 4)
                    break;
                sub_415110();
                goto LABEL_4144cd;
            }
            else if (!((char)v8 & 64))
            {
                v6 = v6 + 1 & 7;
                v0 += 1;
                sub_4035d0();
                if (g_43be70 == 1)
                    break;
            }
            else
            {
                sub_403d00(g_43487c, g_43b630);
                if (!g_434d30)
                    blit_back_to_front(NULL);
                pal_undim();
                sub_404040();
                pal_dim();
LABEL_4144cd:
                v1 = 1;
                break;
            }
        }
    }
    if (!v1)
    {
        sub_403ed0(g_43487c, v2, a0, a1, 26, 26);
        blit_back_to_front(&g_43ca40.field_0);
    }
    sub_403500(&v2);
    sub_403500(&v3);
    sub_404180();
    return v1;
}
