/* sub_421af0 @ 0x421AF0 */
int sub_421af0(void)
{
    char *v2;  // ecx
    unsigned int v3;  // eax
    unsigned int i;  // eax
    unsigned int v0;  // [bp+0x0]
    unsigned int v1;  // [bp+0x4]

    v2 = &v1;
    if (v3 >= 0x1000)
    {
        do
        {
            v2 -= 0x1000;
            i -= 0x1000;
        } while (i >= 0x1000);
    }
    *(unsigned int *)(&v2[-1 * i] - 4) = v0;
    return v0;
}
