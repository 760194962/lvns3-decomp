/* rclick_menu @ 0x415110 -- in-game right-click menu (date header, 8 items or 10 with Ninomae) */
typedef struct ustruct_3 {
    int field_0;
    unsigned int field_4;
    int field_8;
    unsigned int field_c;
} ustruct_3;

typedef struct ustruct_7 {
    unsigned short field_0;
    char field_2;
    char padding_3[3];
    char field_6;
    char padding_7[15];
    unsigned short field_16;
    char padding_18[2];
    unsigned short field_1a;
    unsigned short field_1c;
} ustruct_7;

extern unsigned short g_427a68;
extern int g_427a70;
extern char g_427a78;
extern int g_429218;
extern int g_429240;
extern int g_429250;
extern int g_429260;
extern int g_429280;
extern char g_429298;
extern int g_4292b0;
extern char g_4292d0;
extern char g_4292f0;
extern char g_429350;
extern char g_429640;
extern char g_429650;
extern char g_429bb2;
extern char g_429bb3;
extern char g_429bb4;
extern char g_429bb5;
extern char g_429bd8;
extern char *g_429d80[];
extern char g_ninomae;
extern char g_weather;
extern ustruct_7 *g_script_pos;
extern unsigned short g_script_num;
extern char g_434e0b;
extern char g_434e0d;
extern unsigned short g_434e34;
extern unsigned short g_434e36;
extern unsigned short g_hist_count;
extern char g_have_prev;
extern char g_43714a;
extern char g_43948f;
extern unsigned short g_weather_enable;
extern char g_save_slot;
extern unsigned short g_can_skip;
extern int g_event_data;
extern unsigned short g_skip;
extern unsigned short g_script_stop;
extern struct_g_43ca40 g_dirty_rect;
extern int g_43dd94;

void rclick_menu(void)
{
    int v11;  // 4158
    unsigned short v12;  // ax
    unsigned short v21;  // ax
    char v13;  // ebp
    char v14;  // esi
    unsigned int iter;  // eax
    unsigned short v16;  // di
    unsigned int v17;  // eax
    unsigned int v18;  // 4139
    int v19;  // eax
    unsigned short v20;  // ax
    int v0;  // [bp-0xbc], Other Possible Types: unsigned int
    int v1;  // [bp-0xb8]
    int v2;  // [bp-0xb4]
    int v3;  // [bp-0xb0]
    int v4;  // [bp-0xac], Other Possible Types: unsigned int
    unsigned int v5;  // [bp-0xa8]
    unsigned short v6;  // [bp-0xa6]
    unsigned int v7;  // [bp-0xa4]
    char v8;  // [bp-0xa0]
    char v9[80];  // [bp-0x50]

    v11 = (int)(g_have_prev < 1);
    g_skip = 0;
    g_427a78 = -(char)v11 + 1;
    text_clear(v0, v1, v2, v3);
    v12 = (g_ninomae < 1 ? 8 : 10);
    *(unsigned short *)&v4 = v12;
    if (g_427a68 >= v12)
        g_427a68 = 0;
    v13 = v8;
    v14 = v8;
    *(unsigned short *)((char *)&v4 + 2) = 1;
    while (1)
    {
        v7 = 0;
        iter = g_434e0b - 1;
        if ((int)iter < 31)
        {
            v13 = 3;
            v14 = iter + 1;
        }
        else
        {
            iter -= 31;
            if ((int)iter < 30)
            {
                v13 = 4;
                v14 = iter + 1;
            }
            else
            {
                iter -= 30;
                if ((int)iter <= 30)
                {
                    v13 = 5;
                    v14 = iter + 1;
                }
                else
                {
                    iter = 0xff;
                }
            }
        }
        if (iter != 0xff)
        {
            v7 = 1;
            v5 = 0;
            *(char *)&v5 = g_434e0d;
            str_format(&v8, "%c%c%!1d%c%c%!2d%c%c%c", 182, 0, v13, g_429bb2, g_429bb3, v14, g_429bb4, g_429bb5, g_429bd8);
            v16 = (g_ninomae < 1 ? 80 : 48);
            msg_run(208, v16, &v8, 229, 228, 0, 0);
            msg_run(336, v16, g_429d80[v5], 229, 228, 0, 0);
            blit_back_to_front(&g_dirty_rect.field_0);
        }
        g_434e34 = 240;
        v17 = (v7 < 1 ? 100 : 140);
        v18 = g_ninomae;
        g_434e36 = v17;
        if ((char)v18)
            g_434e36 = g_434e36 - 32;
        v19 = _INSERT(v17, 0, g_427a68);
        v20 = menu_run(&g_429218, v4, &g_427a70, v19, 1, 0, 1);
        if (v20 != 0xffff)
        {
            g_427a68 = v20;
            switch (v20)
            {
            case 0:
                text_clear();
                pal_undim();
                wait_confirm();
                pal_dim();
                *(unsigned short *)((char *)&v4 + 2) = 0;
                continue;
            case 1:
                show_back();
                if (save_slot_menu(0) == 0xffff || !(show_back(), script_test_flag(&g_429240)))
                    goto LABEL_415773;
                trans_out(6);
                weather_stop();
                v21 = save_read_slot(g_save_slot);
                sys_load_merge();
                if (v21 != 1)
                {
                    cd_stop();
                    se_stop();
                    se_unload();
                    g_hist_count = 0;
                }
                else if (!g_43948f)
                {
                    game_load(0);
                    goto LABEL_4153e5;
                }
                else
                {
                    cd_stop();
                    se_stop();
                    se_unload();
                    save_inherit_flags();
                    g_hist_count = 0xff;
                }
                g_script_num = 0xff;
                v0 = 1;
                script_load(0);
                *(short *)&g_script_pos = *(short *)(mem_lock(g_event_data) + 4);
                mem_unlock(g_event_data);
LABEL_4153e5:
                v6 = 0;
                g_script_stop = 2;
                goto LABEL_415773;
            case 2:
                show_back();
                if (save_slot_menu(1) != 0xffff)
                {
                    show_back();
                    if (script_test_flag(&g_429250))
                    {
                        g_43714a = 0;
                        save_write_slot(g_save_slot);
                        sys_save_merge();
                        text_clear();
                        g_434e34 = 216;
                        g_434e36 = 160;
                        msg_run(216, 160, &g_429298, 229, 228, 0, 0);
                        if (!g_weather || !g_weather_enable)
                            blit_back_to_front(&g_dirty_rect.field_0);
                        wait_confirm();
                        text_clear();
                        goto LABEL_415773;
                    }
                }
                break;
            case 3:
                backlog_run();
                continue;
            case 4:
                name_entry();
                continue;
            case 5:
                font_next();
                text_clear();
                continue;
            case 6:
                if (g_43dd94 == 0x100)
                {
                    msg_run(192, 160, &g_4292f0, 229, 228, 0, 0);
                    if (!g_weather || !g_weather_enable)
                        blit_back_to_front(&g_dirty_rect.field_0);
                    wait_confirm();
                    text_clear();
                    goto LABEL_415778;
                }
                else if (script_test_flag(&g_4292b0))
                {
                    if (album_add(1))
                    {
                        album_save();
                        text_clear();
                        msg_run(192, 160, &g_4292d0, 229, 228, 0, 0);
                        str_format(v9, "%c%c%!3d%c", 182, 0, g_43dd94, 175);
                        msg_run(192, 200, v9, 229, 228, 0, 0);
                        msg_run(g_434e34, g_434e36, &g_429640, 229, 228, 0, 0);
                        str_format(v9, "%c%c%!d%c", 182, 0, g_43dd94, 175);
                        msg_run(g_434e34, g_434e36, v9, 229, 228, 0, 0);
                        msg_run(g_434e34, g_434e36, &g_429650, 229, 228, 0, 0);
                        if (!g_weather || !g_weather_enable)
                            blit_back_to_front(&g_dirty_rect.field_0);
                        wait_confirm();
                        text_clear();
                        goto LABEL_415778;
                    }
                    else
                    {
                        msg_run(192, 160, &g_429350, 229, 228, 0, 0);
                        if (!g_weather || !g_weather_enable)
                            blit_back_to_front(&g_dirty_rect.field_0);
                        wait_confirm();
                        text_clear();
                        goto LABEL_415778;
                    }
                }
            case 7:
                if (script_test_flag(&g_429280))
                {
                    g_skip = 0;
                    g_can_skip = 0;
                    trans_out(6);
                    *(unsigned short *)((char *)&v4 + 2) = 0;
                    g_script_stop = 1;
                    goto LABEL_415778;
                }
                break;
            case 8:
                if (script_test_flag(&g_429260))
                {
                    cd_stop();
                    se_stop();
                    se_unload();
                    sys_load_merge();
                    game_load(1);
                    *(unsigned short *)((char *)&v4 + 2) = 0;
                    g_script_stop = 2;
                    goto LABEL_415778;
                }
                break;
            case 9:
                show_back();
                affection_check();
LABEL_415773:
                show_back();
            default:
LABEL_415778:
                if (!*(unsigned short *)((void*)&v4 + 2))
                    goto LABEL_41578a;
                else
                    break;
            }
        }
        else
        {
            text_clear();
            break;
        }
    }
LABEL_41578a:
    g_434e34 = 16;
    g_434e36 = 10;
    return;
}
