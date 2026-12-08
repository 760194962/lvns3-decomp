/* album_init @ 0x410770 -- アルバムの初期化: confirm and clear all entries */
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
extern char g_weather;
extern unsigned short g_434e34;
extern unsigned short g_434e36;
extern unsigned short g_weather_enable;
extern struct_g_43ca40 g_dirty_rect;
extern unsigned int g_43dd94;
extern char g_43dd98;

unsigned int album_init(void)
{
    int v0;  // [bp-0x8]
    unsigned short v1;  // [bp-0x2]

    v1 = 0x101;
    show_back(v0);
    msg_run(184, 180, &g_429310, 229, 228, 0, 0);
    msg_run(224, 212, &g_429370, 229, 228, 0, 0);
    blit_back_to_front(&g_dirty_rect.field_0);
    g_434e34 = 288;
    g_434e36 = g_434e36 + 8;
    if (!(unsigned short)menu_run(&g_4293a0, 2, &v1, -0x1, 1, 0, 1))
    {
        g_43dd94 = 0;
        g_43dd98 = 0;
        album_save();
        text_clear();
        msg_run(184, 180, &g_429330, 229, 228, 0, 0);
        if (!g_weather || !g_weather_enable)
            blit_back_to_front(&g_dirty_rect.field_0);
        wait_confirm();
        text_clear();
    }
    show_back();
    return 1;
}
