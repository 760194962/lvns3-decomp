/* sub_41ce20 @ 0x41CE20 */
extern unsigned short g_43074e;
extern unsigned int g_430750[];
extern unsigned int g_430754[];

unsigned int sub_41ce20(unsigned int i)
{
    unsigned short v0;  // si

    v0 = 0;
    if ((short)g_43074e <= 0)
        return 0;
    while (g_430750[7 * v0] != i)
    {
        v0 += 1;
        if (v0 >= g_43074e)
            return 0;
    }
    return g_430754[7 * v0];
}
