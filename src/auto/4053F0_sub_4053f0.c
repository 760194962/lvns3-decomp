/* sub_4053f0 @ 0x4053F0 */
extern void g_434d60;
extern unsigned int g_434e3e;
extern void g_439400;
extern unsigned int g_4394de;

void sub_4053f0(void)
{
    unsigned int v1;  // ecx
    void* i;  // esi
    void* iter;  // edi
    void* node;  // edi
    unsigned int v5;  // ecx
    unsigned int *k;  // esi
    unsigned int *iter1;  // edi
    unsigned int v8;  // ecx

    v1 = 52;
    i = &g_439400;
    for (iter = &g_434d60; v1; i += 4)
    {
        v1 -= 1;
        *(int *)iter = *(int *)i;
        iter += 4;
    }
    *(short *)iter = *(short *)i;
    node = &g_434d60;
    for (v5 = 20; v5; node += 4)
    {
        v5 -= 1;
        *(unsigned int *)node = 0;
    }
    k = &g_4394de;
    iter1 = &g_434e3e;
    for (v8 = 128; v8; k += 1)
    {
        v8 -= 1;
        *iter1 = *k;
        iter1 += 1;
    }
    return;
}
