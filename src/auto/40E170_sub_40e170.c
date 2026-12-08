/* sub_40e170 @ 0x40E170 */
typedef struct ustruct_3 {
    int field_0;
    unsigned int field_4;
    int field_8;
    unsigned int field_c;
} ustruct_3;

extern void g_43236c;
extern HWND g_432384;
extern unsigned short g_4324f0;
extern unsigned short g_4324f2;
extern unsigned short g_4324f4;
extern unsigned short g_4324f6;
extern unsigned short g_43503e;
extern unsigned short g_435042[];
extern unsigned short g_435044[];
extern unsigned short g_43b62a;
extern unsigned short g_43b62c;
extern unsigned short g_43b650;
extern unsigned short g_43ba30;
extern struct_g_43ca40 g_43ca40;
extern int g_43cc3c;
extern unsigned short g_43cc40;

void sub_40e170(void)
{
    unsigned short v7;  // di
    char v8;  // bl
    unsigned int v16;  // 4132
    int i;  // ebx
    unsigned int v18;  // edi
    unsigned short v19;  // cx
    unsigned int v20;  // eax
    int v21;  // eax
    int v22;  // eax
    int v23;  // eax
    unsigned int v24;  // 4171
    unsigned short v25;  // di
    unsigned short iter;  // si
    unsigned int v10;  // ebp
    unsigned int v11;  // eax
    int v12;  // ecx
    unsigned int v13;  // eax
    HWND v14;  // eax
    unsigned short v15;  // di
    int v0;  // [bp-0x14]
    int v1;  // [bp-0x10]
    int v2;  // [bp-0xc]
    int v3;  // [bp-0x8]
    char v4;  // [bp-0x3]
    unsigned int v5;  // [bp-0x2]

    sub_416690(v0, v1, v2, v3);
    if (g_43503e < 2)
        return;
    v7 = 0xffff;
    v8 = 1;
    ShowCursor(1);
    g_43cc3c = 0;
    v4 = 0;
    iter = g_43503e - 2;
    g_43cc40 = 0xffff;
    while (1)
    {
        if (iter != v7)
        {
            show_back();
            v11 = iter;
            *(unsigned short *)&v12 = g_435042[2 * v11];
            sub_40e550(v12);
            v13 = sub_41cdc0(g_43cc3c);
            sub_413e00(16, 10, v13 + *(short *)(v13 + g_435044[2 * v11] * 2 + 2), 229, 228);
            if (v7 == 0xffff && g_43b650)
            {
                v14 = GetFocus();
                if (v14 == g_432384)
                {
                    v15 = g_4324f6;
                    *(unsigned short *)&v10 = g_4324f0;
                    v16 = _ccall(5, g_43ba30 + 25536, 1, 0);
                    i = 0;
                    *(unsigned short *)&v5 = (unsigned short)(-(v16 & 1) & 0xffff & 8) + 16;
                    do
                    {
                        if (v15 != g_4324f6 || (unsigned short)v10 != g_4324f0 || (v10 = g_4324f6, v18 = (unsigned short)((int)(g_43b62a * 620) / g_4324f2), v19 = (int)(g_43b62c * (v5 & 0xffff)) / g_4324f4, v20 = g_4324f6 - v18, (int)((g_4324f6 - v18 ^ (int)(g_4324f6 - v18) >> 31) - ((int)(g_4324f6 - v18) >> 31)) <= 1 && !(v21 = g_4324f0 - v19, (int)((g_4324f0 - v19 ^ (int)(g_4324f0 - v19) >> 31) - ((int)(g_4324f0 - v19) >> 31)) > 1)))
                            break;
                        i += 1;
                        v15 = (int)(g_4324f6 + v18) / 2;
                        v10 = _INSERT(g_4324f6, 0, (int)(v19 + g_4324f0) / 2);
                        sub_404110(v15, v10);
                        wait_ticks(1);
                    } while (i < 16);
                    if (i >= 16)
                        sub_404110((int)(g_43b62a * 620) / g_4324f2, (int)(g_43b62c * (v5 & 0xffff)) / g_4324f4);
                }
            }
            v8 = 0xff;
        }
        if (v8 != v4)
        {
            v22 = _INSERT(-(v4 < 1), 0, (unsigned short)-(v4 < 1) + 230);
            if (!iter)
                *(unsigned short *)&v22 = 228;
            text_draw_glyph(608, 4, 251, v22, 228);
            v23 = 229 + (v4 < 1);
            if (g_43503e - 2 <= iter)
                *(unsigned short *)&v23 = 228;
            text_draw_glyph(608, 452, 252, v23, 228);
            v8 = v4;
            blit_back_to_front(&g_43ca40.field_0);
        }
        wait_ticks(2);
        v24 = _ccall(5, g_4324f0, g_43b62c >> 1, 0);
        v4 = -((char)v24 & 1) + 1;
        if (g_43236c & 80)
            break;
        if (g_43236c & 1)
        {
            if (iter)
            {
                sub_404110(620, 16);
                v4 = 0;
                g_43236c = g_43236c | 32;
            }
            *(unsigned short *)&g_43236c = *(short *)&g_43236c & 0xfffe;
        }
        else if (g_43236c & 4)
        {
            if (g_43503e - 2 > iter)
            {
                sub_404110(620, 464);
                v4 = 1;
                g_43236c = g_43236c | 32;
            }
            *(unsigned short *)&g_43236c = *(short *)&g_43236c & 0xfffb;
        }
        if (g_43236c & 32)
        {
            if (!v4)
            {
                if (iter)
                    iter -= 1;
            }
            else
            {
                if (g_43503e - 2 > iter)
                    iter += 1;
            }
            sub_404180();
        }
        sub_4035d0();
        v7 = v25;
    }
    if (g_43cc3c)
    {
        sub_41cde0(g_43cc3c);
        sub_41ccb0(g_43cc3c);
        g_43cc3c = 0;
    }
    ShowCursor(0);
    sub_416690(v0);
    return;
}
