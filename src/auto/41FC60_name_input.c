/* name_input @ 0x41FC60 -- one name: grid 20x8 at (32,76), buttons, tabs かな/漢字/画数/決定 */
typedef struct ustruct_3 {
    int field_0;
    unsigned int field_4;
    int field_8;
    unsigned int field_c;
} ustruct_3;

extern char *g_42abf8[];
extern void g_42ac48;
extern void g_42ac58;
extern char *g_42ac98[];
extern char *g_42aca4;
extern char *g_42aca8;
extern char *g_default_names[];
extern short g_42f540[];
extern short g_42f5c0[];
extern char g_input_flags;
extern HWND g_hwnd;
extern unsigned short g_mouse_y;
extern unsigned short g_fb_width;
extern unsigned short g_fb_height;
extern unsigned short g_mouse_x;
extern int g_front_buffer;
extern unsigned short g_client_w;
extern unsigned short g_client_h;
extern int g_back_buffer;
extern unsigned short g_auto_cursor;
extern char g_key_state;
extern char g_dirty_rect;

unsigned int name_input(unsigned short *a0, unsigned int idx, unsigned int a2)
{
    unsigned short *v27;  // ecx
    short *node;  // edx
    unsigned short v37;  // bx
    unsigned short v38;  // di
    unsigned int v39;  // edi
    unsigned int v40;  // eax
    int v41;  // eax
    short count1;  // eax
    unsigned int v44;  // ecx
    unsigned int v45;  // eax
    int *v46;  // esi
    unsigned int v29;  // eax
    unsigned int v47;  // esi
    unsigned short *v48;  // esi
    int index;  // edx
    unsigned short *v50;  // ecx
    short *iter;  // esi
    char *v52;  // edx
    short v53;  // si
    unsigned int v54;  // ecx
    int *v55;  // edi
    int v56;  // edi
    void* i;  // edi
    short v57;  // si
    unsigned short v58;  // di
    unsigned short v59;  // bx
    unsigned int v60;  // edi
    short v61;  // si
    unsigned short v62;  // di
    unsigned short v63;  // bx
    unsigned int v64;  // ebp
    short v65;  // si
    unsigned short v66;  // di
    unsigned int *v31;  // esi
    unsigned short v67;  // bx
    unsigned int v68;  // edi
    unsigned int v69;  // eax
    int v70;  // eax
    int v71;  // eax
    unsigned short *iter1;  // ecx
    short *v73;  // edx
    unsigned int v74;  // eax
    unsigned int *v32;  // esi
    unsigned int *v33;  // edi
    char **v34;  // esi
    int j;  // esi
    HWND v36;  // eax
    unsigned int v0;  // [bp-0x110]
    unsigned int v1;  // [bp-0x10c]
    unsigned int v2;  // [bp-0x108]
    int v3;  // [bp-0x104], Other Possible Types: unsigned int
    short v4;  // [bp-0xee]
    unsigned int v5;  // [bp-0xec]
    int v6;  // [bp-0xe8]
    short v7;  // [bp-0xe4], Other Possible Types: unsigned int
    int iter2;  // [bp-0xe0]
    int v9;  // [bp-0xdc]
    unsigned int v10;  // [bp-0xd8]
    unsigned int v11;  // [bp-0xd4]
    unsigned int v12;  // [bp-0xd0]
    int v13;  // [bp-0xcc]
    short v14;  // [bp-0xc8]
    char v15;  // [bp-0xbe]
    short count2;  // [bp-0xbc]
    unsigned int v17;  // [bp-0xb8], Other Possible Types: unsigned short
    unsigned int v18[4];  // [bp-0xb4]
    char v19;  // [bp-0xa4]
    unsigned int v20;  // [bp-0x74]
    unsigned int v21;  // [bp-0x70]
    unsigned int v22;  // [bp-0x68]
    char v23;  // [bp-0x64]
    unsigned int v24[4];  // [bp-0x50]
    unsigned int v25;  // [bp-0x40]
    char v26;  // [bp+0x0]

    v27 = a0;
    node = &v14;
    do
    {
        v29 = *v27;
        if (v29 == 0xffff)
            v29 = 258;
        *node = v29;
        node += 1;
        v27 += 1;
    } while (node < &count2);
    v6 = 0;
    msg_run(0, 0, g_42abf8[idx], 229, 228, 0, 0);
    rect_set(&g_dirty_rect, 640, 480, 0, 0);
    name_draw(&v14, 0);
    rect_copy(v18, &g_dirty_rect);
    buf_fill_rect(g_front_buffer, 18, 58, 625, 61, 228);
    buf_fill_rect(g_front_buffer, 16, 56, 623, 59, 229);
    buf_fill_rect(g_front_buffer, 18, 310, 625, 313, 228);
    buf_fill_rect(g_front_buffer, 16, 308, 623, 311, 229);
    buf_fill_rect(g_front_buffer, 18, 422, 625, 425, 228);
    buf_fill_rect(g_front_buffer, 16, 420, 623, 423, 229);
    v13 = 0;
    i = &g_42ac48;
    v31 = &v25;
    v12 = 0xffffffff;
    v9 = -0x1;
    v5 = 0xffffffff;
    v11 = 0xffffffff;
    do
    {
        i += 4;
        rect_set(&g_dirty_rect, 640, 480, 0, 0);
        msg_run(0, 0, *(int *)((char *)i - 4), 229, 228, 0, 0);
        v32 = v31 + 4;
        rect_copy(v31, &g_dirty_rect);
        v31 = v32;
    } while (i < &g_42ac58);
    v33 = &v19;
    v34 = &g_42ac98[0];
    do
    {
        if (!a2 || v34 == &g_42ac98[0] || v34 == &g_42aca4)
        {
            rect_set(&g_dirty_rect, 640, 480, 0, 0);
            msg_run(0, 0, *v34, 229, 228, 0, 0);
            rect_copy(v33, &g_dirty_rect);
            if (v34 == &g_42ac98[0])
                text_draw_glyph((unsigned short)*v33 - 24, v33[1], 250, 229, 228);
        }
        v33 += 4;
        v34 += 1;
    } while (v34 < &g_42aca8);
    j = 0;
    v10 = 0;
    iter2 = 0;
    name_lower(0, 0, 0);
    blit_back_to_front(NULL);
    rect_set(v24, 0, 76, 639, 304);
    if (g_auto_cursor)
    {
        v36 = GetFocus();
        if (v36 == g_hwnd)
        {
            v37 = g_mouse_x;
            v38 = g_mouse_y;
            v17 = (unsigned short)v20 + 8;
            v7 = (int)(v22 + v21) / 2;
            do
            {
                if (v37 != g_mouse_x || v38 != g_mouse_y || (v39 = (short)((int)(v17 * g_client_w) / g_fb_width), count2 = (int)(v7 * g_client_h) / g_fb_height, v40 = g_mouse_x - v39, (int)((g_mouse_x - v39 ^ (int)(g_mouse_x - v39) >> 31) - ((int)(g_mouse_x - v39) >> 31)) <= 1 && !(v41 = g_mouse_y - count2, (int)((g_mouse_y - count2 ^ (int)(g_mouse_y - count2) >> 31) - ((int)(g_mouse_y - count2) >> 31)) > 1)))
                    break;
                j += 1;
                v37 = (int)(v39 + g_mouse_x) / 2;
                v38 = (int)(count2 + g_mouse_y) / 2;
                cursor_set_pos(v37, v38);
                wait_ticks(1);
            } while (j < 16);
            if (j >= 16)
                cursor_set_pos((int)(v17 * g_client_w) / g_fb_width, (int)(v7 * g_client_h) / g_fb_height);
        }
    }
    count2 = GetTickCount();
    while (1)
    {
        pump_messages();
        if ((int)((GetTickCount() - count2 ^ (int)(GetTickCount() - count2) >> 31) - ((int)(GetTickCount() - count2) >> 31)) > 10)
        {
            count1 = GetTickCount();
            *(unsigned short *)&v44 = g_mouse_y;
            count2 = count1;
            v45 = _INSERT(count2, 0, g_mouse_x);
            if (g_key_state & 1)
                v44 = ((short)v44 <= 8 ? _INSERT(v44, 0, 0) : _INSERT(v44, 0, (unsigned short)v44 - 8));
            if (g_key_state & 2)
            {
                *(unsigned short *)&v45 = (unsigned short)v45 + 8;
                if ((short)v45 >= 640)
                    *(unsigned short *)&v45 = 639;
            }
            if (g_key_state & 4)
            {
                *(unsigned short *)&v44 = (unsigned short)v44 + 8;
                if ((short)v44 >= 480)
                    *(unsigned short *)&v44 = 479;
            }
            if (g_key_state & 8)
                v45 = ((short)v45 <= 8 ? _INSERT(v45, 0, 0) : _INSERT(v45, 0, (unsigned short)v45 - 8));
            if (g_mouse_x != (unsigned short)v45 || g_mouse_y != (unsigned short)v44)
                cursor_set_pos(v45, v44);
        }
        v7 = 0;
        if (g_input_flags & 32)
        {
            input_clear();
            v7 = 1;
        }
        if (g_input_flags & 16)
            break;
        v46 = &v25;
        v17 = 0;
        v4 = -0x1;
        do
        {
            if ((int)(*v46 * g_client_w) / g_fb_width <= g_mouse_x && (int)(g_client_w * v46[2]) / g_fb_width >= g_mouse_x && (int)(g_client_h * v46[1]) / g_fb_height <= g_mouse_y && (int)(g_client_h * v46[3]) / g_fb_height >= g_mouse_y)
            {
                v4 = v17;
                break;
            }
            v46 += 4;
            v17 += 1;
        } while (v46 < &v26);
        v47 = v4;
        if (v12 != v47)
        {
            rect_set(&g_dirty_rect, 640, 480, 0, 0);
            if (v12 != 0xffffffff)
            {
                msg_run(0, 0, *(int *)&(&g_42ac48)[4 * v12], 229, 228, 0, 0);
                v12 = 0xffffffff;
            }
            if (v4 != -0x1)
            {
                v12 = v47;
                msg_run(0, 0, *(int *)&(&g_42ac48)[4 * v47], 232, 228, 0, 0);
            }
            blit_back_to_front(&g_dirty_rect);
        }
        if (v4 != -0x1 && v7 == 1)
        {
            switch (v12)
            {
            case 0:
                if (v6 <= 0)
                    goto LABEL_42045f;
                rect_set(&g_dirty_rect, 640, 480, 0, 0);
                v6 -= 1;
                v3 = v6;
                break;
            case 1:
                if (v6 >= 5 || (&v14)[v6] == 258)
                    goto LABEL_42045f;
                rect_set(&g_dirty_rect, 640, 480, 0, 0);
                v6 += 1;
                v3 = v6;
                break;
            case 2:
                v48 = &(&v14)[v6];
                if (*v48 == 258)
                    goto LABEL_42045f;
                buf_copy_rect(g_front_buffer, g_back_buffer, v18);
                index = v6;
                if (index < 5)
                {
                    index = 5;
                    do
                    {
                        v50 = v48 + 1;
                        *v48 = *v50;
                        v48 = v50;
                    } while (v48 < &v15);
                }
                (&v14)[index] = 258;
                rect_set(&g_dirty_rect, 640, 480, 0, 0);
                v3 = v6;
                break;
            case 3:
                buf_copy_rect(g_front_buffer, g_back_buffer, v18);
                iter = &v14;
                v6 = 0;
                v52 = g_default_names[idx];
                do
                {
                    iter += 1;
                    v52 += 2;
                    *(unsigned short *)((char *)iter - 2) = *(v52 - 2) * 0x100 + *(v52 - 1);
                } while (iter < &count2);
                rect_set(&g_dirty_rect, 640, 480, 0, 0);
                v3 = 0;
                break;
            default:
                goto LABEL_42045f;
            }
            name_draw(&v14);
            blit_back_to_front(&g_dirty_rect);
        }
LABEL_42045f:
        v53 = -0x1;
        v54 = 0;
        v55 = &v19;
        do
        {
            if ((!a2 || v55 == &v19 || v55 == &v20) && (int)(*v55 * g_client_w) / g_fb_width <= g_mouse_x && (int)(g_client_w * v55[2]) / g_fb_width >= g_mouse_x && (int)(g_client_h * v55[1]) / g_fb_height <= g_mouse_y && (int)(g_client_h * v55[3]) / g_fb_height >= g_mouse_y)
            {
                v53 = v54;
                break;
            }
            v55 += 4;
            v54 += 1;
        } while (v55 < &v23);
        v56 = v53;
        if (v9 != v56)
        {
            rect_set(&g_dirty_rect, 640, 480, 0, 0);
            if (v9 != 0xffffffff)
            {
                msg_run(0, 0, g_42ac98[v9], 229, 228, 0, 0);
                v9 = -0x1;
            }
            if (v53 != -0x1)
            {
                v9 = v56;
                msg_run(0, 0, g_42ac98[v56], 232, 228, 0, 0);
            }
            blit_back_to_front(&g_dirty_rect);
        }
        if (v53 != -0x1 && v7 == 1)
        {
            if (v9 != 3)
            {
                rect_set(&g_dirty_rect, *(int *)&(&v19)[16 * v13] - 24, *(int *)&(&v19)[4 + 16 * v13], *(int *)&(&v19)[16 * v13] - 1, *(int *)&(&v19)[12 + 16 * v13]);
                buf_copy_rect(g_front_buffer, g_back_buffer, &g_dirty_rect);
                v13 = v9;
                text_draw_glyph((unsigned short)*(int *)&(&v19)[16 * v9] - 24, *(int *)&(&v19)[4 + 16 * v9], 250, 229, 228);
                blit_back_to_front(&g_dirty_rect);
                iter2 = 0;
                v10 = 0;
                name_lower(v9, 0, 0);
                blit_back_to_front(NULL);
            }
            else if (v14 != 258)
            {
                break;
            }
        }
        if (v13 == 1)
        {
            v57 = -0x1;
            if ((int)(g_client_w * 32) / g_fb_width <= g_mouse_x && (int)(g_client_w * 592) / g_fb_width > g_mouse_x && (int)(g_client_h * 326) / g_fb_height <= g_mouse_y && (int)(g_client_h * 410) / g_fb_height > g_mouse_y)
            {
                v58 = (int)(g_mouse_x * g_fb_width) / g_client_w - 32;
                v59 = (int)(g_mouse_y * g_fb_height) / g_client_h - 326;
                if ((short)(v58 % 28) < 24 && (short)v59 % 28 < 24)
                    v57 = (short)v59 / 28 * 20 + (short)v58 / 28;
            }
            v60 = v57;
            if (v5 != v60)
            {
                rect_set(&g_dirty_rect, 640, 480, 0, 0);
                if (v5 != 0xffffffff)
                {
                    text_draw_glyph((unsigned short)(v5 % 20) * 28 + 32, (unsigned short)(v5 / 20) * 28 + 326, g_42f540[v5], 229, 228);
                    v5 = 0xffffffff;
                }
                if (v57 != -0x1)
                {
                    v5 = v60;
                    text_draw_glyph((unsigned short)(v60 % 20) * 28 + 32, (unsigned short)(v60 / 20) * 28 + 326, g_42f540[v60], 232, 228);
                }
                blit_back_to_front(&g_dirty_rect);
            }
            if (v57 == -0x1 || v7 != 1 || !g_42f540[v5] || v10 == v5)
                goto LABEL_420b60;
            v10 = v5;
            iter2 = 0;
            name_reading_page(v5, 0);
        }
        else
        {
            if (v13 != 2)
                goto LABEL_420b60;
            v61 = -0x1;
            if ((int)(g_client_w * 32) / g_fb_width <= g_mouse_x && (int)(g_client_w * 608) / g_fb_width > g_mouse_x && (int)(g_client_h * 326) / g_fb_height <= g_mouse_y && (int)(g_client_h * 410) / g_fb_height > g_mouse_y)
            {
                v62 = (int)(g_mouse_x * g_fb_width) / g_client_w - 32;
                v63 = (int)(g_mouse_y * g_fb_height) / g_client_h - 326;
                if ((short)(v62 % 72) < 48 && (short)(v63 % 28) < 24)
                    v61 = (unsigned short)((short)v63 / 28 * 8) + (short)v62 / 72;
            }
            v64 = v61;
            if (v5 != v64)
            {
                rect_set(&g_dirty_rect, 640, 480, 0, 0);
                if (v5 != 0xffffffff)
                {
                    v3 = 175;
                    v2 = v5 + 1;
                    v1 = 0;
                    v0 = 182;
                    str_format(&v23, "%c%c%!2d%c");
                    msg_run((unsigned short)(((unsigned short)((v5 ^ (int)(v5) >> 31 & 0xffff) - ((int)(v5) >> 31)) & 7 ^ (unsigned short)((int)(v5) >> 31)) - ((int)(v5) >> 31 & 0xffff)) * 72 + 32, (unsigned short)((int)(v5 + ((int)(v5) >> 31 & 7)) >> 3) * 28 + 326, &v23, 229, 228, 0, 0);
                    v5 = 0xffffffff;
                }
                if (v61 != -0x1)
                {
                    v5 = v64;
                    v3 = 175;
                    v2 = v64 + 1;
                    v1 = 0;
                    v0 = 182;
                    str_format(&v23, "%c%c%!2d%c");
                    msg_run((unsigned short)(((unsigned short)((v64 ^ (int)(v64) >> 31 & 0xffff) - ((int)(v64) >> 31)) & 7 ^ (unsigned short)((int)(v64) >> 31)) - ((int)(v64) >> 31 & 0xffff)) * 72 + 32, (unsigned short)((int)(v64 + ((int)(v64) >> 31 & 7)) >> 3) * 28 + 326, &v23, 232, 228, 0, 0);
                }
                blit_back_to_front(&g_dirty_rect);
            }
            if (v61 == -0x1 || v7 != 1 || v10 == v5)
                goto LABEL_420b60;
            v10 = v5;
            iter2 = 0;
            name_stroke_page(v5, 0);
        }
        blit_back_to_front(&g_dirty_rect);
LABEL_420b60:
        v65 = -0x1;
        if ((int)(g_client_w * 32) / g_fb_width <= g_mouse_x && (int)(g_client_w * 620) / g_fb_width > g_mouse_x && (int)(g_client_h * 76) / g_fb_height <= g_mouse_y && (int)(g_client_h * 300) / g_fb_height > g_mouse_y)
        {
            v66 = (int)(g_mouse_x * g_fb_width) / g_client_w - 32;
            v67 = (int)(g_mouse_y * g_fb_height) / g_client_h - 76;
            if ((short)(v66 % 28) < 24 && (short)v67 % 28 < 24)
                v65 = (short)v67 / 28 * 21 + (short)v66 / 28;
        }
        v68 = v65;
        if (v11 != v68)
        {
            rect_set(&g_dirty_rect, 640, 480, 0, 0);
            if (v11 != 0xffffffff)
            {
                text_draw_glyph((unsigned short)(v11 % 21) * 28 + 32, (unsigned short)(v11 / 21) * 28 + 76, g_42f5c0[v11], 229, 228);
                v11 = 0xffffffff;
            }
            if (v65 != -0x1)
            {
                v11 = v68;
                text_draw_glyph((unsigned short)(v68 % 21) * 28 + 32, (unsigned short)(v68 / 21) * 28 + 76, g_42f5c0[v68], 232, 228);
            }
            blit_back_to_front(&g_dirty_rect);
        }
        if (v65 == -0x1 || v7 != 1)
            continue;
        v69 = g_42f5c0[v68];
        if (v69 == 251)
        {
            buf_copy_rect(g_front_buffer, g_back_buffer, v24);
            v70 = v13;
            iter2 -= 1;
            if (v70)
            {
                if (v70 != 1)
                {
                    if (v70 != 2)
                        goto LABEL_420dbc;
                    name_stroke_page(v10, iter2);
                }
                else
                {
                    name_reading_page(v10, iter2);
                }
            }
            else
            {
                name_kana_page(iter2);
            }
LABEL_420dbc:
            blit_back_to_front(&g_dirty_rect);
            v11 = 0xffffffff;
        }
        else if (v69 == 252)
        {
            buf_copy_rect(g_front_buffer, g_back_buffer, v24);
            v71 = v13;
            iter2 += 1;
            if (v71)
            {
                if (v71 != 1)
                {
                    if (v71 != 2)
                        goto LABEL_420e49;
                    name_stroke_page(v10, iter2);
                }
                else
                {
                    name_reading_page(v10, iter2);
                }
            }
            else
            {
                name_kana_page(iter2);
            }
LABEL_420e49:
            blit_back_to_front(&g_dirty_rect);
            v11 = 0xffffffff;
        }
        else if (v69)
        {
            (&v14)[v6] = v69;
            if (v6 < 5)
                v6 += 1;
            buf_copy_rect(g_front_buffer, g_back_buffer, v18);
            name_draw(&v14, v6);
            blit_back_to_front(&g_dirty_rect);
        }
    }
    if (!v7)
        return v7;
    iter1 = a0;
    v73 = &v14;
    do
    {
        v74 = *v73;
        if (v74 == 258)
            v74 = 0xffff;
        *iter1 = v74;
        iter1 += 1;
        v73 += 1;
    } while (v73 < &count2);
    return v7;
}
