/* sub_4067b0 @ 0x4067B0 */
extern char g_425b80[];
extern char g_425b82[];
extern char g_425b84[];

void sub_4067b0(char *ptr, short a1)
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
