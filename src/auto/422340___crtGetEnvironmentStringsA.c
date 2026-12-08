/* __crtGetEnvironmentStringsA @ 0x422340 -- MSVC 4.2 CRT (a_env.c): fetch environment block via GetEnvironmentStringsW/A */
extern unsigned int g_42e668;

void* __crtGetEnvironmentStringsA(void)
{
    void* v2;  // ebx
    unsigned short *v3;  // edi
    void* iter;  // edi
    unsigned int v13;  // ecx
    unsigned short *node;  // esi
    int v5;  // esi
    int v6;  // ebp
    void* v7;  // ebx
    void* iter1;  // ebp
    unsigned int v9;  // ebp
    unsigned int v10;  // ecx
    void* iter2;  // esi
    void* v0;  // [bp-0x4]

    v2 = NULL;
    v3 = NULL;
    if (!g_42e668)
    {
        v3 = GetEnvironmentStringsW();
        if (v3)
        {
            g_42e668 = 1;
        }
        else
        {
            v2 = GetEnvironmentStrings();
            if (!v2)
                return NULL;
            g_42e668 = 2;
        }
    }
    if (g_42e668 == 1)
    {
        if (!v3)
        {
            v3 = GetEnvironmentStringsW();
            if (!v3)
                return NULL;
        }
        node = v3;
        if (*v3)
        {
            while (1)
            {
                node += 1;
                if (*node)
                    continue;
                node += 1;
                if (!*node)
                    break;
            }
        }
        v5 = ((int)(node - v3) >> 1) + 1;
        v6 = WideCharToMultiByte(0, 0, v3, v5, NULL, 0, NULL, NULL);
        if (v6)
        {
            v7 = malloc(v6);
            if (v7)
            {
                if (!WideCharToMultiByte(0, 0, v3, v5, v7, v6, NULL, NULL))
                {
                    free(v7);
                    v7 = NULL;
                }
                FreeEnvironmentStringsW(v3);
                return v7;
            }
        }
        FreeEnvironmentStringsW(v3);
        return NULL;
    }
    else if (g_42e668 == 2)
    {
        if (!v2)
        {
            v2 = GetEnvironmentStrings();
            if (!v2)
                return NULL;
        }
        iter1 = v2;
        if (*(char *)v2)
        {
            while (1)
            {
                iter1 += 1;
                if (*(char *)iter1)
                    continue;
                iter1 += 1;
                if (!*(char *)iter1)
                    break;
            }
        }
        v9 = iter1 - v2 + 1;
        v0 = malloc(v9);
        if (!v0)
        {
            FreeEnvironmentStringsA(v2);
            return NULL;
        }
        v10 = v9 >> 2;
        iter2 = v2;
        for (iter = v0; v10; iter2 += 4)
        {
            v10 -= 1;
            *(int *)iter = *(int *)iter2;
            iter += 4;
        }
        for (v13 = v9 & 3; v13; iter2 += 1)
        {
            v13 -= 1;
            *(char *)iter = *(char *)iter2;
            iter += 1;
        }
        FreeEnvironmentStringsA(v2);
        return v0;
    }
    else
    {
        return NULL;
    }
}
