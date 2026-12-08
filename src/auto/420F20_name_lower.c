/* name_lower @ 0x420F20 -- reading list (0x42AFE0) or stroke counts at y 326 */
extern char g_42afe0;
extern char g_42afe1;
extern unsigned short g_42f540[];
extern int g_front_buffer;
extern int g_back_buffer;
extern unsigned int g_dirty_rect;

void name_lower(unsigned int a0, int a1, int a2)
{
    unsigned int v9;  // esi
    unsigned short v10;  // ebp
    short v18;  // bx
    unsigned int v19;  // edi
    int v11;  // edi
    int v12;  // edi
    unsigned short v13;  // bx
    short v14;  // bx
    unsigned short v15;  // si
    unsigned int v16;  // ebp
    unsigned int k;  // edi
    unsigned int v0;  // [bp-0x3c]
    unsigned int v1;  // [bp-0x38]
    unsigned int v2;  // [bp-0x34]
    unsigned int v3;  // [bp-0x30]
    unsigned int j;  // [bp-0x1c]
    unsigned int v5;  // [bp-0x1c]
    unsigned int i;  // [bp-0x18]
    unsigned int v7;  // [bp-0x18]
    char v8[20];  // [bp-0x14]

    rect_set(&g_dirty_rect, 0, 326, 639, 428);
    buf_copy_rect(g_front_buffer, g_back_buffer, &g_dirty_rect);
    v9 = a0;
    if (v9)
    {
        buf_fill_rect(g_front_buffer, 18, 422, 625, 425, 228);
        buf_fill_rect(g_front_buffer, 16, 420, 623, 423, 229);
        if (v9)
        {
            if (v9 == 1)
            {
                v10 = 326;
                v11 = 0;
                i = 3;
                do
                {
                    v7 = i;
                    j = 20;
                    *(unsigned short *)&v9 = 32;
                    do
                    {
                        v12 = v11;
                        v5 = j;
                        v13 = (&g_42afe0)[v12] * 0x100 + (&g_42afe1)[v12];
                        text_draw_glyph(v9, v10, v13, 229, 228);
                        v9 = _INSERT((short)v9, 0, (unsigned short)v9 + 28);
                        v11 = v12 + 2;
                        g_42f540[v12 / 2] = v13;
                        j = v5 - 1;
                    } while (j);
                    v10 += 28;
                    i = v7 - 1;
                } while (i);
                name_reading_page(a1, a2);
                return;
            }
            else if (v9 == 2)
            {
                j = 3;
                v14 = 1;
                v15 = 326;
                do
                {
                    v5 = j;
                    *(unsigned short *)&v16 = 32;
                    k = 8;
                    v18 = v14;
                    do
                    {
                        v19 = k;
                        v3 = 175;
                        v14 = v18 + 1;
                        v2 = v18;
                        v1 = 0;
                        v0 = 182;
                        str_format(v8, "%c%c%!2d%c");
                        msg_run(v16, v15, v8, 229, 228, 0, 0);
                        v16 = _INSERT((short)v16, 0, (unsigned short)v16 + 72);
                        k = v19 - 1;
                        v18 = v14;
                    } while (k);
                    v15 += 28;
                    j = v5 - 1;
                } while (j);
                name_stroke_page(a1, a2);
                return;
            }
            else
            {
                return;
            }
        }
    }
    name_kana_page(a2);
    return;
}
