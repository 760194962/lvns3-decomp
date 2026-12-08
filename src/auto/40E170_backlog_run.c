/* backlog_run @ 0x40E170 -- シナリオ回想: browse 2000-entry history (0x43503E) */
typedef struct ustruct_3 {
    int field_0;
    unsigned int field_4;
    int field_8;
    unsigned int field_c;
} ustruct_3;

extern void g_input_flags;
extern HWND g_hwnd;
extern unsigned short g_mouse_y;
extern unsigned short g_fb_width;
extern unsigned short g_fb_height;
extern unsigned short g_mouse_x;
extern unsigned short g_hist_count;
extern unsigned short g_435042[];
extern unsigned short g_435044[];
extern unsigned short g_client_w;
extern unsigned short g_client_h;
extern unsigned short g_auto_cursor;
extern unsigned short g_window_mode;
extern struct_g_43ca40 g_dirty_rect;
extern int g_backlog_mes;
extern unsigned short g_backlog_scn;

void backlog_run(void)
{
    unsigned short v7;  // di
    char v8;  // bl
    unsigned int v16;  // 4132
    int i;  // ebx
    unsigned int v18;  // edi
    unsigned short v19;  // cx
    unsigned int v20;  // eax
    int v21;  // eax
    int v22;  // eax
    int v23;  // eax
    unsigned int v24;  // 4171
    unsigned short v25;  // di
    unsigned short iter;  // si
    unsigned int v10;  // ebp
    unsigned int v11;  // eax
    int v12;  // ecx
    unsigned int v13;  // eax
    HWND v14;  // eax
    unsigned short v15;  // di
    int v0;  // [bp-0x14]
    int v1;  // [bp-0x10]
    int v2;  // [bp-0xc]
    int v3;  // [bp-0x8]
    char v4;  // [bp-0x3]
    unsigned int v5;  // [bp-0x2]

    text_clear(v0, v1, v2, v3);
    if (g_hist_count < 2)
        return;
    v7 = 0xffff;
    v8 = 1;
    ShowCursor(1);
    g_backlog_mes = 0;
    v4 = 0;
    iter = g_hist_count - 2;
    g_backlog_scn = 0xffff;
    while (1)
    {
        if (iter != v7)
        {
            show_back();
            v11 = iter;
            *(unsigned short *)&v12 = g_435042[2 * v11];
            backlog_load_scn(v12);
            v13 = mem_wire(g_backlog_mes);
            backlog_draw_msg(16, 10, v13 + *(short *)(v13 + g_435044[2 * v11] * 2 + 2), 229, 228);
            if (v7 == 0xffff && g_auto_cursor)
            {
                v14 = GetFocus();
                if (v14 == g_hwnd)
                {
                    v15 = g_mouse_x;
                    *(unsigned short *)&v10 = g_mouse_y;
                    v16 = _ccall(5, g_window_mode + 25536, 1, 0);
                    i = 0;
                    *(unsigned short *)&v5 = (unsigned short)(-(v16 & 1) & 0xffff & 8) + 16;
                    do
                    {
                        if (v15 != g_mouse_x || (unsigned short)v10 != g_mouse_y || (v10 = g_mouse_x, v18 = (unsigned short)((int)(g_client_w * 620) / g_fb_width), v19 = (int)(g_client_h * (v5 & 0xffff)) / g_fb_height, v20 = g_mouse_x - v18, (int)((g_mouse_x - v18 ^ (int)(g_mouse_x - v18) >> 31) - ((int)(g_mouse_x - v18) >> 31)) <= 1 && !(v21 = g_mouse_y - v19, (int)((g_mouse_y - v19 ^ (int)(g_mouse_y - v19) >> 31) - ((int)(g_mouse_y - v19) >> 31)) > 1)))
                            break;
                        i += 1;
                        v15 = (int)(g_mouse_x + v18) / 2;
                        v10 = _INSERT(g_mouse_x, 0, (int)(v19 + g_mouse_y) / 2);
                        cursor_set_pos(v15, v10);
                        wait_ticks(1);
                    } while (i < 16);
                    if (i >= 16)
                        cursor_set_pos((int)(g_client_w * 620) / g_fb_width, (int)(g_client_h * (v5 & 0xffff)) / g_fb_height);
                }
            }
            v8 = 0xff;
        }
        if (v8 != v4)
        {
            v22 = _INSERT(-(v4 < 1), 0, (unsigned short)-(v4 < 1) + 230);
            if (!iter)
                *(unsigned short *)&v22 = 228;
            text_draw_glyph(608, 4, 251, v22, 228);
            v23 = 229 + (v4 < 1);
            if (g_hist_count - 2 <= iter)
                *(unsigned short *)&v23 = 228;
            text_draw_glyph(608, 452, 252, v23, 228);
            v8 = v4;
            blit_back_to_front(&g_dirty_rect.field_0);
        }
        wait_ticks(2);
        v24 = _ccall(5, g_mouse_y, g_client_h >> 1, 0);
        v4 = -((char)v24 & 1) + 1;
        if (g_input_flags & 80)
            break;
        if (g_input_flags & 1)
        {
            if (iter)
            {
                cursor_set_pos(620, 16);
                v4 = 0;
                g_input_flags = g_input_flags | 32;
            }
            *(unsigned short *)&g_input_flags = *(short *)&g_input_flags & 0xfffe;
        }
        else if (g_input_flags & 4)
        {
            if (g_hist_count - 2 > iter)
            {
                cursor_set_pos(620, 464);
                v4 = 1;
                g_input_flags = g_input_flags | 32;
            }
            *(unsigned short *)&g_input_flags = *(short *)&g_input_flags & 0xfffb;
        }
        if (g_input_flags & 32)
        {
            if (!v4)
            {
                if (iter)
                    iter -= 1;
            }
            else
            {
                if (g_hist_count - 2 > iter)
                    iter += 1;
            }
            input_clear();
        }
        pump_messages();
        v7 = v25;
    }
    if (g_backlog_mes)
    {
        mem_unwire(g_backlog_mes);
        mem_free(g_backlog_mes);
        g_backlog_mes = 0;
    }
    ShowCursor(0);
    text_clear(v0);
    return;
}
