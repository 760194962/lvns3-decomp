/* script_load @ 0x402C70 -- load %04x.SCN EVENT DATA (g_event_data) and MESSAGE DATA (g_msg_data), update g_seen_flags/g_can_skip/menu 40030, reset g_script_pos */
extern HWND g_hwnd;
extern char g_4324f9;
extern unsigned int g_cd_state;
extern unsigned short g_script_pos;
extern unsigned short g_script_num;
extern char g_434ded;
extern char g_seen_flags;
extern unsigned short g_can_skip;
extern int g_event_data;
extern unsigned short g_skip;
extern unsigned int g_msg_data;

void script_load(unsigned short a0)
{
    unsigned int idx;  // ebx
    int v6;  // edi
    unsigned short *v7;  // ebx
    char v0;  // [bp-0x24]
    char v1;  // [bp-0x20]
    char v2;  // [bp+0x8]

    if (!(*&(&g_seen_flags)[a0 >> 3] & 1 << ((char)a0 & 7 & 31)) && (a0 < 32 || a0 >= 128))
    {
        EnableMenuItem(GetMenu(g_hwnd), 40030, 3);
        DrawMenuBar(g_hwnd);
        g_can_skip = 0;
        g_skip = 0;
    }
    else
    {
        EnableMenuItem(GetMenu(g_hwnd), 40030, MF_UNHILITE);
        DrawMenuBar(g_hwnd);
        g_can_skip = 1;
    }
    if ((short)(g_script_num & 0xfff8) < 0x1000)
    {
        idx = g_script_num >> 3;
        (&g_seen_flags)[idx] = (&g_seen_flags)[idx] | (char)(1 << ((char)g_script_num & 7 & 31));
    }
    if (g_script_num != a0)
    {
        handle_free(&g_event_data);
        handle_free(&g_msg_data);
        str_format(&v1, "%04x.SCN", a0);
        v6 = pak_load(&v1, &v0, 1);
        v7 = mem_lock(v6);
        g_event_data = lzss_decode_alloc(&v7[8 * *v7], "EVENT DATA");
        g_msg_data = lzss_decode_alloc(&v7[8 * v7[1]], "MESSAGE DATA");
        mem_unlock(v6);
        mem_free(v6);
        g_script_num = a0;
    }
    if (!v2)
        return;
    g_4324f9 = 0;
    if (g_cd_state != 1)
        cd_fade_out();
    g_script_pos = *(short *)(mem_lock(g_event_data) + 2);
    mem_unlock(g_event_data);
    g_434ded = 1;
    return;
}
