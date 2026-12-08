/* game_init_globals @ 0x4031F0 -- WinMain init: reset default state, character slots, vars/flags, default palette + pal_set_text_colors, reg_load_config */
typedef struct st_4031f0_0 {
    unsigned short field_0;
    char field_2;
    char padding_3[23];
    unsigned short field_1a;
} st_4031f0_0;

extern char g_pal_default;
extern char g_pal_backup;
extern unsigned int g_font_choice;
extern unsigned short g_43235c;
extern unsigned int g_432364;
extern unsigned short g_input_flags;
extern unsigned int g_43238c;
extern unsigned short g_fb_width;
extern unsigned short g_fb_height;
extern unsigned short g_text_speed;
extern int g_pal_cur;
extern struct_g_434d32 g_chr_order;
extern struct_g_434d3e g_script_pos;
extern char g_se_current;
extern char g_se_state;
extern char g_bg_shown;
extern char g_bg_stored;
extern char g_434d4c;
extern char g_434d4d;
extern void g_vars;
extern unsigned int g_seen_flags;
extern unsigned short g_hist_count;
extern unsigned short g_435040;
extern unsigned short g_force_fade;
extern char g_have_prev;
extern char g_disp_state;
extern void g_4370b0;
extern unsigned int g_43718e;
extern unsigned short g_mouse_down;
extern unsigned short g_client_w;
extern unsigned short g_client_h;
extern unsigned short g_in_transition;
extern unsigned int g_chr_pal_locked;
extern unsigned int g_43b63c;
extern unsigned int g_dat_pak_index;
extern unsigned int g_43b64c;
extern unsigned short g_auto_cursor;
extern unsigned int g_43b654;
extern unsigned int g_43b658;
extern unsigned short g_se_enabled;
extern char g_43b65e;
extern unsigned short g_43b660;
extern unsigned int g_43b664;
extern unsigned short g_weather_enable;
extern unsigned int g_43ba34;
extern unsigned short g_can_skip;
extern unsigned int g_chr_pal_slot;
extern unsigned int g_43be2c;
extern unsigned int g_event_data;
extern unsigned short g_skip;
extern unsigned int g_bg_buf;
extern unsigned int g_font;
extern unsigned int g_msg_data;
extern unsigned short g_game_mode;
extern int g_pal_bg;
extern unsigned short g_43c250;
extern unsigned short g_auto_skip;
extern unsigned int g_se_buf;
extern char g_43c636;
extern unsigned short g_fast_datetime;
extern unsigned int g_chr_pal;
extern unsigned short g_cd_present;
extern unsigned short g_script_stop;
extern unsigned int g_43c64c;
extern unsigned short g_43ca00;
extern unsigned short g_43ca0a;
extern unsigned int g_weather_buf;
extern char g_key_state;
extern unsigned int g_43ca38;

void game_init_globals(void)
{
    st_4031f0_0 *iter;  // ecx
    void* node;  // edi
    unsigned int v3;  // ecx
    void* iter1;  // edi
    unsigned int v5;  // ecx
    unsigned int *iter2;  // edi
    unsigned int v7;  // ecx
    unsigned int *m;  // edi
    unsigned int v9;  // ecx
    char *n;  // eax

    g_43ca0a = 0;
    g_43c250 = 1;
    g_43ca38 = 0;
    g_auto_skip = 0;
    g_se_enabled = 1;
    g_cd_present = 1;
    g_fast_datetime = 1;
    g_weather_enable = 1;
    g_43b658 = 0;
    g_auto_cursor = 1;
    g_force_fade = 0;
    g_mouse_down = 0;
    g_input_flags = 0;
    g_43b65e = 0;
    g_script_stop = 0;
    g_key_state = 0;
    g_fb_width = 640;
    g_432364 = 0;
    g_client_w = 640;
    g_43b664 = 0;
    g_43b660 = 0;
    g_fb_height = 480;
    g_client_h = 480;
    g_game_mode = 0;
    g_disp_state = 0;
    g_skip = 0;
    g_43c636 = 0;
    g_can_skip = 0;
    g_43238c = 0;
    g_43ca00 = 0;
    g_bg_buf = 0;
    g_43235c = 0;
    g_font = 0;
    g_text_speed = 1;
    g_dat_pak_index = 0;
    g_in_transition = 0;
    g_43c64c = 0;
    g_se_buf = 0;
    g_msg_data = 0;
    g_event_data = 0;
    g_chr_pal = 0;
    g_weather_buf = 0;
    g_43b654 = 0;
    g_43b64c = 0;
    g_font_choice = 0;
    g_43ba34 = 0;
    iter = &g_chr_order.field_0;
    g_434d4d = 0xff;
    g_434d4c = 0xff;
    g_bg_stored = 0xff;
    g_bg_shown = 0xff;
    do
    {
        iter->field_0 = 0xffff;
        iter = &iter->field_2;
        iter->field_1a = 0xffff;
    } while (iter < &g_script_pos.field_0);
    g_43be2c = 0xffffffff;
    g_chr_pal_slot = 0xffffffff;
    g_43b63c = 0xffffffff;
    g_chr_pal_locked = 0xffffffff;
    g_se_current = 0xff;
    node = &g_vars;
    g_435040 = 0;
    v3 = 52;
    g_hist_count = 0;
    g_have_prev = 0;
    for (g_se_state = 0; v3; node += 4)
    {
        v3 -= 1;
        *(unsigned int *)node = 0;
    }
    *(unsigned short *)node = 0;
    iter1 = &g_4370b0;
    for (v5 = 52; v5; iter1 += 4)
    {
        v5 -= 1;
        *(unsigned int *)iter1 = 0;
    }
    *(unsigned short *)iter1 = 0;
    iter2 = &g_seen_flags;
    for (v7 = 128; v7; iter2 += 1)
    {
        v7 -= 1;
        *iter2 = 0;
    }
    m = &g_43718e;
    for (v9 = 128; v9; m += 1)
    {
        v9 -= 1;
        *m = 0;
    }
    n = &g_pal_default;
    do
    {
        *n = 0xff;
        n += 4;
        *(n - 3) = 0xff;
        *(n - 2) = 0xff;
        *(n - 1) = 1;
    } while (n < &g_pal_backup);
    pal_set_text_colors();
    pal_copy_all(&g_pal_cur, &g_pal_default);
    pal_copy_all(&g_pal_backup, &g_pal_cur);
    pal_copy_all(&g_pal_bg, &g_pal_cur);
    reg_load_config();
    return;
}
