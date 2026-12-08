/* pal_scale @ 0x40F230 -- scale palette entries 0x00-0xE3 */
typedef struct ustruct_3 {
    int field_0;
    unsigned int field_4;
    int field_8;
    unsigned int field_c;
} ustruct_3;

extern char g_pal_cur[];
extern char g_434891[];
extern char g_434892[];
extern unsigned short g_bpp;
extern HPALETTE g_hpal;
extern unsigned short g_pal_steps;
extern Byte g_pal_disp[];
extern char g_43c651[];
extern char g_43c652[];

void pal_scale(short a0, short a1)
{
    short i;  // ebp
    unsigned int index;  // ecx
    unsigned int v2;  // ebx
    unsigned int v3;  // ebx
    unsigned int v4;  // ebx
    short j;  // cx
    short v6;  // cx
    unsigned int idx;  // eax
    char v8;  // 4141
    char v9;  // 4147

    i = 0;
    do
    {
        index = i * 4;
        v2 = (int)(a0 * g_pal_cur[index]) / g_pal_steps;
        if (a1)
            v2 += (int)(a1 * (0xff - v2)) / g_pal_steps;
        g_pal_disp[index] = v2;
        v3 = (int)(a0 * g_434891[index]) / g_pal_steps;
        if (a1)
            v3 += (int)(a1 * (0xff - v3)) / g_pal_steps;
        g_43c651[index] = v3;
        v4 = (int)(a0 * g_434892[index]) / g_pal_steps;
        if (a1)
            v4 += (int)(a1 * (0xff - v4)) / g_pal_steps;
        i += 1;
        g_43c652[index] = v4;
    } while (i < 228);
    j = 228;
    do
    {
        v6 = j + 1;
        idx = j * 4;
        v8 = g_434891[idx];
        g_pal_disp[idx] = g_pal_cur[idx];
        v9 = g_434892[idx];
        g_43c651[idx] = v8;
        g_43c652[idx] = v9;
        j = v6;
    } while (j < 236);
    AnimatePalette(g_hpal, 0, 236, &g_pal_disp[0]);
    if (g_bpp > 8)
        blit_back_to_front(NULL);
    return;
}
