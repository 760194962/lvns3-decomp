/* album_viewer @ 0x4114F0 -- アルバムを見る: browse photos + right-click menu (0x4295D0) */
typedef struct ustruct_3 {
    int field_0;
    unsigned int field_4;
    int field_8;
    unsigned int field_c;
} ustruct_3;

extern int g_4295d0;
extern int g_429690;
extern int g_4296b0;
extern unsigned short g_input_flags;
extern unsigned short g_434e34;
extern unsigned short g_434e36;
extern struct_g_43ca40 g_dirty_rect;
extern unsigned int g_43dd94;
extern char g_43dd9c;
extern char g_43ddbc;

unsigned int album_viewer(void)
{
    unsigned int i;  // esi
    unsigned int v8;  // edi
    unsigned int v9;  // ebp
    char v10;  // cl
    unsigned int v11;  // eax
    unsigned int node;  // edi
    char *v13;  // ebx
    char *v14;  // ebx
    unsigned int iter;  // [bp-0x14]
    unsigned int v1;  // [bp-0x10]
    char v2;  // [bp-0xc], Other Possible Types: unsigned int
    char v3;  // [bp-0xb]
    char v4;  // [bp-0x8], Other Possible Types: unsigned short
    int v5;  // [bp-0x4]

    v1 = 0;
    v2 = 0x1010101;
    i = 1;
    v8 = 0;
    v5 = 0;
    v4 = 0x101;
    iter = 0;
    do
    {
        if (!g_43dd94)
            break;
        if ((int)iter >= (int)g_43dd94)
            iter = g_43dd94 - 1;
        if (!v8)
        {
            trans_out(0);
            weather_stop();
            v8 = 1;
            album_render(&(&g_43dd9c)[32 * iter]);
            trans_in(0);
        }
        v9 = 1;
        input_clear();
        v10 = g_input_flags;
        if (i)
        {
            do
            {
                if (v10 & 32)
                {
                    iter += 1;
                    if ((int)iter >= (int)g_43dd94)
                    {
                        v1 = 1;
                        iter = g_43dd94 - 1;
                    }
                    else
                    {
                        v8 = 0;
                        break;
                    }
                }
                if (v10 & 16 || v1)
                {
                    v1 = 0;
                    pal_dim();
                    if (i)
                    {
                        do
                        {
                            if (!v9)
                                break;
                            v2 = -(iter < 1) + 1;
                            g_434e34 = 240;
                            g_434e36 = 140;
                            v3 = (int)(g_43dd94 - 1) > (int)iter;
                            v4 = (int)g_43dd94 > 0;
                            v11 = (short)menu_run(&g_4295d0, 6, &v2, v5, 1, 0, 1);
                            if (v11 == 0xffffffff)
                            {
                                show_back();
                                break;
                            }
                            v5 = v11;
                            switch (v5)
                            {
                            case 0:
                                v8 = 0;
                                v9 = 0;
                                iter -= 1;
                                show_back();
                                break;
                            case 1:
                                v8 = 0;
                                v9 = 0;
                                iter += 1;
                                show_back();
                                break;
                            case 2:
                                if (album_info(&iter))
                                {
                                    v8 = 0;
                                    show_back();
                                    v9 = 0;
                                    break;
                                }
                                break;
                            case 3:
                                album_date_setting();
                                break;
                            case 4:
                                if (script_test_flag(&g_429690))
                                {
                                    node = iter;
                                    if ((int)(g_43dd94 - 1) > (int)node)
                                    {
                                        v13 = &(&g_43ddbc)[32 * node];
                                        do
                                        {
                                            v14 = v13 + 32;
                                            node += 1;
                                            album_copy_entry(v13 - 32, v13);
                                            v13 = v14;
                                        } while ((int)(g_43dd94 - 1) > (int)node);
                                    }
                                    g_43dd94 = g_43dd94 - 1;
                                    album_save();
                                    msg_run(192, 200, &g_4296b0, 229, 228, 0, 0);
                                    v8 = 0;
                                    v9 = 0;
                                    blit_back_to_front(&g_dirty_rect.field_0);
                                    wait_confirm();
                                    show_back();
                                    break;
                                }
                                break;
                            case 5:
                                v8 = 0;
                                show_back();
                                i = 0;
                                break;
                            }
                        } while (i);
                    }
                    if (v8)
                    {
                        pal_undim();
                        break;
                    }
                }
                pump_messages();
                v10 = g_input_flags;
            } while (i);
        }
    } while (i);
    trans_out(0);
    weather_stop();
    return 1;
}
