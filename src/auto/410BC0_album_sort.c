/* album_sort @ 0x410BC0 -- アルバムの整理: sort by date/character/type with optional dedup */
typedef struct ustruct_3 {
    int field_0;
    unsigned int field_4;
    int field_8;
    unsigned int field_c;
} ustruct_3;

typedef struct st_410bc0_0 {
    char field_0;
    char field_1;
    char field_2;
    char padding_3[4];
    char field_7;
    unsigned short field_8;
    char padding_a[10];
    unsigned short field_14;
} st_410bc0_0;

extern int g_4293a0;
extern int g_4294e0;
extern int g_429620;
extern int g_429658;
extern int g_4296d0;
extern unsigned short g_434e34;
extern unsigned short g_434e36;
extern struct_g_43ca40 g_dirty_rect;
extern unsigned int g_album_buf;
extern int g_43dd94;
extern int g_43dd9c;

unsigned int album_sort(unsigned int a0, unsigned int iter, unsigned int a2, unsigned int a3, unsigned int i2, unsigned long long a5)
{
    unsigned int v5;  // edi
    unsigned short i;  // bx
    char *node;  // ecx
    int k;  // eax
    int v17;  // eax
    st_410bc0_0 *v19;  // edx
    int v20;  // ecx
    st_410bc0_0 *iter1;  // esi
    int v22;  // edi
    unsigned short *v23;  // eax
    unsigned short *v24;  // ecx
    int v7;  // ebp
    int v25;  // esi
    int i3;  // ebx
    char *iter2;  // edi
    int m;  // ebx
    char *v29;  // edi
    int i4;  // ebx
    char *v31;  // edi
    int n;  // ebx
    char *v33;  // edi
    int i0;  // ebx
    int v8;  // edi
    char *v35;  // edi
    int i1;  // ebx
    char *v37;  // edi
    int v9;  // esi
    int v10;  // ebx
    int v11;  // ebp
    unsigned int *j;  // esi
    unsigned int *v13;  // edi
    unsigned int v14;  // ecx
    unsigned short v0;  // [bp+0x2]
    char v1;  // [bp+0x6]
    unsigned int v2;  // [bp+0x14]
    char v3[8];  // [bp+0x104]

    _chkstk();
    a0 = 0x101;
    v5 = 0;
    v1 = 1;
    i = a5;
    do
    {
        show_back(v7, v8, v9, v10);
        msg_run(232, 128, &g_4294e0, 229, 228, 0, 0);
        blit_back_to_front(&g_dirty_rect.field_0);
        g_434e34 = 240;
        g_434e36 = 180;
        v0 = menu_run(&g_429620, 3, &a0, -0x1, 1, 0, 1);
        if (v0 == 0xffff)
            break;
        show_back();
        msg_run(200, 180, &g_429658, 229, 228, 0, 0);
        blit_back_to_front(&g_dirty_rect.field_0);
        g_434e34 = 288;
        g_434e36 = 220;
        i = menu_run(&g_4293a0, 2, &a0, -0x1, 1, 0, 1);
    } while (i == 0xffff);
    if (v0 != 0xffff && i != 0xffff)
    {
        v11 = g_43dd94;
        j = &g_album_buf;
        v13 = &a5;
        for (v14 = 2112; v14; j += 1)
        {
            v14 -= 1;
            *v13 = *j;
            v13 += 1;
        }
        if (g_43dd94 > 0)
        {
            node = &v3[7];
            k = g_43dd94;
            do
            {
                v17 = k;
                *node = 1;
                node += 32;
                k = v17 - 1;
            } while (k);
        }
        if (!i)
        {
            iter = 0;
            if (g_43dd94 > 0)
            {
                a3 = &v3[7];
                do
                {
                    if (*a3)
                    {
                        v19 = a3 - 7;
                        v20 = iter + 1;
                        if (v20 < v11)
                        {
                            iter1 = &(v3)[4 * v20];
                            i2 = v11 - v20;
                            do
                            {
                                v2 = i2;
                                a2 = 1;
                                if (v19->field_0 != iter1->field_0 || v19->field_1 != iter1->field_1 || v19->field_2 != iter1->field_2)
                                    a2 = 0;
                                if (a2)
                                {
                                    v22 = 0;
                                    v23 = &v19->field_14;
                                    v24 = &iter1->field_14;
                                    do
                                    {
                                        if (*v24 != *v23 || *(short *)((char *)v24 - 12) != *(short *)((char *)v23 - 12))
                                        {
                                            a2 = 0;
                                            break;
                                        }
                                        v23 += 1;
                                        v24 += 1;
                                        v22 += 1;
                                    } while (v22 < 6);
                                    if (a2)
                                        iter1->field_7 = 0;
                                }
                                iter1 = iter1[1].padding_a;
                                i2 = v2 - 1;
                            } while (i2);
                        }
                    }
                    a3 += 32;
                    iter += 1;
                } while (iter < v11);
            }
        }
        v25 = &g_43dd9c;
        g_43dd94 = 0;
        if (!v0)
        {
            iter = 0;
            do
            {
                if (g_43dd94 >= v11)
                    break;
                i3 = 0;
                if (v11 > 0)
                {
                    iter2 = &v3[0];
                    do
                    {
                        if (g_43dd94 >= v11)
                            break;
                        if (iter2[7] && iter2[5] == iter)
                        {
                            iter2[7] = 0;
                            album_copy_entry(v25, iter2);
                            g_43dd94 = g_43dd94 + 1;
                            v25 = &(&g_43dd9c)[8 * g_43dd94];
                        }
                        iter2 += 32;
                        i3 += 1;
                    } while (i3 < v11);
                }
                iter += 1;
            } while (iter < 70);
            m = 0;
            if (v11 > 0)
            {
                v29 = &v3[0];
                do
                {
                    if (g_43dd94 >= v11)
                        break;
                    if (v29[7] && v29[5] == 0xff)
                    {
                        v29[7] = 0;
                        album_copy_entry(v25, v29);
                        g_43dd94 = g_43dd94 + 1;
                        v25 = &(&g_43dd9c)[8 * g_43dd94];
                    }
                    v29 += 32;
                    m += 1;
                } while (m < v11);
            }
        }
        else if (v0 == 1)
        {
            iter = 0;
            do
            {
                if (g_43dd94 >= v11)
                    break;
                i4 = 0;
                if (v11 > 0)
                {
                    v31 = &v3[0];
                    do
                    {
                        if (g_43dd94 >= v11)
                            break;
                        if (v31[7] && album_char_id(v31) == iter)
                        {
                            v31[7] = 0;
                            album_copy_entry(v25, v31);
                            g_43dd94 = g_43dd94 + 1;
                            v25 = &(&g_43dd9c)[8 * g_43dd94];
                        }
                        v31 += 32;
                        i4 += 1;
                    } while (i4 < v11);
                }
                iter += 1;
            } while (iter < 9);
        }
        else
        {
            n = 0;
            if (v11 > 0)
            {
                v33 = &v3[0];
                do
                {
                    if (g_43dd94 >= v11)
                        break;
                    if (v33[7] && *v33 != 0xff)
                    {
                        v33[7] = 0;
                        album_copy_entry(v25, v33);
                        g_43dd94 = g_43dd94 + 1;
                        v25 = &(&g_43dd9c)[8 * g_43dd94];
                    }
                    v33 += 32;
                    n += 1;
                } while (n < v11);
            }
            i0 = 0;
            if (v11 > 0)
            {
                v35 = &v3[0];
                do
                {
                    if (g_43dd94 >= v11)
                        break;
                    if (v35[7] && v35[1] != 0xff)
                    {
                        v35[7] = 0;
                        album_copy_entry(v25, v35);
                        g_43dd94 = g_43dd94 + 1;
                        v25 = &(&g_43dd9c)[8 * g_43dd94];
                    }
                    v35 += 32;
                    i0 += 1;
                } while (i0 < v11);
            }
            i1 = 0;
            if (v11 > 0)
            {
                v37 = &v3[0];
                do
                {
                    if (g_43dd94 >= v11)
                        break;
                    if (v37[7] && v37[2] != 0xff)
                    {
                        v37[7] = 0;
                        album_copy_entry(v25, v37);
                        g_43dd94 = g_43dd94 + 1;
                        v25 = &(&g_43dd9c)[8 * g_43dd94];
                    }
                    v37 += 32;
                    i1 += 1;
                } while (i1 < v11);
            }
        }
        album_save();
        show_back();
        msg_run(200, 200, &g_4296d0, 229, 228, 0, 0);
        v5 = 1;
        blit_back_to_front(&g_dirty_rect.field_0);
        wait_confirm();
    }
    show_back();
    return v5;
}
