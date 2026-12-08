/* str_format_str @ 0x41E120 -- emit width-padded %s string argument with kana conversion for str_format */
extern unsigned short g_fmt_kana_mode;
extern char g_hira_table;
extern char g_kata_table;
extern unsigned short g_42f428;

void str_format_str(unsigned int a0, char *a1, unsigned int a2, unsigned short a3)
{
    char *iter;  // esi
    unsigned int v2;  // eax
    unsigned short v3;  // dx
    unsigned int i;  // edi
    unsigned int v5;  // ecx
    unsigned short v6;  // dx
    unsigned int v7;  // edx
    unsigned short v0;  // [bp-0x2]

    v0 = g_42f428;
    iter = a1;
    v2 = str_format_len(iter);
    if (!(a3 & 2))
    {
        v3 = v2;
        i = a2;
        v5 = a0;
        if ((short)v2 < (int)i)
        {
            do
            {
                v3 += 1;
                *(char *)(g_42f428 + v5) = 32;
                g_42f428 = g_42f428 + 1;
            } while (v3 < (int)i);
        }
    }
    else
    {
        v5 = a0;
        i = a2;
    }
    while (1)
    {
        v6 = *iter;
        iter += 1;
        if (!v6)
            break;
        if ((short)v6 < 128)
        {
            *(char *)(g_42f428 + v5) = v6;
            g_42f428 = g_42f428 + 1;
        }
        else if ((short)v6 < 160 || (short)v6 > 223)
        {
            iter += 1;
            *(char *)(g_42f428 + v5) = v6;
            g_42f428 = g_42f428 + 1;
            *(char *)(g_42f428 + v5) = *(iter - 1);
            g_42f428 = g_42f428 + 1;
        }
        else if (!g_fmt_kana_mode)
        {
            *(char *)(g_42f428 + v5) = v6;
            g_42f428 = g_42f428 + 1;
        }
        else
        {
            v7 = (short)(v6 * 2 - 320);
            *(short *)(g_42f428 + v5) = (g_fmt_kana_mode == 1 ? *(short *)&(&g_kata_table)[v7] : *(short *)&(&g_hira_table)[v7]);
            g_42f428 = g_42f428 + 2;
        }
        if ((int)i <= 0)
            continue;
        if (g_42f428 - v0 >= (int)i)
            break;
    }
    if (a3 & 2 && (short)v2 < (int)i)
    {
        do
        {
            *(unsigned short *)&v2 = (unsigned short)v2 + 1;
            *(char *)(g_42f428 + v5) = 32;
            g_42f428 = g_42f428 + 1;
        } while ((short)v2 < (int)i);
    }
    return;
}
