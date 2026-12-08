/* time_set @ 0x4042F0 -- bytecode 33: time of day (var 0xAE) */
extern int g_4252f8;
extern char g_43236c;
extern unsigned int g_432384;
extern char g_434e0e;
extern char g_434e0f;
extern int g_43b630;
extern unsigned short g_43bdfc;
extern unsigned short g_43be70;
extern unsigned short g_43c638;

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
        v7 = g_43bdfc;
        v8 = 1;
        g_43bdfc = 1;
        v9 = GetMenu(g_432384);
        EnableMenuItem(v9, 40030, MF_UNHILITE);
        DrawMenuBar(g_432384);
        pal_undim(v1);
        sub_41dd20(&v6, g_4252f8, g_434e0e);
        v2 = sub_40c6b0(&v6, &v5, 0);
        sub_40bcc0(g_43b630, v2, 160, 0, 124);
        sub_403500(&v2);
        if (g_434e0e == 1 || g_434e0e == 4 || g_434e0e == 7 || g_434e0e == 10 || g_434e0e == 12 || g_434e0e == 14 || g_434e0e == 0x11)
            v8 = 0;
        if (v8)
        {
            se_load(23);
            se_play(1, 0);
        }
        chr_fade_b(2, 4);
        sub_4040a0(120);
        if (v8)
        {
            sub_401af0();
            sub_401a90();
        }
        bg_erase(3);
        chr_fade_b(2, 4);
        g_43bdfc = v7;
        if (v7)
            return;
        g_43be70 = 0;
        EnableMenuItem(v9, 40030, 3);
        DrawMenuBar(g_432384);
        return;
    }
    else
    {
        v3 = g_434e0e;
        g_434e0e = a0;
        if ((int)v3 >= (int)a0)
            return;
        v10 = g_43bdfc;
        v0 = g_432384;
        g_43bdfc = 1;
        v4 = GetMenu(v0);
        EnableMenuItem(v4, 40030, MF_UNHILITE);
        DrawMenuBar(g_432384);
        pal_undim(v1);
        if (g_43c638)
            v3 = a0;
        i = v3;
        if ((int)i <= (int)a0)
        {
            do
            {
                sub_41dd20(&v6, g_4252f8, i);
                v2 = sub_40c6b0(&v6, &v5, 0);
                sub_40bcc0(g_43b630, v2, 160, 0, 124);
                sub_403500(&v2);
                if (v3 == i)
                {
                    chr_fade_b(2, 4);
                    sub_4040a0(30);
                }
                else if (g_43c638)
                {
                    sub_418c10(2);
                }
                else
                {
                    chr_fade_b(2, 1);
                }
                if (g_43be70 == 1)
                {
                    sub_4035d0();
                    if (g_43236c & 48)
                    {
                        g_43be70 = 0;
                        sub_404180();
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
        sub_4040a0(120);
        if (v12)
        {
            sub_401af0();
            sub_401a90();
        }
        bg_erase(3);
        chr_fade_b(2, 4);
        g_43bdfc = v10;
        if (v10)
            return;
        g_43be70 = 0;
        EnableMenuItem(v4, 40030, 3);
        DrawMenuBar(g_432384);
        return;
    }
}
