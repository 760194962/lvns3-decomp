/* pal_fade_any_to_black @ 0x40E6D0 -- fade current display state (normal/white/dim) to black */
extern char g_pal_cur;
extern char g_434c40;
extern char g_disp_state;

void pal_fade_any_to_black(int a0)
{
    char *iter;  // eax
    char v0[944];  // [bp-0x3b0]

    if (g_disp_state == 1)
    {
        pal_fade_to_black(a0);
        return;
    }
    else if (g_disp_state == 2)
    {
        pal_copy_all(v0, &g_pal_cur);
        iter = &g_pal_cur;
        do
        {
            *iter = 0xff;
            iter += 4;
            *(iter - 3) = 0xff;
            *(iter - 2) = 0xff;
        } while (iter < &g_434c40);
        pal_fade_to_black(a0);
        pal_copy_all(&g_pal_cur, v0);
        return;
    }
    else
    {
        if (g_disp_state == 3)
            pal_fade_dim_to_black(a0);
        else
            pal_set_black();
        return;
    }
}
