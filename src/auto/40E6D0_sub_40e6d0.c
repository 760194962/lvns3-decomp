/* sub_40e6d0 @ 0x40E6D0 */
extern char g_434890;
extern char g_434c40;
extern char g_436f87;

void sub_40e6d0(int a0)
{
    char *iter;  // eax
    char v0[944];  // [bp-0x3b0]

    if (g_436f87 == 1)
    {
        pal_fade_to_black(a0);
        return;
    }
    else if (g_436f87 == 2)
    {
        sub_4039e0(v0, &g_434890);
        iter = &g_434890;
        do
        {
            *iter = 0xff;
            iter += 4;
            *(iter - 3) = 0xff;
            *(iter - 2) = 0xff;
        } while (iter < &g_434c40);
        pal_fade_to_black(a0);
        sub_4039e0(&g_434890, v0);
        return;
    }
    else
    {
        if (g_436f87 == 3)
            sub_40ec20(a0);
        else
            sub_40fb80();
        return;
    }
}
