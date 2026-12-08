/* sub_4148f0 @ 0x4148F0 */
extern int g_432354;
extern char g_4392d7;

int sub_4148f0(void)
{
    int v1;  // ecx

    v1 = g_432354;
    do
    {
        v1 += 1;
        if (v1 > 7)
        {
            v1 = 0;
            break;
        }
    } while ((&g_4392d7)[v1] != 1);
    if (v1 == g_432354)
        return v1;
    g_432354 = v1;
    return (unsigned int)sub_4147f0();
}
