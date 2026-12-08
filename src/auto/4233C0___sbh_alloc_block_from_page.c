/* __sbh_alloc_block_from_page @ 0x4233C0 -- MSVC 4.2 CRT SBH (sbheap.c): find contiguous free run in a single 4 KB SBH page alloc_map */
typedef struct st_4233c0_0 {
    char *field_0;
    unsigned int field_4;
    char field_8;
    char field_9;
    char field_a;
    char field_b;
    char padding_c[236];
    char field_f8;
    char field_f9;
} st_4233c0_0;

unsigned int __sbh_alloc_block_from_page(st_4233c0_0 *a0, unsigned int a1, unsigned int a2)
{
    char *v0;  // edi
    char *v1;  // ecx
    char *v10;  // esi
    char *iter;  // ebp
    unsigned int iter1;  // esi
    char *v4;  // ecx
    unsigned int v5;  // ebx
    char *v6;  // esi
    char *node;  // ebp
    char *v8;  // ecx
    unsigned int v9;  // ebx

    v0 = a0->field_0;
    if (a2 <= a0->field_4)
    {
        *v0 = a2;
        if (&v0[a2] < &a0->field_f8)
        {
            a0->field_0 = &a0->field_0[a2];
            a0->field_4 = a0->field_4 - a2;
        }
        else
        {
            a0->field_4 = 0;
            a0->field_0 = &a0->field_8;
        }
        return 0x10 * v0 + -0x10 * a0 + (char *)a0 + 128;
    }
    else
    {
        v1 = &v0[a0->field_4];
        iter = v0;
        if (*v1)
            iter = v1;
        iter1 = a1;
        if (&iter[a2] < &a0->field_f8)
        {
            do
            {
                if (!*iter)
                {
                    v4 = iter + 1;
                    v5 = 1;
                    if (!*v4)
                    {
                        do
                        {
                            v4 += 1;
                            v5 += 1;
                        } while (!*v4);
                    }
                    if (v5 >= a2)
                    {
                        v6 = &iter[a2];
                        if (v6 < &a0->field_f8)
                        {
                            a0->field_0 = v6;
                            a0->field_4 = v5 - a2;
                        }
                        else
                        {
                            a0->field_4 = 0;
                            a0->field_0 = &a0->field_8;
                        }
                        *iter = a2;
                        return 0x10 * iter + -0x10 * a0 + (char *)a0 + 128;
                    }
                    else if (v0 == iter)
                    {
                        iter = v4;
                        a0->field_4 = v5;
                    }
                    else
                    {
                        iter1 -= v5;
                        if (a2 > iter1)
                            return 0;
                        iter = v4;
                    }
                }
                else
                {
                    iter = &iter[*iter];
                }
            } while (&iter[a2] < &a0->field_f8);
        }
        node = &a0->field_8;
        if (v0 <= &a0->field_8)
            return 0;
        while (1)
        {
            if (&node[a2] > &a0->padding_c[235])
                return 0;
            if (!*node)
            {
                v8 = node + 1;
                v9 = 1;
                if (!*v8)
                {
                    do
                    {
                        v8 += 1;
                        v9 += 1;
                    } while (!*v8);
                }
                if (v9 >= a2)
                    break;
                iter1 -= v9;
                if (a2 > iter1)
                    return 0;
                node = v8;
            }
            else
            {
                node = &node[*node];
            }
            if (v0 <= node)
                return 0;
        }
        v10 = &node[a2];
        if (v10 < &a0->field_f8)
        {
            a0->field_0 = v10;
            a0->field_4 = v9 - a2;
        }
        else
        {
            a0->field_4 = 0;
            a0->field_0 = &a0->field_8;
        }
        *node = a2;
        return 0x10 * node + -0x10 * a0 + (char *)a0 + 128;
    }
}
