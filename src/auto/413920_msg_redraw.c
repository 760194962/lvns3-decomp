/* msg_redraw @ 0x413920 -- msg C9 / after menu: redraw current message text from page start up to a0 */
typedef struct RECT {
    int left;
    int top;
    int right;
    int bottom;
} RECT;

extern char g_kinsoku;
extern char g_427a42;
extern HWND g_hwnd;
extern unsigned short g_434b4a[];
extern unsigned short g_434b4c[];
extern unsigned short g_434b4e[];
extern unsigned short g_434b50[];
extern unsigned short g_434b52[];
extern unsigned short g_434e32;
extern unsigned short g_434e34;
extern unsigned short g_434e36;
extern unsigned short g_434e38;
extern unsigned short g_434e3a;
extern unsigned short g_4394d2;
extern unsigned short g_4394d4;
extern unsigned short g_4394d6;
extern unsigned short g_4394d8;
extern unsigned short g_4394da;
extern int g_msg_data;

void msg_redraw(char *a0)
{
    unsigned int v5;  // eax
    char *iter;  // esi
    unsigned int v15;  // edx
    unsigned short v16;  // bx
    char *v17;  // edi
    unsigned int v18;  // eax
    int v19;  // eax
    int v20;  // edx
    int v21;  // eax
    int v22;  // ecx
    unsigned int v7;  // ecx
    int v8;  // ecx
    unsigned short v9;  // di
    unsigned short v10;  // cx
    unsigned short v11;  // cx
    unsigned short v12;  // ax
    char *v13;  // esi
    unsigned int v14;  // edx
    int v0;  // [bp-0x14]
    int v1;  // [bp-0x10]
    int v2;  // [bp-0xc]
    int v3;  // [bp-0x8]
    unsigned short v4;  // [bp-0x2]

    v5 = mem_lock(g_msg_data, v0, v1, v2, v3);
    iter = g_4394d2 + v5;
    mem_unlock(g_msg_data);
    g_434e32 = g_4394d2;
    g_434e34 = g_4394d4;
    g_434e36 = g_4394d6;
    g_434e38 = g_4394d8;
    g_434e3a = g_4394da;
    if (iter != a0)
    {
        do
        {
            v8 = _INSERT(v7, 0, *iter);
            iter += 1;
            if ((unsigned short)v8 == 175)
                break;
            if ((unsigned short)v8 >= 32)
            {
                v9 = 0;
                switch ((char)v8)
                {
                case 60: case 61: case 63: case 64: case 65: case 66: case 70: case 71: case 72:
                    iter += 1;
                    break;
                case 67:
                    iter += 3;
                    break;
                case 68:
                    iter += 2;
                    break;
                case 69:
                    iter += 1;
                    break;
                case 97: case 98:
                    iter += 2;
                    break;
                case 114: case 115: case 119: case 120: case 123: case 124:
                    iter += 1;
                    break;
                case 128: case 131: case 132: case 135:
                    iter += 1;
                    break;
                case 160: case 164: case 165:
                    iter += 1;
                    break;
                case 162: case 167:
                    iter += 2;
                    break;
                case 176:
                    if (!v4)
                    {
                        g_434e36 = g_434e36 + 30;
                        g_434e34 = g_4394d4;
                        break;
                    }
                    break;
                case 177:
                    g_434e34 = 0;
                    if (!v4)
                    {
                        g_434e36 = g_434e36 + 30;
                        break;
                    }
                    break;
                case 180:
                    v10 = *iter;
                    iter += 1;
                    v8 = (v10 < 8 ? _INSERT(CONCAT(v10, 0), 0, v10 + 228) : _INSERT(CONCAT(v10, 0), 0, 229));
                    g_434e38 = v8;
                    break;
                case 181:
                    v11 = *iter;
                    iter += 1;
                    v8 = (v11 < 8 ? _INSERT(CONCAT(v11, 0), 0, v11 + 228) : _INSERT(CONCAT(v11, 0), 0, 229));
                    g_434e3a = v8;
                    break;
                case 182:
                    *(unsigned short *)&v8 = *iter;
                    iter += 1;
                    break;
                case 183:
                    *(unsigned short *)&v8 = *iter;
                    iter += 1;
                    break;
                case 185: case 186:
                    v12 = *iter;
                    iter += 1;
                    if ((unsigned short)v8 == 185)
                    {
                        g_434e34 = v12 * 8;
                        break;
                    }
                    else
                    {
                        v13 = iter + 1;
                        g_434e36 = v12 + *iter * 0x100;
                        iter = v13;
                        break;
                    }
                case 188: case 207: case 243: case 245: case 246: case 247: case 248:
                    iter += 1;
                    break;
                case 189: case 190: case 191: case 192:
                    iter += 3;
                    break;
                case 193: case 194: case 195:
                    iter += 3;
                    break;
                case 196:
                    iter += 6;
                    break;
                case 197: case 198:
                    iter += 9;
                    break;
                case 200: case 204: case 206:
                    iter += 2;
                    break;
                case 209: case 210: case 211: case 212: case 213: case 214:
                    *(unsigned short *)&v8 = g_434b52[(unsigned short)v8];
                    if ((unsigned short)v8 == 0xffff)
                        goto LABEL_413b88;
                    else
                        goto LABEL_413b84;
                case 216: case 217: case 218: case 219: case 220: case 221:
                    *(unsigned short *)&v8 = g_434b50[(unsigned short)v8];
                    if ((unsigned short)v8 == 0xffff)
                        goto LABEL_413b88;
                    else
                        goto LABEL_413b84;
                case 223: case 224: case 225: case 226: case 227: case 228:
                    *(unsigned short *)&v8 = g_434b4e[(unsigned short)v8];
                    if ((unsigned short)v8 == 0xffff)
                        goto LABEL_413b88;
                    else
                        goto LABEL_413b84;
                case 230: case 231: case 232: case 233: case 234: case 235:
                    *(unsigned short *)&v8 = g_434b4c[(unsigned short)v8];
                    if ((unsigned short)v8 == 0xffff)
                        goto LABEL_413b88;
                    else
                        goto LABEL_413b84;
                case 237: case 238: case 239: case 240: case 241: case 242:
                    *(unsigned short *)&v8 = g_434b4a[(unsigned short)v8];
                    if ((unsigned short)v8 == 0xffff)
                        goto LABEL_413b88;
                    else
                        goto LABEL_413b84;
                }
                goto LABEL_413b88;
            }
            else
            {
                iter += 1;
                v8 = _INSERT(CONCAT((unsigned short)v8 * 0x100, 0), 0, *(iter - 1) + (unsigned short)v8 * 0x100);
            }
LABEL_413b84:
            v9 = 1;
LABEL_413b88:
            if (v9)
            {
                v4 = 0;
                v15 = v14;
                if (g_434e34 >= 592)
                {
                    v16 = 0;
                    v15 = v14;
                    if (g_434e34 < 616)
                    {
                        v17 = &g_kinsoku;
                        do
                        {
                            v15 = v17[1];
                            if (*v17 * 0x100 + v15 == (unsigned short)v8)
                                v16 = 1;
                            v17 += 2;
                        } while (v17 < &g_427a42);
                    }
                    if (!v16)
                    {
                        v4 = 1;
                        g_434e36 = g_434e36 + 30;
                        g_434e34 = g_4394d4;
                    }
                }
                if ((unsigned short)v8)
                {
                    if ((unsigned short)v8 == 0x1fff)
                        *(unsigned short *)&v8 = 0;
                    v19 = _INSERT(v18, 0, g_434e3a);
                    v20 = _INSERT(v15, 0, g_434e38);
                    v21 = _INSERT(v19, 0, g_434e34);
                    v22 = _INSERT(v8, 0, g_434e36);
                    text_draw_glyph(v21, v22, v8, v20, v19);
                }
                g_434e34 = g_434e34 + 24;
                if (g_434e34 >= 616)
                {
                    v4 = 1;
                    g_434e36 = g_434e36 + 30;
                    g_434e34 = g_4394d4;
                }
            }
        } while (iter != a0);
    }
    InvalidateRect(g_hwnd, NULL, 0);
    return;
}
