/* trans_out @ 0x408EE0 -- out transition n (to black), then clear buffers */
extern char g_bg_shown;
extern char g_434d4c;
extern char g_434d4d;
extern unsigned short g_force_fade;
extern unsigned short g_can_skip;
extern unsigned short g_skip;
extern unsigned short g_game_mode;
extern unsigned short g_auto_skip;

void trans_out(short a0)
{
    if ((g_skip == 1 || g_auto_skip == 1 && g_can_skip == 1) && g_game_mode != 6)
        a0 = 11;
    if (g_force_fade == 1)
        a0 = 0;
    switch (a0)
    {
    case 0:
        trans_out_fade();
        break;
    case 1:
        trans_out_1();
        break;
    case 2:
        trans_out_2();
        break;
    case 3:
        trans_out_3();
        break;
    case 4:
        trans_out_4();
        break;
    case 5:
        trans_out_5();
        break;
    case 6:
        trans_out_6();
        break;
    case 7:
        trans_out_7();
        break;
    case 8:
        trans_out_8();
        break;
    case 9:
        trans_out_9();
        break;
    case 10:
        trans_out_10();
        break;
    case 11:
        trans_out_11();
        break;
    case 12:
        trans_out_fade();
        break;
    case 13:
        trans_out_13();
        break;
    case 14:
        trans_out_scroll(0, 1);
        break;
    case 15:
        trans_out_scroll(1, 1);
        break;
    case 16:
        trans_out_scroll(2, 1);
        break;
    case 17:
        trans_out_scroll(3, 1);
        break;
    case 18:
        trans_out_18();
        break;
    case 19:
        trans_out_19();
        break;
    case 20:
        blood_drip(0);
        break;
    case 21:
        trans_out_21();
        break;
    case 22:
        trans_out_fade();
        break;
    case 23:
        trans_out_fade();
        break;
    case 24:
        trans_out_fade();
        break;
    case 25:
        trans_out_fade();
        break;
    case 26:
        trans_out_fade();
        break;
    case 27:
        trans_out_fade();
        break;
    case 28:
        trans_out_fade();
        break;
    case 29:
        trans_out_fade();
        break;
    case 30:
        trans_out_30();
        break;
    case 31:
        trans_out_fade_slow();
        break;
    case 32:
        pal_save();
        break;
    default:
        trans_out_fade();
        break;
    }
    g_bg_shown = 0xff;
    g_434d4c = 0xff;
    g_434d4d = 0xff;
    return;
}
