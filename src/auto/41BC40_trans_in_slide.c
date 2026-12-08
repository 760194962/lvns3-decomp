/* trans_in_slide @ 0x41BC40 -- in 14-17: slide back buffer over front from 4 directions (0 down, 1 right, 2 up, 3 left) in a1 x 500 ms */
typedef struct ustruct_3 {
    int field_0;
    unsigned int field_4;
    int field_8;
    unsigned int field_c;
} ustruct_3;

extern HWND g_hwnd;
extern int g_front_buffer;
extern char g_weather;
extern unsigned short g_in_transition;
extern unsigned int g_back_buffer;
extern unsigned short g_weather_erase;
extern unsigned short g_weather_draw_only;

void trans_in_slide(unsigned int a0, unsigned int a1)
{
    unsigned int v20;  // d
    unsigned int v27;  // eax
    unsigned int v28;  // 4109
    unsigned int v29;  // 4175
    unsigned int v30;  // id
    unsigned int v31;  // ac
    unsigned int v32;  // ecx
    unsigned int *v33;  // esi
    unsigned int *iter;  // edi
    unsigned int v36;  // eax
    unsigned int v21;  // ebx
    unsigned int v37;  // eax
    unsigned int v38;  // eax
    unsigned int v39;  // 4132
    unsigned int *node;  // edi
    unsigned int *v41;  // esi
    unsigned int v42;  // edx
    unsigned int v43;  // edx
    unsigned int iter1;  // ecx
    unsigned int v46;  // eax
    unsigned int v47;  // eax
    unsigned int v48;  // eax
    unsigned int v49;  // eax
    unsigned int v50;  // 4106
    unsigned int v51;  // 4172
    unsigned int v22;  // esi
    unsigned int *iter2;  // edi
    unsigned int *v53;  // esi
    unsigned int v55;  // eax
    unsigned int v56;  // eax
    unsigned int v57;  // eax
    unsigned int v58;  // 4132
    unsigned int *v59;  // edi
    unsigned int *v60;  // esi
    unsigned int v61;  // edx
    unsigned int v62;  // edx
    unsigned int v63;  // ecx
    unsigned int v23;  // edi
    unsigned int v25;  // eax
    unsigned int v26;  // eax
    unsigned int *v0;  // [bp-0x58]
    unsigned int *v1;  // [bp-0x54]
    unsigned int v2;  // [bp-0x50]
    unsigned int v3;  // [bp-0x4c]
    char *v4;  // [bp-0x48]
    char *v5;  // [bp-0x44]
    unsigned int v6;  // [bp-0x40]
    unsigned int v7;  // [bp-0x3c]
    unsigned int v8;  // [bp-0x38]
    unsigned int v9;  // [bp-0x34]
    unsigned int v10;  // [bp-0x30]
    unsigned int *v11;  // [bp-0x20]
    unsigned int *v12;  // [bp-0x1c]
    unsigned int v13;  // [bp-0x18]
    unsigned int v14;  // [bp-0x14]
    unsigned int v15;  // [bp-0x10]
    unsigned int v16;  // [bp-0xc]
    unsigned int v17;  // [bp-0xc]
    unsigned int v18;  // [bp-0x8]
    char v19;  // [bp-0x4]

    v20 = 1;
    pal_restore();
    g_in_transition = 1;
    v18 = g_weather;
    if (g_weather)
    {
        g_weather_erase = 1;
        weather_redraw();
    }
    v11 = mem_lock(g_front_buffer) + 1064;
    v12 = mem_lock(g_back_buffer) + 1064;
    switch (a0)
    {
    case 0:
        v15 = a1 * 500;
        v13 = GetTickCount();
        while (1)
        {
            v25 = GetTickCount() - v13;
            if (v25 >= v15)
                break;
            v26 = v25 * 480;
            v27 = v26 / v15;
            if (v27)
            {
                v17 = v27 * 640;
                v28 = v17;
                v16 = v28 >> 2;
                v14 = 0x4b000 - v17;
                v29 = _ccall(27, v28 >> 2, v28 >> 1, 0);
                v10 = v29 | 0x202 | v20 & 0x400 | v30 * 0x200000 & 0x200000 | v31 * 0x40000 & 0x40000;
                v9 = v14;
                v8 = v32;
                v7 = v26 % v15;
                v6 = v21;
                v5 = &v10;
                v4 = &v19;
                v3 = v22;
                v2 = v23;
                v33 = (char *)v12 + v14;
                for (iter = v11; v16; v33 += 1)
                {
                    v16 -= 1;
                    *iter = *v33;
                    iter += 1;
                }
                v21 = v6;
                v22 = v3;
                v23 = v2;
                v20 = (v10 >> 10 & 1 ? 0xffffffff : 1);
                if (v18)
                {
                    g_weather_draw_only = 1;
                    g_weather = v18;
                    weather_redraw();
                }
                blit_back_to_front(NULL);
            }
            pump_messages();
        }
        goto LABEL_41bf3d;
    case 1:
        v15 = a1 * 500;
        v13 = GetTickCount();
        while (1)
        {
            v36 = GetTickCount() - v13;
            if (v36 >= v15)
                break;
            v37 = v36 * 640;
            v38 = v37 / v15 >> 2;
            if (v38)
            {
                v16 = v38;
                v14 = v38 * 4;
                v39 = _ccall(15, v38, 0, 0);
                v10 = v39 | 0x202 | v20 & 0x400 | v30 * 0x200000 & 0x200000 | v31 * 0x40000 & 0x40000;
                v9 = v14;
                v8 = v32;
                v7 = v37 % v15;
                v6 = v21;
                v5 = &v10;
                v4 = &v19;
                v3 = v22;
                v2 = v23;
                node = v11;
                v41 = (char *)v12 - v14 + 160;
                v42 = 480;
                do
                {
                    v43 = v42;
                    v1 = node;
                    v0 = v41;
                    for (iter1 = v16; iter1; v41 += 1)
                    {
                        iter1 -= 1;
                        *node = *v41;
                        node += 1;
                    }
                    v41 = v0 + 160;
                    node = v1 + 160;
                    v42 = v43 - 1;
                } while (v42);
                v21 = v6;
                v22 = v3;
                v23 = v2;
                v20 = (v10 >> 10 & 1 ? 0xffffffff : 1);
                if (v18)
                {
                    g_weather_draw_only = 1;
                    g_weather = v18;
                    weather_redraw();
                }
                blit_back_to_front(NULL);
            }
            pump_messages();
        }
        goto LABEL_41bf3d;
    case 2:
        v15 = a1 * 500;
        v13 = GetTickCount();
        while (1)
        {
            v46 = GetTickCount() - v13;
            if (v46 >= v15)
                break;
            v47 = v46 * 480;
            v48 = v47 / v15;
            if (v48)
            {
                v49 = v48 * 640;
                v16 = v49;
                v14 = v49;
                v50 = v16;
                v16 = v50 >> 2;
                v51 = _ccall(27, v50 >> 2, v50 >> 1, 0);
                v10 = v51 | 0x202 | v20 & 0x400 | v30 * 0x200000 & 0x200000 | v31 * 0x40000 & 0x40000;
                v9 = v49;
                v8 = v32;
                v7 = v47 % v15;
                v6 = v21;
                v5 = &v10;
                v4 = &v19;
                v3 = v22;
                v2 = v23;
                iter2 = (char *)v11 - v14 + 0x12c00;
                for (v53 = v12; v16; v53 += 1)
                {
                    v16 -= 1;
                    *iter2 = *v53;
                    iter2 += 1;
                }
                v21 = v6;
                v22 = v3;
                v23 = v2;
                v20 = (v10 >> 10 & 1 ? 0xffffffff : 1);
                if (v18)
                {
                    g_weather_draw_only = 1;
                    g_weather = v18;
                    weather_redraw();
                }
                blit_back_to_front(NULL);
            }
            pump_messages();
        }
        goto LABEL_41bf3d;
    case 3:
        v15 = a1 * 500;
        v13 = GetTickCount();
        while (1)
        {
            v55 = GetTickCount() - v13;
            if (v55 >= v15)
                break;
            v56 = v55 * 640;
            v57 = v56 / v15 >> 2;
            if (v57)
            {
                v16 = v57;
                v14 = v57 * 4;
                v58 = _ccall(15, v57, 0, 0);
                v10 = v58 | 0x202 | v20 & 0x400 | v30 * 0x200000 & 0x200000 | v31 * 0x40000 & 0x40000;
                v9 = v14;
                v8 = v32;
                v7 = v56 % v15;
                v6 = v21;
                v5 = &v10;
                v4 = &v19;
                v3 = v22;
                v2 = v23;
                v59 = (char *)v11 - v14 + 160;
                v60 = v12;
                v61 = 480;
                do
                {
                    v62 = v61;
                    v1 = v59;
                    v0 = v60;
                    for (v63 = v16; v63; v60 += 1)
                    {
                        v63 -= 1;
                        *v59 = *v60;
                        v59 += 1;
                    }
                    v60 = v0 + 160;
                    v59 = v1 + 160;
                    v61 = v62 - 1;
                } while (v61);
                v21 = v6;
                v22 = v3;
                v23 = v2;
                v20 = (v10 >> 10 & 1 ? 0xffffffff : 1);
                if (v18)
                {
                    g_weather_draw_only = 1;
                    g_weather = v18;
                    weather_redraw();
                }
                blit_back_to_front(NULL);
            }
            pump_messages();
        }
LABEL_41bf3d:
        buf_copy(g_front_buffer, g_back_buffer);
        break;
    }
    blit_back_to_front(NULL);
    mem_unlock(g_back_buffer);
    mem_unlock(g_front_buffer);
    DrawMenuBar(g_hwnd);
    if (v18)
    {
        g_weather_draw_only = 1;
        g_weather = v18;
        weather_redraw();
    }
    g_in_transition = 0;
    return;
}
