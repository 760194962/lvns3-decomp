/* sub_404070 @ 0x404070 */
extern void g_43236c;

void sub_404070(void)
{
    *(unsigned short *)&g_43236c = *(short *)&g_43236c & 0xff8f;
    if ((char)*(short *)&g_43236c & 112)
        return;
    do
    {
        sub_4035d0();
    } while (!(g_43236c & 112));
    return;
}
