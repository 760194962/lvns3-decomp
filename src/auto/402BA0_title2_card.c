/* title2_card @ 0x402BA0 -- bytecode 21 03: title2.lf2 on off-white with petals */
extern int g_pal_cur;
extern int g_back_buffer;

void title2_card(void)
{
    unsigned int v0;  // [bp-0x8]
    char v1;  // [bp-0x4]

    pal_fade_to_white(1);
    pal_set_entry(&g_pal_cur, 0xff, 254, 253);
    buf_fill_rect(g_back_buffer, 0, 0, 639, 479, 0);
    v0 = pak_load("title2.lf2", &v1, 0);
    lf2_draw(g_back_buffer, v0, 0, 0, 124, v0);
    handle_free(&v0);
    show_back();
    wait_ticks(100);
    weather_set(4);
    pal_fade_from_white(2);
    wait_ticks(300);
    pal_fade_to_white(2);
    weather_stop();
    return;
}
