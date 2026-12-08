/* music_room @ 0x406C70 -- hidden title item 5 (blank glyph at 416,252) */
typedef struct ustruct_3 {
    int field_0;
    unsigned int field_4;
    int field_8;
    unsigned int field_c;
} ustruct_3;

extern int g_425bec;
extern char g_music_room_list;
extern int g_429768;
extern int g_429788;
extern int g_429798;
extern int g_4297a8;
extern int g_429860;
extern struct_g_43ca40 g_dirty_rect;

unsigned int music_room(void)
{
    unsigned int v3;  // esi
    unsigned int v4;  // esi
    unsigned short v5;  // ax
    unsigned int v6;  // eax
    unsigned int v7;  // 4103
    unsigned int v8;  // 4110
    unsigned int v0;  // [bp-0xc]
    unsigned int v1;  // [bp-0x8]

    v4 = _INSERT(v3, 0, 0);
    bg_load(11);
    cd_stop();
    v1 = 0;
    cd_play(0);
    weather_set(4);
    trans_in(0);
    wait_ticks(30);
    pal_dim();
    msg_run(260, 80, &g_429768, 229, 228, 0, 0);
    blit_back_to_front(&g_dirty_rect.field_0);
    msg_run(96, 150, &g_429788, 229, 228, 0, 0);
    msg_run(96, 180, &g_4297a8, 229, 228, 0, 0);
    blit_back_to_front(&g_dirty_rect.field_0);
    music_room_draw_track(0, 150);
    msg_run(96, 250, &g_429798, 229, 228, 0, 0);
    msg_run(96, 280, &g_4297a8, 229, 228, 0, 0);
    blit_back_to_front(&g_dirty_rect.field_0);
    v1 = 250;
    v0 = 0;
    while (1)
    {
LABEL_406d99:
        music_room_draw_track(v0, v1);
LABEL_406d9e:
        while (1)
        {
            v5 = menu_run(&g_429860, 4, &g_425bec, -0x1, 1, 0, 0);
            if (v5 == 0xffff)
            {
                trans_out(0);
                cd_stop();
                weather_stop();
                return 1;
            }
            v6 = v5;
            switch (v6)
            {
            case 0:
                v7 = _ccall(6, v6, 3, 0);
                v0 = _INSERT(v4, 0, (unsigned short)v4 - 1);
                v8 = _ccall(8, 20, (unsigned short)v4 - 1, 0, v7);
                if (v8 & 1)
                    *(unsigned short *)&v0 = 33;
                v1 = 250;
                v4 = v0;
                goto LABEL_406d99;
            case 1:
                music_room_draw_track(v4, 150);
                cd_stop();
                v1 = 0;
                cd_play(*&(&g_music_room_list)[v4]);
                goto LABEL_406d9e;
            case 2:
                cd_fade_out();
                break;
            case 3:
                v0 = _INSERT(v4, 0, (unsigned short)v4 + 1);
                if ((short)v0 >= 0x22)
                    *(unsigned short *)&v0 = 0;
                v1 = 250;
                v4 = v0;
                goto LABEL_406d99;
            }
        }
    }
}
