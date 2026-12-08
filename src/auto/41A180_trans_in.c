/* trans_in @ 0x41A180 -- in transition n; cases include 8 wipe (0x41B350), 9 shutter (0x41B550), 10 columns (0x41B730), 31 copy+40 ms (0x41C9A0) */
extern char g_434890;
extern unsigned short g_436f84;
extern char g_43ba40;
extern unsigned short g_43bdfc;
extern unsigned short g_43be70;
extern unsigned short g_43be84;
extern unsigned short g_43c264;

void trans_in(short a0)
{
    if ((g_43be70 == 1 || g_43c264 == 1 && g_43bdfc == 1) && g_43be84 != 6)
        a0 = 11;
    if (g_436f84 == 1)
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
        sub_41bc40(0, 1);
        return;
    case 15:
        sub_41bc40(1, 1);
        return;
    case 16:
        sub_41bc40(2, 1);
        return;
    case 17:
        sub_41bc40(3, 1);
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
        sub_41c180(0, 12);
        return;
    case 23:
        sub_41c180(1, 12);
        return;
    case 24:
        sub_41c180(2, 12);
        return;
    case 25:
        sub_41c180(3, 12);
        return;
    case 26:
        sub_41c180(0, 4);
        return;
    case 27:
        sub_41c180(1, 4);
        return;
    case 28:
        sub_41c180(2, 4);
        return;
    case 29:
        sub_41c180(3, 4);
        return;
    case 30:
        trans_in_30();
        return;
    case 31:
        trans_in_31();
        return;
    case 32:
        sub_40e790(&g_43ba40, &g_434890, 1);
        return;
    default:
        trans_in_fade();
        return;
    }
}
