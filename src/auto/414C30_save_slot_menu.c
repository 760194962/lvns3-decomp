/* save_slot_menu @ 0x414C30 -- interactive 5-slot bookmark selection menu (returns 0-4 or 0xFFFF on cancel) */
typedef struct ustruct_3 {
    int field_0;
    unsigned int field_4;
    int field_8;
    unsigned int field_c;
} ustruct_3;

typedef struct ustruct_10 {
    unsigned short field_0;
    char field_2;
    char padding_3[9];
    unsigned short field_c;
    char field_e;
    char field_f;
    char field_10;
    char field_11;
    char field_12;
    char field_13;
    char field_14;
} ustruct_10;

extern char *g_4294b8[];
extern char g_input_flags;
extern HWND g_hwnd;
extern unsigned short g_mouse_y;
extern unsigned short g_fb_width;
extern unsigned short g_fb_height;
extern unsigned short g_mouse_x;
extern char g_disp_state;
extern unsigned short g_client_w;
extern unsigned short g_client_h;
extern unsigned short g_auto_cursor;
extern char g_save_slot;

unsigned short save_slot_menu(short a0)
{
    unsigned short v7;  // bx
    unsigned int v8;  // edi
    unsigned int v17;  // eax
    short i;  // ebp
    unsigned short v19;  // di
    unsigned int v20;  // ecx
    unsigned int v21;  // eax
    int v22;  // eax
    unsigned short v23;  // si
    unsigned short v24;  // bx
    unsigned int v25;  // edi
    unsigned int v26;  // 4105
    unsigned int v9;  // edi
    unsigned int v10;  // esi
    ustruct_10 *v11;  // ebp
    unsigned int v12;  // 4134
    HWND v13;  // eax
    unsigned short v14;  // si
    unsigned short v15;  // di
    unsigned short v16;  // ax
    uint48_t v0;  // [bp-0xca]
    int v1;  // [bp-0xc4], Other Possible Types: unsigned int
    char v2;  // [bp-0xc0]
    char v3;  // [bp-0xbc]
    char v4;  // [bp-0xb8]
    char v5;  // [bp-0xb4]
    char v6;  // [bp-0x70]

    ShowCursor(1);
    v7 = 0;
    msg_run(64, 8, g_4294b8[a0], 229, 228, 0, 0);
    if (g_save_slot < 5)
        v7 = g_save_slot;
    v9 = _INSERT(v8, 0, 0);
    do
    {
        v10 = (short)v9;
        v11 = &(&v6)[22 * v10];
        save_read_info(v9, v11);
        v12 = _ccall(5, (unsigned short)v9 - v7, 1, 0);
        save_slot_draw(v9, v11, -(v12 & 1) + 230, 228);
        *(unsigned short *)&v9 = (unsigned short)v9 + 1;
        rect_set(&(&v2)[16 * v10], 64, v10 * 86 + 40, 576, v10 * 86 + 126);
    } while ((short)v9 < 5);
    blit_back_to_front(NULL);
    if (g_auto_cursor)
    {
        v13 = GetFocus();
        if (v13 == g_hwnd)
        {
            v14 = g_mouse_x;
            v15 = g_mouse_y;
            if (v7 == 0xffff)
            {
                v16 = 32;
                *(unsigned short *)((char *)&v0 + 2) = 32;
            }
            else
            {
                v17 = v7 * 16;
                v16 = (unsigned short)*(int *)&(&v3)[v17] + 32;
                *(unsigned short *)((char *)&v0 + 2) = (unsigned short)*(int *)&(&v4)[v17] - 16;
            }
            i = 0;
            *(unsigned short *)&v0 = v16;
            do
            {
                if (v14 != g_mouse_x || v15 != g_mouse_y || (*(unsigned short *)&v1 = (int)((*(unsigned int *)((void*)&v0 + 2) & 0xffff) * g_client_w) / g_fb_width, v19 = (int)((*(unsigned int *)&v0 & 0xffff) * g_client_h) / g_fb_height, v20 = v1 & 0xffff, v21 = g_mouse_x - v20, (int)((g_mouse_x - v20 ^ (int)(g_mouse_x - v20) >> 31) - ((int)(g_mouse_x - v20) >> 31)) <= 1 && !(v22 = g_mouse_y - v19, (int)((g_mouse_y - v19 ^ (int)(g_mouse_y - v19) >> 31) - ((int)(g_mouse_y - v19) >> 31)) > 1)))
                    break;
                i += 1;
                v14 = (int)(v20 + g_mouse_x) / 2;
                v15 = (int)(v19 + g_mouse_y) / 2;
                cursor_set_pos(v14, v15);
                wait_ticks(1);
            } while (i < 16);
            if (i >= 16)
                cursor_set_pos((int)((*(unsigned int *)((void*)&v0 + 2) & 0xffff) * g_client_w) / g_fb_width, (int)((*(unsigned int *)&v0 & 0xffff) * g_client_h) / g_fb_height);
        }
    }
    if (!g_disp_state)
        pal_fade_black_to_dim(1);
    *(unsigned short *)&v0 = v7;
    while (1)
    {
        if (*(unsigned short *)&v0 != v7)
        {
            if (*(unsigned short *)&v0 != 0xffff)
                save_slot_draw(*(unsigned short *)&v0, &(&v6)[22 * *(unsigned short *)&v0], 230, 0xffff);
            if (v7 != 0xffff)
                save_slot_draw(v7, &(&v6)[22 * v7], 229, 0xffff);
            blit_back_to_front(NULL);
        }
        *(unsigned int *)((char *)&v0 + 2) = 0;
        v1 = 0;
        v23 = 0;
        *(unsigned short *)&v0 = v7;
        v24 = 0xffff;
        *(unsigned short *)((char *)&v0 + 2) = g_fb_width;
        *(unsigned short *)&v1 = g_mouse_x;
        do
        {
            v25 = v23 * 16;
            if ((int)(g_client_w * *(int *)&(&v2)[v25]) / (int)*(unsigned int *)((void*)&v0 + 2) <= v1 && (int)(g_client_w * *(int *)&(&v4)[v25]) / (int)*(unsigned int *)((void*)&v0 + 2) >= v1 && (int)(g_client_h * *(int *)&(&v3)[v25]) / g_fb_height <= g_mouse_y && (int)(g_client_h * *(int *)&(&v5)[v25]) / g_fb_height >= g_mouse_y)
            {
                v24 = v23;
                break;
            }
            v23 += 1;
        } while ((short)v23 < 5);
        if (!(g_input_flags & 16))
        {
            if (g_input_flags & 32)
            {
                input_clear();
                v7 = v24;
                if (v7 != 0xffff)
                    break;
            }
            else if (g_input_flags & 1)
            {
                v7 = 4;
                v26 = _ccall(14, 14, v24, 0, 0);
                if (!(v26 & 1))
                    v7 = *(unsigned short *)&v0 - 1;
                cursor_set_pos((int)(g_client_w * ((unsigned short)*(int *)&(&v4)[16 * v7] - 16)) / (int)*(unsigned int *)((void*)&v0 + 2), (int)(g_client_h * ((unsigned short)*(int *)&(&v3)[16 * v7] + 32)) / g_fb_height);
                pump_messages();
                continue;
            }
            else
            {
                v7 = v24;
                if (g_input_flags & 4)
                {
                    v7 = 0;
                    if ((short)v24 < 4)
                        v7 = *(unsigned short *)&v0 + 1;
                    cursor_set_pos((int)(g_client_w * ((unsigned short)*(int *)&(&v4)[16 * v7] - 16)) / (int)*(unsigned int *)((void*)&v0 + 2), (int)(g_client_h * ((unsigned short)*(int *)&(&v3)[16 * v7] + 32)) / g_fb_height);
                }
            }
            pump_messages();
        }
        else
        {
            v24 = 0xffff;
            input_clear();
            break;
        }
    }
    if (v24 != 0xffff)
        g_save_slot = v24;
    ShowCursor(0);
    return v24;
}
