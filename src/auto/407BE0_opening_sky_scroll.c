/* opening_sky_scroll @ 0x407BE0 -- 24 s: sky (S19) rises off the top, 0x11 comes up below; calls 0x407F00/0x4080F0 */
typedef struct ustruct_3 {
    int field_0;
    unsigned int field_4;
    int field_8;
    unsigned int field_c;
} ustruct_3;

extern unsigned int g_425c28;
extern char g_input_flags;
extern HWND g_hwnd;
extern unsigned int g_front_buffer;
extern char g_weather;
extern unsigned short g_force_fade;
extern unsigned short g_bpp;
extern unsigned short g_in_transition;
extern unsigned int g_back_buffer;
extern unsigned short g_weather_erase;
extern unsigned short g_weather_draw_only;

unsigned int opening_sky_scroll(unsigned int a0)
{
    unsigned int v33;  // d
    int idx;  // ebx
    unsigned int v43;  // ecx
    void* v44;  // edi
    int v45;  // esi
    unsigned int v47;  // eax
    unsigned int v48;  // eax
    unsigned int v49;  // 4109
    unsigned int v50;  // 4175
    unsigned int v51;  // id
    unsigned int v52;  // ac
    unsigned int *i;  // esi
    unsigned int v53;  // ecx
    unsigned int *m;  // esi
    unsigned int *iter;  // edi
    unsigned int v56;  // ecx
    unsigned int v57;  // ecx
    unsigned int *n;  // esi
    void* iter1;  // eax
    unsigned short *v37;  // edx
    unsigned int v38;  // ecx
    void* node;  // edi
    unsigned int v40;  // ecx
    unsigned int v41;  // ecx
    unsigned int v42;  // 4106
    void* v0;  // [bp-0x8c]
    int v1;  // [bp-0x88]
    char *v2;  // [bp-0x84]
    char *v3;  // [bp-0x80]
    int v4;  // [bp-0x7c]
    unsigned int v5;  // [bp-0x78]
    unsigned int v6;  // [bp-0x74]
    unsigned int v7;  // [bp-0x70]
    unsigned int v8;  // [bp-0x6c]
    unsigned long long v9;  // [bp-0x5c]
    unsigned int v10;  // [bp-0x54]
    unsigned short v11;  // [bp-0x50]
    unsigned short v12;  // [bp-0x4e]
    unsigned int v13;  // [bp-0x4c]
    unsigned int v14;  // [bp-0x48]
    unsigned int v15;  // [bp-0x44]
    unsigned int v16;  // [bp-0x40]
    unsigned int v17;  // [bp-0x3c]
    unsigned int v18;  // [bp-0x38]
    unsigned int *v19;  // [bp-0x34]
    unsigned int count1;  // [bp-0x30]
    unsigned int v21;  // [bp-0x2c]
    unsigned int v22;  // [bp-0x28]
    unsigned int *v23;  // [bp-0x24]
    unsigned int *v24;  // [bp-0x20]
    unsigned int v25;  // [bp-0x1c]
    int v26;  // [bp-0x18]
    unsigned int v27;  // [bp-0x14]
    unsigned int v28;  // [bp-0x10]
    unsigned int v29;  // [bp-0x10]
    int v30;  // [bp-0xc]
    unsigned int v31;  // [bp-0x8]
    char v32;  // [bp-0x4]

    v33 = 1;
    v27 = 0;
    if (g_force_fade == 1)
    {
        opening_flares(0);
        trans_out_fade();
        title_logo();
        pal_restore();
        weather_set(4);
        trans_in_fade();
        return 1;
    }
    v9 = CONCAT(640, 40);
    v10 = 480;
    v14 = 0x4b000;
    v11 = 1;
    v12 = 8;
    idx = 0;
    v13 = 0;
    v15 = 0;
    v16 = 0;
    v17 = 0;
    v18 = 0;
    v26 = mem_alloc(310824, "op_disp22 buf");
    i = &v9;
    iter1 = mem_lock(v26);
    v37 = iter1 + 40;
    v19 = iter1 + 1064;
    for (v38 = 10; v38; i += 1)
    {
        v38 -= 1;
        *(unsigned int *)iter1 = *i;
        iter1 += 4;
    }
    do
    {
        v37[idx] = idx;
        idx += 1;
    } while (idx < 236);
    if (idx < 0x100)
    {
        node = &v37[idx];
        v40 = 0x100 - idx;
        for (v41 = v40 >> 1; v41; node += 4)
        {
            v41 -= 1;
            *(unsigned int *)node = 0;
        }
        v42 = _ccall(27, v40 >> 1, v40, 0);
        for (v43 = 0 + (v42 & 1); v43; iter1 = v44)
        {
            v43 -= 1;
            *(unsigned short *)node = 0;
            v44 = node + 2;
            node = v44;
        }
    }
    buf_copy(v26, g_front_buffer);
    v23 = mem_lock(g_front_buffer) + 1064;
    v24 = v19;
    v45 = 1;
    v21 = mem_lock(g_back_buffer) + 1064;
    opening_flares(0);
    g_in_transition = 1;
    weather_set(5);
    v31 = g_weather;
    if (g_weather)
    {
        g_weather_erase = 1;
        weather_redraw();
    }
    v25 = a0 * 1000;
    count1 = GetTickCount();
    do
    {
        v47 = GetTickCount() - count1;
        if (v25 <= v47)
        {
            buf_copy(g_front_buffer, g_back_buffer);
            goto LABEL_407e50;
        }
        v48 = v47 * 480;
        v30 = v48 / v25;
        if (v30)
        {
            v28 = v30 * 640;
            v49 = v28;
            v29 = v49 >> 2;
            v22 = 0x4b000 - v28;
            v50 = _ccall(27, v49 >> 2, v49 >> 1, 0);
            v8 = v50 | 0x202 | v33 & 0x400 | v51 * 0x200000 & 0x200000 | v52 * 0x40000 & 0x40000;
            v7 = v22;
            v6 = v53;
            v5 = v48 % v25;
            v4 = idx;
            v3 = &v8;
            v2 = &v32;
            v1 = v45;
            v0 = iter1;
            m = v21 + v22;
            iter = v23;
            for (v56 = v29; v56; m += 1)
            {
                v56 -= 1;
                *iter = *m;
                iter += 1;
            }
            v57 = 0x12c00 - v29;
            for (n = v24; v57; n += 1)
            {
                v57 -= 1;
                *iter = *n;
                iter += 1;
            }
            idx = v4;
            iter1 = v0;
            v33 = (v8 >> 10 & 1 ? 0xffffffff : 1);
            if (v31 && (unsigned int)v30 > 240 && g_bpp <= 8)
            {
                g_weather_draw_only = 1;
                g_weather = v31;
                weather_redraw();
            }
            v45 = v30;
            opening_flares(v45);
            opening_credit(v45);
            blit_back_to_front(NULL);
        }
        pump_messages();
    } while (!(g_input_flags & 48));
    if (v31)
    {
        g_weather_erase = 1;
        g_weather = v31;
        weather_redraw();
    }
    input_clear();
    v27 = 1;
LABEL_407e50:
    mem_unlock(g_back_buffer);
    mem_unlock(g_front_buffer);
    handle_free(&v26);
    DrawMenuBar(g_hwnd);
    if (v31)
    {
        g_weather_draw_only = 1;
        g_weather = v31;
        weather_redraw();
        blit_back_to_front(NULL);
    }
    g_in_transition = 0;
    title_logo();
    pal_restore();
    if (!v27)
        opening_wait_until(g_425c28);
    trans_in(12);
    return v27;
}
