/* sub_421f40 @ 0x421F40 */
extern unsigned int g_42e5d8;
extern unsigned int g_42e658;

unsigned int sub_421f40(unsigned int a0)
{
    unsigned int *v0;  // edx

    v0 = &g_42e5d8;
    do
    {
        if (*v0 == a0)
            break;
        v0 += 3;
    } while (g_42e658 * 12 + 4384216 > v0);
    return -(*v0 - a0 < 1) & v0;
}
