/* crt_parse_cmdline @ 0x422160 -- MSVC 4.2 CRT static parse_cmdline (stdargv.c): tokenize Win32 command line (quotes, backslashes, MBCS) */
extern char g_42e671;

void crt_parse_cmdline(char *a0, char **a1, char *a2, unsigned int *a3, unsigned int *a4)
{
    char *node;  // esi
    char *iter;  // eax
    unsigned int v11;  // ebp
    char v12;  // dl
    char *v13;  // esi
    char i;  // dl
    char *iter1;  // esi
    char *v5;  // esi
    unsigned int v6;  // edi
    unsigned int v7;  // ebx
    unsigned int v8;  // ebp
    char *v9;  // edx
    unsigned int v10;  // ebp
    char **v0;  // [bp+0x8]

    node = a0;
    iter = a2;
    *a4 = 0;
    *a3 = 1;
    if (a1)
    {
        v0 = a1 + 1;
        *a1 = iter;
        a1 = v0;
    }
    if (*node != 0x22)
    {
        do
        {
            *a4 = *a4 + 1;
            if (iter)
            {
                *iter = *node;
                iter += 1;
            }
            i = *node;
            iter1 = node + 1;
            if (*&(&g_42e671)[*node] & 4)
            {
                *a4 = *a4 + 1;
                if (iter)
                {
                    *iter = *iter1;
                    iter += 1;
                    iter1 += 1;
                }
                else
                {
                    iter1 += 1;
                }
            }
            node = iter1;
            if (i == 32)
                break;
            if (!i)
                goto LABEL_4221d0;
        } while (i != 9);
        if (!i)
        {
LABEL_4221d0:
            node -= 1;
        }
        else if (iter)
        {
            *(iter - 1) = 0;
        }
    }
    else
    {
        node += 1;
        if (*node != 0x22)
        {
            do
            {
                if (!*node)
                    break;
                if (*&(&g_42e671)[*node] & 4)
                {
                    *a4 = *a4 + 1;
                    if (iter)
                    {
                        v5 = node + 1;
                        *iter = *node;
                        iter += 1;
                        node = v5;
                    }
                }
                *a4 = *a4 + 1;
                if (iter)
                {
                    *iter = *node;
                    iter += 1;
                }
                node += 1;
            } while (*node != 0x22);
        }
        *a4 = *a4 + 1;
        if (iter)
        {
            *iter = 0;
            iter += 1;
        }
        if (*node == 0x22)
            node += 1;
    }
    for (; *node; *a4 = *a4 + 1)
    {
        for (v6 = 0; *node == 32 || *node == 9; node += 1);
        if (!*node)
            break;
        if (a1)
        {
            v0 = a1 + 1;
            *a1 = iter;
            a1 = v0;
        }
        *a3 = *a3 + 1;
        while (1)
        {
            v7 = 1;
            v8 = 0;
            if (*node == 92)
            {
                do
                {
                    node += 1;
                    v8 += 1;
                } while (*node == 92);
            }
            if (*node == 0x22)
            {
                if (!(v8 & 1))
                {
                    if (v6 && !(v9 = node + 1, *v9 != 0x22))
                        node = v9;
                    else
                        v7 = 0;
                    v6 = -(-(v6 < 1));
                }
                v8 >>= 1;
            }
            v10 = v8 - 1;
            if (v8)
            {
                do
                {
                    v11 = v10;
                    if (iter)
                    {
                        *iter = 92;
                        iter += 1;
                    }
                    *a4 = *a4 + 1;
                    v10 = v11 - 1;
                } while (v11);
            }
            v12 = *node;
            if (!*node || !v6 && (v12 == 32 || v12 == 9))
                break;
            if (v7)
            {
                if (iter)
                {
                    v13 = node;
                    if (*&(&g_42e671)[v12] & 4)
                    {
                        *iter = v12;
                        v13 = node + 1;
                        iter += 1;
                        *a4 = *a4 + 1;
                    }
                    iter += 1;
                    node = v13 + 1;
                    *(iter - 1) = *v13;
                    *a4 = *a4 + 1;
                    continue;
                }
                else if (*&(&g_42e671)[v12] & 4)
                {
                    node += 1;
                    *a4 = *a4 + 1;
                    *a4 = *a4 + 1;
                }
                else
                {
                    *a4 = *a4 + 1;
                }
            }
            node += 1;
        }
        if (iter)
        {
            *iter = 0;
            iter += 1;
        }
    }
    if (a1)
        *a1 = NULL;
    *a3 = *a3 + 1;
    return;
}
