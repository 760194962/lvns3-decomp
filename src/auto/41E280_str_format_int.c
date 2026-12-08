/* str_format_int @ 0x41E280 -- emit formatted integer digits from g_fmt_digits with padding and ASCII or fullwidth digits */
extern unsigned short g_429b80[];
extern unsigned short g_429ba0;
extern char g_42a510;
extern char g_fmt_digits;
extern short g_42f428;

void* str_format_int(unsigned int a0, unsigned short a1, void* i, unsigned short a3)
{
    unsigned int v1;  // edx
    short v2;  // di
    unsigned short v11;  // di
    unsigned int idx;  // eax
    unsigned int v13;  // cc_op
    unsigned int v14;  // cc_dep1
    unsigned int v15;  // cc_dep2
    unsigned int v16;  // cc_ndep
    unsigned int v17;  // 4117
    unsigned int v18;  // 4103
    unsigned int v20;  // 4110
    short v3;  // dx
    void* v21;  // edi
    unsigned short v22;  // bx
    void* v23;  // eax
    void* v24;  // eax
    void* v4;  // eax
    unsigned int v5;  // 4141
    unsigned short v6;  // ax
    unsigned short v7;  // di
    unsigned int v8;  // esi
    unsigned short v9;  // bx
    unsigned int v10;  // ebx
    unsigned short v0;  // [bp-0x4]

    *(unsigned short *)&v1 = a1;
    if (i != 0xffffffff && (short)v1 > i)
    {
        if ((char)a3 & 1)
        {
            v2 = 0;
            if (i <= NULL)
                return (short)v1;
            do
            {
                v2 += 1;
                *(unsigned short *)(g_42f428 + a0) = g_429ba0;
                g_42f428 = g_42f428 + 2;
            } while (v2 < i);
            return v2;
        }
        else
        {
            v3 = 0;
            if (i <= NULL)
                return (short)v1;
            do
            {
                v4 = g_42f428;
                v3 += 1;
                *((char *)v4 + a0) = 45;
                g_42f428 = g_42f428 + 1;
            } while (v3 < i);
            return v4;
        }
    }
    v0 = a3 & 2;
    if (!(a3 & 2))
    {
        v5 = _ccall(5, a3 & 8, 1, 0);
        v6 = (unsigned short)-(v5 & 1) & 0x11;
        if ((char)a3 & 1)
        {
            v7 = v1;
            if ((short)v1 >= i)
                goto LABEL_41e3af;
            v8 = a0;
            do
            {
                v7 += 1;
                *(unsigned short *)(g_42f428 + v8) = g_429b80[v6];
                g_42f428 = g_42f428 + 2;
            } while (v7 < i);
        }
        else
        {
            v9 = v1;
            v8 = a0;
            if ((short)v1 < i)
            {
                do
                {
                    v9 += 1;
                    *(char *)(g_42f428 + v8) = *&(&g_42a510)[v6];
                    g_42f428 = g_42f428 + 1;
                } while (v9 < i);
            }
        }
    }
    else
    {
LABEL_41e3af:
        v8 = a0;
    }
    v10 = v1 - 1;
    if ((short)v10 >= 0)
    {
        v11 = a3 & 1;
        do
        {
            idx = *&(&g_fmt_digits)[v10];
            if (v11)
            {
                *(unsigned short *)(g_42f428 + v8) = g_429b80[idx];
                g_42f428 = g_42f428 + 2;
                v13 = 2;
                v14 = g_42f428;
                v15 = 2;
                v16 = 0;
            }
            else
            {
                *(char *)(g_42f428 + v8) = *(char *)(idx + 4367632);
                g_42f428 = g_42f428 + 1;
                v17 = _ccall(14, v11, 0, 0);
                v16 = v17;
                v13 = 0x11;
                v14 = g_42f428 + 1;
                v15 = 0;
            }
            v18 = _ccall(v13, v14, v15, v16);
            v20 = _ccall(8, 20, (unsigned short)v10 - 1, 0, v18);
            *(unsigned short *)&v10 = (unsigned short)v10 - 1;
        } while (!(v20 & 1));
    }
    if (!v0)
        return v24;
    v21 = (short)v1;
    v22 = v1;
    if (i > v21)
    {
        do
        {
            v22 += 1;
            *(char *)(g_42f428 + v8) = 32;
            g_42f428 = g_42f428 + 1;
        } while (v22 < i);
    }
    if (!((char)a3 & 1) || i <= v21)
        return v23;
    do
    {
        v23 = g_42f428;
        *(unsigned short *)&v1 = (unsigned short)v1 + 1;
        *((char *)v23 + v8) = 32;
        g_42f428 = g_42f428 + 1;
    } while ((short)v1 < i);
    return v23;
}
