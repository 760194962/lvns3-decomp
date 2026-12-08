/* date_render_page @ 0x404C80 -- render calendar page (month, digits, weekday, holiday/weekend palette shift) for day a0 into back buffer slot a1*242 */
typedef struct st_404c80_0 {
    char padding_0[307624];
    char field_4b1a8;
} st_404c80_0;

extern int g_425304;
extern int g_425308;
extern int g_42530c;
extern int g_425310;
extern int g_back_buffer;

char * date_render_page(int a0, unsigned int a1)
{
    int v19;  // eax
    int v20;  // ecx
    char *v29;  // eax
    st_404c80_0 *v31;  // eax
    unsigned int v32;  // 4125
    unsigned int v33;  // id
    unsigned int v34;  // ac
    unsigned int v35;  // ecx
    unsigned int v36;  // edx
    char *iter;  // edi
    unsigned int i;  // ecx
    int v21;  // edi
    unsigned int v39;  // ecx
    unsigned int v40;  // ecx
    int v22;  // edi
    int v23;  // ebx
    unsigned int v24;  // esi
    int v25;  // edi
    int v26;  // eax
    int v27;  // eax
    int v28;  // edi
    unsigned int v0;  // [bp-0xd4]
    int v1;  // [bp-0xd0]
    unsigned int v2;  // [bp-0xcc]
    char *v3;  // [bp-0xc8]
    char *v4;  // [bp-0xc4]
    int v5;  // [bp-0xc0]
    unsigned int v6;  // [bp-0xbc]
    unsigned int v7;  // [bp-0xb8]
    char *v8;  // [bp-0xb4], Other Possible Types: unsigned int
    unsigned int v9;  // [bp-0xb0]
    char v10;  // [bp-0xa0]
    char *v11;  // [bp-0x20]
    int v12;  // [bp-0x1c]
    int v13;  // [bp-0x18]
    char v14;  // [bp-0x14]
    unsigned int v15;  // [bp-0x10]
    unsigned int v16;  // [bp-0xc]
    int v17;  // [bp-0x8]
    char v18;  // [bp-0x4]

    v19 = a0 - 1;
    v15 = 0;
    if (v19 < 31)
    {
        v20 = 3;
        v21 = v19 + 1;
        if (v21 == 20)
            goto LABEL_404cd2;
    }
    else
    {
        v22 = v19 - 31;
        if (v22 < 30)
        {
            v20 = 4;
            v21 = v22 + 1;
            if (v21 == 29)
                goto LABEL_404cd2;
        }
        else
        {
            v20 = 5;
            v21 = v22 - 29;
            if (v21 == 3 || v21 == 5)
            {
LABEL_404cd2:
                v15 = 1;
            }
        }
    }
    v13 = (v19 + 6) % 7;
    v23 = v21 / 10;
    v12 = v21 % 10;
    if (v23 > 3)
        v23 = 0;
    v24 = a1 * 242;
    str_format(&v10, g_425304, v20);
    v25 = _INSERT(v21, 0, v24);
    v17 = pak_load(&v10, &v14, 0);
    lf2_draw(g_back_buffer, v17, v25, 0, 0);
    handle_free(&v17);
    if (!v23)
    {
        str_format(&v10, g_42530c, v12);
        v17 = pak_load(&v10, &v14, 0);
        v9 = 0;
        v26 = _INSERT(CONCAT((unsigned short)v25, 0), 0, (unsigned short)v25 + 65);
        v8 = 106;
    }
    else
    {
        str_format(&v10, g_425310, v23);
        v17 = pak_load(&v10, &v14, 0);
        v27 = _INSERT(CONCAT((unsigned short)v25, 0), 0, (unsigned short)v25 + 36);
        lf2_draw_abs(g_back_buffer, v17, v27, 108, 0);
        handle_free(&v17);
        str_format(&v10, g_425310, v12);
        v17 = pak_load(&v10, &v14, 0);
        v9 = 0;
        v26 = _INSERT(CONCAT((unsigned short)v25, 0), 0, (unsigned short)v25 + 122);
        v8 = 108;
    }
    lf2_draw_abs(g_back_buffer, v17, v26);
    handle_free(&v17);
    str_format(&v10, g_425308, v13);
    v28 = _INSERT(v25, 0, (unsigned short)v25 + 82);
    v17 = pak_load(&v10, &v14, 0);
    lf2_draw_abs(g_back_buffer, v17, v28, 0x101, 0);
    v29 = (unsigned int)handle_free(&v17);
    v16 = 0;
    if (!v13 || v15)
    {
        v16 = 26;
    }
    else if (v13 == 6)
    {
        v16 = 52;
    }
    if (!v16)
        return v29;
    v31 = mem_lock(g_back_buffer) + v24;
    v11 = &v31->field_4b1a8;
    v32 = _ccall(3, v31, 307624, 0);
    v9 = v32 | 0x202 | v33 * 0x200000 & 0x200000 | v34 * 0x40000 & 0x40000;
    v8 = v11;
    v7 = v35;
    v6 = v36;
    v5 = v23;
    v4 = &v9;
    v3 = &v18;
    v2 = v24;
    v1 = v28;
    iter = v11;
    i = 306;
    do
    {
        v0 = i;
        v39 = 242;
        do
        {
            v40 = v39;
            if ((char)*iter < 26)
                *iter = *iter + (char)v16;
            iter += 1;
            v39 = v40 - 1;
        } while (v40 != 1);
        iter -= 882;
        i = v0 - 1;
    } while (i);
    return v11;
}
