/* trans_out @ 0x408EE0 -- out transition n (to black), then clear buffers */
extern char g_434d4a;
extern char g_434d4c;
extern char g_434d4d;
extern unsigned short g_436f84;
extern unsigned short g_43bdfc;
extern unsigned short g_43be70;
extern unsigned short g_43be84;
extern unsigned short g_43c264;

void trans_out(short a0)
{
    if ((g_43be70 == 1 || g_43c264 == 1 && g_43bdfc == 1) && g_43be84 != 6)
        a0 = 11;
    if (g_436f84 == 1)
        a0 = 0;
    switch (a0)
    {
    case 0:
        trans_out_fade();
        break;
    case 1:
        sub_409180();
        break;
    case 2:
        sub_409690();
        break;
    case 3:
        sub_409930();
        break;
    case 4:
        sub_409bd0();
        break;
    case 5:
        sub_409e40();
        break;
    case 6:
        sub_409e80();
        break;
    case 7:
        sub_409ec0();
        break;
    case 8:
        sub_40a090();
        break;
    case 9:
        sub_40a280();
        break;
    case 10:
        sub_40a490();
        break;
    case 11:
        sub_40a620();
        break;
    case 12:
        trans_out_fade();
        break;
    case 13:
        sub_40a670();
        break;
    case 14:
        sub_40aa40(0, 1);
        break;
    case 15:
        sub_40aa40(1, 1);
        break;
    case 16:
        sub_40aa40(2, 1);
        break;
    case 17:
        sub_40aa40(3, 1);
        break;
    case 18:
        sub_40ae30();
        break;
    case 19:
        sub_40b000();
        break;
    case 20:
        sub_40b230(0);
        break;
    case 21:
        sub_40b5c0();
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
        sub_40b8a0();
        break;
    case 31:
        trans_out_fade_slow();
        break;
    case 32:
        sub_40fbe0();
        break;
    default:
        trans_out_fade();
        break;
    }
    g_434d4a = 0xff;
    g_434d4c = 0xff;
    g_434d4d = 0xff;
    return;
}
