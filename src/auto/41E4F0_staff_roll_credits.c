/* staff_roll_credits @ 0x41E4F0 -- bytecode 95 00: V93 shrink to 448x336, 14 credit pages (0x42A528), leaf.lf2 */
typedef struct ustruct_3 {
    int field_0;
    unsigned int field_4;
    int field_8;
    unsigned int field_c;
} ustruct_3;

typedef struct PALETTEENTRY {
    Byte peRed;
    Byte peGreen;
    Byte peBlue;
    Byte peFlags;
} PALETTEENTRY;

extern char g_pal_default;
extern char g_42a528;
extern char g_42aa98;
extern unsigned int g_42aae0;
extern unsigned int g_42aae4;
extern unsigned int g_42aae8[];
extern unsigned int g_42ab80;
extern unsigned int g_42ab88;
extern unsigned int g_staff_clock;
extern void g_front_buffer;
extern char g_pal_cur;
extern char g_434c30;
extern char g_434c34;
extern char g_434c38;
extern char g_weather;
extern char g_434d4c;
extern char g_disp_state;
extern unsigned short g_bpp;
extern unsigned short g_in_transition;
extern void g_back_buffer;
extern unsigned short g_weather_erase;
extern HPALETTE g_hpal;
extern unsigned short g_can_skip;
extern unsigned short g_skip;
extern HGLOBAL g_bg_buf;
extern unsigned short g_game_mode;
extern unsigned short g_pal_steps;
extern struct_g_43c650 g_pal_disp;
extern char g_43c9f4;
extern char g_43c9f8;
extern unsigned short g_weather_draw_only;
extern struct_g_43ca40 g_dirty_rect;

void staff_roll_credits(unsigned int a0)
{
    unsigned int v11;  // 4141
    unsigned int count;  // eax
    int v21;  // esi
    char v22;  // bl
    char v23;  // bl
    char v24;  // bl
    char v25;  // bl
    unsigned int v26;  // eax
    unsigned int v27;  // ebx
    unsigned int v13;  // 4110
    unsigned int v14;  // esi
    unsigned int v15;  // ebx
    unsigned int i;  // edi
    int v17;  // ebp
    char *v18;  // edi
    unsigned int *v19;  // ebp
    int v20;  // eax
    unsigned int v0;  // [bp-0x3c]
    unsigned short v1;  // [bp-0x26]
    int v2;  // [bp-0x24], Other Possible Types: unsigned int
    unsigned int j;  // [bp-0x20]
    void* v4;  // [bp-0x1c], Other Possible Types: unsigned int
    unsigned int v5;  // [bp-0x18]
    unsigned int count1;  // [bp-0x14]
    unsigned int k;  // [bp-0x10]
    unsigned int v8;  // [bp-0xc]
    int v9;  // [bp-0x8]
    unsigned int v10;  // [bp-0x4]

    v1 = g_game_mode;
    g_game_mode = 6;
    v11 = g_disp_state;
    g_skip = 0;
    g_can_skip = 0;
    if ((char)v11 == 3)
        pal_undim();
    wait_ticks(120);
    cd_mark_finish();
    cd_fade_out();
    wait_ticks(60);
    v0 = 0;
    cd_play(31);
    count = GetTickCount();
    v13 = g_434d4c;
    g_staff_clock = count;
    if (!(char)v13)
    {
        cg_load_v(147);
        trans_in(0);
    }
    v14 = mem_lock(*(int *)&g_back_buffer) + 307624;
    v4 = mem_lock(*(int *)&g_front_buffer) + 1064;
    v15 = g_weather;
    v4 += 306560;
    g_in_transition = 1;
    if (v15)
    {
        g_weather_erase = 1;
        weather_redraw();
    }
    pal_set_entry(&g_434c30, 0xff, 0xff, 0xff);
    pal_set_entry(&g_434c38, 0xff, 0xff, 0xff);
    pal_set_entry(&g_434c34, 0xff, 0xff, 0xff);
    pal_restore();
    j = staff_wait_until(g_42aae0);
    if (!j)
    {
        i = 1;
        v2 = 1000;
        count1 = GetTickCount();
        do
        {
            v17 = 1000 - (unsigned int)((GetTickCount() - count1) * 300 / 2000);
            if (v17 <= 700)
            {
                i = 0;
                v17 = 700;
            }
            if (v2 != v17)
            {
                v2 = v17;
                buf_fill_rect(*(int *)&g_front_buffer, 0, 0, 639, 479, 232);
                image_shrink(v4, v14, v17 * 640 / 1000, v17 * 480 / 1000);
                if (v15)
                {
                    g_weather_draw_only = 1;
                    g_weather = v15;
                    weather_redraw();
                    blit_back_to_front(NULL);
                    g_weather = v15;
                    g_weather_erase = 1;
                    weather_redraw();
                }
                else
                {
                    blit_back_to_front(NULL);
                }
            }
            pump_messages();
        } while (i);
        mem_unlock(*(int *)&g_front_buffer);
        mem_unlock(*(int *)&g_back_buffer);
    }
    if (v15)
    {
        g_weather_draw_only = 1;
        g_weather = v15;
        weather_redraw();
    }
    g_in_transition = 0;
    if (!j)
    {
        v18 = &g_42a528;
        v19 = &g_42aae4;
        v8 = 0;
        while (!j)
        {
            pal_set_entry(&g_434c38, 0xff, 0xff, 0xff);
            pal_set_entry(&g_434c34, 0xff, 0xff, 0xff);
            if (*v18 != 175)
            {
                do
                {
                    v18 = msg_run(0, 0, v18, 234, 233, 0, 0);
                    blit_back_to_front(&g_dirty_rect.field_0);
                } while (*v18 != 175);
            }
            v18 += 1;
            j = staff_wait_click(*v19);
            if (!j)
            {
                if (g_bpp > 8)
                {
                    g_in_transition = 1;
                    v5 = g_weather;
                    if (g_weather)
                    {
                        g_weather_erase = 1;
                        weather_redraw();
                    }
                }
                else
                {
                    v5 = 0;
                }
                k = 1;
                count1 = GetTickCount();
                do
                {
                    v20 = GetTickCount() - count1;
                    if (v20 > 800)
                    {
                        k = 0;
                        v20 = 800;
                    }
                    v21 = v20 * g_pal_steps / 800;
                    if (v2 != v21 || !k)
                    {
                        if (v5)
                        {
                            g_weather_draw_only = 1;
                            g_weather = v5;
                            weather_redraw();
                            v4 = (int)(0 / g_pal_steps) + 0xff;
                            v2 = (int)-(v21 * 245) / g_pal_steps + 0xff;
                            v22 = 0xff - v21 * 128 / g_pal_steps;
                            pal_set_entry(&g_434c38, v4, v2, v22);
                            pal_set_entry(&g_43c9f8, v4, v2, v22);
                            v4 = (int)(0 / g_pal_steps) + 0xff;
                            v2 = (int)-(v21 * 61) / g_pal_steps + 0xff;
                            v23 = (int)-(v21 * 26) / g_pal_steps + 0xff;
                            pal_set_entry(&g_434c34, v4, v2, v23);
                            pal_set_entry(&g_43c9f4, v4, v2, v23);
                            AnimatePalette(g_hpal, 0, 236, &g_pal_disp.peRed);
                            if (g_bpp > 8)
                                blit_back_to_front(NULL);
                            g_weather_erase = 1;
                            g_weather = v5;
                            weather_redraw();
                        }
                        else
                        {
                            v4 = (int)(0 / g_pal_steps) + 0xff;
                            v2 = (int)-(v21 * 245) / g_pal_steps + 0xff;
                            v24 = 0xff - v21 * 128 / g_pal_steps;
                            pal_set_entry(&g_434c38, v4, v2, v24);
                            pal_set_entry(&g_43c9f8, v4, v2, v24);
                            v25 = (char)(0 / g_pal_steps) + 0xff;
                            v2 = (int)-(v21 * 61) / g_pal_steps + 0xff;
                            v4 = (int)-(v21 * 26) / g_pal_steps + 0xff;
                            pal_set_entry(&g_434c34, v25, v2, v4);
                            pal_set_entry(&g_43c9f4, v25, v2, v4);
                            AnimatePalette(g_hpal, 0, 236, &g_pal_disp.peRed);
                            if (g_bpp > 8)
                                blit_back_to_front(NULL);
                        }
                    }
                    v2 = v21;
                    pump_messages();
                } while (k);
                if (v5)
                {
                    g_weather_draw_only = 1;
                    g_weather = v5;
                    weather_redraw();
                }
                g_in_transition = 0;
                if (v19 == &g_42ab80 || !(j = staff_wait_click(v19[1]), !j))
                    goto LABEL_41ec82;
                pal_fade_to_white(1);
                bg_load((&g_42aa98)[v8]);
                v26 = mem_lock(g_bg_buf);
                v27 = mem_lock(*(int *)&g_back_buffer) + 307624;
                buf_fill_rect(*(int *)&g_back_buffer, 0, 0, 639, 479, 232);
                image_shrink(v27, v26 + 306560, 448, 336);
                mem_unlock(*(int *)&g_back_buffer);
                mem_unlock(g_bg_buf);
                text_clear();
                j = staff_wait_click(v19[2]);
                if (j)
                    goto LABEL_41ec82;
                pal_set_entry(&g_434c38, 0xff, 0xff, 0xff);
                v19 += 3;
                pal_set_entry(&g_434c34, 0xff, 0xff, 0xff);
                pal_fade_from_white(2);
                v8 += 1;
                if (v19 >= "leaf.lf2")
                    goto LABEL_41ec82;
            }
            else
            {
LABEL_41ec82:
                if (j)
                    goto LABEL_41ed7c;
                j = staff_wait_click(g_42aae8[3 * v8]);
                break;
            }
        }
        if (j)
            goto LABEL_41ed9c;
        pal_fade_to_white(2);
        pal_set_entry(&g_pal_cur, 0xff, 0xff, 0xff);
        buf_fill_rect(*(int *)&g_back_buffer, 0, 0, 639, 479, 0);
        buf_fill_rect(*(int *)&g_front_buffer, 0, 0, 639, 479, 0);
        v9 = pak_load("leaf.lf2", &v10, 0);
        lf2_draw(*(int *)&g_back_buffer, v9, 0, 0, 124);
        handle_free(&v9);
        show_back();
        blit_back_to_front(NULL);
        j = staff_wait_click(g_42ab88);
        weather_set(4);
    }
LABEL_41ed7c:
    if (j)
        goto LABEL_41eda3;
    pal_fade_from_white(2);
    wait_confirm();
    pal_fade_any_to_black(1);
LABEL_41ed9c:
    if (!j)
        goto LABEL_41edad;
LABEL_41eda3:
    pal_fade_any_to_black(1);
LABEL_41edad:
    weather_stop();
    buf_clear_show(*(int *)&g_front_buffer);
    fill_buffer(*(int *)&g_back_buffer);
    pal_set_text_colors();
    pal_copy_all(&g_pal_cur, &g_pal_default);
    pal_restore();
    cd_mark_finish();
    cd_fade_out();
    g_game_mode = v1;
    return;
}
