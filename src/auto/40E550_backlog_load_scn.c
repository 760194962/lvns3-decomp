/* backlog_load_scn @ 0x40E550 -- load and cache message data from %04x.SCN for scenario backlog viewing */
typedef struct st_40e550_0 {
    char padding_0[2];
    unsigned short field_2;
} st_40e550_0;

extern int g_backlog_mes;
extern unsigned short g_backlog_scn;

void backlog_load_scn(unsigned short a0)
{
    unsigned int v2;  // edi
    st_40e550_0 *v3;  // eax
    unsigned int v0;  // [bp-0x24]
    char v1;  // [bp-0x20]

    if (a0 == g_backlog_scn && g_backlog_mes)
        return;
    if (g_backlog_mes)
    {
        mem_unwire(g_backlog_mes);
        mem_free(g_backlog_mes);
        g_backlog_mes = 0;
    }
    str_format(&v1, "%04x.SCN", a0);
    v2 = pak_load(&v1, &v0, 1);
    v3 = mem_lock(v2);
    g_backlog_mes = lzss_decode_alloc(&v3[4 * v3->field_2], "VIEW MES DATA");
    mem_unlock(v2);
    mem_free(v2);
    g_backlog_scn = a0;
    return;
}
