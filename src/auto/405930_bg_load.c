/* bg_load @ 0x405930 -- background S%02d%c.LF2 */
typedef struct st_405930_0 {
    unsigned short field_0;
    char field_2;
    char padding_3[23];
    unsigned short field_1a;
} st_405930_0;

extern char g_425b60;
extern char g_pal_cur;
extern char g_434891;
extern char g_434892;
extern struct_g_434d32 g_chr_order;
extern struct_g_434d3e g_script_pos;
extern char g_bg_shown;
extern char g_bg_stored;
extern char g_434d4c;
extern char g_434d4d;
extern char g_color_filter;
extern char g_434dee;
extern char g_434e0b;
extern char g_434e29;
extern unsigned int g_back_buffer;
extern unsigned int g_pal_base;
extern unsigned int g_chr_pal_slot;
extern unsigned int g_43be2c;
extern int g_bg_buf;
extern unsigned short g_game_mode;
extern char g_pal_bg;
extern char g_pal_prev;

void bg_load(char a0)
{
    st_405930_0 *iter;  // eax
    unsigned int v4;  // ebx
    int v5;  // ebx
    int v6;  // 4102
    short v8;  // dx
    unsigned int v9;  // eax
    int v10;  // eax
    int v0;  // [bp-0x28]
    char v1;  // [bp-0x24]
    char v2;  // [bp-0x20]

    pal_copy_all(&g_pal_prev, &g_pal_cur);
    g_434d4c = 0xff;
    g_434d4d = 0xff;
    iter = &g_chr_order.field_0;
    do
    {
        iter->field_0 = 0xffff;
        iter = &iter->field_2;
        iter->field_1a = 0xffff;
    } while (iter < &g_script_pos.field_0);
    v5 = _INSERT(v4, 0, a0);
    g_43be2c = 0xffffffff;
    g_chr_pal_slot = 0xffffffff;
    g_color_filter = 0;
    v6 = g_bg_buf;
    g_bg_stored = a0;
    if (v6)
        handle_free(&g_bg_buf);
    if (!(char)v5)
    {
        g_434892 = 0;
        g_434891 = 0;
        g_pal_cur = 0;
        screen_fill(0);
    }
    else if ((char)v5 == 254)
    {
        g_434892 = 0xff;
        g_434891 = 0xff;
        g_pal_cur = 0xff;
        screen_fill(0);
    }
    else if ((char)v5 == 253)
    {
        g_pal_cur = 0xff;
        g_434892 = 0;
        g_434891 = 0;
        screen_fill(0);
    }
    else if ((char)v5 == 252)
    {
        blood_slash(0);
    }
    else if ((char)v5 == 251)
    {
        g_pal_cur = 0xff;
        g_434891 = 120;
        g_434892 = 0;
        screen_fill(0);
    }
    else
    {
        v8 = (char)(_INSERT((char)v5, 1, 0) % 50);
        if (g_game_mode == 4)
        {
            if (v8 == 0x11 || v8 == 18 || v8 == 33 || v8 == 0x22)
            {
                if (g_434e0b <= 31)
                {
                    v8 = 0x22;
                    goto LABEL_405b2c;
                }
                if (g_434e0b <= 46)
                {
                    g_434e29 = 4;
                    v8 = 0x11;
                }
                else
                {
                    if (g_434e0b <= 58)
                    {
                        g_434e29 = 7;
                        v8 = 33;
                    }
                    else
                    {
                        v8 = 18;
                        goto LABEL_405b2c;
                    }
                }
            }
            else if (v8 == 20 || v8 == 32 || v8 == 35 || v8 == 36)
            {
                if (g_434e0b <= 31)
                {
                    v8 = 36;
                    goto LABEL_405b2c;
                }
                if (g_434e0b <= 46)
                {
                    g_434e29 = 4;
                    v8 = 32;
                }
                else if (g_434e0b <= 58)
                {
                    g_434e29 = 7;
                    v8 = 20;
                }
                else
                {
                    v8 = 35;
LABEL_405b2c:
                    g_434e29 = 0;
                }
            }
        }
        str_format(&v2, "S%02d%c.LF2", v8, *(char *)(unsigned short)&(&g_425b60)[(char)v5 / 50]);
        v0 = pak_load(&v2, &v1, 0);
        fill_buffer(g_back_buffer);
        lf2_draw(g_back_buffer, v0, 0, 0, 0);
        handle_free(&v0);
        weather_set_palette(v5, &g_pal_cur);
    }
    g_bg_buf = mem_alloc(0x4b000, "BACK GRP");
    bg_backup(g_bg_buf, g_back_buffer);
    g_bg_shown = v5;
    g_bg_stored = v5;
    pal_copy_all(&g_pal_bg, &g_pal_cur);
    v9 = pal_copy_range(&g_pal_base, &g_pal_cur, 0, 124);
    if (g_434dee)
    {
        v10 = _INSERT(v9, 0, g_434dee);
        pal_apply_filter(v10, 0);
        g_434dee = 0;
    }
    return;
}
