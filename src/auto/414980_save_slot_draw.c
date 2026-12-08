/* save_slot_draw @ 0x414980 -- draw one save/bookmark slot box (border, label, hero name, timestamp or empty) */
typedef struct st_414980_0 {
    unsigned short field_0;
    char field_2;
    char padding_3[11];
    char field_e;
    char field_f;
    char field_10;
    char field_11;
    char padding_12[2];
    char field_14;
} st_414980_0;

extern char *g_4290d8[];
extern char g_429bb2;
extern char g_429bb3;
extern char g_429bb4;
extern char g_429bb5;
extern char g_429bb8;
extern char g_429bb9;
extern char g_429bba;
extern char g_429bbb;
extern char g_429bc0;
extern char g_429bd8;
extern int g_front_buffer;

void save_slot_draw(short a0, st_414980_0 *a1, unsigned short a2, unsigned short a3)
{
    unsigned short v4;  // bx
    unsigned short v5;  // ebp
    unsigned short v6;  // ebp
    unsigned short v7;  // bx
    unsigned short v8;  // bx
    unsigned short v9;  // ebp
    unsigned short v10;  // ebp
    st_414980_0 *v11;  // ebx
    unsigned int v12;  // eax
    unsigned int v0;  // [bp-0x58], Other Possible Types: unsigned short
    unsigned int v1;  // [bp-0x58]
    unsigned int v2;  // [bp-0x54]
    char v3[80];  // [bp-0x50]

    v0 = a0 * 86;
    v4 = v0 + 40;
    v5 = v4 + 3;
    if (a3 != 0xffff)
        buf_fill_rect(g_front_buffer, 66, v4 + 2, 577, v5 + 2, a3);
    buf_fill_rect(g_front_buffer, 64, v4, 575, v5, a2);
    v6 = v0 + 44;
    v7 = v6 + 77;
    if (a3 != 0xffff)
        buf_fill_rect(g_front_buffer, 66, v6 + 2, 69, v7 + 2, a3);
    buf_fill_rect(g_front_buffer, 64, v6, 67, v7, a2);
    if (a3 != 0xffff)
        buf_fill_rect(g_front_buffer, 574, v6 + 2, 577, v7 + 2, a3);
    buf_fill_rect(g_front_buffer, 572, v6, 575, v7, a2);
    v8 = v0 + 118;
    v9 = v8 + 3;
    if (a3 != 0xffff)
        buf_fill_rect(g_front_buffer, 66, v8 + 2, 577, v9 + 2, a3);
    buf_fill_rect(g_front_buffer, 64, v8, 575, v9, a2);
    *(unsigned short *)&v2 = v0 + 56;
    msg_run(96, v2, g_4290d8[a0], a2, a3, 0, 0);
    if (!a1->field_14)
    {
        msg_run(272, (a0 + 1) * 86, &g_429bc0, a2, a3, 0, 0);
        return;
    }
    v10 = 272;
    v0 = 6;
    v11 = a1;
    do
    {
        v1 = v0;
        v12 = v11->field_0;
        if (v12 != 0xffff)
            text_draw_glyph(v10, v2, v12, a2, a3);
        v10 += 24;
        v11 = &v11->field_2;
        v0 = v1 - 1;
    } while (v1 != 1);
    str_format(v3, "%c%c%!2d%c%c%!2d%c%c%!2d%c%c%!2d%c%c%c", 182, 0, a1->field_e, g_429bb2, g_429bb3, a1->field_f, g_429bb4, g_429bb5, a1->field_10, g_429bb8, g_429bb9, a1->field_11, g_429bba, g_429bbb, g_429bd8);
    msg_run(272, (a0 + 1) * 86, v3, a2, a3, 0, 0);
    return;
}
