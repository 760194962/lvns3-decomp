/* staff_draw_lyric @ 0x41F770 -- draw next Brand-new Heart lyric line at (0,420) when clock >= 0x42AAA8[i] */
typedef struct ustruct_3 {
    int field_0;
    unsigned int field_4;
    int field_8;
    unsigned int field_c;
} ustruct_3;

extern unsigned int g_42aaa8[];
extern unsigned int g_42f710;
extern int g_42f714;
extern int g_front_buffer;
extern struct_g_43ca40 g_dirty_rect;

char * staff_draw_lyric(char *a0, unsigned int a1)
{
    unsigned int v0;  // eax
    char *v1;  // eax

    if (g_42f714 >= 14)
    {
        return a0;
    }
    else if (*a0 == 175)
    {
        return a0;
    }
    else if (a1 < g_42aaa8[g_42f714])
    {
        return a0;
    }
    else if (staff_wait_until(g_42aaa8[g_42f714]))
    {
        return NULL;
    }
    else
    {
        v0 = g_42f714 - 13;
        if (g_42f714 == 12)
            g_42f710 = a0;
        buf_fill_rect(g_front_buffer, 0, 420, 639, 450, (unsigned short)(0xffffffff + (v0 < 1)) & 232);
        v1 = msg_run(0, 420, a0, 234, 233, 0, 0);
        blit_back_to_front(&g_dirty_rect.field_0);
        g_42f714 = g_42f714 + 1;
        return v1;
    }
}
