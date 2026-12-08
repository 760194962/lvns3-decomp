/* chr_pal_gc @ 0x421870 -- release character palette bank slots (g_chr_pal_slot) no longer referenced by g_chr_id[0..5] */
extern unsigned short g_chr_id;
extern unsigned short g_color_filter;
extern unsigned int g_chr_pal_slot;
extern unsigned int g_event_data;

void chr_pal_gc(void)
{
    unsigned int *iter;  // eax
    unsigned int v2;  // edx
    unsigned short *v3;  // esi

    iter = &g_chr_pal_slot;
    do
    {
        if (*iter != 0xffffffff)
        {
            v2 = 0;
            v3 = &g_chr_id;
            do
            {
                if ((*v3 & 0xff00) == *iter)
                {
                    v2 = 1;
                    break;
                }
                v3 += 1;
            } while (v3 < &g_color_filter);
            if (!v2)
                *iter = 0xffffffff;
        }
        iter += 1;
    } while (iter < &g_event_data);
    return;
}
