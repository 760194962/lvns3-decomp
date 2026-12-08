/* history_push @ 0x40E620 -- append (scn_id, msg_id) to history ring buffer (shift 500 at 2000) */
typedef struct st_40e620_0 {
    unsigned short field_0;
    unsigned short field_2;
    char field_4;
    char padding_5[1995];
    unsigned short field_7d0;
    unsigned short field_7d2;
} st_40e620_0;

extern unsigned short g_script_num;
extern unsigned short g_hist_count[];
extern unsigned short g_435040[];
extern unsigned short g_435042[];
extern unsigned short g_435044[];
extern struct_g_4367b2 g_4367b2;

void history_push(char a0)
{
    st_40e620_0 *i;  // ecx
    st_40e620_0 *v1;  // ecx

    if (g_hist_count[0] && g_hist_count[2 * g_hist_count[0]] == g_script_num && g_435040[2 * g_hist_count[0]] == a0)
        return;
    if (g_hist_count[0] >= 2000)
    {
        i = &g_435042[0];
        do
        {
            v1 = &i->field_4;
            *(unsigned short *)((char *)v1 - 4) = i->field_7d0;
            *(short *)((char *)v1 - 2) = *(short *)&v1->padding_5[1993];
            i = v1;
        } while (i < &g_4367b2.field_0);
        g_hist_count[0] = 1500;
    }
    g_435042[2 * g_hist_count[0]] = g_script_num;
    g_435044[2 * g_hist_count[0]] = a0;
    g_hist_count[0] = g_hist_count[0] + 1;
    return;
}
