/* __sbh_alloc_block @ 0x423140 -- MSVC 4.2 CRT SBH (sbheap.c): allocate paragraphs from existing SBH pages, commit more, or add region */
typedef struct st_423140_1 {
    struct st_423140_1 *field_0;
    char padding_4[4];
    int field_8;
    int field_c;
    char padding_10[2048];
    unsigned int field_810;
} st_423140_1;

typedef struct st_423140_0 {
    struct st_423140_0 *field_0;
    char padding_4[4];
    int field_8;
    char padding_c[4];
    char field_10;
    char padding_11[2047];
    unsigned int field_810;
} st_423140_0;

typedef struct st_422de0_2 {
    struct st_422de0_2 *field_0;
    struct st_422de0_3 *field_4;
    unsigned int field_8;
    unsigned int field_c;
    char field_10;
    char padding_11[1023];
    char field_410;
    char padding_411[1023];
    struct st_422de0_1 *field_810;
} st_422de0_2;

typedef struct ustruct_11 {
    void* field_0;
    void* field_4;
    unsigned int field_8;
    unsigned int field_c;
    char field_10;
    char padding_11[1023];
    char field_410;
    char padding_411[1023];
    void* field_810;
} ustruct_11;

typedef struct st_422de0_0 {
    char padding_0[240];
    char field_f0;
} st_422de0_0;

typedef struct st_422de0_1 {
    struct st_422de0_0 *field_0;
    unsigned int field_4;
    char field_8;
    char padding_9[239];
    char field_f8;
} st_422de0_1;

typedef struct st_422de0_3 {
    struct st_422de0_2 *field_0;
} st_422de0_3;

typedef struct st_423140_2 {
    unsigned int field_0;
    unsigned int field_4;
    char field_8;
} st_423140_2;

extern char g_400000;
extern ustruct_11 g_42eb60;
extern st_423140_0 *g_42f374;

unsigned int __sbh_alloc_block(unsigned int a0)
{
    st_423140_0 *v0;  // edi
    st_423140_0 *v1;  // edi
    st_423140_1 *v10;  // esi
    st_422de0_2 *v11;  // eax
    st_423140_2 *v12;  // edx
    unsigned int v13;  // edx
    unsigned int v14;  // ecx
    unsigned int node;  // edi
    unsigned int v16;  // ebp
    void* v17;  // eax
    unsigned int i;  // ecx
    void* iter;  // ebp
    int v2;  // esi
    char *v20;  // edx
    unsigned int v21;  // ecx
    st_423140_2 *v22;  // eax
    unsigned int v3;  // ebp
    unsigned int v4;  // eax
    unsigned int v5;  // eax
    unsigned int v6;  // ebp
    int v7;  // esi
    unsigned int v8;  // eax
    unsigned int v9;  // eax

    v0 = g_42f374;
    do
    {
        v1 = v0;
        if (v1->field_810)
        {
            v2 = v1->field_8;
            if (v2 < 0x400)
            {
                v3 = v2 * 0x1000;
                do
                {
                    v4 = (&v1->field_10)[v2];
                    if (v4 >= a0 && (&v1->field_10)[v2] != 0xff && v1->padding_11[0x3ff + v2] > a0)
                    {
                        v5 = __sbh_alloc_block_from_page(v1->field_810 + v3, v4, a0);
                        if (v5)
                        {
                            g_42f374 = v1;
                            (&v1->field_10)[v2] = (&v1->field_10)[v2] - (char)a0;
                            v1->field_8 = v2;
                            return v5;
                        }
                        v1->padding_11[0x3ff + v2] = a0;
                    }
                    v3 += 0x1000;
                    v2 += 1;
                } while ((int)v3 < &g_400000);
            }
            v6 = 0;
            v7 = 0;
            if (v1->field_8 > 0)
            {
                do
                {
                    v8 = (&v1->field_10)[v7];
                    if (v8 >= a0 && (&v1->field_10)[v7] != 0xff && v1->padding_11[0x3ff + v7] > a0)
                    {
                        v9 = __sbh_alloc_block_from_page(v1->field_810 + v6, v8, a0);
                        if (v9)
                        {
                            g_42f374 = v1;
                            (&v1->field_10)[v7] = (&v1->field_10)[v7] - (char)a0;
                            v1->field_8 = v7;
                            return v9;
                        }
                        v1->padding_11[0x3ff + v7] = a0;
                    }
                    v6 += 0x1000;
                    v7 += 1;
                } while (v1->field_8 > v7);
            }
        }
        v0 = v1->field_0;
    } while (g_42f374 != v1->field_0);
    v10 = &g_42eb60.field_0;
    while (!v10->field_810 || v10->field_c == 0xffffffff)
    {
        if (v10->field_0 == &g_42eb60.field_0)
        {
            v11 = __sbh_new_region();
            if (!v11)
                return 0;
            v12 = v11->field_810;
            v12->field_8 = a0;
            g_42f374 = v11;
            v12->field_0 = &(&v12->field_8)[a0];
            v12->field_4 = 240 - a0;
            v11->field_10 = v11->field_10 - (char)a0;
            return (char *)&v11->field_810[1].field_4 + 3;
        }
    }
    v13 = v10->field_c;
    v14 = v13 + 16;
    if ((int)v14 >= 0x400)
        v14 = 0x400;
    node = v13 + 1;
    if ((int)v14 > (int)node)
    {
        do
        {
            if (v10->padding_10[node] != 0xff)
                break;
            node += 1;
        } while ((int)v14 > (int)node);
    }
    v16 = v13 * 0x1000;
    v17 = VirtualAlloc(v10->field_810 + v16, (node - v13) * 0x1000, MEM_COMMIT, PAGE_READWRITE);
    if (v17 != v16 + v10->field_810)
        return 0;
    i = v10->field_c;
    iter = i * 0x1000 + v10->field_810;
    if ((int)i < (int)node)
    {
        do
        {
            i += 1;
            *(void* *)iter = iter + 8;
            iter += 0x1000;
            v20 = (char *)v10 + i - 1;
            *(unsigned int *)((char *)iter - 0xffc) = 240;
            *((char *)iter - 3848) = 0xff;
            v20[16] = 240;
            v20[1040] = 241;
        } while ((int)i < (int)node);
    }
    g_42f374 = v10;
    if ((int)node < 0x400)
    {
        do
        {
            if (v10->padding_10[node] == 0xff)
                break;
            node += 1;
        } while ((int)node < 0x400);
    }
    v21 = v10->field_c;
    v10->field_c = 0xffffffff;
    if ((int)node < 0x400)
        v10->field_c = node;
    v22 = v10->field_810 + v21 * 0x1000;
    v22->field_8 = a0;
    v10->field_8 = v21;
    v10->padding_10[v21] = v10->padding_10[v21] - (char)a0;
    v22->field_0 = &(&v22->field_8)[a0];
    v22->field_4 = v22->field_4 - a0;
    return v10->field_810 + v21 * 0x1000 + 0x100;
}
