/* staff_roll_lyrics @ 0x41F160 -- bytecode 95 nn: V98 shrink, 14 timed lyrics (0x42A898/0x42AAA8), leaf.lf2 */
typedef struct ustruct_3 {
    int field_0;
    unsigned int field_4;
    int field_8;
    unsigned int field_c;
} ustruct_3;

extern char g_pal_default;
extern unsigned int g_42a898;
extern char g_42aa98;
extern unsigned int g_42aae0;
extern unsigned int g_42aae8[];
extern unsigned int g_42ab84[2];
extern unsigned int g_42ab88;
extern char *g_42f710;
extern unsigned int g_42f714;
extern unsigned int g_staff_clock;
extern void g_front_buffer;
extern char g_pal_cur;
extern char g_434c30;
extern char g_434c34;
extern char g_434c38;
extern char g_weather;
extern char g_434d4c;
extern char g_disp_state;
extern unsigned short g_in_transition;
extern void g_back_buffer;
extern unsigned short g_weather_erase;
extern unsigned short g_can_skip;
extern unsigned short g_skip;
extern HGLOBAL g_bg_buf;
extern unsigned short g_game_mode;
extern unsigned short g_weather_draw_only;

void staff_roll_lyrics(unsigned int a0)
{
    unsigned int v12;  // 4141
    unsigned int count;  // eax
    unsigned int *v22;  // ebp
    void* v23;  // eax
    unsigned int v14;  // 4110
    void* v15;  // eax
    unsigned int v16;  // ebx
    unsigned int v17;  // edi
    unsigned int i;  // esi
    int v19;  // ebp
    unsigned int v20;  // ebx
    unsigned int v21;  // esi
    unsigned int v0;  // [bp-0x40]
    unsigned short v1;  // [bp-0x2a]
    unsigned int count1;  // [bp-0x28]
    void* v3;  // [bp-0x24]
    int v4;  // [bp-0x20]
    int v5;  // [bp-0x1c]
    void* v6;  // [bp-0x18]
    unsigned int v7;  // [bp-0x14]
    unsigned int v8;  // [bp-0x10]
    unsigned int v9;  // [bp-0xc]
    unsigned int v10;  // [bp-0x8]
    unsigned int v11;  // [bp-0x4]

    v1 = g_game_mode;
    g_game_mode = 6;
    v12 = g_disp_state;
    g_skip = 0;
    g_can_skip = 0;
    if ((char)v12 == 3)
        pal_undim();
    wait_ticks(120);
    cd_mark_finish();
    cd_fade_out();
    wait_ticks(60);
    v0 = 0;
    cd_play(31);
    count = GetTickCount();
    v14 = g_434d4c;
    g_staff_clock = count;
    if (!(char)v14)
    {
        cg_load_v(152);
        trans_in(0);
    }
    v3 = mem_lock(*(int *)&g_back_buffer) + 1064;
    v15 = mem_lock(*(int *)&g_front_buffer);
    v3 += 306560;
    g_in_transition = 1;
    v16 = g_weather;
    v6 = v15 + 307624;
    if (v16)
    {
        g_weather_erase = 1;
        weather_redraw();
    }
    pal_set_entry(&g_434c30, 0xff, 0xff, 0xff);
    pal_set_entry(&g_434c38, 0xff, 10, 127);
    pal_set_entry(&g_434c34, 0xff, 194, 229);
    pal_restore();
    v17 = staff_wait_until(g_42aae0);
    if (!v17)
    {
        i = 1;
        v4 = 1000;
        count1 = GetTickCount();
        do
        {
            v19 = 1000 - (unsigned int)((GetTickCount() - count1) * 300 / 2000);
            if (v19 <= 700)
            {
                i = 0;
                v19 = 700;
            }
            if (v4 != v19)
            {
                v4 = v19;
                buf_fill_rect(*(int *)&g_front_buffer, 0, 0, 639, 479, 232);
                image_shrink(v6, v3, v19 * 640 / 1000, v19 * 480 / 1000);
                if (v16)
                {
                    g_weather = v16;
                    g_weather_draw_only = 1;
                    weather_redraw();
                    blit_back_to_front(NULL);
                    g_weather_erase = 1;
                    g_weather = v16;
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
    if (v16)
    {
        g_weather_draw_only = 1;
        g_weather = v16;
        weather_redraw();
    }
    v20 = 0;
    g_in_transition = 0;
    v7 = 0;
    v8 = 420;
    v9 = 640;
    v10 = 450;
    if (!v17)
    {
        v21 = &g_42a898;
        v22 = &g_42aae8[0];
        g_42f714 = 0;
        while (1)
        {
            if (v17)
                break;
            v21 = staff_draw_lyric(v21, *v22);
            if (v21)
            {
                if (v22 == &g_42ab84[0])
                    goto LABEL_41f56e;
                v17 = staff_wait_until(*v22);
                if (v17)
                    break;
                staff_fade_to_white(1);
                bg_load((&g_42aa98)[v20]);
                v3 = mem_lock(g_bg_buf);
                v23 = mem_lock(*(int *)&g_back_buffer);
                buf_fill_rect(*(int *)&g_back_buffer, 0, 0, 639, 479, 232);
                image_shrink(v23 + 307624, v3 + 306560, 448, 336);
                mem_unlock(*(int *)&g_back_buffer);
                mem_unlock(g_bg_buf);
                buf_copy_rect(*(int *)&g_back_buffer, *(int *)&g_front_buffer, &v7);
                weather_set(4);
                text_clear();
                v21 = staff_draw_lyric(v21, v22[1]);
                if (!v21)
                    goto LABEL_41f569;
                v17 = staff_wait_until(v22[1]);
                if (v17)
                    break;
                v22 += 3;
                v20 += 1;
                staff_fade_from_white(2);
                if (v22 >= ".lf2")
                    goto LABEL_41f56e;
            }
            else
            {
LABEL_41f569:
                v17 = 1;
LABEL_41f56e:
                if (v17)
                    goto LABEL_41f6c3;
                v17 = staff_wait_until(g_42aae8[3 * v20]);
                break;
            }
        }
    }
    else
    {
        v21 = v7;
    }
    if (v17)
        goto LABEL_41f6e8;
    staff_fade_to_white(2);
    pal_set_entry(&g_pal_cur, 0xff, 0xff, 0xff);
    buf_fill_rect(*(int *)&g_back_buffer, 0, 0, 639, 479, 0);
    v5 = pak_load("leaf.lf2", &v11, 0);
    lf2_draw(*(int *)&g_back_buffer, v5, 0, 0, 124);
    handle_free(&v5);
    g_in_transition = 1;
    count1 = g_weather;
    buf_copy(*(int *)&g_front_buffer, *(int *)&g_back_buffer);
    msg_run(0, 420, g_42f710, 234, 233, 0, 0);
    buf_copy_rect(*(int *)&g_back_buffer, *(int *)&g_front_buffer, &v7);
    if (count1)
    {
        g_weather_draw_only = 1;
        g_weather = count1;
        weather_redraw();
    }
    blit_back_to_front(NULL);
    g_in_transition = 0;
    v17 = staff_wait_until(g_42ab88);
LABEL_41f6c3:
    if (v17)
        goto LABEL_41f6fb;
    staff_fade_from_white(2);
    if (!staff_draw_lyric(v21, 9999999))
        v17 = 1;
LABEL_41f6e8:
    if (v17)
        goto LABEL_41f6ff;
    wait_confirm();
    pal_fade_any_to_black(1);
LABEL_41f6fb:
    if (!v17)
        goto LABEL_41f709;
LABEL_41f6ff:
    pal_fade_any_to_black(1);
LABEL_41f709:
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
