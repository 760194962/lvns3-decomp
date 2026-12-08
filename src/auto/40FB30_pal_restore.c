/* pal_restore @ 0x40FB30 -- re-output back buffer with the normal palette */
typedef struct ustruct_3 {
    int field_0;
    unsigned int field_4;
    int field_8;
    unsigned int field_c;
} ustruct_3;

extern char g_434890;
extern char g_436f87;
extern unsigned short g_43b628;
extern HPALETTE g_43bdf8;
extern char g_43c650;

void pal_restore(void)
{
    sub_4039e0(&g_43c650, &g_434890);
    AnimatePalette(g_43bdf8, 0, 236, &g_43c650);
    if (g_43b628 > 8)
        blit_back_to_front(NULL);
    g_436f87 = 1;
    return;
}
