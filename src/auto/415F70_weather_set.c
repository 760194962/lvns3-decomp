/* weather_set @ 0x415F70 -- bytecode 4A / msg CF: start or stop weather overlay (1-3 rain, 4-6 dense petals, 7-9 light petals) */
extern unsigned int g_pal_cur;
extern char g_434c00;
extern char g_434c04;
extern char g_434c08;
extern char g_434c0c;
extern char g_434c10;
extern char g_434c14;
extern char g_434c18;
extern char g_434c1c;
extern char g_weather;
extern char g_bg_shown;
extern char g_disp_state;
extern unsigned short g_weather_erase;
extern unsigned short g_weather_enable;
extern unsigned int g_pal_base;
extern unsigned short g_can_skip;
extern unsigned short g_skip;
extern unsigned short g_auto_skip;
extern unsigned short g_pal_steps;
extern unsigned short g_weather_draw_only;
extern unsigned int g_weather_buf;
extern unsigned int g_43ca54;
extern unsigned int g_43cc30;
extern unsigned int g_43cc34;
extern unsigned int g_43cc38;

void weather_set(unsigned int a0)
{
    unsigned int v4;  // ebx
    unsigned int v5;  // ebp
    unsigned int v14;  // esi
    unsigned int *iter;  // edi
    unsigned short v16;  // ax
    char v17;  // al
    unsigned int v6;  // edi
    unsigned int *node;  // esi
    unsigned short v8;  // ax
    unsigned int v9;  // ebp
    unsigned int v10;  // edi
    unsigned int *iter1;  // esi
    unsigned short v12;  // ax
    unsigned int v13;  // ebp
    unsigned int v0;  // [bp-0x20]
    unsigned int v1;  // [bp-0x1c]
    unsigned int v2;  // [bp-0x18]
    unsigned int iter2;  // [bp-0x4]

    if (!g_weather_buf)
        return;
    v4 = a0;
    if (g_weather == v4)
    {
        return;
    }
    else if (!v4)
    {
        weather_stop();
        return;
    }
    else
    {
        if (g_skip == 1 || g_auto_skip == 1 && g_can_skip == 1)
        {
            if (g_weather == 3 || g_weather == 6)
                weather_stop();
            if (v4 == 0xff || v4 == 3 || v4 == 6)
            {
                weather_stop();
                return;
            }
        }
        if (v4 == 0xff)
        {
            if (g_weather != 3 && g_weather != 6)
            {
                weather_stop();
                return;
            }
            if (!g_weather)
                return;
            while (g_weather_enable)
            {
                pump_messages();
                if (!g_weather)
                    return;
            }
            return;
        }
        else
        {
            switch (v4)
            {
            case 1: case 2: case 3:
                if ((char)(g_bg_shown / 50) < 2)
                {
                    pal_set_entry(&g_434c00, 0xff, 0xff, 0xff);
                    pal_set_entry(&g_434c04, 239, 247, 0xff);
                    pal_set_entry(&g_434c08, 223, 239, 0xff);
                    pal_set_entry(&g_434c0c, 207, 231, 0xff);
                    pal_set_entry(&g_434c10, 191, 223, 0xff);
                    pal_set_entry(&g_434c14, 175, 215, 0xff);
                    pal_set_entry(&g_434c18, 159, 207, 0xff);
                    v2 = 0xff;
                    v1 = 199;
                    v0 = 143;
                }
                else
                {
                    pal_set_entry(&g_434c00, 159, 159, 159);
                    pal_set_entry(&g_434c04, 149, 154, 159);
                    pal_set_entry(&g_434c08, 139, 149, 159);
                    pal_set_entry(&g_434c0c, 129, 144, 159);
                    pal_set_entry(&g_434c10, 0x77, 139, 159);
                    pal_set_entry(&g_434c14, 109, 134, 159);
                    pal_set_entry(&g_434c18, 99, 129, 159);
                    v2 = 159;
                    v1 = 124;
                    v0 = 89;
                }
                pal_set_entry(&g_434c1c, v0, v1, v2);
                random_byte(1);
                if (v4 == 3)
                    goto LABEL_4164de;
                v5 = 0;
                v6 = 0;
                node = &g_43ca54;
                iter2 = 0;
                do
                {
                    v8 = random_byte(2);
                    *(unsigned int *)((char *)node - 4) = ((int)(v8 * 352 + ((int)(v8 * 352) >> 31 & 0xff)) >> 8) + (int)((iter2 & 1) * 320) / 1 - 32;
                    *node = v6;
                    if (v4 != 2)
                        *node = v5;
                    v5 += 16;
                    v6 -= 496;
                    node += 2;
                    iter2 += 1;
                } while (node < &g_43cc34);
                if (v4 == 2)
                {
                    v4 = 1;
                    goto LABEL_4164c3;
                }
                break;
            case 4: case 5: case 6: case 7: case 8: case 9:
                pal_set_entry(&g_434c00, 228, 152, 178);
                pal_set_entry(&g_434c04, 231, 154, 190);
                pal_set_entry(&g_434c08, 235, 166, 200);
                pal_set_entry(&g_434c0c, 239, 179, 211);
                pal_set_entry(&g_434c10, 243, 192, 222);
                pal_set_entry(&g_434c14, 247, 205, 233);
                pal_set_entry(&g_434c18, 251, 218, 244);
                pal_set_entry(&g_434c1c, 0xff, 231, 0xff);
                random_byte(1);
                if (v4 != 4 && v4 != 5)
                {
                    if (v4 != 7 && v4 != 8)
                        goto LABEL_4164de;
                    v9 = 0;
                    v10 = 0;
                    iter1 = &g_43ca54;
                    iter2 = 0;
                    do
                    {
                        v12 = random_byte(2);
                        *(unsigned int *)((char *)iter1 - 4) = ((int)(v12 * 352 + ((int)(v12 * 352) >> 31 & 0xff)) >> 8) + (int)(-(-((iter2 & 4) < 1)) * 320) / 1 - 32;
                        *iter1 = v10;
                        if (v4 != 8)
                            *iter1 = v9;
                        v9 += 48;
                        v10 -= 40;
                        iter1 += 2;
                        iter2 += 1;
                    } while (iter1 < &g_43cc34);
                    if (v4 == 8)
                        v4 = 7;
                }
                else
                {
                    v13 = 0;
                    v14 = 0;
                    iter = &g_43ca54;
                    iter2 = 0;
                    do
                    {
                        v16 = random_byte(2);
                        *(unsigned int *)((char *)iter - 4) = ((int)(v16 * 352 + ((int)(v16 * 352) >> 31 & 0xff)) >> 8) + (int)(-(-((iter2 & 4) < 1)) * 320) / 1 - 32;
                        *iter = v13;
                        if (v4 != 5)
                            *iter = v14;
                        v14 += 16;
                        v13 -= 40;
                        iter += 2;
                        iter2 += 1;
                    } while (iter < &g_43cc34);
                    if (v4 == 5)
                        v4 = 4;
                }
LABEL_4164c3:
                g_weather_draw_only = 1;
                g_weather_erase = 0;
                g_43cc38 = 0;
                g_43cc30 = 0;
LABEL_4164de:
                g_weather = v4;
                break;
            }
            pal_copy_range(&g_pal_base, &g_pal_cur, 220, 8);
            v17 = g_disp_state;
            if (g_disp_state)
            {
                if (g_disp_state == 1)
                {
                    pal_restore();
                    v17 = g_disp_state;
                }
                if (v17 == 3)
                    pal_scale(g_pal_steps * 10 / 15, 0);
            }
            g_43cc34 = GetTickCount();
            return;
        }
    }
}
