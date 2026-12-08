/* date_set @ 0x404650 -- bytecode 32: date (var 0xAB) */
typedef struct st_404190_0 {
    int field_0;
    unsigned int field_4;
    int field_8;
    unsigned int field_c;
} st_404190_0;

typedef struct ustruct_3 {
    int field_0;
    unsigned int field_4;
    int field_8;
    unsigned int field_c;
} ustruct_3;

typedef struct st_404650_0 {
    char padding_0[3];
    int field_3;
} st_404650_0;

extern int g_4252fc;
extern unsigned int g_425300;
extern char g_cal_flip_pos;
extern unsigned int g_hwnd;
extern unsigned int g_front_buffer;
extern char g_se_current;
extern char g_se_state;
extern char g_434e0b;
extern char g_434e0c;
extern char g_434e0d;
extern unsigned int g_back_buffer;
extern unsigned short g_can_skip;
extern unsigned short g_skip;
extern unsigned short g_fast_datetime;
extern struct_g_43ca40 g_dirty_rect;

void date_set(int i)
{
    unsigned short v8;  // si
    HMENU v9;  // edi
    unsigned int v18;  // edi
    int v19;  // eax
    int v20;  // edx
    int *v21;  // esi
    int v10;  // ebx
    int v11;  // edi
    unsigned int v12;  // eax
    int idx;  // edi
    int v14;  // eax
    int j;  // ebp
    int v16;  // ebx
    int v17;  // esi
    unsigned int v0;  // [bp-0xc4]
    int v1;  // [bp-0xc0]
    st_404650_0 v2;  // [bp-0xaf], Other Possible Types: uint56_t
    unsigned int v5;  // [bp-0xa4]
    int v6[8];  // [bp-0xa0]
    int v7[8];  // [bp-0x80]

    if (i == 240)
    {
        g_434e0b = 3;
        g_434e0c = 0;
        g_434e0d = 1;
        return;
    }
    else if (!i)
    {
        v8 = g_can_skip;
        g_can_skip = 1;
        v9 = GetMenu(g_hwnd);
        EnableMenuItem(v9, 40030, MF_UNHILITE);
        DrawMenuBar(g_hwnd);
        pal_set_black(v1);
        buf_clear_show(g_front_buffer);
        fill_buffer(g_back_buffer);
        date_render_page(g_434e0b, 0);
        str_format(v7, g_4252fc, 0);
        *(uint32_t *)(v2.padding_0)[1] = pak_load(v7, (char *)&v2.field_3 + 3, 0);
        lf2_draw(g_front_buffer, *(uint32_t *)(v2.padding_0)[1], 0, 0, 0);
        handle_free((v2.padding_0)[1]);
        str_format(v7, g_425300, 0);
        v6 = (int (32 bits)[8])pak_load(v7, (char *)&v2.field_3 + 3, 0);
        date_draw_flip_frame(v6, 0);
        handle_free(v6);
        blit_back_to_front(NULL);
        buf_copy(g_back_buffer, g_front_buffer);
        trans_in(30);
        wait_ticks_or_click(120);
        trans_out(30);
        buf_clear_show(g_front_buffer);
        fill_buffer(g_back_buffer);
        pal_restore();
        g_can_skip = v8;
        if (v8)
            return;
        g_skip = 0;
        EnableMenuItem(v9, 40030, 3);
        DrawMenuBar(g_hwnd);
        return;
    }
    else
    {
        v10 = g_434e0b;
        if (i == 241)
            i = v10 + 1;
        g_434e0b = i;
        g_434e0d = (i + 5) % 7;
        if (v10 >= i)
        {
            buf_clear_show(g_front_buffer);
            fill_buffer(g_back_buffer);
            pal_restore();
            return;
        }
        *(unsigned short *)((char *)&v2 + 1) = g_can_skip;
        v0 = g_hwnd;
        g_can_skip = 1;
        v5 = GetMenu(v0);
        EnableMenuItem(v5, 40030, MF_UNHILITE);
        DrawMenuBar(g_hwnd);
        pal_set_black(v1);
        buf_clear_show(g_front_buffer);
        v11 = 0;
        fill_buffer(g_back_buffer);
        v12 = g_425300;
        do
        {
            idx = v11 + 1;
            str_format(v7, v12, v11);
            (&v5)[idx] = pak_load(v7, (char *)&v2.field_3 + 3, 0);
            v12 = g_425300;
            v11 = idx;
        } while (v11 < 8);
        if (g_fast_datetime)
            v10 = g_434e0b;
        date_render_page(v10, 0);
        str_format(v7, g_4252fc, 0);
        v14 = pak_load(v7, (char *)&v2.field_3 + 3, 0);
        *(int *)(v2.padding_0)[1] = v14;
        lf2_draw(g_front_buffer, v14, 0, 0, 0);
        handle_free((v2.padding_0)[1]);
        date_draw_flip_frame(*(unsigned int *)v6, 0);
        blit_back_to_front(NULL);
        buf_copy(g_back_buffer, g_front_buffer);
        trans_in(30);
        fill_buffer(g_back_buffer);
        if (!g_fast_datetime)
        {
            v2.padding_0[0] = 0xff;
            if (!g_se_state)
            {
                v2.padding_0[0] = g_se_current;
                se_load(5);
            }
            if (v10 < i)
            {
                do
                {
                    j = 0;
                    v16 = v10 + 1;
                    date_render_page(v10, 0);
                    v17 = 0;
                    date_render_page(v16, 1);
                    do
                    {
                        if (j == 12)
                            se_play(1, 0);
                        v18 = tick();
                        if (j < 24)
                        {
                            date_draw_flip_frame(*(int *)((char *)v6 + j), v17);
                        }
                        else
                        {
                            v19 = _INSERT(v18, 0, *(short *)(j + 4346650));
                            *(short *)&v20 = *(short *)&(&g_cal_flip_pos)[j];
                            lf2_draw(g_front_buffer, *(int *)((char *)v6 + j), v20, v19, 0);
                        }
                        j += 4;
                        v17 += 1;
                        blit_back_to_front(&g_dirty_rect.field_0);
                        wait_since(v18, 10);
                    } while (j < 32);
                    v10 = v16;
                } while (i > v10);
            }
            if (g_se_current != 0xff)
            {
                se_wait_end();
                se_unload();
            }
            if (*(char *)&*(uint56_t *)v2.padding_0 != 0xff)
                se_load(*(char *)&*(uint56_t *)v2.padding_0);
        }
        wait_ticks_or_click(120);
        buf_copy(g_back_buffer, g_front_buffer);
        trans_out(30);
        buf_clear_show(g_front_buffer);
        fill_buffer(g_back_buffer);
        v21 = &v6[0];
        do
        {
            handle_free(v21);
            v21 += 1;
        } while (v21 < v7);
        pal_restore();
        g_can_skip = *(unsigned short *)((void*)&*(uint56_t *)v2.padding_0 + 1);
        if (g_can_skip)
            return;
        g_skip = 0;
        EnableMenuItem(v5, 40030, 3);
        DrawMenuBar(g_hwnd);
        return;
    }
}
