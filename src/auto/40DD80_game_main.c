/* game_main @ 0x40DD80 -- CD check, logo, opening, title loop */
typedef struct OFSTRUCT {
    Byte cBytes;
    Byte fFixedDisk;
    unsigned short nErrCode;
    unsigned short Reserved1;
    unsigned short Reserved2;
    CHAR szPathName[128];
} OFSTRUCT;

typedef struct ustruct_3 {
    int field_0;
    unsigned int field_4;
    int field_8;
    unsigned int field_c;
} ustruct_3;

extern char g_427718;
extern char g_427719;
extern char g_42771a;
extern char g_42771b;
extern char g_42771c;
extern char g_42771d;
extern char g_42771e;
extern char g_42771f;
extern Byte g_427724;
extern Byte g_427764;
extern char g_ninomae;
extern HWND g_hwnd;
extern unsigned int g_43238c;
extern unsigned int g_front_buffer;
extern unsigned short g_script_num;
extern unsigned int g_back_buffer;
extern unsigned short g_can_skip;
extern unsigned short g_skip;
extern unsigned short g_game_mode;
extern unsigned short g_43c258;
extern unsigned short g_script_stop;

void game_main(void)
{
    unsigned short v3;  // si
    int v4;  // ebp
    unsigned short v13;  // di
    int v5;  // edi
    int v6;  // esi
    int v7;  // ebx
    int v8;  // ebx
    int v9;  // ebp
    int v10;  // eax
    enum MESSAGEBOX_RESULT v11;  // eax
    int v12;  // esi
    Byte v0[80];  // [bp-0xd8]
    OFSTRUCT v1;  // [bp-0x88]

    g_game_mode = 3;
    v3 = 0;
    g_skip = 0;
    font_scan(v4, v5, v6, v7);
    g_43c258 = 4;
    g_script_num = 0xff;
    fill_buffer(g_front_buffer);
    fill_buffer(g_back_buffer);
    pal_set_black();
    g_427718 = g_427718 + 125;
    g_427719 = g_427719 - 29;
    g_42771a = g_42771a - 63;
    g_42771b = g_42771b - 66;
    g_42771c = g_42771c - 89;
    g_42771d = g_42771d - 94;
    g_42771e = g_42771e - 9;
    g_42771f = g_42771f + 9;
    while (1)
    {
        v8 = 0;
        do
        {
            v9 = v8 + 65;
            str_format(v0, "%c:\\", v9);
            if ((unsigned short)GetDriveTypeA(v0) == 5)
            {
                str_format(v0, "%c:\\%s", v9, &g_427718);
                v10 = OpenFile(v0, &v1, 0);
                if (v10 != -0x1)
                {
                    v3 = 1;
                    g_43238c = v8;
                }
                _lclose(v10);
            }
            if (v3 == 1)
                goto LABEL_40decd;
            v8 += 1;
        } while (v8 < 26);
        if (v3 != 1)
        {
            ShowCursor(1);
            v11 = MessageBoxA(g_hwnd, &g_427724, &g_427764, 0x11);
            ShowCursor(0);
            if (v11 == IDCANCEL)
                game_exit(NULL);
        }
        else
        {
LABEL_40decd:
            v12 = 0;
            leaf_logo();
            v13 = opening();
            g_game_mode = 0;
            g_skip = 0;
            while (1)
            {
                g_43c258 = 4;
                if (!v13)
                {
                    v13 = 1;
                    pal_set_black();
                    fill_buffer(g_back_buffer);
                    bg_load(0x11);
                    title_logo();
                    buf_copy(g_front_buffer, g_back_buffer);
                    blit_back_to_front(NULL);
                    weather_set(4);
                    trans_in(0);
                    wait_click();
                    pal_dim();
                }
                *(short *)&v12 = title_menu(v12);
                g_ninomae = check_ninomae();
                if ((unsigned short)v12 == 4)
                {
                    trans_out(5);
                    weather_stop();
                    cd_stop();
                    buf_clear_show(g_front_buffer);
                    game_exit(NULL);
                }
                switch ((unsigned short)v12)
                {
                case -1:
                    g_game_mode = 3;
                    trans_out(0);
                    weather_stop();
                    cd_stop();
                    se_stop();
                    v13 = opening();
                    if (!v13)
                    {
                        v13 = 1;
                        pal_set_black();
                        fill_buffer(g_back_buffer);
                        bg_load(0x11);
                        title_logo();
                        buf_copy(g_front_buffer, g_back_buffer);
                        blit_back_to_front(NULL);
                        weather_set(4);
                        trans_in(0);
                        pal_dim();
                    }
                    g_game_mode = 0;
                    break;
                case 0:
                    cd_stop();
                    g_game_mode = 1;
                    g_skip = 0;
                    g_script_stop = 0;
                    v13 = game_start_menu();
                    g_game_mode = 0;
                    g_skip = 0;
                    g_can_skip = 0;
                    script_unload(0xff);
                    if (!v13)
                    {
                        bg_free();
                        se_stop();
                        se_unload();
                        cd_mark_finish();
                        cd_fade_out();
                        buf_clear_show(g_front_buffer);
                        fill_buffer(g_back_buffer);
                        break;
                    }
                    else
                    {
                        show_back();
                        break;
                    }
                case 1:
                    bookmark_clear();
                    break;
                case 2:
                    v13 = 0;
                    trans_out(5);
                    weather_stop();
                    cd_stop();
                    g_game_mode = 9;
                    album_menu();
                    g_game_mode = 0;
                    break;
                case 3:
                    font_next();
                    show_back();
                    break;
                case 5:
                    v13 = 0;
                    trans_out(5);
                    weather_stop();
                    music_room();
                    break;
                }
            }
        }
    }
}
