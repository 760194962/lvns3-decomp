/* sub_4108f0 @ 0x4108F0 */
extern unsigned int g_43dcb0;
extern unsigned int g_43dd94;

unsigned int sub_4108f0(void)
{
    unsigned int v0;  // [bp-0x8]
    unsigned int v1;  // [bp-0x4]

    if (sub_410630())
    {
        v1 = 0x2100;
        v0 = &g_43dcb0;
        sub_40c210("LVNS3.ALB");
        sub_410710();
    }
    else
    {
        g_43dd94 = 0;
    }
    return 1;
}
