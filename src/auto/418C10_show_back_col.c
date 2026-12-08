/* show_back_col @ 0x418C10 -- bytecode 44 00 n: copy 320x480 character column (slot a0%3, x from g_col_x_show) from back to front at once */
typedef struct ustruct_3 {
    int field_0;
    unsigned int field_4;
    int field_8;
    unsigned int field_c;
} ustruct_3;

typedef struct st_418c10_0 {
    char padding_0[1064];
    unsigned int field_428;
} st_418c10_0;

extern unsigned short g_col_x_show[];
extern int g_front_buffer;
extern char g_weather;
extern unsigned short g_in_transition;
extern int g_back_buffer;
extern unsigned short g_weather_erase;
extern unsigned short g_weather_draw_only;
extern char g_dirty_rect;

void show_back_col(char a0)
{
    unsigned int v11;  // eax
    unsigned int v12;  // eax
    unsigned int i;  // ebx
    unsigned int v22;  // ebx
    unsigned int v23;  // ecx
    unsigned int v24;  // eax
    unsigned int v13;  // edx
    unsigned int v14;  // ecx
    st_418c10_0 *v15;  // eax
    unsigned int v16;  // 4134
    unsigned int v17;  // id
    unsigned int v18;  // ac
    unsigned int *iter;  // edi
    unsigned int *node;  // esi
    char *v0;  // [bp-0x3c]
    char *v1;  // [bp-0x38]
    unsigned int v2;  // [bp-0x30]
    unsigned int v3;  // [bp-0x2c]
    unsigned int *v4;  // [bp-0x28]
    ustruct_3 *v5;  // [bp-0x24], Other Possible Types: unsigned int
    unsigned int *v6;  // [bp-0x14]
    unsigned int *v7;  // [bp-0x10]
    unsigned int v8;  // [bp-0xc]
    unsigned int v9;  // [bp-0x8]
    char v10;  // [bp-0x4]

    g_in_transition = 1;
    v8 = g_weather;
    if (g_weather)
    {
        g_weather_erase = 1;
        weather_redraw();
    }
    v9 = &g_col_x_show[(char)(a0 % 3)];
    v11 = mem_lock(g_front_buffer);
    v6 = v11 + *(short *)v9 + 1064;
    v12 = mem_lock(g_back_buffer);
    v13 = v9;
    v14 = *(short *)v13;
    v15 = v12 + v14;
    v7 = &v15->field_428;
    v16 = _ccall(3, v15, 1064, 0);
    v5 = v16 | 0x202 | v17 * 0x200000 & 0x200000 | v18 * 0x40000 & 0x40000;
    v4 = v7;
    v3 = v14;
    v2 = v13;
    v1 = &v5;
    v0 = &v10;
    iter = v6;
    node = v7;
    i = 480;
    do
    {
        v22 = i;
        for (v23 = 80; v23; node += 1)
        {
            v23 -= 1;
            *iter = *node;
            iter += 1;
        }
        iter += 80;
        node += 80;
        i = v22 - 1;
    } while (i);
    mem_unlock(g_back_buffer);
    mem_unlock(g_front_buffer);
    if (v8)
    {
        g_weather_draw_only = 1;
        g_weather = v8;
        weather_redraw();
        v5 = NULL;
    }
    else
    {
        v24 = *(short *)v9;
        rect_set(&g_dirty_rect, v24, 0, v24 + 320, 480);
        v5 = &g_dirty_rect;
    }
    blit_back_to_front(v5);
    g_in_transition = 0;
    return;
}
