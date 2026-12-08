/* date_draw_flip_frame @ 0x404BB0 -- composite calendar page-flip frame a1 onto front buffer replacing mask 0xD1/0xD3 with cur/next day pages from back buffer */
extern unsigned short g_cal_flip_pos[];
extern int g_front_buffer;
extern unsigned int g_back_buffer;

void date_draw_flip_frame(int a0, unsigned int a1)
{
    unsigned int v13;  // eax
    int v14;  // ecx
    char *node;  // esi
    unsigned int i;  // ecx
    unsigned int v25;  // ecx
    unsigned int v26;  // ecx
    int v15;  // eax
    unsigned int v17;  // 4122
    unsigned int v18;  // id
    unsigned int v19;  // ac
    unsigned int v20;  // ecx
    unsigned int v21;  // edx
    char *iter;  // edi
    unsigned int v0;  // [bp-0x40]
    char *v1;  // [bp-0x34]
    char *v2;  // [bp-0x30]
    unsigned int v3;  // [bp-0x28]
    unsigned int v4;  // [bp-0x24]
    char *v5;  // [bp-0x20]
    unsigned int v6;  // [bp-0x1c]
    int v7;  // [bp-0x18]
    int v8;  // [bp-0x14]
    int v9;  // [bp-0x10]
    char *v10;  // [bp-0xc]
    char *v11;  // [bp-0x8]
    char v12;  // [bp-0x4]

    v13 = a1 * 4;
    *(short *)&v14 = *(short *)(v13 + 4346650);
    v15 = _INSERT(v13, 0, *(short *)(v13 + (char *)&g_cal_flip_pos[0]));
    lf2_draw(g_front_buffer, a0, v15, v14, 0, v7, v8, v9);
    v10 = mem_lock(g_front_buffer) + 251503;
    v6 = g_back_buffer;
    v11 = mem_lock(v6) + 307624;
    v17 = _ccall(3, &v6, 4, 0);
    v6 = v17 | 0x202 | v18 * 0x200000 & 0x200000 | v19 * 0x40000 & 0x40000;
    v5 = v11;
    v4 = v20;
    v3 = v21;
    v2 = &v6;
    v1 = &v12;
    iter = v10;
    node = v11;
    i = 306;
    do
    {
        v0 = i;
        v25 = 242;
        do
        {
            v26 = v25;
            if (*iter == 209)
            {
                *iter = *node;
                iter += 1;
                node += 1;
            }
            else if (*iter == 211)
            {
                *iter = node[242];
                iter += 1;
                node += 1;
            }
            else
            {
                iter += 1;
                node += 1;
            }
            v25 = v26 - 1;
        } while (v26 != 1);
        node -= 882;
        iter -= 882;
        i = v0 - 1;
    } while (i);
    mem_unlock(g_back_buffer);
    mem_unlock(g_front_buffer);
    return;
}
