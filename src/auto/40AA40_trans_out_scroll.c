/* trans_out_scroll @ 0x40AA40 -- out 14-17: scroll screen off to black (dir 0=down, 1=right, 2=up, 3=left; dur a1*500 ms) */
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

void trans_out_scroll(unsigned int a0, unsigned int a1)
{
    unsigned int v23;  // d
    unsigned int v30;  // eax
    unsigned int v31;  // 4109
    unsigned int v32;  // 4170
    unsigned int v33;  // id
    unsigned int v34;  // ac
    unsigned int v35;  // ecx
    unsigned int *iter;  // edi
    unsigned int iter1;  // ecx
    unsigned int v38;  // ecx
    unsigned int *v39;  // esi
    unsigned int v24;  // ebx
    unsigned int v41;  // eax
    unsigned int v42;  // eax
    unsigned int v43;  // eax
    unsigned int v44;  // 4124
    unsigned int *iter2;  // edi
    unsigned int v46;  // edx
    unsigned int v47;  // edx
    unsigned int v48;  // ecx
    unsigned int *v49;  // edi
    unsigned int *v50;  // esi
    unsigned int v51;  // edx
    unsigned int v52;  // ebx
    unsigned int v53;  // edx
    unsigned int v54;  // ecx
    unsigned int v56;  // eax
    unsigned int v25;  // esi
    unsigned int v57;  // eax
    unsigned int v58;  // eax
    unsigned int v59;  // eax
    unsigned int v60;  // 4106
    unsigned int v61;  // 4172
    unsigned int *v62;  // esi
    unsigned int v63;  // ecx
    unsigned int *node;  // edi
    unsigned int v66;  // eax
    unsigned int v67;  // eax
    unsigned int v68;  // eax
    unsigned int v69;  // 4132
    unsigned int *v70;  // edi
    unsigned int v26;  // edi
    unsigned int *v71;  // esi
    unsigned int v72;  // edx
    unsigned int v73;  // ebx
    unsigned int v74;  // edx
    unsigned int v75;  // ecx
    unsigned int *v76;  // edi
    unsigned int v77;  // edx
    unsigned int v78;  // edx
    unsigned int v79;  // ecx
    unsigned int v28;  // eax
    unsigned int v29;  // eax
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
    int v11;  // [bp-0x2c]
    int v12;  // [bp-0x28]
    int v13;  // [bp-0x24]
    unsigned int *v14;  // [bp-0x20]
    unsigned int *v15;  // [bp-0x1c]
    unsigned int v16;  // [bp-0x18]
    unsigned int v17;  // [bp-0x14]
    unsigned int v18;  // [bp-0x10]
    unsigned int v19;  // [bp-0xc]
    unsigned int v20;  // [bp-0x8]
    unsigned int v21;  // [bp-0x8]
    char v22;  // [bp-0x4]

    v23 = 1;
    pal_restore(v11, v12, v13);
    g_in_transition = 1;
    v19 = g_weather;
    if (g_weather)
    {
        g_weather_erase = 1;
        weather_redraw();
    }
    v15 = mem_lock(g_front_buffer) + 1064;
    v14 = mem_lock(g_back_buffer) + 1064;
    switch (a0)
    {
    case 0:
        v18 = a1 * 500;
        v16 = GetTickCount();
        while (1)
        {
            v28 = GetTickCount() - v16;
            if (v28 >= v18)
                break;
            v29 = v28 * 480;
            v30 = v29 / v18;
            if (v30)
            {
                v21 = v30 * 640;
                v31 = v21;
                v20 = v31 >> 2;
                v17 = 0x4b000 - v21;
                v32 = _ccall(27, v31 >> 2, v31 >> 1, 0);
                v10 = v32 | 0x202 | v23 & 0x400 | v33 * 0x200000 & 0x200000 | v34 * 0x40000 & 0x40000;
                v9 = v17;
                v8 = v35;
                v7 = v29 % v18;
                v6 = v24;
                v5 = &v10;
                v4 = &v22;
                v3 = v25;
                v2 = v26;
                iter = v15;
                for (iter1 = v20; iter1; iter += 1)
                {
                    iter1 -= 1;
                    *iter = 0xe4e4e4e4;
                }
                v38 = 0x12c00 - v20;
                for (v39 = v14; v38; v39 += 1)
                {
                    v38 -= 1;
                    *iter = *v39;
                    iter += 1;
                }
                v24 = v6;
                v25 = v3;
                v26 = v2;
                v23 = (v10 >> 10 & 1 ? 0xffffffff : 1);
                if (v19)
                {
                    g_weather_draw_only = 1;
                    g_weather = v19;
                    weather_redraw();
                }
                blit_back_to_front(NULL);
            }
            pump_messages();
        }
        break;
    case 1:
        v18 = a1 * 500;
        v16 = GetTickCount();
        while (1)
        {
            v41 = GetTickCount() - v16;
            if (v41 >= v18)
                break;
            v42 = v41 * 640;
            v43 = v42 / v18 >> 2;
            if (v43)
            {
                v20 = v43;
                v17 = v43 * 4;
                v44 = _ccall(15, v43, 0, 0);
                v10 = v44 | 0x202 | v23 & 0x400 | v33 * 0x200000 & 0x200000 | v34 * 0x40000 & 0x40000;
                v9 = v17;
                v8 = v35;
                v7 = v42 % v18;
                v6 = v24;
                v5 = &v10;
                v4 = &v22;
                v3 = v25;
                v2 = v26;
                iter2 = v15;
                v46 = 480;
                do
                {
                    v47 = v46;
                    v1 = iter2;
                    for (v48 = v20; v48; iter2 += 1)
                    {
                        v48 -= 1;
                        *iter2 = 0xe4e4e4e4;
                    }
                    iter2 = v1 + 160;
                    v46 = v47 - 1;
                } while (v46);
                v49 = (char *)v15 + v17;
                v50 = v14;
                v51 = 480;
                v52 = 160 - v20;
                do
                {
                    v53 = v51;
                    v1 = v49;
                    v0 = v50;
                    for (v54 = v52; v54; v50 += 1)
                    {
                        v54 -= 1;
                        *v49 = *v50;
                        v49 += 1;
                    }
                    v50 = v0 + 160;
                    v49 = v1 + 160;
                    v51 = v53 - 1;
                } while (v51);
                v24 = v6;
                v25 = v3;
                v26 = v2;
                v23 = (v10 >> 10 & 1 ? 0xffffffff : 1);
                if (v19)
                {
                    g_weather_draw_only = 1;
                    g_weather = v19;
                    weather_redraw();
                }
                blit_back_to_front(NULL);
            }
            pump_messages();
        }
        break;
    case 2:
        v18 = a1 * 500;
        v16 = GetTickCount();
        while (1)
        {
            v56 = GetTickCount() - v16;
            if (v56 >= v18)
                break;
            v57 = v56 * 480;
            v58 = v57 / v18;
            if (v58)
            {
                v59 = v58 * 640;
                v20 = v59;
                v17 = v59;
                v60 = v20;
                v20 = v60 >> 2;
                v61 = _ccall(27, v60 >> 2, v60 >> 1, 0);
                v10 = v61 | 0x202 | v23 & 0x400 | v33 * 0x200000 & 0x200000 | v34 * 0x40000 & 0x40000;
                v9 = v59;
                v8 = v35;
                v7 = v57 % v18;
                v6 = v24;
                v5 = &v10;
                v4 = &v22;
                v3 = v25;
                v2 = v26;
                v62 = (char *)v14 + v17;
                v63 = 0x12c00 - v20;
                for (node = v15; v63; v62 += 1)
                {
                    v63 -= 1;
                    *node = *v62;
                    node += 1;
                }
                for (; v20; node += 1)
                {
                    v20 -= 1;
                    *node = 0xe4e4e4e4;
                }
                v24 = v6;
                v25 = v3;
                v26 = v2;
                v23 = (v10 >> 10 & 1 ? 0xffffffff : 1);
                if (v19)
                {
                    g_weather_draw_only = 1;
                    g_weather = v19;
                    weather_redraw();
                }
                blit_back_to_front(NULL);
            }
            pump_messages();
        }
        break;
    case 3:
        v18 = a1 * 500;
        v16 = GetTickCount();
        while (1)
        {
            v66 = GetTickCount() - v16;
            if (v66 >= v18)
                break;
            v67 = v66 * 640;
            v68 = v67 / v18 >> 2;
            if (v68)
            {
                v20 = v68;
                v17 = v68 * 4;
                v69 = _ccall(15, v68, 0, 0);
                v10 = v69 | 0x202 | v23 & 0x400 | v33 * 0x200000 & 0x200000 | v34 * 0x40000 & 0x40000;
                v9 = v17;
                v8 = v35;
                v7 = v67 % v18;
                v6 = v24;
                v5 = &v10;
                v4 = &v22;
                v3 = v25;
                v2 = v26;
                v70 = v15;
                v71 = (char *)v14 + v17;
                v72 = 480;
                v73 = 160 - v20;
                do
                {
                    v74 = v72;
                    v1 = v70;
                    v0 = v71;
                    for (v75 = v73; v75; v71 += 1)
                    {
                        v75 -= 1;
                        *v70 = *v71;
                        v70 += 1;
                    }
                    v71 = v0 + 160;
                    v70 = v1 + 160;
                    v72 = v74 - 1;
                } while (v72);
                v76 = (char *)v15 - v17 + 160;
                v77 = 480;
                do
                {
                    v78 = v77;
                    v1 = v76;
                    for (v79 = v20; v79; v76 += 1)
                    {
                        v79 -= 1;
                        *v76 = 0xe4e4e4e4;
                    }
                    v76 = v1 + 160;
                    v77 = v78 - 1;
                } while (v77);
                v24 = v6;
                v25 = v3;
                v26 = v2;
                v23 = (v10 >> 10 & 1 ? 0xffffffff : 1);
                if (v19)
                {
                    g_weather_draw_only = 1;
                    g_weather = v19;
                    weather_redraw();
                }
                blit_back_to_front(NULL);
            }
            pump_messages();
        }
        break;
    }
    mem_unlock(g_back_buffer);
    mem_unlock(g_front_buffer);
    buf_clear_show(g_front_buffer);
    fill_buffer(g_back_buffer);
    DrawMenuBar(g_hwnd);
    if (v19)
    {
        g_weather_draw_only = 1;
        g_weather = v19;
        weather_redraw();
    }
    g_in_transition = 0;
    return;
}
