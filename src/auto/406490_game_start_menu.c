/* game_start_menu @ 0x406490 -- slot first (0x414C30), then 続きから/初めから for a used slot; new game runs the name entry */
typedef struct ustruct_5 {
    unsigned short field_0;
    char field_2;
    char padding_3[3];
    char field_6;
    char padding_7[15];
    unsigned short field_16;
    char padding_18[2];
    unsigned short field_1a;
} ustruct_5;

extern int g_425b78;
extern int g_429150;
extern HWND g_hwnd;
extern unsigned int g_front_buffer;
extern ustruct_5 *g_script_pos;
extern unsigned short g_script_num;
extern char g_434db0;
extern char g_434db1;
extern char g_434def;
extern unsigned short g_434e34;
extern unsigned short g_434e36;
extern unsigned short g_hist_count;
extern char g_disp_state;
extern char g_43948f;
extern unsigned int g_back_buffer;
extern char g_save_slot;
extern unsigned short g_can_skip;
extern int g_event_data;
extern unsigned short g_skip;
extern unsigned short g_game_mode;
extern unsigned short g_script_stop;

unsigned short game_start_menu(void)
{
    unsigned short i;  // di
    unsigned short v3;  // si
    unsigned short v4;  // bx
    unsigned short v5;  // ax
    unsigned int v6;  // eax
    unsigned int v7;  // 4110
    unsigned short v8;  // ebp
    unsigned short v9;  // si
    unsigned int v11;  // 4119
    int v0;  // [bp-0x14], Other Possible Types: unsigned int

    if (g_game_mode == 1)
    {
        i = 1;
        v3 = 0;
        v4 = 0;
        do
        {
            show_back();
            g_434e34 = 260;
            g_434e36 = 120;
            if ((unsigned short)save_slot_menu(0) == 0xffff)
                return 1;
            show_back();
            v5 = save_read_slot(g_save_slot);
            v6 = (unsigned int)sys_load_merge();
            if (v5 == 1)
            {
                if (g_43948f == 1)
                {
                    save_inherit_flags();
                }
                else
                {
                    g_434e34 = 236;
                    v7 = g_434db0;
                    g_434e36 = 280;
                    if ((char)v7 != 0xff || (v6 = _INSERT(CONCAT(g_434db1 & 3, 0), 0, 3), (g_434db1 & 3) != 3))
                        *(unsigned short *)&v6 = 2;
                    v8 = menu_run(&g_429150, v6, &g_425b78, 0, 1, 0, 1);
                    if (v8 != 0xffff)
                    {
                        if (!v8 && !g_43948f)
                        {
                            v4 = 1;
                            i = 0;
                            goto LABEL_406592;
                        }
                        else
                        {
                            i = 0;
                            save_inherit_flags();
                            if (v8 == 2)
                            {
                                v4 = 2;
                                goto LABEL_406592;
                            }
                        }
                    }
                }
            }
            i = 0;
            v3 = 1;
LABEL_406592:
        } while (i);
        trans_out(0);
        weather_stop();
        pal_restore();
        if (!v4)
        {
            g_434def = 0;
            g_hist_count = 0;
            g_script_num = 0xffff;
            v0 = 1;
            script_load(0);
            *(short *)&g_script_pos = *(short *)(mem_lock(g_event_data) + 4);
            mem_unlock(g_event_data);
            pal_fade_from_black(1);
            if (v3)
            {
                v0 = 1;
                cd_play(2);
                v9 = g_can_skip;
                g_can_skip = 0;
                bg_load(11);
                weather_set(4);
                trans_in(0);
                wait_ticks(30);
                pal_dim();
                name_entry();
                trans_out(0);
                weather_stop();
                fill_buffer(g_back_buffer);
                buf_clear_show(g_front_buffer);
                pal_restore();
                g_can_skip = v9;
                cd_fade_out();
            }
        }
        else if (v4 == 1)
        {
            game_load(0);
        }
        else
        {
            v0 = 1;
            g_hist_count = 0;
            g_script_num = 0xffff;
            g_434def = 0;
            script_load(114);
            *(short *)&g_script_pos = *(short *)(mem_lock(g_event_data) + 4);
            mem_unlock(g_event_data);
            pal_fade_from_black(1);
        }
    }
    if (g_script_stop != 1)
    {
        do
        {
            g_game_mode = 4;
            g_script_stop = 0;
            script_run();
        } while (g_script_stop != 1);
    }
    weather_stop();
    EnableMenuItem(GetMenu(g_hwnd), 40030, 3);
    DrawMenuBar(g_hwnd);
    v0 = 1;
    g_skip = 0;
    v11 = g_disp_state;
    g_can_skip = 0;
    if ((char)v11 == 1)
        pal_fade_to_black(v0);
    else
        pal_fade_dim_to_black(v0);
    return 0;
}
