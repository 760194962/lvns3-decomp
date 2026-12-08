/* sub_410770 @ 0x410770 */
typedef struct ustruct_3 {
    int field_0;
    unsigned int field_4;
    int field_8;
    unsigned int field_c;
} ustruct_3;

extern int g_429310;
extern int g_429330;
extern int g_429370;
extern int g_4293a0;
extern char g_434d30;
extern unsigned short g_434e34;
extern unsigned short g_434e36;
extern unsigned short g_43b668;
extern struct_g_43ca40 g_43ca40;
extern unsigned int g_43dd94;
extern char g_43dd98;

unsigned int sub_410770(void)
{
    int v0;  // [bp-0x8]
    unsigned short v1;  // [bp-0x2]

    v1 = 0x101;
    show_back(v0);
    sub_4121a0(184, 180, &g_429310, 229, 228, 0, 0);
    sub_4121a0(224, 212, &g_429370, 229, 228, 0, 0);
    blit_back_to_front(&g_43ca40.field_0);
    g_434e34 = 288;
    g_434e36 = g_434e36 + 8;
    if (!(unsigned short)sub_4157d0(&g_4293a0, 2, &v1, -0x1, 1, 0, 1))
    {
        g_43dd94 = 0;
        g_43dd98 = 0;
        sub_4108f0();
        sub_416690();
        sub_4121a0(184, 180, &g_429330, 229, 228, 0, 0);
        if (!g_434d30 || !g_43b668)
            blit_back_to_front(&g_43ca40.field_0);
        sub_404040();
        sub_416690();
    }
    show_back();
    return 1;
}
