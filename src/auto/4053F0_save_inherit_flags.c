/* save_inherit_flags @ 0x4053F0 -- copy cleared/persistent vars (0x50..0xD1, zeroing 0x00..0x4F) and 512-byte seen flags from loaded snapshot to active state */
extern void g_vars;
extern unsigned int g_seen_flags;
extern void g_439400;
extern unsigned int g_4394de;

void save_inherit_flags(void)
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
    for (iter = &g_vars; v1; i += 4)
    {
        v1 -= 1;
        *(int *)iter = *(int *)i;
        iter += 4;
    }
    *(short *)iter = *(short *)i;
    node = &g_vars;
    for (v5 = 20; v5; node += 4)
    {
        v5 -= 1;
        *(unsigned int *)node = 0;
    }
    k = &g_4394de;
    iter1 = &g_seen_flags;
    for (v8 = 128; v8; k += 1)
    {
        v8 -= 1;
        *iter1 = *k;
        iter1 += 1;
    }
    return;
}
