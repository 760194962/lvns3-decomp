/* pal_scale_all @ 0x40F360 -- scale and whiten all 236 palette entries (0x00-0xEB), animate and blit if >8 bpp */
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

void pal_scale_all(short a0, short a1)
{
    short i;  // ebp
    unsigned int idx;  // ecx
    unsigned int v2;  // ebx
    unsigned int v3;  // ebx
    unsigned int v4;  // ebx

    i = 0;
    do
    {
        idx = i * 4;
        v2 = (int)(a0 * g_pal_cur[idx]) / g_pal_steps;
        if (a1)
            v2 += (int)(a1 * (0xff - v2)) / g_pal_steps;
        g_pal_disp[idx] = v2;
        v3 = (int)(a0 * g_434891[idx]) / g_pal_steps;
        if (a1)
            v3 += (int)(a1 * (0xff - v3)) / g_pal_steps;
        g_43c651[idx] = v3;
        v4 = (int)(a0 * g_434892[idx]) / g_pal_steps;
        if (a1)
            v4 += (int)(a1 * (0xff - v4)) / g_pal_steps;
        i += 1;
        g_43c652[idx] = v4;
    } while (i < 236);
    AnimatePalette(g_hpal, 0, 236, &g_pal_disp[0]);
    if (g_bpp > 8)
        blit_back_to_front(NULL);
    return;
}
