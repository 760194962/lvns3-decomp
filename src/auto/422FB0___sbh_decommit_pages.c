/* __sbh_decommit_pages @ 0x422FB0 -- MSVC 4.2 CRT SBH (sbheap.c): decommit empty 4 KB SBH pages and release empty regions */
typedef struct st_422fb0_0 {
    char padding_0[4];
    struct st_422fb0_0 *field_4;
    char padding_8[4];
    int field_c;
    char field_10;
    char field_11;
    char field_12;
    char padding_13[1019];
    char field_40e;
    char field_40f;
    char padding_410[1024];
    unsigned int field_810;
} st_422fb0_0;

typedef struct ustruct_12 {
    void* field_0;
    void* field_4;
    char padding_8[4];
    int field_c;
    char field_10;
    char field_11;
    char field_12;
    char padding_13[1019];
    char field_40e;
    char field_40f;
    char padding_410[1024];
    void* field_810;
} ustruct_12;

extern st_422fb0_0 *g_42eb64;
extern unsigned int g_42f378;

st_422fb0_0 * __sbh_decommit_pages(int iter)
{
    st_422fb0_0 *iter1;  // esi
    st_422fb0_0 *v2;  // eax
    ustruct_12 *v3;  // eax
    int v4;  // ebp
    char *node;  // ebx
    int i;  // edi
    int v7;  // edx
    char *v8;  // ecx
    unsigned int v0;  // [bp-0x4]

    iter1 = g_42eb64;
    while (1)
    {
        v3 = v2;
        if (iter1->field_810)
        {
            v4 = 0x3ff;
            node = &iter1->field_40f;
            v0 = 0;
            i = 0x3ff000;
            do
            {
                if (*node != 240 || !(iter = iter, VirtualFree(iter1->field_810 + i, 0x1000, MEM_DECOMMIT)))
                    continue;
                *node = 0xff;
                g_42f378 = g_42f378 - 1;
                if (iter1->field_c == -0x1 || v4 < iter1->field_c)
                    iter1->field_c = v4;
                v0 += 1;
                iter -= 1;
                if (iter == 1)
                    break;
                i -= 0x1000;
                v4 -= 1;
                node -= 1;
            } while (i >= 0);
            v3 = iter1;
            iter1 = iter1->field_4;
            if (v0)
            {
                iter = iter;
                if (v3->field_10 == 0xff)
                {
                    v7 = 1;
                    v8 = &v3->field_11;
                    do
                    {
                        if (*v8 != 0xff)
                            break;
                        v7 += 1;
                        v8 += 1;
                    } while (v7 < 0x400);
                    if (v7 == 0x400)
                    {
                        v3 = (unsigned int)__sbh_release_region(v3);
                        iter = iter;
                    }
                }
            }
        }
        if (iter1 == g_42eb64)
        {
            return v3;
        }
        else if (iter <= 0)
        {
            return v3;
        }
    }
}
