/* album_info @ 0x4117D0 -- photo info & jump dialog (index, date, character, type, +-10/+-1) */
typedef struct ustruct_3 {
    int field_0;
    unsigned int field_4;
    int field_8;
    unsigned int field_c;
} ustruct_3;

typedef struct st_411080_0 {
    char field_0;
    char field_1;
    char field_2;
    char padding_3[5];
    unsigned short field_8;
} st_411080_0;

typedef struct st_4117d0_0 {
    char field_0;
} st_4117d0_0;

extern int g_429630;
extern int g_429640;
extern int g_429650;
extern int g_4296f0;
extern int g_429700;
extern int g_429710;
extern unsigned int g_429720;
extern unsigned int g_429730;
extern unsigned int g_429740;
extern char g_429750;
extern char g_42975b;
extern char g_429bb2;
extern char g_429bb3;
extern char g_429bb4;
extern char g_429bb5;
extern unsigned int g_429cb0[];
extern struct st_4117d0_0 *g_429d80[];
extern int g_front_buffer;
extern char g_weather;
extern unsigned short g_434e34;
extern unsigned short g_434e36;
extern unsigned short g_in_transition;
extern unsigned int g_back_buffer;
extern unsigned short g_weather_draw_only;
extern int g_43dd94;
extern char g_43dd9c;

unsigned int album_info(int *a0)
{
    int iter;  // eax
    char v27;  // 4103
    int v36;  // ecx
    int v37;  // edx
    unsigned int node;  // ebx
    unsigned int v39;  // eax
    int v40;  // edx
    int v41;  // eax
    unsigned int v42;  // eax
    int v43;  // edx
    int v44;  // eax
    unsigned int v45;  // eax
    unsigned int v28;  // edi
    int v46;  // eax
    unsigned int index;  // ecx
    int v48;  // ecx
    unsigned int v49;  // eax
    int v50;  // edx
    int v51;  // eax
    unsigned int v52;  // eax
    int v53;  // edx
    int v54;  // eax
    int idx;  // eax
    int v29;  // ebp
    int v56;  // ecx
    int v57;  // edx
    int v58;  // eax
    int v59;  // ecx
    unsigned int v60;  // eax
    int v61;  // eax
    int v62;  // ecx
    int v63;  // eax
    int v64;  // ecx
    int v65;  // eax
    st_411080_0 *v30;  // edi
    int v31;  // ecx
    int v32;  // edx
    unsigned int v33;  // eax
    int v34;  // edx
    int v35;  // eax
    int v0;  // [bp-0x114]
    int v1;  // [bp-0x110]
    char *v2;  // [bp-0x10c], Other Possible Types: int, unsigned int
    int v3;  // [bp-0x108], Other Possible Types: unsigned int
    int v4;  // [bp-0x104], Other Possible Types: unsigned int
    int v5;  // [bp-0x100], Other Possible Types: unsigned int
    int v6;  // [bp-0xfc], Other Possible Types: unsigned int
    int v7;  // [bp-0xe8]
    unsigned int v8;  // [bp-0xe4]
    unsigned int v9;  // [bp-0xe0]
    unsigned int v10;  // [bp-0xdc]
    unsigned int i;  // [bp-0xd8]
    int v12;  // [bp-0xd4]
    uint56_t v13;  // [bp-0xd0], Other Possible Types: char
    unsigned int v14;  // [bp-0xbc]
    char v15;  // [bp-0xb8]
    char *v16;  // [bp-0xb4]
    char *v17;  // [bp-0xb0]
    char *v18;  // [bp-0xac]
    char *v19;  // [bp-0xa8]
    char *v20;  // [bp-0xa4]
    char v21;  // [bp-0xa0]
    char v22;  // [bp-0x50]
    char v23;  // [bp-0x3c]
    char v24;  // [bp-0x28]
    char v25;  // [bp-0x14]

    v9 = 0;
    v14 = 0x1010101;
    v12 = *a0;
    v15 = 1;
    if (*a0 >= g_43dd94)
        *a0 = g_43dd94 - 1;
    v16 = &v22;
    v17 = &v23;
    v18 = &v13;
    v19 = &v24;
    v20 = &v25;
    str_format(&v22, "%c%c%c%c%c%c%c%c%c%!d%c", 185, 20, 186, 64, 1, 182, 0, 0, 249, 10, 175);
    str_format(&v23, "%c%c%c%c%c%c%c%c%c%c", 185, 31, 186, 64, 1, 182, 0, 0, 249, 175);
    v13 = _INSERT(CONCAT(v13, 0), 0, 185);
    *((char *)&v13 + 1) = 36;
    *((char *)&v13 + 2) = 186;
    *((char *)&v13 + 3) = 64;
    *((char *)&v13 + 4) = 1;
    iter = 5;
    do
    {
        v27 = (&g_42975b)[iter];
        *((char *)&v13 + iter) = (&g_42975b)[iter];
        if (v27 == 175)
        {
            *((char *)&v13 + iter + 1) = 0;
            break;
        }
        iter += 1;
    } while (iter < 19);
    str_format(&v24, "%c%c%c%c%c%c%c%c%c%c", 185, 44, 186, 64, 1, 182, 0, 0, 250, 175);
    v28 = 1;
    v29 = 2;
    str_format(&v25, "%c%c%c%c%c%c%c%!d%c%c%c", 185, 49, 186, 64, 1, 182, 0, 10, 0, 250, 175);
    i = 1;
    do
    {
        if (v28)
        {
            v6 = g_back_buffer;
            v10 = g_weather;
            g_in_transition = 1;
            buf_copy(g_front_buffer, v6);
            v30 = &(&g_43dd9c)[32 * *a0];
            msg_run(272, 80, &g_429630, 229, 228, 0, 0);
            str_format(&v21, "%c%c%!3d%c", 182, 0, *a0 + 1, 175);
            msg_run(192, 120, &v21, 229, 228, 0, 0);
            *(unsigned short *)&v31 = g_434e36;
            *(unsigned short *)&v32 = g_434e34;
            msg_run(v32, v31, &g_429640, 229, 228, 0, 0);
            v33 = str_format(&v21, "%c%c%!d%c", 182, 0, g_43dd94, 175);
            *(unsigned short *)&v34 = g_434e36;
            v35 = _INSERT(v33, 0, g_434e34);
            msg_run(v35, v34, &v21, 229, 228, 0, 0);
            *(unsigned short *)&v36 = g_434e36;
            *(unsigned short *)&v37 = g_434e34;
            msg_run(v37, v36, &g_429650, 229, 228, 0, 0);
            node = v30->padding_3[2] - 1;
            if ((int)node < 31)
            {
                v7 = 3;
            }
            else
            {
                node -= 31;
                if ((int)node < 30)
                {
                    v7 = 4;
                }
                else
                {
                    node -= 30;
                    if ((int)node > 30)
                        node = 0;
                    v7 = 5;
                }
            }
            v8 = v30->padding_3[3];
            if ((int)v8 >= 7)
                v8 = 0;
            v6 = 0;
            v5 = 0;
            v4 = 228;
            v3 = 229;
            v2 = &g_4296f0;
            v1 = 0xaa;
            v0 = 192;
            if (v30->padding_3[2] != 0xff)
            {
                msg_run(v0, v1, v2, v3, v4, v5, v6);
                v39 = str_format(&v21, "%c%c%!d%c%c%c", 182, 0, v7, g_429bb2, g_429bb3, 175);
                *(unsigned short *)&v40 = g_434e36;
                v41 = _INSERT(v39, 0, g_434e34);
                msg_run(v41, v40, &v21, 229, 228, 0, 0);
                g_434e34 = g_434e34 + 8;
                v42 = str_format(&v21, "%c%c%!d%c%c%c", 182, 0, node + 1, g_429bb4, g_429bb5, 175);
                *(unsigned short *)&v43 = g_434e36;
                v44 = _INSERT(v42, 0, g_434e34);
                v45 = msg_run(v44, v43, &v21, 229, 228, 0, 0);
                g_434e34 = g_434e34 + 8;
                v6 = 0;
                v5 = 0;
                v46 = _INSERT(v45, 0, g_434e36);
                v4 = 228;
                index = v8;
                v3 = 229;
                v48 = _INSERT(index, 0, g_434e34);
                v2 = g_429d80[index];
                v1 = v46;
                v0 = v48;
            }
            else
            {
                msg_run(v0, v1, v2, v3, v4, v5, v6);
                v49 = str_format(&v21, "%c%c%!2d%c%c%c", 182, 0, 999, g_429bb2, g_429bb3, 175);
                *(unsigned short *)&v50 = g_434e36;
                v51 = _INSERT(v49, 0, g_434e34);
                msg_run(v51, v50, &v21, 229, 228, 0, 0);
                g_434e34 = g_434e34 + 8;
                v52 = str_format(&v21, "%c%c%!2d%c%c%c", 182, 0, 999, g_429bb4, g_429bb5, 175);
                *(unsigned short *)&v53 = g_434e36;
                v54 = _INSERT(v52, 0, g_434e34);
                v6 = 0;
                v5 = 0;
                v4 = 228;
                v3 = 229;
                v2 = &v21;
                v1 = v53;
                v0 = v54;
            }
            msg_run(v0, v1, v2, v3, v4, v5, v6);
            msg_run(192, 210, &g_429710, 229, 228, 0, 0);
            idx = album_char_id(v30);
            v6 = 0;
            v5 = 0;
            v4 = 228;
            v3 = 229;
            if ((unsigned int)idx < 8)
            {
                *(unsigned short *)&v56 = g_434e36;
                *(unsigned short *)&v57 = g_434e34;
                v2 = g_429cb0[idx];
                v1 = v56;
                v0 = v57;
            }
            else
            {
                v58 = _INSERT(idx, 0, g_434e36);
                v2 = &g_429750;
                *(unsigned short *)&v59 = g_434e34;
                v1 = v58;
                v0 = v59;
            }
            msg_run(v0, v1, v2);
            v60 = msg_run(192, 250, &g_429700, 229, 228, 0, 0);
            if (v30->field_1 != 0xff)
            {
                v6 = 0;
                v5 = 0;
                v4 = 228;
                v3 = 229;
                v2 = &g_429730;
            }
            else if (v30->field_2 != 0xff && v30->field_2)
            {
                v6 = 0;
                v5 = 0;
                v4 = 228;
                v3 = 229;
                v2 = &g_429740;
            }
            else
            {
                v6 = 0;
                v5 = 0;
                v4 = 228;
                v3 = 229;
                v2 = &g_429720;
            }
            v61 = _INSERT(v60, 0, g_434e36);
            *(unsigned short *)&v62 = g_434e34;
            msg_run(v62, v61);
            if (v10)
            {
                g_weather_draw_only = 1;
                g_weather = v10;
                weather_redraw();
            }
            v28 = 0;
            blit_back_to_front(NULL);
            g_in_transition = 0;
        }
        v29 = (short)menu_run(&v16, 5, &v14, v29, 1, 0, 1);
        if (v29 == -0x1)
            break;
        switch (v29)
        {
        case 0:
            v63 = *a0;
            if (v63 > 10)
            {
                *a0 = v63 - 10;
                break;
            }
            else
            {
                if (!v63)
                    continue;
                *a0 = 0;
                break;
            }
        case 1:
            if (*a0 <= 0)
                continue;
            *a0 = *a0 - 1;
            break;
        case 2:
            i = 0;
            v9 = 1;
            continue;
        case 3:
            if (g_43dd94 - 1 <= *a0)
                continue;
            *a0 = *a0 + 1;
            break;
        case 4:
            v64 = g_43dd94 - 1;
            v65 = *a0 + 10;
            if (v65 < v64)
            {
                *a0 = v65;
                break;
            }
            else
            {
                if (g_43dd94 - *a0 == 1)
                    continue;
                *a0 = v64;
                break;
            }
        default:
            goto LABEL_411ece;
        }
        v28 = 1;
LABEL_411ece:
    } while (i);
    show_back();
    if (!v9)
        *a0 = v12;
    return v9;
}
