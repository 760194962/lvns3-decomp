/* sub_404040 @ 0x404040 */
extern unsigned short g_43236c;

void sub_404040(void)
{
    unsigned short v1;  // ax

    v1 = g_43236c & 0xff9f;
    g_43236c = v1;
    if (!((char)v1 & 96))
    {
        do
        {
            sub_4035d0();
            v1 = g_43236c;
        } while (!((char)g_43236c & 96));
    }
    g_43236c = v1 & 0xff9f;
    return;
}
