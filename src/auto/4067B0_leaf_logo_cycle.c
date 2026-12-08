/* leaf_logo_cycle @ 0x4067B0 -- palette step of the logo colour cycle (table 0x425B80) */
extern char g_425b80[];
extern char g_425b82[];
extern char g_425b84[];

void leaf_logo_cycle(char *ptr, short a1)
{
    int v0;  // eax
    unsigned int index;  // eax
    unsigned int idx;  // ecx

    if (a1 < 0)
    {
        memset(ptr, -0x1, 3);
        return;
    }
    v0 = (short)(a1 / 5);
    if (v0 >= 5)
        return;
    index = v0 * 3;
    idx = index * 2;
    *ptr = *ptr + g_425b80[2 * index];
    ptr[1] = ptr[1] + g_425b82[idx];
    ptr[2] = ptr[2] + g_425b84[idx];
    return;
}
