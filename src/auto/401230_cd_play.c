/* cd_play @ 0x401230 -- play music n (table 0x428540 + 2 = CD track); loop flag cuts 187 frames early */
extern char g_428540;
extern unsigned short g_432352;
extern unsigned int g_432360;
extern unsigned int g_432384;
extern unsigned int g_434880;
extern char g_434d42;
extern unsigned int g_43c630;
extern unsigned short g_43c634;
extern unsigned short g_43c648;

void cd_play(char a0)
{
    unsigned int v17;  // ecx
    unsigned int v18;  // eax
    unsigned int v19;  // ebx
    unsigned short v20;  // ax
    char v0;  // [bp-0x33]
    char node;  // [bp-0x32]
    char iter;  // [bp-0x31]
    unsigned int v3;  // [bp-0x30]
    unsigned int v4;  // [bp-0x30]
    unsigned int v5;  // [bp-0x30]
    unsigned int v6;  // [bp-0x2c]
    unsigned int v7;  // [bp-0x24]
    unsigned int v8;  // [bp-0x20]
    unsigned int v9;  // [bp-0x1c]
    unsigned int v10;  // [bp-0x18]
    unsigned int v11;  // [bp-0x14]
    unsigned int v12;  // [bp-0x10]
    unsigned int v13;  // [bp-0xc]
    unsigned int v14;  // [bp-0x8]
    unsigned int v15;  // [bp-0x4]
    unsigned int v16;  // [bp+0x8]

    if (a0 == 0xff)
        return;
    v17 = g_434880;
    if (a0 == g_434d42 && g_434880 == 1)
        return;
    if (!g_43c648)
    {
        g_432352 = 1;
        g_434d42 = a0;
        g_434880 = 1;
        return;
    }
    v18 = g_432360;
    if (!g_432360)
    {
        sub_401000(1);
        v17 = g_434880;
        v18 = g_432360;
    }
    if (v18 != 4)
    {
        g_432352 = 1;
        g_434d42 = a0;
        g_434880 = 1;
        return;
    }
    if (v17 == 1)
        cd_stop();
    g_434d42 = a0;
    v3 = g_432384;
    v6 = 10;
    v0 = *&(&g_428540)[a0] + 1;
    mciSendCommandA(g_43c630, 2061, 0x400, &v3);
    v4 = g_432384;
    v15 = v0 + 1;
    mciSendCommandA(g_43c630, 2055, 0x8, &v14);
    v5 = g_432384;
    v6 = 2;
    mciSendCommandA(g_43c630, 2061, 0x400, &v5);
    v13 = v15;
    v12 = 1;
    mciSendCommandA(g_43c630, 2068, 0x110, &v10);
    v19 = v11 >> 16;
    v0 += 1;
    v20 = v11;
    node = v20;
    iter = *(char *)((void*)&v20 + 1);
    if (v16)
    {
        if (*(char *)((void*)&v20 + 1) >= 2)
        {
            iter -= 2;
        }
        else if (node)
        {
            iter += 58;
            node -= 1;
        }
        if (v16)
        {
            if ((char)v19 >= 37)
            {
                *(char *)&v19 = (char)v19 - 37;
            }
            else
            {
                if (iter)
                {
                    iter -= 1;
                }
                else
                {
                    if (!node)
                        goto LABEL_4013f7;
                    iter += 59;
                    node -= 1;
                }
                *(char *)&v19 = (char)v19 + 37;
            }
        }
    }
LABEL_4013f7:
    v3 = g_432384;
    v6 = 10;
    mciSendCommandA(g_43c630, 2061, 0x400, &v3);
    v7 = g_432384;
    v8 = v0;
    v9 = ((char)v19 * 0x10000 | node) * 0x100 | iter * 0x10000 | v8;
    if (!mciSendCommandA(g_43c630, 2054, 0xd, &v7))
        g_434880 = 1;
    g_43c634 = 10;
    g_432352 = v16;
    return;
}
