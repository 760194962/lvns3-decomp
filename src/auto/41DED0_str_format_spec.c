/* str_format_spec @ 0x41DED0 -- parse % format specifier (c/s/d/x, width, -, 0, ! fullwidth, l) for str_format */
extern char g_fmt_digits;
extern void* g_42f424;
extern short g_42f428;
extern short g_42f42c;

void str_format_spec(int a0, unsigned int a1)
{
    unsigned int v1;  // esi
    unsigned int v2;  // esi
    unsigned int v11;  // ecx
    unsigned int v12;  // edx
    int v13;  // ebp
    unsigned short v14;  // cx
    int v16;  // ebp
    unsigned short v17;  // dx
    int v18;  // ebp
    int v3;  // edi
    short v4;  // ax
    short v5;  // ax
    unsigned int v6;  // 4146
    unsigned int v7;  // esi
    short v8;  // bx
    unsigned int v9;  // ebp
    int v10;  // ebp
    unsigned int v0;  // [bp-0x4]

    v2 = _INSERT(v1, 0, 0);
    v3 = -0x1;
    while (1)
    {
        while (1)
        {
            while (1)
            {
                while (1)
                {
                    v4 = *(char *)(g_42f42c + a1);
                    g_42f42c = g_42f42c + 1;
                    if (v4 > 96)
                        v4 -= 32;
                    if (v4 == 67)
                    {
                        *(char *)(g_42f428 + a0) = *(char *)g_42f424;
                        g_42f424 = g_42f424 + 4;
                        g_42f428 = g_42f428 + 1;
                        return;
                    }
                    if (v4 == 83)
                    {
                        str_format_str(a0, *(int *)g_42f424, v3, v2);
                        g_42f424 = g_42f424 + 4;
                        return;
                    }
                    if (v4 != 33)
                        break;
                    v2 |= 1;
                }
                if (v4 != 45)
                    break;
                v2 |= 2;
            }
            if (v4 != 76)
                break;
            v2 |= 4;
        }
        if (v4 >= 48 && v4 <= 57)
        {
            if (v4 == 48)
                v2 |= 8;
            v5 = *(char *)(g_42f42c + a1);
            g_42f42c = g_42f42c + 1;
            v3 = v4 - 48;
            if (v5 >= 48)
            {
                do
                {
                    if (v5 > 57)
                        break;
                    v3 = v5 + v3 * 10 - 48;
                    v5 = *(char *)(g_42f42c + a1);
                    g_42f42c = g_42f42c + 1;
                } while (v5 >= 48);
            }
            g_42f42c = g_42f42c - 1;
        }
        else if (v4 == 0x44 || v4 == 88)
        {
            break;
        }
    }
    v6 = _ccall(5, v4 - 0x44, 1, 0);
    v7 = v2 | 4;
    v8 = (unsigned short)(-(v6 & 1) & 0xffff & 0xfffffffa) + 16;
    if ((unsigned short)v7 & 4)
    {
        v10 = _INSERT(v9, 0, 0);
        v11 = *(int *)g_42f424;
        v0 = v8;
        while (1)
        {
            v12 = v11 / v0;
            v13 = _INSERT(v10, 0, (unsigned short)v10 + 1);
            *&(&g_fmt_digits)[v10] = (char)v11 - ((char)v12 * (char)v0 >> 0);
            if (!v12)
                break;
            v11 = v12;
            v10 = v13;
        }
        str_format_int(a0, v13, v3, v7);
        g_42f424 = g_42f424 + 4;
        return;
    }
    else
    {
        v14 = *(short *)g_42f424;
        v16 = _INSERT(v9, 0, 0);
        v0 = v8;
        while (1)
        {
            v17 = v14 / (int)v0;
            v18 = _INSERT(v16, 0, (unsigned short)v16 + 1);
            *&(&g_fmt_digits)[v16] = (char)v14 - ((char)v17 * (char)v0 >> 0);
            if (!v17)
                break;
            v14 = v17;
            v16 = v18;
        }
        str_format_int(a0, v18, v3, v7);
        g_42f424 = g_42f424 + 2;
        return;
    }
}
