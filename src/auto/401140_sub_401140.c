/* sub_401140 @ 0x401140 */
extern unsigned int g_432360;
extern unsigned int g_432384;
extern unsigned int g_43c630;

void sub_401140(void)
{
    unsigned int v0;  // [bp-0x4]

    if (g_432360 == 4)
    {
        v0 = g_432384;
        mciSendCommandA(g_43c630, 0x808, 0x1, &v0);
        mciSendCommandA(g_43c630, 2052, 0x1, &v0);
    }
    return;
}
