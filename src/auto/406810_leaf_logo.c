/* leaf_logo @ 0x406810 -- LEAF.LFG: fade to white, reveal, 80-frame colour cycle, blinds, fade to black; CD track 2 */
typedef struct ustruct_3 {
    int field_0;
    unsigned int field_4;
    int field_8;
    unsigned int field_c;
} ustruct_3;

extern unsigned int g_front_buffer;
extern char g_pal_cur;
extern char g_4348c8;
extern char g_4348c9;
extern char g_4348ca;

void leaf_logo(void)
{
    short i;  // cx
    short v10;  // cx
    short k;  // bx
    unsigned int v19;  // eax
    unsigned short v20;  // si
    unsigned int v21;  // eax
    unsigned short v22;  // si
    short j;  // cx
    short v12;  // cx
    unsigned int v13;  // esi
    unsigned int v14;  // esi
    unsigned int v15;  // edi
    unsigned int v16;  // eax
    short v17;  // ax
    unsigned int v0;  // [bp-0x3cc]
    int v1;  // [bp-0x3c8]
    int v2;  // [bp-0x3c4]
    int v3;  // [bp-0x3c0]
    int v4;  // [bp-0x3bc]
    int v5;  // [bp-0x3b8]
    char v6;  // [bp-0x3b4]
    char v7[944];  // [bp-0x3b0]

    pal_set_black(v1, v2, v3, v4);
    v5 = pak_load("LEAF.LFG", &v6, 0);
    buf_fill_rect(g_front_buffer, 0, 0, 639, 479, 15);
    lfg_decode_handle(g_front_buffer, v5, 0, 40);
    handle_free(&v5);
    blit_back_to_front(NULL);
    pal_copy_all(v7, &g_pal_cur);
    i = 0;
    do
    {
        v10 = i + 1;
        memset(&(&g_pal_cur)[4 * i], 0, 3);
        i = v10;
    } while (i < 16);
    v0 = 0;
    cd_play(0);
    pal_fade_to_white(2);
    wait_ticks(10);
    pal_copy_all(&g_pal_cur, v7);
    j = 5;
    do
    {
        v12 = j + 1;
        memset(&(&g_pal_cur)[4 * j], -0x1, 3);
        j = v12;
    } while (j < 16);
    v14 = _INSERT(v13, 0, 0);
    pal_fade_from_white(2);
    do
    {
        v16 = tick();
        if ((unsigned short)v14 == 50)
        {
            g_4348c8 = 208;
            g_4348c9 = 208;
            g_4348ca = 208;
        }
        *(unsigned short *)&v15 = 5;
        do
        {
            v17 = (unsigned short)(v14 + v15) - 20;
            if ((char)v17 & 1)
                leaf_logo_cycle(&(&g_pal_cur)[4 * (unsigned short)v15], v17 / 2);
            *(unsigned short *)&v15 = (unsigned short)v15 + 1;
        } while ((short)v15 < 14);
        *(unsigned short *)&v14 = (unsigned short)v14 + 1;
        pal_restore();
        wait_since(v16, 5);
    } while ((short)v14 < 80);
    k = 0;
    do
    {
        *(short *)&v15 = k;
        v19 = tick();
        v20 = 6;
        v21 = g_front_buffer;
        do
        {
            v22 = v20;
            if ((short)v15 >= 0)
            {
                buf_fill_rect(v21, 0, v15, 639, v15, 0);
                buf_fill_rect(g_front_buffer, 0, 479 - (unsigned short)v15, 639, 479 - (unsigned short)v15, 0);
                v21 = g_front_buffer;
            }
            v15 = _INSERT((short)v15, 0, (unsigned short)v15 - 5);
            v20 = v22 - 1;
        } while ((v22 - 1) * 0x10000);
        k += 6;
        wait_since(v19, 1);
        blit_back_to_front(NULL);
    } while (k < 150);
    wait_ticks(90);
    pal_fade_to_black(2);
    buf_clear_show(g_front_buffer);
    return;
}
