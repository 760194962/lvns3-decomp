/* blit_back_to_front @ 0x404190 -- output the whole back buffer */
typedef struct RECT {
    int left;
    int top;
    int right;
    int bottom;
} RECT;

typedef struct st_404190_0 {
    int field_0;
    unsigned int field_4;
    int field_8;
    unsigned int field_c;
} st_404190_0;

extern HWND g_432384;
extern unsigned short g_4324f2;
extern unsigned short g_4324f4;
extern struct_g_432510 g_432510;
extern unsigned int g_432514;
extern unsigned int g_432518;
extern unsigned int g_43251c;
extern short g_436f88;
extern unsigned short g_43b62a;
extern unsigned short g_43b62c;
extern unsigned short g_43ba30;

void blit_back_to_front(st_404190_0 *a0)
{
    unsigned int v0;  // 4168
    unsigned int v1;  // eax

    if (!a0)
    {
        InvalidateRect(g_432384, NULL, 0);
    }
    else if (a0->field_8 < a0->field_0)
    {
        return;
    }
    else if ((int)a0->field_4 <= (int)a0->field_c)
    {
        g_432510.left = (int)(a0->field_0 * g_43b62a) / g_4324f2;
        v0 = g_43ba30;
        g_432518 = (int)(a0->field_8 * g_43b62a) / g_4324f2 + 1;
        if ((unsigned short)v0 == 40000)
        {
            g_432514 = (int)(g_43b62c * (a0->field_4 - g_436f88)) / g_4324f4;
            v1 = (int)(g_43b62c * (a0->field_c - g_436f88)) / g_4324f4;
        }
        else
        {
            g_432514 = (int)(a0->field_4 * g_43b62c) / g_4324f4;
            v1 = (int)(a0->field_c * g_43b62c) / g_4324f4;
        }
        g_43251c = v1 + 1;
        InvalidateRect(g_432384, &g_432510.left, 0);
        a0->field_4 = 480;
        a0->field_8 = 0;
        a0->field_c = 0;
        a0->field_0 = 640;
    }
    else
    {
        return;
    }
    UpdateWindow(g_432384);
    return;
}
