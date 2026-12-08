/* weather_rain_step @ 0x4166A0 -- weather_redraw helper for rain (modes 1-3): erase, advance, and draw diagonal streaks */
typedef struct ustruct_3 {
    int field_0;
    unsigned int field_4;
    int field_8;
    unsigned int field_c;
} ustruct_3;

extern unsigned short g_432500;
extern int g_front_buffer;
extern char g_weather;
extern unsigned short g_in_transition;
extern unsigned short g_weather_erase;
extern unsigned short g_weather_draw_only;
extern int g_weather_buf;
extern int g_weather_pos;
extern int g_43cc30;
extern unsigned int g_43cc34;
extern unsigned int g_43cc38;

void weather_rain_step(void)
{
    unsigned int v23;  // d
    unsigned int v28;  // ecx
    unsigned int v29;  // edx
    char *v30;  // eax
    unsigned int v31;  // 4175
    char *v32;  // edi
    char *v33;  // esi
    unsigned int iter;  // ebx
    unsigned int v35;  // edx
    unsigned int l;  // ecx
    unsigned int v37;  // ecx
    unsigned int v24;  // ebx
    char *v38;  // esi
    char *v39;  // edi
    unsigned int v40;  // edx
    unsigned int v41;  // 4097
    unsigned int v42;  // esi
    unsigned int count;  // eax
    int *iter1;  // eax
    unsigned int v45;  // ecx
    unsigned int v46;  // edx
    char *v47;  // eax
    unsigned int v48;  // 4175
    char *v49;  // edi
    char *v50;  // esi
    unsigned int iter2;  // ebx
    unsigned int v52;  // edx
    unsigned int m;  // ecx
    unsigned int v54;  // ecx
    char v55;  // 4105
    char *v56;  // esi
    char *v57;  // edi
    unsigned int v58;  // edx
    char v59;  // 4105
    unsigned int v60;  // 4097
    int v25;  // edi
    unsigned int v26;  // id
    unsigned int v27;  // ac
    int v0;  // [bp-0x58]
    unsigned int v1;  // [bp-0x54]
    char *v2;  // [bp-0x50]
    char *v3;  // [bp-0x4c]
    unsigned int v4;  // [bp-0x48]
    unsigned int v5;  // [bp-0x44]
    unsigned int v6;  // [bp-0x40]
    char *v7;  // [bp-0x3c]
    unsigned int v8;  // [bp-0x38]
    int v9;  // [bp-0x34]
    int v10;  // [bp-0x30]
    int v11;  // [bp-0x2c]
    char *v12;  // [bp-0x28]
    unsigned int v13;  // [bp-0x24]
    char *v14;  // [bp-0x20]
    unsigned int v15;  // [bp-0x1c]
    int *i;  // [bp-0x18]
    int *node;  // [bp-0x14]
    char *v18;  // [bp-0x10]
    unsigned int v19;  // [bp-0xc]
    int v20;  // [bp-0x8], Other Possible Types: unsigned int
    char v21;  // [bp-0x4]

    v23 = 1;
    v12 = mem_lock(g_weather_buf, v9, v10, v11);
    v15 = 0;
    v13 = mem_lock(g_front_buffer) + 1064;
    if (g_weather_draw_only != 1)
    {
        i = &g_weather_pos;
        v18 = v12;
        do
        {
            v28 = *i;
            v29 = i[1];
            v19 = v28;
            v20 = v29;
            v30 = -(v29 * 640) + v13 + v28;
            v14 = v30 + 306560;
            v31 = _ccall(3, v30, 306560, 0);
            v8 = v31 | 0x202 | v23 & 0x400 | v26 * 0x200000 & 0x200000 | v27 * 0x40000 & 0x40000;
            v7 = v14;
            v6 = v28;
            v5 = v29;
            v4 = v24;
            v3 = &v8;
            v2 = &v21;
            v0 = v25;
            v32 = v14;
            v33 = v18;
            iter = v19;
            v35 = v20;
            l = 32;
            do
            {
                v37 = l;
                if (iter < 640 && v35 < 480 && *v33 < 220 && *v32 >= 220 && *v32 < 228)
                    *v32 = *v33;
                v38 = v33 + 1;
                v39 = v32 - 640;
                v40 = v35 + 1;
                if (iter < 640 && v40 < 480 && *v38 < 220 && *v39 >= 220 && *v39 < 228)
                    *v39 = *v38;
                v33 = v38 + 1;
                v32 = v39 - 639;
                iter += 1;
                v35 = v40 + 1;
                l = v37 - 1;
            } while (l);
            v24 = v4;
            v25 = v0;
            v41 = v8;
            v23 = (v41 >> 10 & 1 ? 0xffffffff : 1);
            v26 = v41 >> 21 & 1;
            v27 = v41 >> 18 & 1;
            v18 += 0x100;
            i += 2;
        } while (i < &g_43cc30);
    }
    v42 = 0;
    if (!g_in_transition)
    {
        v42 = 1;
        g_43cc34 = GetTickCount();
    }
    else
    {
        count = GetTickCount();
        if (count - g_43cc34 > 80)
        {
            v42 = 1;
            g_43cc34 = count;
        }
    }
    if (v42)
    {
        iter1 = &g_weather_pos;
        v24 = 3;
        v42 = 544;
        do
        {
            v19 = *iter1 + 32;
            v20 = iter1[1] + 64;
            if ((int)v19 >= 672)
                v19 += 0xfffffd40;
            if (g_weather != 3 && v20 >= 544)
                v20 -= 608;
            iter1 += 2;
            *(unsigned int *)((char *)iter1 - 8) = v19;
            v25 = v20;
            *(int *)((char *)iter1 - 4) = v25;
        } while (iter1 < &g_43cc30);
        g_43cc38 = g_43cc38 + 1;
    }
    if (g_weather_erase != 1)
    {
        node = &g_weather_pos;
        v18 = v12;
        do
        {
            v45 = *node;
            v46 = node[1];
            v19 = v45;
            v20 = v46;
            v47 = -(v46 * 640) + v13 + v45;
            v14 = v47 + 306560;
            v48 = _ccall(3, v47, 306560, 0);
            v8 = v48 | 0x202 | v23 & 0x400 | v26 * 0x200000 & 0x200000 | v27 * 0x40000 & 0x40000;
            v7 = v14;
            v6 = v45;
            v5 = v46;
            v4 = v24;
            v3 = &v8;
            v2 = &v21;
            v1 = v42;
            v0 = v25;
            v49 = v14;
            v50 = v18;
            iter2 = v19;
            v52 = v20;
            m = 32;
            do
            {
                v54 = m;
                if (iter2 < 640 && v52 < 480)
                {
                    v15 = 1;
                    v55 = *v49;
                    *v50 = *v49;
                    if (v55 < 220)
                        *v49 = ((char)v54 - 1 >> 2) - 36;
                }
                v56 = v50 + 1;
                v57 = v49 - 640;
                v58 = v52 + 1;
                if (iter2 < 640 && v58 < 480)
                {
                    v15 = 1;
                    v59 = *v57;
                    *v56 = *v57;
                    if (v59 < 220)
                        *v57 = ((char)v54 - 1 >> 2) - 36;
                }
                v50 = v56 + 1;
                v49 = v57 - 639;
                iter2 += 1;
                v52 = v58 + 1;
                m = v54 - 1;
            } while (m);
            v24 = v4;
            v42 = v1;
            v25 = v0;
            v60 = v8;
            v23 = (v60 >> 10 & 1 ? 0xffffffff : 1);
            v26 = v60 >> 21 & 1;
            v27 = v60 >> 18 & 1;
            v18 += 0x100;
            node += 2;
        } while (node < &g_43cc30);
    }
    else
    {
        g_weather = 0;
    }
    g_43cc30 = g_43cc30 + 1;
    g_weather_draw_only = 0;
    g_weather_erase = 0;
    if (!v15 && g_weather == 3)
        g_weather = 0;
    g_432500 = 1;
    if (!g_in_transition)
        blit_back_to_front(NULL);
    mem_unlock(g_front_buffer);
    mem_unlock(g_weather_buf);
    return;
}
