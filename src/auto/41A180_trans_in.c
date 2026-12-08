/* trans_in @ 0x41A180 -- in transition n; cases include 8 wipe (0x41B350), 9 shutter (0x41B550), 10 columns (0x41B730), 31 copy+40 ms (0x41C9A0) */
extern char g_pal_cur;
extern unsigned short g_force_fade;
extern char g_pal_saved;
extern unsigned short g_can_skip;
extern unsigned short g_skip;
extern unsigned short g_game_mode;
extern unsigned short g_auto_skip;

void trans_in(short a0)
{
    if ((g_skip == 1 || g_auto_skip == 1 && g_can_skip == 1) && g_game_mode != 6)
        a0 = 11;
    if (g_force_fade == 1)
        a0 = 0;
    switch (a0)
    {
    case 0:
        trans_in_fade();
        return;
    case 1:
        trans_in_1();
        return;
    case 2:
        trans_in_2();
        return;
    case 3:
        trans_in_3();
        return;
    case 4:
        trans_in_4();
        return;
    case 5:
        trans_in_5();
        return;
    case 6:
        trans_in_6();
        return;
    case 7:
        trans_in_7();
        return;
    case 8:
        trans_in_8();
        return;
    case 9:
        trans_in_9();
        return;
    case 10:
        trans_in_10();
        return;
    case 11:
        trans_in_11();
        return;
    case 12:
        trans_in_12();
        return;
    case 13:
        trans_in_13();
        return;
    case 14:
        trans_in_slide(0, 1);
        return;
    case 15:
        trans_in_slide(1, 1);
        return;
    case 16:
        trans_in_slide(2, 1);
        return;
    case 17:
        trans_in_slide(3, 1);
        return;
    case 18:
        trans_in_18();
        return;
    case 19:
        trans_in_fade();
        return;
    case 20:
        trans_in_fade();
        return;
    case 21:
        trans_in_fade();
        return;
    case 22:
        trans_in_push(0, 12);
        return;
    case 23:
        trans_in_push(1, 12);
        return;
    case 24:
        trans_in_push(2, 12);
        return;
    case 25:
        trans_in_push(3, 12);
        return;
    case 26:
        trans_in_push(0, 4);
        return;
    case 27:
        trans_in_push(1, 4);
        return;
    case 28:
        trans_in_push(2, 4);
        return;
    case 29:
        trans_in_push(3, 4);
        return;
    case 30:
        trans_in_30();
        return;
    case 31:
        trans_in_31();
        return;
    case 32:
        pal_crossfade(&g_pal_saved, &g_pal_cur, 1);
        return;
    default:
        trans_in_fade();
        return;
    }
}
