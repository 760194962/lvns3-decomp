/* album_date_setting @ 0x411110 -- 日付の表示設定: toggle camera date stamp (g_43dd98) */
typedef struct ustruct_3 {
    int field_0;
    unsigned int field_4;
    int field_8;
    unsigned int field_c;
} ustruct_3;

extern int g_4293a0;
extern int g_429678;
extern unsigned short g_434e34;
extern unsigned short g_434e36;
extern struct_g_43ca40 g_dirty_rect;
extern char g_43dd98;

unsigned int album_date_setting(void)
{
    unsigned int v2;  // eax
    unsigned short v0;  // [bp-0x2]

    v0 = 0x101;
    show_back();
    msg_run(208, 180, &g_429678, 229, 228, 0, 0);
    blit_back_to_front(&g_dirty_rect.field_0);
    g_434e34 = 288;
    g_434e36 = g_434e36 + 8;
    v2 = (short)menu_run(&g_4293a0, 2, &v0, g_43dd98, 1, 0, 1);
    if (v2 != 0xffffffff)
    {
        g_43dd98 = v2;
        album_save();
    }
    show_back();
    return 1;
}
