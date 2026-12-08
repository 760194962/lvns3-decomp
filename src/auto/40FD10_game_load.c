/* game_load @ 0x40FD10 -- restore game state from slot or previous choice (arg 1) */
typedef struct ustruct_5 {
    unsigned short field_0;
    char field_2;
    char padding_3[3];
    char field_6;
    char padding_7[15];
    unsigned short field_16;
    char padding_18[2];
    unsigned short field_1a;
} ustruct_5;

extern unsigned int g_front_buffer;
extern ustruct_5 *g_script_pos;
extern unsigned short g_script_num;
extern char g_bg_shown;
extern char g_bg_stored;
extern char g_434d4c;
extern char g_434d4d;
extern void g_vars;
extern char g_434e29;
extern unsigned int g_seen_flags;
extern unsigned short g_hist_count;
extern unsigned short g_435040;
extern unsigned short g_435042[];
extern unsigned short g_435044[];
extern char g_have_prev;
extern char g_4393d0;
extern unsigned short g_4393d2[];
extern unsigned short g_4393de;
extern unsigned short g_4393e0;
extern char g_4393e2;
extern char g_4393e3;
extern char g_4393e4;
extern unsigned short g_4393e6;
extern unsigned short g_4393e8;
extern char g_4393ea;
extern char g_4393eb;
extern char g_4393ec;
extern char g_4393ed;
extern unsigned short g_4393ee[];
extern char g_4393fa;
extern void g_439400;
extern unsigned int g_4394de;
extern unsigned short g_4396de;
extern unsigned short g_4396e0;
extern unsigned short g_4396e2[];
extern unsigned short g_4396e4[];
extern unsigned int g_back_buffer;
extern int g_bg_buf;

void game_load(unsigned int a0)
{
    unsigned int v2;  // edi
    unsigned int v3;  // esi
    short v12;  // dx
    unsigned int idx;  // ecx
    unsigned short v14;  // ax
    short l;  // bx
    unsigned int v16;  // eax
    int v17;  // eax
    unsigned int v18;  // eax
    int v19;  // eax
    int v20;  // ecx
    unsigned int v4;  // ebx
    void* i;  // esi
    void* iter;  // edi
    unsigned int v7;  // ecx
    unsigned int *j;  // esi
    unsigned int *node;  // edi
    unsigned int v10;  // ecx
    short k;  // dx
    unsigned int v0;  // [bp-0x4]
    unsigned short v1;  // [bp+0x10]

    gs_prev_to_tmp(v2, v3, v4);
    g_have_prev = 0;
    cd_mark_finish();
    if (v1)
        trans_out(6);
    cd_fade_out();
    weather_stop();
    fill_buffer(g_back_buffer);
    buf_clear_show(g_front_buffer);
    i = &g_439400;
    iter = &g_vars;
    se_stop();
    se_unload();
    handle_free(&g_bg_buf);
    for (v7 = 52; v7; i += 4)
    {
        v7 -= 1;
        *(int *)iter = *(int *)i;
        iter += 4;
    }
    *(short *)iter = *(short *)i;
    j = &g_4394de;
    node = &g_seen_flags;
    for (v10 = 128; v10; j += 1)
    {
        v10 -= 1;
        *node = *j;
        node += 1;
    }
    k = 0;
    g_hist_count = g_4396de;
    g_435040 = g_4396e0;
    do
    {
        v12 = k + 1;
        idx = k * 4;
        v14 = *(short *)(idx + (char *)&g_4396e4[0]);
        *(short *)(idx + (char *)&g_435042[0]) = *(short *)(idx + (char *)&g_4396e2[0]);
        *(unsigned short *)(idx + (char *)&g_435044[0]) = v14;
        k = v12;
    } while (k < 2000);
    v0 = 0;
    g_bg_shown = 0xff;
    g_bg_stored = 0xff;
    g_434d4c = 0xff;
    g_434d4d = 0xff;
    g_script_num = 0xffff;
    script_load(g_4393e0);
    *(unsigned short *)&g_script_pos = g_4393de;
    v0 = 1;
    cd_play(g_4393e2);
    if (g_4393ea != 0xff)
    {
        bg_load(g_4393eb);
    }
    else
    {
        g_bg_shown = 0xff;
        g_bg_stored = 0xff;
        if (g_4393ec != 0xff)
        {
            cg_load_v(g_4393ec);
        }
        else
        {
            if (g_4393ed == 0xff)
                goto LABEL_40fe8a;
            cg_load_h(g_4393ed);
        }
    }
LABEL_40fe8a:
    l = 0;
    do
    {
        *(unsigned short *)&j = 0;
        do
        {
            v16 = (unsigned short)j * 2;
            if (*(short *)(v16 + (char *)&g_4393d2[0]) == (char)l)
            {
                v17 = _INSERT(v16, 0, *(short *)(v16 + (char *)&g_4393ee[0]));
                if ((unsigned short)v17 != 0xffff)
                    chr_load(j, v17);
            }
            *(unsigned short *)&j = (unsigned short)j + 1;
        } while ((short)(unsigned short)j < 6);
        l += 1;
    } while (l < 6);
    if (g_4393e3 != 0xff)
    {
        v18 = (unsigned int)se_load(g_4393e3);
        if (g_4393e4 == 1)
        {
            v19 = _INSERT(v18, 0, g_4393e8);
            *(unsigned short *)&v20 = g_4393e6;
            se_play(v20, v19);
        }
    }
    else
    {
        se_unload();
    }
    pal_save();
    if (g_4393fa)
        pal_apply_filter(g_4393fa, 0);
    weather_set(g_4393d0);
    g_434e29 = 0;
    trans_in(0);
    gs_save_bookmark();
    input_clear();
    wait_ticks(30);
    return;
}
