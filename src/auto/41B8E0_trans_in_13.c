/* trans_in_13 @ 0x41B8E0 -- in 13 */
typedef struct ustruct_3 {
    int field_0;
    unsigned int field_4;
    int field_8;
    unsigned int field_c;
} ustruct_3;

extern int g_front_buffer;
extern char g_weather;
extern unsigned short g_in_transition;
extern int g_back_buffer;
extern unsigned short g_weather_erase;
extern unsigned short g_weather_draw_only;
extern char g_dirty_rect;

void trans_in_13(void)
{
    unsigned int v31;  // d
    unsigned int v39;  // ecx
    unsigned int v40;  // eax
    unsigned int v41;  // eax
    unsigned int v42;  // 4198
    unsigned int v43;  // id
    unsigned int v44;  // ac
    unsigned int v45;  // edx
    void* iter;  // esi
    void* iter1;  // edi
    unsigned int k;  // edx
    unsigned int v33;  // ebx
    unsigned int v49;  // edx
    unsigned int v50;  // ecx
    unsigned int v51;  // ecx
    unsigned int v52;  // 4131
    unsigned int v53;  // ecx
    unsigned int v54;  // 4119
    unsigned int v55;  // 4097
    unsigned int v56;  // eax
    unsigned int v57;  // 4211
    void* iter2;  // esi
    void* node;  // edi
    unsigned int l;  // edx
    unsigned int v61;  // edx
    unsigned int v62;  // ecx
    unsigned int v63;  // ecx
    unsigned int v64;  // 4131
    unsigned int v65;  // ecx
    unsigned int v66;  // 4119
    int v34;  // esi
    unsigned int v35;  // edi
    unsigned int v36;  // eax
    void* v0;  // [bp-0x84]
    void* v1;  // [bp-0x80]
    unsigned int v2;  // [bp-0x7c]
    int v3;  // [bp-0x78]
    char *v4;  // [bp-0x74]
    char *v5;  // [bp-0x70]
    unsigned int v6;  // [bp-0x6c]
    unsigned int v7;  // [bp-0x68]
    unsigned int v8;  // [bp-0x64]
    unsigned int v9;  // [bp-0x60]
    unsigned int v10;  // [bp-0x5c]
    unsigned int count;  // [bp-0x4c]
    unsigned int v12;  // [bp-0x48]
    unsigned int v13;  // [bp-0x44]
    unsigned int v14;  // [bp-0x40]
    unsigned int v15;  // [bp-0x3c]
    unsigned int v16;  // [bp-0x38]
    unsigned int i;  // [bp-0x34]
    unsigned int v18;  // [bp-0x30]
    unsigned int v19;  // [bp-0x2c]
    unsigned int v20;  // [bp-0x28]
    int j;  // [bp-0x24]
    unsigned int v22;  // [bp-0x20]
    unsigned int v23;  // [bp-0x1c]
    unsigned int v24;  // [bp-0x18]
    unsigned int v25;  // [bp-0x14]
    unsigned int v26;  // [bp-0x10]
    unsigned int v27;  // [bp-0xc]
    unsigned int v28;  // [bp-0x8]
    char v29;  // [bp-0x4]

    v31 = 1;
    g_in_transition = 1;
    v24 = g_weather;
    if (g_weather)
    {
        g_weather_erase = 1;
        weather_redraw();
    }
    pal_restore();
    v16 = mem_lock(g_front_buffer) + 1064;
    i = 1;
    v12 = 0;
    v15 = mem_lock(g_back_buffer) + 1064;
    count = GetTickCount();
    do
    {
        v36 = GetTickCount() - count;
        if (v36 >= 700)
        {
            i = 0;
            v36 = 700;
        }
        v25 = v36 * 384 / 700;
        if (v12 != v25)
        {
            v12 = v25;
            v27 = v25 * (short)sin_half_deg(0) >> 15;
            if (v27 > 320)
                v27 = 320;
            v28 = v25 * (short)cos_half_deg(0) >> 15;
            v20 = v28;
            if (v28 > 240)
                v28 = 240;
            j = 1;
            do
            {
                *(unsigned short *)&v34 = j;
                v26 = v25 * (short)cos_half_deg(v34) >> 15;
                if (v26 > 240)
                    v26 = 240;
                v23 = v25 * (short)sin_half_deg(v34) >> 15;
                if (v23 > 320)
                    v23 = 320;
                if (v26 == v28)
                    v27 = v23;
                v39 = 0;
                if (v26 < v28 && v23 > v27 && v27 && v28 || j == 180 && v26 < v28 && v27 && v28)
                    v39 = 1;
                if (v39)
                {
                    v22 = -(v28 * 640) - v27 + 153920;
                    v13 = v27 * 2;
                    v19 = v13;
                    v40 = v28;
                    v41 = v40 - v26;
                    v14 = v41;
                    v18 = v41;
                    v42 = _ccall(6, v40, v26, 0);
                    v10 = v42 | 0x202 | v31 & 0x400 | v43 * 0x200000 & 0x200000 | v44 * 0x40000 & 0x40000;
                    v9 = v41;
                    v8 = v39;
                    v7 = v45;
                    v6 = v33;
                    v5 = &v10;
                    v4 = &v29;
                    v3 = v34;
                    v2 = v35;
                    iter = v15 + v22;
                    iter1 = v16 + v22;
                    k = v18;
                    do
                    {
                        v49 = k;
                        v1 = iter;
                        v0 = iter1;
                        v50 = v19;
                        v51 = v50 >> 1;
                        v52 = _ccall(2, 27, v50 >> 1, v50, 0);
                        if (v52 & 1)
                        {
                            *(char *)iter1 = *(char *)iter;
                            iter1 += 1;
                            iter += 1;
                        }
                        v53 = v51 >> 1;
                        v54 = _ccall(2, 27, v51 >> 1, v51, 0);
                        if (v54 & 1)
                        {
                            *(short *)iter1 = *(short *)iter;
                            iter1 += 2;
                            iter += 2;
                        }
                        if (v53)
                        {
                            for (; v53; iter += 4)
                            {
                                v53 -= 1;
                                *(int *)iter1 = *(int *)iter;
                                iter1 += 4;
                            }
                        }
                        iter1 = v0 + 640;
                        iter = v1 + 640;
                        k = v49 - 1;
                    } while (k);
                    v55 = v10;
                    v19 = v13;
                    v18 = v14;
                    v56 = v26 * 640 - v27;
                    v22 = v56 + 153920;
                    v57 = _ccall(3, v56, 153920, 0);
                    v10 = v57 | 0x202 | (v55 >> 10 & 1 ? 0xffffffff : 1) & 0x400 | (v55 >> 21 & 1) * 0x200000 & 0x200000 | (v55 >> 18 & 1) * 0x40000 & 0x40000;
                    v9 = v22;
                    v8 = v19;
                    v7 = v18;
                    v5 = &v10;
                    v4 = &v29;
                    iter2 = v15 + v22;
                    node = v16 + v22;
                    l = v18;
                    do
                    {
                        v61 = l;
                        v1 = iter2;
                        v0 = node;
                        v62 = v19;
                        v63 = v62 >> 1;
                        v64 = _ccall(2, 27, v62 >> 1, v62, 0);
                        if (v64 & 1)
                        {
                            *(char *)node = *(char *)iter2;
                            node += 1;
                            iter2 += 1;
                        }
                        v65 = v63 >> 1;
                        v66 = _ccall(2, 27, v63 >> 1, v63, 0);
                        if (v66 & 1)
                        {
                            *(short *)node = *(short *)iter2;
                            node += 2;
                            iter2 += 2;
                        }
                        if (v65)
                        {
                            for (; v65; iter2 += 4)
                            {
                                v65 -= 1;
                                *(int *)node = *(int *)iter2;
                                node += 4;
                            }
                        }
                        node = v0 + 640;
                        iter2 = v1 + 640;
                        l = v61 - 1;
                    } while (l);
                    v34 = v3;
                    v35 = v2;
                    v31 = (v10 >> 10 & 1 ? 0xffffffff : 1);
                    v27 = v23;
                    v28 = v26;
                }
                j += 1;
            } while (j < 181);
            if (v24)
            {
                v34 = 1;
                g_weather_draw_only = 1;
                g_weather = v24;
                weather_redraw();
                blit_back_to_front(NULL);
                g_weather_erase = 1;
                g_weather = v24;
                weather_redraw();
            }
            else
            {
                rect_set(&g_dirty_rect, 320 - v20, 240 - v20, v20 + 320, v20 + 240);
                blit_back_to_front(&g_dirty_rect);
            }
        }
    } while (i);
    mem_unlock(g_back_buffer);
    mem_unlock(g_front_buffer);
    if (v24)
    {
        g_weather_draw_only = 1;
        g_weather = v24;
        weather_redraw();
    }
    g_in_transition = 0;
    show_back();
    return;
}
