/* backlog_draw_msg @ 0x413E00 -- render a historical message instantly without executing media codes */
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

void backlog_draw_msg(unsigned short a0, unsigned short a1, char *a2, int a3, int a4)
{
    int v3;  // edi
    int v4;  // edi
    char *v13;  // ebx
    int v5;  // ecx
    char *iter;  // esi
    unsigned short v7;  // bx
    unsigned short v8;  // cx
    unsigned short v9;  // cx
    unsigned short v10;  // dx
    char *v11;  // esi
    unsigned short v12;  // ebp
    unsigned short v0;  // [bp-0x8]
    int v1;  // [bp-0x6]
    unsigned int v2;  // [bp-0x4]

    *(unsigned short *)&v1 = a0;
    v4 = _INSERT(v3, 0, a1);
    *(unsigned short *)&v5 = *a2;
    iter = a2 + 1;
    if ((unsigned short)v5 != 175)
    {
        do
        {
            if ((unsigned short)v5 >= 32)
            {
                v7 = 0;
                switch ((char)v5)
                {
                case 60: case 61: case 63: case 64: case 65: case 66: case 70: case 71: case 72:
                    iter += 1;
                    continue;
                case 67:
                    iter += 3;
                    continue;
                case 68:
                    iter += 2;
                    continue;
                case 69:
                    iter += 1;
                    continue;
                case 97: case 98:
                    iter += 2;
                    continue;
                case 114: case 115: case 119: case 120: case 123: case 124:
                    iter += 1;
                    continue;
                case 128: case 131: case 132: case 135:
                    iter += 1;
                    continue;
                case 160: case 164: case 165:
                    iter += 1;
                    continue;
                case 162: case 167:
                    iter += 2;
                    continue;
                case 176:
                    if (!v0)
                    {
                        *(unsigned short *)&v4 = (unsigned short)v4 + 30;
                        *(unsigned short *)&v1 = a0;
                        goto LABEL_414002;
                    }
                    continue;
                case 177:
                    *(unsigned short *)&v1 = 0;
                    if (!v0)
                    {
                        *(unsigned short *)&v4 = (unsigned short)v4 + 30;
                        goto LABEL_414002;
                    }
                    continue;
                case 180:
                    v8 = *iter;
                    iter += 1;
                    if (v8 < 8)
                    {
                        v5 = _INSERT(CONCAT(v8, 0), 0, v8 + 228);
                        *(unsigned short *)&a3 = v5;
                        goto LABEL_414002;
                    }
                    else
                    {
                        v5 = _INSERT(CONCAT(v8, 0), 0, 229);
                        *(unsigned short *)&a3 = v5;
                        goto LABEL_414002;
                    }
                case 181:
                    v9 = *iter;
                    iter += 1;
                    if (v9 < 8)
                    {
                        v5 = _INSERT(CONCAT(v9, 0), 0, v9 + 228);
                        *(unsigned short *)&a4 = v5;
                        goto LABEL_414002;
                    }
                    else
                    {
                        v5 = _INSERT(CONCAT(v9, 0), 0, 229);
                        *(unsigned short *)&a4 = v5;
                        goto LABEL_414002;
                    }
                case 182:
                    *(unsigned short *)&v5 = *iter;
                    iter += 1;
                    continue;
                case 183:
                    *(unsigned short *)&v5 = *iter;
                    iter += 1;
                    continue;
                case 185: case 186:
                    v10 = *iter;
                    iter += 1;
                    if ((unsigned short)v5 == 185)
                    {
                        a0 = v10 * 8;
                        *(unsigned short *)&v1 = a0;
                        goto LABEL_414002;
                    }
                    else
                    {
                        v11 = iter + 1;
                        *(unsigned short *)&v4 = v10 + *iter * 0x100;
                        iter = v11;
                        goto LABEL_414002;
                    }
                case 188: case 207: case 243: case 245: case 246: case 247: case 248:
                    iter += 1;
                    continue;
                case 189: case 190: case 191: case 192:
                    iter += 3;
                    continue;
                case 193: case 194: case 195:
                    iter += 3;
                    continue;
                case 196:
                    iter += 6;
                    continue;
                case 197: case 198:
                    iter += 9;
                    continue;
                case 200: case 204: case 206:
                    iter += 2;
                    continue;
                case 209: case 210: case 211: case 212: case 213: case 214:
                    *(unsigned short *)&v5 = g_434b52[(unsigned short)v5];
                    if ((unsigned short)v5 == 0xffff)
                        continue;
                    break;
                case 216: case 217: case 218: case 219: case 220: case 221:
                    *(unsigned short *)&v5 = g_434b50[(unsigned short)v5];
                    if ((unsigned short)v5 == 0xffff)
                        continue;
                    break;
                case 223: case 224: case 225: case 226: case 227: case 228:
                    *(unsigned short *)&v5 = g_434b4e[(unsigned short)v5];
                    if ((unsigned short)v5 == 0xffff)
                        continue;
                    break;
                case 230: case 231: case 232: case 233: case 234: case 235:
                    *(unsigned short *)&v5 = g_434b4c[(unsigned short)v5];
                    if ((unsigned short)v5 == 0xffff)
                        continue;
                    break;
                case 237: case 238: case 239: case 240: case 241: case 242:
                    *(unsigned short *)&v5 = g_434b4a[(unsigned short)v5];
                    if ((unsigned short)v5 == 0xffff)
                        continue;
                    break;
                default:
                    goto LABEL_414002;
                }
            }
            else
            {
                iter += 1;
                v5 = _INSERT(CONCAT((unsigned short)v5 * 0x100, 0), 0, (unsigned short)v5 * 0x100 + *(iter - 1));
            }
            v7 = 1;
LABEL_414002:
            v12 = 0;
            if (v7)
            {
                v0 = 0;
                if ((unsigned short)v1 >= 592)
                {
                    if ((unsigned short)v1 < 616)
                    {
                        v13 = &g_kinsoku;
                        v2 = (unsigned short)v5;
                        do
                        {
                            if (*v13 * 0x100 + v13[1] == v2)
                                v12 = 1;
                            v13 += 2;
                        } while (v13 < &g_427a42);
                    }
                    if (!v12)
                    {
                        v0 = 1;
                        *(unsigned short *)&v4 = (unsigned short)v4 + 30;
                        *(unsigned short *)&v1 = a0;
                    }
                }
                if ((unsigned short)v5)
                {
                    if ((unsigned short)v5 == 0x1fff)
                        *(unsigned short *)&v5 = 0;
                    text_draw_glyph(v1, v4, v5, a3, a4);
                }
                v1 = (unsigned short)v1 + 24;
                if ((unsigned short)v1 >= 616)
                {
                    v0 = 1;
                    v1 = a0;
                }
            }
            *(unsigned short *)&v5 = *iter;
            iter += 1;
            v4 = v3;
        } while ((unsigned short)v5 != 175);
    }
    InvalidateRect(g_hwnd, NULL, 0);
    return;
}
