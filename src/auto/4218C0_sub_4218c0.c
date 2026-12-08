/* sub_4218c0 @ 0x4218C0 */
extern unsigned int g_43b638;
extern unsigned int g_43b63c;
extern unsigned int g_43be28;
extern unsigned int g_43be2c;

void sub_4218c0(unsigned int a0)
{
    if (a0)
    {
        g_43b638 = g_43be28;
        g_43b63c = g_43be2c;
    }
    else
    {
        g_43b63c = 0xffffffff;
        g_43b638 = 0xffffffff;
    }
    return;
}
