/* sub_40dd80 @ 0x40DD80 */
typedef struct OFSTRUCT {
    Byte cBytes;
    Byte fFixedDisk;
    unsigned short nErrCode;
    unsigned short Reserved1;
    unsigned short Reserved2;
    CHAR szPathName[128];
} OFSTRUCT;

typedef struct ustruct_3 {
    int field_0;
    unsigned int field_4;
    int field_8;
    unsigned int field_c;
} ustruct_3;

extern char g_427718;
extern char g_427719;
extern char g_42771a;
extern char g_42771b;
extern char g_42771c;
extern char g_42771d;
extern char g_42771e;
extern char g_42771f;
extern Byte g_427724;
extern Byte g_427764;
extern char g_432368;
extern HWND g_432384;
extern unsigned int g_43238c;
extern unsigned int g_43487c;
extern unsigned short g_434d40;
extern unsigned int g_43b630;
extern unsigned short g_43bdfc;
extern unsigned short g_43be70;
extern unsigned short g_43be84;
extern unsigned short g_43c258;
extern unsigned short g_43c64a;

void sub_40dd80(void)
{
    unsigned short v3;  // si
    int v4;  // ebp
    unsigned short v13;  // di
    int v5;  // edi
    int v6;  // esi
    int v7;  // ebx
    int v8;  // ebx
    int v9;  // ebp
    int v10;  // eax
    enum MESSAGEBOX_RESULT v11;  // eax
    int v12;  // esi
    Byte v0[80];  // [bp-0xd8]
    OFSTRUCT v1;  // [bp-0x88]

    g_43be84 = 3;
    v3 = 0;
    g_43be70 = 0;
    sub_414920(v4, v5, v6, v7);
    g_43c258 = 4;
    g_434d40 = 0xff;
    sub_403cb0(g_43487c);
    sub_403cb0(g_43b630);
    sub_40fb80();
    g_427718 = g_427718 + 125;
    g_427719 = g_427719 - 29;
    g_42771a = g_42771a - 63;
    g_42771b = g_42771b - 66;
    g_42771c = g_42771c - 89;
    g_42771d = g_42771d - 94;
    g_42771e = g_42771e - 9;
    g_42771f = g_42771f + 9;
    while (1)
    {
        v8 = 0;
        do
        {
            v9 = v8 + 65;
            sub_41dd20(v0, "%c:\\", v9);
            if ((unsigned short)GetDriveTypeA(v0) == 5)
            {
                sub_41dd20(v0, "%c:\\%s", v9, &g_427718);
                v10 = OpenFile(v0, &v1, 0);
                if (v10 != -0x1)
                {
                    v3 = 1;
                    g_43238c = v8;
                }
                _lclose(v10);
            }
            if (v3 == 1)
                goto LABEL_40decd;
            v8 += 1;
        } while (v8 < 26);
        if (v3 != 1)
        {
            ShowCursor(1);
            v11 = MessageBoxA(g_432384, &g_427724, &g_427764, 0x11);
            ShowCursor(0);
            if (v11 == IDCANCEL)
                sub_403530(NULL);
        }
        else
        {
LABEL_40decd:
            v12 = 0;
            sub_406810();
            v13 = sub_4073d0();
            g_43be84 = 0;
            g_43be70 = 0;
            while (1)
            {
                g_43c258 = 4;
                if (!v13)
                {
                    v13 = 1;
                    sub_40fb80();
                    sub_403cb0(g_43b630);
                    bg_load(0x11);
                    sub_407b60();
                    sub_403d00(g_43487c, g_43b630);
                    blit_back_to_front(NULL);
                    sub_415f70(4);
                    trans_in(0);
                    sub_404070();
                    pal_dim();
                }
                *(short *)&v12 = sub_40dd40(v12);
                g_432368 = sub_406e50();
                if ((unsigned short)v12 == 4)
                {
                    trans_out(5);
                    sub_416570();
                    cd_stop();
                    sub_403c40(g_43487c);
                    sub_403530(NULL);
                }
                switch ((unsigned short)v12)
                {
                case -1:
                    g_43be84 = 3;
                    trans_out(0);
                    sub_416570();
                    cd_stop();
                    sub_401930();
                    v13 = sub_4073d0();
                    if (!v13)
                    {
                        v13 = 1;
                        sub_40fb80();
                        sub_403cb0(g_43b630);
                        bg_load(0x11);
                        sub_407b60();
                        sub_403d00(g_43487c, g_43b630);
                        blit_back_to_front(NULL);
                        sub_415f70(4);
                        trans_in(0);
                        pal_dim();
                    }
                    g_43be84 = 0;
                    break;
                case 0:
                    cd_stop();
                    g_43be84 = 1;
                    g_43be70 = 0;
                    g_43c64a = 0;
                    v13 = sub_406490();
                    g_43be84 = 0;
                    g_43be70 = 0;
                    g_43bdfc = 0;
                    sub_402e50(0xff);
                    if (!v13)
                    {
                        sub_405db0();
                        sub_401930();
                        sub_401a90();
                        cd_mark_finish();
                        cd_fade_out();
                        sub_403c40(g_43487c);
                        sub_403cb0(g_43b630);
                        break;
                    }
                    else
                    {
                        show_back();
                        break;
                    }
                case 1:
                    sub_406a40();
                    break;
                case 2:
                    v13 = 0;
                    trans_out(5);
                    sub_416570();
                    cd_stop();
                    g_43be84 = 9;
                    sub_410a90();
                    g_43be84 = 0;
                    break;
                case 3:
                    sub_4148f0();
                    show_back();
                    break;
                case 5:
                    v13 = 0;
                    trans_out(5);
                    sub_416570();
                    sub_406c70();
                    break;
                }
            }
        }
    }
}
