/* msg_overlay_step @ 0x41CF80 -- advance frame-stepped overlay message by 1 (8 bpp) or 4 (>8 bpp) glyphs/codes, drawing with bit 7 set (color 128) */
extern char g_42a351;
extern char g_42a39b;
extern unsigned short g_430732;
extern unsigned short g_430734;
extern unsigned short g_430736;
extern unsigned short g_430738;
extern unsigned short g_43073a;
extern unsigned short g_43073e;
extern unsigned short g_430740;
extern unsigned short g_430742;
extern unsigned short g_430744;
extern unsigned short g_430746;
extern char g_430748;
extern unsigned short g_43074a;
extern char g_43074c;
extern void g_input_flags;
extern unsigned short g_434b4a[];
extern unsigned short g_434b4c[];
extern unsigned short g_434b4e[];
extern unsigned short g_434b50[];
extern unsigned short g_434b52[];
extern char g_434dfd;
extern char g_434dfe;
extern char g_434dff;
extern char g_434e00;
extern char g_434e01;
extern char g_434e02;
extern unsigned short g_bpp;
extern char g_msg_overlay_active;
extern unsigned short g_can_skip;
extern unsigned short g_skip;
extern HGLOBAL g_msg_data;
extern unsigned short g_auto_skip;

void msg_overlay_step(void)
{
    unsigned short v3;  // ebp
    void* v4;  // eax
    char *v12;  // edi
    char *v5;  // esi
    unsigned int v6;  // ebx
    unsigned short v7;  // di
    char *v8;  // esi
    unsigned short v9;  // ax
    char *v10;  // esi
    unsigned short v11;  // cx
    unsigned short v0;  // [bp-0x4]
    unsigned short v1;  // [bp-0x2]

    v0 = 0;
    if (g_43074c)
    {
        g_43074c = g_43074c - 1;
        return;
    }
    else if (g_43074a)
    {
        if (g_skip == 1 || g_auto_skip == 1 && g_can_skip == 1)
            g_input_flags = g_input_flags | 32;
        msg_overlay_wait_icon();
        return;
    }
    else
    {
        v3 = 0;
        v4 = mem_lock_once(g_msg_data);
        v1 = 0;
        v5 = g_430746 + v4;
        while (1)
        {
            if (g_input_flags & 32)
            {
                v1 = 1;
                *(unsigned short *)&g_input_flags = *(short *)&g_input_flags & 0xffdf;
            }
            v7 = 0;
            v8 = v5 + 1;
            *(unsigned short *)&v6 = *(v8 - 1);
            if ((unsigned short)v6 == 175)
            {
                g_msg_overlay_active = 0;
                v5 = v8;
            }
            else
            {
                if ((unsigned short)v6 >= 32)
                {
                    v5 = v8;
                    switch ((char)v6)
                    {
                    case -80:
                        v5 = v8;
                        if (!g_43073a)
                        {
                            g_430742 = g_430742 + 30;
                            g_430740 = g_43073e;
                            v5 = v8;
                            break;
                        }
                        break;
                    case -79:
                        g_430740 = 0;
                        v5 = v8;
                        if (!g_43073a)
                        {
                            g_430742 = g_430742 + 30;
                            v5 = v8;
                            break;
                        }
                        break;
                    case -78:
                        v1 = 0;
                        v5 = v8;
                        if (!g_skip && (!g_auto_skip || (v5 = v8, !g_can_skip)))
                        {
                            g_430736 = 4;
                            g_430734 = 250;
                            g_43074a = 1;
                            input_clear();
                            v0 = 1;
                            v5 = v8;
                            break;
                        }
                        break;
                    case -77:
                        v1 = 0;
                        v5 = v8;
                        if (!g_skip)
                        {
                            g_430736 = 4;
                            g_430734 = 253;
                            g_43074a = 1;
                            input_clear();
                            v0 = 1;
                            v5 = v8;
                            break;
                        }
                        break;
                    case -76:
                        g_430738 = *v8;
                        v5 = v8 + 1;
                        break;
                    case -75:
                        g_430732 = *v8;
                        v5 = v8 + 1;
                        break;
                    case -74:
                        v5 = v8 + 1;
                        g_430748 = *v8;
                        break;
                    case -71: case -70:
                        v9 = *v8;
                        v5 = v8 + 1;
                        if ((unsigned short)v6 == 185)
                        {
                            g_430740 = v9 * 8;
                            g_43073e = g_430740;
                            break;
                        }
                        else
                        {
                            v10 = v5 + 1;
                            g_430742 = v9 + *v5 * 0x100;
                            g_430744 = g_430742;
                            v5 = v10;
                            break;
                        }
                    case -56:
                        g_434dfd = 1;
                        v5 = v8 + 2;
                        g_434dfe = *v8;
                        g_434dff = *(v5 - 1);
                        break;
                    case -52:
                        g_434e00 = 1;
                        v5 = v8 + 2;
                        g_434e01 = *v8;
                        g_434e02 = *(v5 - 1);
                        break;
                    case -47: case -46: case -45: case -44: case -43: case -42:
                        *(unsigned short *)&v6 = g_434b52[(unsigned short)v6];
                        v5 = v8;
                        if ((unsigned short)v6 == 0xffff)
                            goto LABEL_41d28c;
                        else
                            goto LABEL_41d288;
                    case -40: case -39: case -38: case -37: case -36: case -35:
                        *(unsigned short *)&v6 = g_434b50[(unsigned short)v6];
                        v5 = v8;
                        if ((unsigned short)v6 == 0xffff)
                            goto LABEL_41d28c;
                        else
                            goto LABEL_41d288;
                    case -33: case -32: case -31: case -30: case -29: case -28:
                        *(unsigned short *)&v6 = g_434b4e[(unsigned short)v6];
                        v5 = v8;
                        if ((unsigned short)v6 == 0xffff)
                            goto LABEL_41d28c;
                        else
                            goto LABEL_41d288;
                    case -26: case -25: case -24: case -23: case -22: case -21:
                        *(unsigned short *)&v6 = g_434b4c[(unsigned short)v6];
                        v5 = v8;
                        if ((unsigned short)v6 == 0xffff)
                            goto LABEL_41d28c;
                        else
                            goto LABEL_41d288;
                    case -19: case -18: case -17: case -16: case -15: case -14:
                        *(unsigned short *)&v6 = g_434b4a[(unsigned short)v6];
                        v5 = v8;
                        if ((unsigned short)v6 == 0xffff)
                            goto LABEL_41d28c;
                        else
                            goto LABEL_41d288;
                    case -13:
                        v5 = v8 + 1;
                        chr_pal_lock(*v8);
                        break;
                    case -12:
                        g_can_skip = 1;
                        v5 = v8;
                        break;
                    case -11: case -10: case -9:
                        v5 = v8 + 1;
                        break;
                    }
                    goto LABEL_41d28c;
                }
                else
                {
                    v8 += 1;
                    v6 = _INSERT(CONCAT((unsigned short)v6 * 0x100, 0), 0, *(v8 - 1) + (unsigned short)v6 * 0x100);
                }
LABEL_41d288:
                v7 = 1;
                v5 = v8;
            }
LABEL_41d28c:
            if (v7)
            {
                g_43073a = 0;
                if (g_430740 >= 592)
                {
                    v11 = 0;
                    if (g_430740 < 616)
                    {
                        v12 = &g_42a351;
                        do
                        {
                            if (*v12 == (unsigned short)v6)
                                v11 = 1;
                            v12 += 2;
                        } while (v12 < &g_42a39b);
                    }
                    if (!v11)
                    {
                        g_43073a = 1;
                        g_430742 = g_430742 + 30;
                        g_430740 = g_43073e;
                    }
                }
                if ((unsigned short)v6)
                {
                    if ((unsigned short)v6 == 0x1fff)
                        *(unsigned short *)&v6 = 0;
                    text_draw_glyph(g_430740, g_430742, v6, 128, 0xffff);
                    g_43074c = g_430748;
                }
                g_430740 = g_430740 + 24;
                if (g_430740 >= 616)
                {
                    g_43073a = 1;
                    g_430742 = g_430742 + 30;
                    g_430740 = g_43073e;
                }
            }
            if (!g_msg_overlay_active || v0 == 1)
                break;
            if (g_bpp <= 8)
            {
                if (!v1 && !g_skip && (!g_auto_skip || !g_can_skip))
                    break;
            }
            else
            {
                if (v3 >= 3 && !v1 && !g_skip && (!g_auto_skip || !g_can_skip))
                    break;
            }
            v3 += 1;
        }
        g_430746 = (unsigned short)&v5[-1 * (mem_lock_once(g_msg_data) & 0xffff)];
        return;
    }
}
