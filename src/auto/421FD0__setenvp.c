/* _setenvp @ 0x421FD0 -- MSVC 4.2 CRT (stdenvp.c): build _environ array from _aenvptr skipping '=' entries */
typedef struct st_421fd0_0 {
    char field_0;
} st_421fd0_0;

typedef struct st_421fd0_1 {
    void* field_0;
} st_421fd0_1;

extern st_421fd0_1 *g_42e584;
extern st_421fd0_0 *g_42e5b0;

unsigned int _setenvp(void)
{
    char *v2;  // edx
    unsigned int v3;  // esi
    void* v12;  // eax
    unsigned int v13;  // ecx
    char *v14;  // edi
    char *v15;  // edi
    unsigned int v16;  // ecx
    void* iter;  // edi
    unsigned int v18;  // ecx
    void* node;  // edi
    unsigned int v20;  // ecx
    unsigned int v21;  // eax
    unsigned int v4;  // ecx
    char *v5;  // edi
    char *v6;  // edi
    void* *iter1;  // ebx
    char *v8;  // ebp
    int v9;  // ecx
    char *v10;  // edi
    char *v11;  // edi
    int v0;  // [bp-0x4]

    v2 = g_42e5b0;
    v3 = 0;
    if (*(char *)g_42e5b0)
    {
        do
        {
            if (*v2 != 61)
                v3 += 1;
            v4 = 0xffffffff;
            v5 = v2;
            do
            {
                v6 = v5;
                if (!v4)
                    break;
                v4 -= 1;
                v5 = v6 + 1;
            } while (*v6);
            v2 = &v2[~v4];
        } while (*v2);
    }
    g_42e584 = malloc(v3 * 4 + 4);
    iter1 = g_42e584;
    if (!g_42e584)
        _amsg_exit(9);
    v8 = g_42e5b0;
    if (*(char *)g_42e5b0)
    {
        do
        {
            v9 = -0x1;
            v10 = v8;
            do
            {
                v11 = v10;
                if (!v9)
                    break;
                v9 -= 1;
                v10 = v11 + 1;
            } while (*v11);
            v0 = ~v9;
            if (*v8 != 61)
            {
                v12 = malloc(v0);
                *iter1 = v12;
                if (!v12)
                    _amsg_exit(9);
                v13 = 0xffffffff;
                v14 = v8;
                do
                {
                    v15 = v14;
                    if (!v13)
                        break;
                    v13 -= 1;
                    v14 = v15 + 1;
                } while (*v15);
                v16 = ~v13;
                iter = &v14[-1 * v16];
                v18 = v16 >> 2;
                node = *iter1;
                for (iter1 += 1; v18; iter += 4)
                {
                    v18 -= 1;
                    *(int *)node = *(int *)iter;
                    node += 4;
                }
                for (v20 = v16 & 3; v20; iter += 1)
                {
                    v20 -= 1;
                    *(char *)node = *(char *)iter;
                    node += 1;
                }
            }
            v8 = &v8[v0];
        } while (*v8);
    }
    v21 = free(g_42e5b0);
    g_42e5b0 = 0;
    *iter1 = NULL;
    return v21;
}
