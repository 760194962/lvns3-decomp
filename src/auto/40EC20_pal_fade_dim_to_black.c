/* pal_fade_dim_to_black @ 0x40EC20 -- bytecode 7C: fade palette from dimmed (2/3) to black */
extern char g_pal_cur[];
extern char g_434891[];
extern char g_434892[];
extern char g_disp_state;
extern unsigned short g_can_skip;
extern unsigned short g_skip;
extern unsigned short g_auto_skip;

void pal_fade_dim_to_black(int a0)
{
    short i;  // si
    unsigned int idx;  // edi
    char v0[944];  // [bp-0x3b0]

    if (!g_disp_state)
        return;
    i = 0;
    pal_copy_all(v0, &g_pal_cur[0]);
    do
    {
        idx = i * 4;
        i += 1;
        g_pal_cur[idx] = g_pal_cur[idx] * 10 / 15;
        g_434891[idx] = g_434891[idx] * 10 / 15;
        g_434892[idx] = g_434892[idx] * 10 / 15;
    } while (i < 228);
    if (g_skip != 1 && (g_auto_skip != 1 || g_can_skip != 1))
        pal_fade_to_black(a0);
    else
        pal_set_black();
    pal_copy_all(&g_pal_cur[0], v0);
    g_disp_state = 0;
    return;
}
