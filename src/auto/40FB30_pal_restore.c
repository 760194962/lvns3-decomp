/* pal_restore @ 0x40FB30 -- re-output back buffer with the normal palette */
typedef struct ustruct_3 {
    int field_0;
    unsigned int field_4;
    int field_8;
    unsigned int field_c;
} ustruct_3;

extern char g_pal_cur;
extern char g_disp_state;
extern unsigned short g_bpp;
extern HPALETTE g_hpal;
extern char g_pal_disp;

void pal_restore(void)
{
    pal_copy_all(&g_pal_disp, &g_pal_cur);
    AnimatePalette(g_hpal, 0, 236, &g_pal_disp);
    if (g_bpp > 8)
        blit_back_to_front(NULL);
    g_disp_state = 1;
    return;
}
