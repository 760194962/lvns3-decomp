/* sub_421870 @ 0x421870 */
extern unsigned short g_434d4e;
extern unsigned short g_434d5a;
extern unsigned int g_43be28;
extern unsigned int g_43be30;

void sub_421870(void)
{
    unsigned int *iter;  // eax
    unsigned int v2;  // edx
    unsigned short *v3;  // esi

    iter = &g_43be28;
    do
    {
        if (*iter != 0xffffffff)
        {
            v2 = 0;
            v3 = &g_434d4e;
            do
            {
                if ((*v3 & 0xff00) == *iter)
                {
                    v2 = 1;
                    break;
                }
                v3 += 1;
            } while (v3 < &g_434d5a);
            if (!v2)
                *iter = 0xffffffff;
        }
        iter += 1;
    } while (iter < &g_43be30);
    return;
}
