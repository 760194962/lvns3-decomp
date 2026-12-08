/* sub_418d40 @ 0x418D40 */
typedef struct ustruct_3 {
    int field_0;
    unsigned int field_4;
    int field_8;
    unsigned int field_c;
} ustruct_3;

extern int g_43487c;
extern char g_434d30;
extern unsigned short g_436f84;
extern unsigned short g_43b62e;
extern int g_43b630;
extern unsigned short g_43b652;
extern unsigned short g_43bdfc;
extern unsigned short g_43be70;
extern unsigned short g_43c264;
extern unsigned short g_43ca08;
extern char g_43ca40;

void sub_418d40(void)
{
    unsigned int v19;  // d
    unsigned int v24;  // ac
    unsigned int v26;  // cc_op
    unsigned int v27;  // cc_dep1
    unsigned int v28;  // cc_dep2
    unsigned int v29;  // cc_ndep
    unsigned int v30;  // 4116
    unsigned int v31;  // ecx
    unsigned int v32;  // edx
    unsigned int v33;  // ecx
    unsigned int v20;  // ebx
    unsigned int *iter;  // esi
    unsigned int *iter1;  // edi
    unsigned int v36;  // ecx
    unsigned int *iter2;  // esi
    unsigned int *node;  // edi
    unsigned int v39;  // 4097
    unsigned int v21;  // esi
    unsigned int v22;  // edi
    unsigned int v23;  // id
    unsigned int v0;  // [bp-0x54]
    unsigned int v1;  // [bp-0x50]
    char *v2;  // [bp-0x4c]
    char *v3;  // [bp-0x48]
    unsigned int v4;  // [bp-0x44]
    unsigned int v5;  // [bp-0x40]
    unsigned int v6;  // [bp-0x3c]
    unsigned int v7;  // [bp-0x38]
    unsigned int v8;  // [bp-0x34]
    unsigned int *v9;  // [bp-0x24]
    unsigned int *v10;  // [bp-0x20]
    unsigned int v11;  // [bp-0x1c]
    unsigned int *v12;  // [bp-0x18]
    unsigned int *v13;  // [bp-0x14]
    unsigned int v14;  // [bp-0x10]
    unsigned int i;  // [bp-0xc]
    unsigned int v16;  // [bp-0x8]
    char v17;  // [bp-0x4]

    v19 = 1;
    if (g_43be70 != 1 && g_436f84 != 1 && (g_43c264 != 1 || g_43bdfc != 1))
    {
        g_43b62e = 1;
        v16 = g_434d30;
        if (g_434d30)
        {
            g_43b652 = 1;
            sub_4165d0();
        }
        v12 = sub_41cdb0(g_43487c) + 1064;
        v13 = sub_41cdb0(g_43b630) + 1064;
        v14 = 480;
        i = 1;
        v9 = v12 + 76640;
        v10 = v13 + 76640;
        do
        {
            v11 = sub_403ff0();
            v30 = _ccall(v26, v27, v28, v29);
            v8 = v30 | 0x202 | v19 & 0x400 | v23 * 0x200000 & 0x200000 | v24 * 0x40000 & 0x40000;
            v7 = v11;
            v6 = v31;
            v5 = v32;
            v4 = v20;
            v3 = &v8;
            v2 = &v17;
            v1 = v21;
            v0 = v22;
            v33 = 160;
            iter = v13;
            for (iter1 = v12; v33; iter += 1)
            {
                v33 -= 1;
                *iter1 = *iter;
                iter1 += 1;
            }
            v36 = 160;
            iter2 = v10;
            for (node = v9; v36; iter2 += 1)
            {
                v36 -= 1;
                *node = *iter2;
                node += 1;
            }
            v21 = v1;
            v22 = v0;
            v39 = v8;
            v19 = (v39 >> 10 & 1 ? 0xffffffff : 1);
            v23 = v39 >> 21 & 1;
            v24 = v39 >> 18 & 1;
            v12 += 320;
            v13 += 320;
            v9 += 0x3ffffec0;
            v10 += 0x3ffffec0;
            if (v16)
            {
                *(char *)&v20 = v16;
                v21 = 1;
                g_43ca08 = 1;
                g_434d30 = v16;
                sub_4165d0();
                blit_back_to_front(NULL);
                wait_since(v11, 1);
                g_43b652 = 1;
                g_434d30 = v20;
                sub_4165d0();
            }
            else
            {
                sub_403a70(&g_43ca40, 0, i - 1, 640, i);
                blit_back_to_front(&g_43ca40);
                sub_403a70(&g_43ca40, 0, v14 - 1, 640, v14);
                blit_back_to_front(&g_43ca40);
                wait_since(v11, 1);
            }
            v14 -= 2;
            i += 2;
        } while ((int)i < 481);
        sub_41cdd0(g_43487c);
        sub_41cdd0(g_43b630);
        if (v16)
        {
            g_43ca08 = 1;
            g_434d30 = v16;
            sub_4165d0();
        }
        g_43b62e = 0;
        return;
    }
    show_back();
    return;
}
