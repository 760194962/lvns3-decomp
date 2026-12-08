/* sub_41fc10 @ 0x41FC10 */
extern unsigned int g_42acf8[];

unsigned int sub_41fc10(unsigned short *a0, unsigned int idx)
{
    unsigned short *iter;  // edx
    int v1;  // ecx
    char *v2;  // edi
    unsigned int v3;  // eax

    iter = a0;
    v1 = 0;
    do
    {
        v2 = g_42acf8[idx] + v1;
        v3 = *v2 * 0x100 + v2[1];
        if (v3 == 258)
            v3 = 0xffff;
        *iter = v3;
        iter += 1;
        v1 += 2;
    } while (v1 < 12);
    return v3;
}
