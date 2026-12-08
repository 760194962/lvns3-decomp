/* album_rate @ 0x411F10 -- CG達成率: total and per-character completion from 0x4278C0/0x427938 */
typedef struct ustruct_3 {
    int field_0;
    unsigned int field_4;
    int field_8;
    unsigned int field_c;
} ustruct_3;

extern char g_4278c0;
extern char g_427938;
extern unsigned int g_429750;
extern char g_429cb0;
extern int g_429da0;
extern int g_429db0;
extern unsigned short g_434e34;
extern unsigned short g_434e36;
extern struct_g_43ca40 g_dirty_rect;
extern int g_43dd94;
extern char g_43dd9d;
extern char g_43dd9e;

void album_rate(void)
{
    int idx;  // edx
    unsigned int *v16;  // esi
    int v25;  // edi
    char *v26;  // eax
    int v27;  // edx
    int v28;  // edi
    int j;  // ecx
    int *v30;  // esi
    int v31;  // eax
    int v32;  // ecx
    int v34;  // ecx
    unsigned int v17;  // ebp
    int iter;  // edi
    int v37;  // esi
    unsigned int v38;  // eax
    int v39;  // eax
    int v40;  // esi
    char *node;  // eax
    char v19;  // cl
    int v20;  // edi
    char *v21;  // ebx
    unsigned int v22;  // ebp
    char *iter1;  // ecx
    char v24;  // bl
    unsigned int v0;  // [bp-0xc4]
    unsigned int v1;  // [bp-0xc0]
    unsigned int v2;  // [bp-0xbc]
    unsigned int v3;  // [bp-0xb8]
    unsigned int v4;  // [bp-0xb4]
    int v5;  // [bp-0xb0]
    int v6;  // [bp-0xac]
    int v7;  // [bp-0xa8]
    int v8;  // [bp-0xa4]
    unsigned int v9;  // [bp-0xa0]
    int v10;  // [bp-0x9c]
    int v41;  // [bp-0x98]
    int v11;  // [bp-0x78]
    int v12;  // [bp-0x74]
    char v13;  // [bp-0x50]

    show_back(v5, v6, v7, v8);
    v10 = 0;
    v9 = 0;
    idx = 0;
    v12 = v11;
    do
    {
        v16 = (char *)&v12 + idx;
        v17 = *(int *)&(&g_4278c0)[idx];
        *(unsigned int *)((char *)&v41 + idx) = 0;
        node = NULL;
        *v16 = 0;
        while (1)
        {
            v19 = node[v17];
            if (node[v17] == 0xff)
                break;
            v20 = 0;
            *(unsigned int *)((char *)&v41 + idx) = *(int *)((char *)&v41 + idx) + 1;
            if (g_43dd94 > 0)
            {
                v21 = &g_43dd9d;
                do
                {
                    if (*v21 == v19)
                    {
                        *v16 = *v16 + 1;
                        goto LABEL_411f7b;
                    }
                    v21 += 32;
                    v20 += 1;
                } while (v20 < g_43dd94);
                node += 1;
            }
            else
            {
LABEL_411f7b:
                node += 1;
            }
        }
        v22 = *(int *)&(&g_427938)[idx];
        iter1 = NULL;
        while (1)
        {
            v24 = iter1[v22];
            if (iter1[v22] == 0xff)
                break;
            v25 = 0;
            *(unsigned int *)((char *)&v41 + idx) = *(int *)((char *)&v41 + idx) + 1;
            if (g_43dd94 > 0)
            {
                v26 = &g_43dd9e;
                do
                {
                    if (*v26 == v24)
                    {
                        *v16 = *v16 + 1;
                        goto LABEL_411fb6;
                    }
                    v26 += 32;
                    v25 += 1;
                } while (v25 < g_43dd94);
                iter1 += 1;
            }
            else
            {
LABEL_411fb6:
                iter1 += 1;
            }
        }
        v27 = idx + 4;
        v9 += *v16;
        v10 += *(int *)((char *)&v41 + idx);
        idx = v27;
    } while (idx < 36);
    v28 = (int)(v9 * 100) / v10;
    if (v28 < 0)
        v28 = 0;
    if (v28 > 100)
        v28 = 100;
    j = 0;
    do
    {
        v30 = (char *)&v12 + j;
        v31 = *v30 * 100 / *(int *)((char *)&v41 + j);
        *v30 = v31;
        if (v31 < 0)
            *v30 = 0;
        if (*v30 > 100)
            *v30 = 100;
        j += 4;
    } while (j < 36);
    msg_run(216, 60, &g_429da0, 229, 228, 0, 0);
    str_format(&v13, "%c%c%!3d%c", 182, 0, v28, 175);
    *(unsigned short *)&v32 = g_434e36;
    msg_run(_INSERT(0, 0, g_434e34), v32, &v13, 229, 228, 0, 0);
    *(unsigned short *)&v34 = g_434e36;
    iter = 0;
    v37 = _INSERT(v30, 0, 120);
    msg_run(_INSERT(0, 0, g_434e34), v34, &g_429db0, 229, 228, 0, 0);
    do
    {
        v4 = 0;
        v3 = 0;
        v2 = 228;
        v1 = 229;
        if (iter < 32)
            v0 = *(int *)&(&g_429cb0)[iter];
        else
            v0 = &g_429750;
        iter += 4;
        msg_run(200, v37);
        str_format(&v13, "%c%c%!3d%c", 182, 0, *(int *)((char *)&v11 + iter), 175);
        v38 = msg_run(352, v37, &v13, 229, 228, 0, 0);
        v39 = _INSERT(v38, 0, g_434e34);
        v40 = _INSERT((short)v37, 0, (unsigned short)v37 + 36);
        msg_run(v39, v37, &g_429db0, 229, 228, 0, 0);
        v37 = v40;
    } while (iter < 36);
    blit_back_to_front(&g_dirty_rect.field_0);
    wait_click();
    show_back();
    return;
}
