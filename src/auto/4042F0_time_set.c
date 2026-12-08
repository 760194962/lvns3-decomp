/* time_set @ 0x4042F0 -- bytecode 33: time of day (var 0xAE) */
extern int g_4252f8;
extern char g_input_flags;
extern unsigned int g_hwnd;
extern char g_434e0e;
extern char g_434e0f;
extern int g_back_buffer;
extern unsigned short g_can_skip;
extern unsigned short g_skip;
extern unsigned short g_fast_datetime;

void time_set(unsigned int a0)
{
    unsigned short v7;  // di
    unsigned int v8;  // esi
    HMENU v9;  // ebp
    unsigned short v10;  // si
    unsigned int i;  // ebp
    unsigned int v12;  // edi
    unsigned int v0;  // [bp-0x74]
    int v1;  // [bp-0x70]
    int v2;  // [bp-0x60]
    unsigned int v3;  // [bp-0x5c]
    HMENU v4;  // [bp-0x58]
    char v5;  // [bp-0x54]
    char v6;  // [bp-0x50]

    if (a0 == 240)
    {
        g_434e0e = 0;
        g_434e0f = 0;
        return;
    }
    else if (a0 == 241)
    {
        v7 = g_can_skip;
        v8 = 1;
        g_can_skip = 1;
        v9 = GetMenu(g_hwnd);
        EnableMenuItem(v9, 40030, MF_UNHILITE);
        DrawMenuBar(g_hwnd);
        pal_undim(v1);
        str_format(&v6, g_4252f8, g_434e0e);
        v2 = pak_load(&v6, &v5, 0);
        lf2_draw(g_back_buffer, v2, 160, 0, 124);
        handle_free(&v2);
        if (g_434e0e == 1 || g_434e0e == 4 || g_434e0e == 7 || g_434e0e == 10 || g_434e0e == 12 || g_434e0e == 14 || g_434e0e == 0x11)
            v8 = 0;
        if (v8)
        {
            se_load(23);
            se_play(1, 0);
        }
        chr_fade_b(2, 4);
        wait_ticks_or_click(120);
        if (v8)
        {
            se_wait_end();
            se_unload();
        }
        bg_erase(3);
        chr_fade_b(2, 4);
        g_can_skip = v7;
        if (v7)
            return;
        g_skip = 0;
        EnableMenuItem(v9, 40030, 3);
        DrawMenuBar(g_hwnd);
        return;
    }
    else
    {
        v3 = g_434e0e;
        g_434e0e = a0;
        if ((int)v3 >= (int)a0)
            return;
        v10 = g_can_skip;
        v0 = g_hwnd;
        g_can_skip = 1;
        v4 = GetMenu(v0);
        EnableMenuItem(v4, 40030, MF_UNHILITE);
        DrawMenuBar(g_hwnd);
        pal_undim(v1);
        if (g_fast_datetime)
            v3 = a0;
        i = v3;
        if ((int)i <= (int)a0)
        {
            do
            {
                str_format(&v6, g_4252f8, i);
                v2 = pak_load(&v6, &v5, 0);
                lf2_draw(g_back_buffer, v2, 160, 0, 124);
                handle_free(&v2);
                if (v3 == i)
                {
                    chr_fade_b(2, 4);
                    wait_ticks_or_click(30);
                }
                else if (g_fast_datetime)
                {
                    show_back_col(2);
                }
                else
                {
                    chr_fade_b(2, 1);
                }
                if (g_skip == 1)
                {
                    pump_messages();
                    if (g_input_flags & 48)
                    {
                        g_skip = 0;
                        input_clear();
                    }
                }
                i += 1;
            } while ((int)i <= (int)a0);
        }
        v12 = 1;
        if (a0 == 1 || a0 == 4 || a0 == 7 || a0 == 10 || a0 == 12 || a0 == 14 || a0 == 0x11)
            v12 = 0;
        if (v12)
        {
            se_load(23);
            se_play(1, 0);
        }
        wait_ticks_or_click(120);
        if (v12)
        {
            se_wait_end();
            se_unload();
        }
        bg_erase(3);
        chr_fade_b(2, 4);
        g_can_skip = v10;
        if (v10)
            return;
        g_skip = 0;
        EnableMenuItem(v4, 40030, 3);
        DrawMenuBar(g_hwnd);
        return;
    }
}
