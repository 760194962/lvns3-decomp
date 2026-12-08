/* __sbh_new_region @ 0x422DE0 -- MSVC 4.2 CRT SBH (sbheap.c): reserve 4 MB region via VirtualAlloc, commit initial 16 pages */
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

extern char g_400000;
extern struct_g_42eb60 g_42eb60;
extern st_422de0_3 *g_42eb64;
extern unsigned int g_42f370;
extern HANDLE g_43fdb0;

st_422de0_2 * __sbh_new_region(void)
{
    st_422de0_2 *v1;  // esi
    st_422de0_1 *iter;  // ebx
    int v3;  // ebp
    st_422de0_2 *v4;  // edi
    unsigned int v5;  // ecx
    st_422de0_1 *node;  // edi

    if (!g_42f370)
    {
        v1 = &g_42eb60.field_0;
    }
    else
    {
        v1 = HeapAlloc(g_43fdb0, HEAP_NONE, 0x814);
        if (!v1)
            return NULL;
    }
    iter = VirtualAlloc(NULL, &g_400000, MEM_RESERVE, PAGE_READWRITE);
    if (iter)
    {
        if (VirtualAlloc(iter, 0x10000, MEM_COMMIT, PAGE_READWRITE))
        {
            if (v1 == &g_42eb60.field_0)
            {
                if (!g_42eb60.field_0)
                    g_42eb60.field_0 = &g_42eb60.field_0;
                if (!g_42eb64)
                    g_42eb64 = &g_42eb60.field_0;
            }
            else
            {
                v1->field_0 = &g_42eb60.field_0;
                v1->field_4 = g_42eb64;
                g_42eb64 = v1;
                *(st_422de0_2 **)v1->field_4 = v1;
            }
            v3 = 0;
            v1->field_810 = iter;
            v1->field_8 = 0;
            v1->field_c = 16;
            do
            {
                v4 = (char *)v1 + v3;
                if (v3 < 16)
                    v4->field_10 = 240;
                else
                    v4->field_10 = 0xff;
                v3 += 1;
                v4->field_410 = 241;
            } while (v3 < 0x400);
            v5 = 0x4000;
            for (node = iter; v5; node = &node->field_4)
            {
                v5 -= 1;
                node->field_0 = NULL;
            }
            if (&v1->field_810[263].padding_9[40] <= iter)
                return v1;
            do
            {
                iter->field_0 = &iter->field_8;
                iter->field_4 = 240;
                iter->field_f8 = 0xff;
                iter = &iter[16].padding_9[103];
            } while (&v1->field_810[263].padding_9[40] > iter);
            return v1;
        }
        VirtualFree(iter, NULL, MEM_RELEASE);
    }
    if (v1 != &g_42eb60.field_0)
        HeapFree(g_43fdb0, HEAP_NONE, v1);
    return NULL;
}
