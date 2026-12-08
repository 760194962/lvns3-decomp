/* wait_icon_draw @ 0x414270 -- blinking wait / page icon */
typedef struct ustruct_3 {
    int field_0;
    unsigned int field_4;
    int field_8;
    unsigned int field_c;
} ustruct_3;

extern unsigned short g_input_flags;
extern int g_front_buffer;
extern char g_weather;
extern unsigned int g_back_buffer;
extern unsigned short g_can_skip;
extern unsigned short g_skip;
extern unsigned short g_game_mode;
extern unsigned short g_auto_skip;
extern struct_g_43ca40 g_dirty_rect;

unsigned int wait_icon_draw(int a0, int a1, unsigned short a2, int a3, int a4, unsigned int a5)
{
    unsigned int v4;  // esi
    int v5;  // esi
    unsigned short v6;  // di
    unsigned int count;  // eax
    unsigned short v8;  // cx
    unsigned int count1;  // eax
    unsigned int v10;  // 4146
    short v0;  // [bp-0xe]
    unsigned int v1;  // [bp-0xc]
    int v2;  // [bp-0x8]
    int v3;  // [bp-0x4]

    v1 = 0;
    if (g_skip == 1)
        return 0;
    if (g_auto_skip == 1)
    {
        v5 = _INSERT(v4, 0, a2);
        if (g_can_skip == 1 && (unsigned short)v5 != 253)
            return 0;
    }
    else
    {
        v5 = _INSERT(v4, 0, a2);
    }
    v2 = mem_alloc(676, "cursor buf 1");
    v3 = mem_alloc(676, "cursor buf 2");
    buf_grab_rect(v2, g_back_buffer, a0, a1, 26, 26);
    text_draw_glyph(a0, a1, v5, a3, a4);
    blit_back_to_front(&g_dirty_rect.field_0);
    v6 = 0;
    buf_grab_rect(v3, g_front_buffer, a0, a1, 26, 26);
    v0 = 0;
    input_clear();
    if (g_skip != 1)
    {
        while (1)
        {
            if ((v6 & 3) == 3)
            {
                if (v6 & 0xfffc)
                    text_draw_glyph(a0, a1, v5, a3, a4);
                else
                    buf_put_rect(g_front_buffer, v2, a0, a1, 26, 26);
                blit_back_to_front(&g_dirty_rect.field_0);
            }
            count = GetTickCount();
            do
            {
                pump_messages();
                v8 = g_input_flags;
                if ((char)g_input_flags & 112)
                    break;
                count1 = GetTickCount();
                v8 = g_input_flags;
            } while ((int)((GetTickCount() - count ^ (int)(GetTickCount() - count) >> 31) - ((int)(GetTickCount() - count) >> 31)) <= 30 && g_skip != 1);
            if (g_game_mode == 8)
            {
                v8 = 0;
                g_input_flags = 0;
                v10 = _ccall(5, (unsigned short)(v5 - 253), 1, 0);
                if ((int)((-(v10 & 1) & 12) + 24) <= v0)
                    v8 = 32;
            }
            g_input_flags = v8;
            if ((char)v8 & 32)
                break;
            if ((char)v8 & 16)
            {
                if (!a5 || g_game_mode != 4)
                    break;
                rclick_menu();
                goto LABEL_4144cd;
            }
            else if (!((char)v8 & 64))
            {
                v6 = v6 + 1 & 7;
                v0 += 1;
                pump_messages();
                if (g_skip == 1)
                    break;
            }
            else
            {
                buf_copy(g_front_buffer, g_back_buffer);
                if (!g_weather)
                    blit_back_to_front(NULL);
                pal_undim();
                wait_confirm();
                pal_dim();
LABEL_4144cd:
                v1 = 1;
                break;
            }
        }
    }
    if (!v1)
    {
        buf_put_rect(g_front_buffer, v2, a0, a1, 26, 26);
        blit_back_to_front(&g_dirty_rect.field_0);
    }
    handle_free(&v2);
    handle_free(&v3);
    input_clear();
    return v1;
}
