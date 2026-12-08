/* trans_in_push @ 0x41C180 -- in 22-29 / msg code CE: push old front buffer off while scrolling back buffer in from 4 directions in a1 x 1000 ms */
typedef struct ustruct_3 {
    int field_0;
    unsigned int field_4;
    int field_8;
    unsigned int field_c;
} ustruct_3;

extern HWND g_hwnd;
extern unsigned int g_front_buffer;
extern char g_weather;
extern unsigned short g_in_transition;
extern unsigned int g_back_buffer;
extern unsigned short g_weather_erase;
extern unsigned short g_weather_draw_only;

void trans_in_push(unsigned int a0, unsigned int a1)
{
    unsigned int v33;  // d
    int idx;  // ebx
    unsigned int v43;  // ecx
    void* v44;  // edi
    unsigned int v46;  // eax
    unsigned int v47;  // eax
    unsigned int v48;  // eax
    unsigned int v49;  // 4109
    unsigned int v50;  // 4175
    unsigned int v51;  // id
    unsigned int v52;  // ac
    unsigned int *i;  // esi
    unsigned int v53;  // ecx
    unsigned int *v54;  // esi
    unsigned int *iter;  // edi
    unsigned int iter1;  // ecx
    unsigned int v57;  // ecx
    unsigned int *v58;  // esi
    unsigned int v60;  // eax
    unsigned int v61;  // eax
    unsigned int v62;  // eax
    void* iter2;  // eax
    unsigned int v63;  // 4132
    unsigned int *v64;  // edi
    unsigned int *v65;  // esi
    unsigned int v66;  // edx
    unsigned int v67;  // edx
    unsigned int v68;  // ecx
    unsigned int *v69;  // edi
    unsigned short *v37;  // edx
    unsigned int *v70;  // esi
    unsigned int v71;  // edx
    unsigned int v72;  // ebx
    unsigned int v73;  // edx
    unsigned int v74;  // ecx
    unsigned int v76;  // eax
    unsigned int v77;  // eax
    unsigned int v78;  // eax
    unsigned int v79;  // eax
    unsigned int v38;  // ecx
    unsigned int v80;  // 4106
    unsigned int v81;  // 4172
    unsigned int *v82;  // esi
    unsigned int v83;  // ecx
    unsigned int *node;  // edi
    unsigned int *v85;  // esi
    void* k;  // edi
    unsigned int v87;  // eax
    unsigned int v88;  // eax
    unsigned int v89;  // eax
    unsigned int v90;  // 4132
    unsigned int *v91;  // edi
    unsigned int *v92;  // esi
    unsigned int v93;  // edx
    unsigned int v40;  // ecx
    unsigned int v94;  // ebx
    unsigned int v95;  // edx
    unsigned int v96;  // ecx
    unsigned int *v97;  // edi
    unsigned int *v98;  // esi
    unsigned int v99;  // edx
    unsigned int v100;  // edx
    unsigned int v101;  // ecx
    unsigned int v41;  // ecx
    unsigned int v42;  // 4106
    unsigned int *v0;  // [bp-0x8c]
    unsigned int *v1;  // [bp-0x88]
    void* v2;  // [bp-0x84]
    unsigned int *v3;  // [bp-0x80]
    char *v4;  // [bp-0x7c]
    char *v5;  // [bp-0x78]
    int v6;  // [bp-0x74]
    unsigned int v7;  // [bp-0x70]
    unsigned int v8;  // [bp-0x6c]
    unsigned int v9;  // [bp-0x68]
    unsigned int v10;  // [bp-0x64]
    unsigned long long v11;  // [bp-0x54]
    unsigned int v12;  // [bp-0x4c]
    unsigned short v13;  // [bp-0x48]
    unsigned short v14;  // [bp-0x46]
    unsigned int v15;  // [bp-0x44]
    unsigned int v16;  // [bp-0x40]
    unsigned int v17;  // [bp-0x3c]
    unsigned int v18;  // [bp-0x38]
    unsigned int v19;  // [bp-0x34]
    unsigned int v20;  // [bp-0x30]
    unsigned int *v21;  // [bp-0x2c]
    int v22;  // [bp-0x28]
    unsigned int *v23;  // [bp-0x24]
    unsigned int *v24;  // [bp-0x20]
    unsigned int *v25;  // [bp-0x1c]
    unsigned int v26;  // [bp-0x18]
    unsigned int v27;  // [bp-0x14]
    unsigned int v28;  // [bp-0x10]
    unsigned int v29;  // [bp-0xc]
    unsigned int v30;  // [bp-0x8]
    unsigned int v31;  // [bp-0x8]
    char v32;  // [bp-0x4]

    v33 = 1;
    pal_restore();
    g_in_transition = 1;
    v29 = g_weather;
    if (g_weather)
    {
        g_weather_erase = 1;
        weather_redraw();
    }
    v11 = CONCAT(640, 40);
    v12 = 480;
    v16 = 0x4b000;
    v13 = 1;
    v14 = 8;
    idx = 0;
    v15 = 0;
    v17 = 0;
    v18 = 0;
    v19 = 0;
    v20 = 0;
    v22 = mem_alloc(310824, "op_disp22 buf");
    i = &v11;
    iter2 = mem_lock(v22);
    v37 = iter2 + 40;
    v21 = iter2 + 1064;
    for (v38 = 10; v38; i += 1)
    {
        v38 -= 1;
        *(unsigned int *)iter2 = *i;
        iter2 += 4;
    }
    do
    {
        v37[idx] = idx;
        idx += 1;
    } while (idx < 236);
    if (idx < 0x100)
    {
        k = &v37[idx];
        v40 = 0x100 - idx;
        for (v41 = v40 >> 1; v41; k += 4)
        {
            v41 -= 1;
            *(unsigned int *)k = 0;
        }
        v42 = _ccall(27, v40 >> 1, v40, 0);
        for (v43 = 0 + (v42 & 1); v43; iter2 = v44)
        {
            v43 -= 1;
            *(unsigned short *)k = 0;
            v44 = k + 2;
            k = v44;
        }
    }
    buf_copy(v22, g_front_buffer);
    v25 = mem_lock(g_front_buffer) + 1064;
    v23 = v21;
    v24 = mem_lock(g_back_buffer) + 1064;
    switch (a0)
    {
    case 0:
        v28 = a1 * 1000;
        v26 = GetTickCount();
        while (1)
        {
            v46 = GetTickCount() - v26;
            if (v46 >= v28)
                break;
            v47 = v46 * 480;
            v48 = v47 / v28;
            if (v48)
            {
                v30 = v48 * 640;
                v49 = v30;
                v31 = v49 >> 2;
                v27 = 0x4b000 - v30;
                v50 = _ccall(27, v49 >> 2, v49 >> 1, 0);
                v10 = v50 | 0x202 | v33 & 0x400 | v51 * 0x200000 & 0x200000 | v52 * 0x40000 & 0x40000;
                v9 = v27;
                v8 = v53;
                v7 = v47 % v28;
                v6 = idx;
                v5 = &v10;
                v4 = &v32;
                v3 = i;
                v2 = iter2;
                v54 = (char *)v24 + v27;
                iter = v25;
                for (iter1 = v31; iter1; v54 += 1)
                {
                    iter1 -= 1;
                    *iter = *v54;
                    iter += 1;
                }
                v57 = 0x12c00 - v31;
                for (v58 = v23; v57; v58 += 1)
                {
                    v57 -= 1;
                    *iter = *v58;
                    iter += 1;
                }
                idx = v6;
                i = v3;
                iter2 = v2;
                v33 = (v10 >> 10 & 1 ? 0xffffffff : 1);
                if (v29)
                {
                    g_weather_draw_only = 1;
                    g_weather = v29;
                    weather_redraw();
                }
                blit_back_to_front(NULL);
            }
            pump_messages();
        }
        goto LABEL_41c5b0;
    case 1:
        v28 = a1 * 1000;
        v26 = GetTickCount();
        while (1)
        {
            v60 = GetTickCount() - v26;
            if (v60 >= v28)
                break;
            v61 = v60 * 640;
            v62 = v61 / v28 >> 2;
            if (v62)
            {
                v31 = v62;
                v27 = v62 * 4;
                v63 = _ccall(15, v62, 0, 0);
                v10 = v63 | 0x202 | v33 & 0x400 | v51 * 0x200000 & 0x200000 | v52 * 0x40000 & 0x40000;
                v9 = v27;
                v8 = v53;
                v7 = v61 % v28;
                v6 = idx;
                v5 = &v10;
                v4 = &v32;
                v3 = i;
                v2 = iter2;
                v64 = v25;
                v65 = (char *)v24 - v27 + 160;
                v66 = 480;
                do
                {
                    v67 = v66;
                    v1 = v64;
                    v0 = v65;
                    for (v68 = v31; v68; v65 += 1)
                    {
                        v68 -= 1;
                        *v64 = *v65;
                        v64 += 1;
                    }
                    v65 = v0 + 160;
                    v64 = v1 + 160;
                    v66 = v67 - 1;
                } while (v66);
                v69 = (char *)v25 + v27;
                v70 = v23;
                v71 = 480;
                v72 = 160 - v31;
                do
                {
                    v73 = v71;
                    v1 = v69;
                    v0 = v70;
                    for (v74 = v72; v74; v70 += 1)
                    {
                        v74 -= 1;
                        *v69 = *v70;
                        v69 += 1;
                    }
                    v70 = v0 + 160;
                    v69 = v1 + 160;
                    v71 = v73 - 1;
                } while (v71);
                idx = v6;
                i = v3;
                iter2 = v2;
                v33 = (v10 >> 10 & 1 ? 0xffffffff : 1);
                if (v29)
                {
                    g_weather_draw_only = 1;
                    g_weather = v29;
                    weather_redraw();
                }
                blit_back_to_front(NULL);
            }
            pump_messages();
        }
        goto LABEL_41c5b0;
    case 2:
        v28 = a1 * 1000;
        v26 = GetTickCount();
        while (1)
        {
            v76 = GetTickCount() - v26;
            if (v76 >= v28)
                break;
            v77 = v76 * 480;
            v78 = v77 / v28;
            if (v78)
            {
                v79 = v78 * 640;
                v30 = v79;
                v27 = v79;
                v80 = v30;
                v31 = v80 >> 2;
                v81 = _ccall(27, v80 >> 2, v80 >> 1, 0);
                v10 = v81 | 0x202 | v33 & 0x400 | v51 * 0x200000 & 0x200000 | v52 * 0x40000 & 0x40000;
                v9 = v79;
                v8 = v53;
                v7 = v77 % v28;
                v6 = idx;
                v5 = &v10;
                v4 = &v32;
                v3 = i;
                v2 = iter2;
                v82 = (char *)v23 + v27;
                v83 = 0x12c00 - v31;
                for (node = v25; v83; v82 += 1)
                {
                    v83 -= 1;
                    *node = *v82;
                    node += 1;
                }
                for (v85 = v24; v31; v85 += 1)
                {
                    v31 -= 1;
                    *node = *v85;
                    node += 1;
                }
                idx = v6;
                i = v3;
                iter2 = v2;
                v33 = (v10 >> 10 & 1 ? 0xffffffff : 1);
                if (v29)
                {
                    g_weather_draw_only = 1;
                    g_weather = v29;
                    weather_redraw();
                }
                blit_back_to_front(NULL);
            }
            pump_messages();
        }
        goto LABEL_41c5b0;
    case 3:
        v28 = a1 * 1000;
        v26 = GetTickCount();
        while (1)
        {
            v87 = GetTickCount() - v26;
            if (v87 >= v28)
                break;
            v88 = v87 * 640;
            v89 = v88 / v28 >> 2;
            if (v89)
            {
                v31 = v89;
                v27 = v89 * 4;
                v90 = _ccall(15, v89, 0, 0);
                v10 = v90 | 0x202 | v33 & 0x400 | v51 * 0x200000 & 0x200000 | v52 * 0x40000 & 0x40000;
                v9 = v27;
                v8 = v53;
                v7 = v88 % v28;
                v6 = idx;
                v5 = &v10;
                v4 = &v32;
                v3 = i;
                v2 = iter2;
                v91 = v25;
                v92 = (char *)v23 + v27;
                v93 = 480;
                v94 = 160 - v31;
                do
                {
                    v95 = v93;
                    v1 = v91;
                    v0 = v92;
                    for (v96 = v94; v96; v92 += 1)
                    {
                        v96 -= 1;
                        *v91 = *v92;
                        v91 += 1;
                    }
                    v92 = v0 + 160;
                    v91 = v1 + 160;
                    v93 = v95 - 1;
                } while (v93);
                v97 = (char *)v25 - v27 + 160;
                v98 = v24;
                v99 = 480;
                do
                {
                    v100 = v99;
                    v1 = v97;
                    v0 = v98;
                    for (v101 = v31; v101; v98 += 1)
                    {
                        v101 -= 1;
                        *v97 = *v98;
                        v97 += 1;
                    }
                    v98 = v0 + 160;
                    v97 = v1 + 160;
                    v99 = v100 - 1;
                } while (v99);
                idx = v6;
                i = v3;
                iter2 = v2;
                v33 = (v10 >> 10 & 1 ? 0xffffffff : 1);
                if (v29)
                {
                    g_weather_draw_only = 1;
                    g_weather = v29;
                    weather_redraw();
                }
                blit_back_to_front(NULL);
            }
            pump_messages();
        }
LABEL_41c5b0:
        buf_copy(g_front_buffer, g_back_buffer);
        break;
    }
    mem_unlock(g_back_buffer);
    mem_unlock(g_front_buffer);
    handle_free(&v22);
    DrawMenuBar(g_hwnd);
    if (v29)
    {
        g_weather_draw_only = 1;
        g_weather = v29;
        weather_redraw();
    }
    g_in_transition = 0;
    return;
}
