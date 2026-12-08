/* sub_410710 @ 0x410710 */
extern char g_43dcb0;
extern unsigned int g_43fda4;

unsigned int sub_410710(void)
{
    unsigned int v1;  // ecx
    int iter;  // ebx
    unsigned int v3;  // esi
    unsigned int v4;  // edi
    unsigned int j;  // eax
    unsigned int v6;  // eax

    v1 = g_43fda4;
    iter = 227;
    v3 = 0;
    do
    {
        (&g_43dcb0)[iter] = (&g_43dcb0)[iter] - ((&g_43dcb0)[iter % 227] + (char)iter);
        iter += 1;
    } while ((unsigned int)iter < 0x2100);
    v4 = 0;
    j = 0;
    g_43fda4 = 0;
    do
    {
        v6 = j + 1;
        v4 += (&g_43dcb0)[j];
        j = v6;
    } while (j < 0x2100);
    if (v1 == v4)
        v3 = 1;
    return v3;
}
