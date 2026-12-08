/* msg_show @ 0x4025C0 -- show message n (bytecode 69/6A) */
typedef struct st_4025c0_0 {
    short field_0;
} st_4025c0_0;

extern short g_wave_h_phase;
extern short g_wave_h_amp;
extern int g_front_buffer;
extern int g_pal_cur;
extern int g_434a80;
extern unsigned short g_force_fade;
extern char g_disp_state;
extern unsigned short g_bpp;
extern int g_back_buffer;
extern char g_msg_overlay_active;
extern unsigned short g_can_skip;
extern unsigned short g_skip;
extern int g_msg_data;
extern unsigned short g_auto_skip;
extern unsigned short g_pal_steps;
extern unsigned int g_43c62c;
extern st_4025c0_0 *g_43c63c;

void msg_show(short a0, unsigned short a1, unsigned short a2)
{
    short i;  // ax
    short v11;  // ax
    short v20;  // bx
    unsigned int v21;  // ebp
    int v22;  // eax
    unsigned short v23;  // ax
    unsigned int v24;  // ebp
    short k;  // ax
    short l;  // ax
    short v27;  // ax
    short j;  // ax
    short v13;  // ax
    unsigned int v14;  // 4121
    unsigned int v15;  // eax
    unsigned int v16;  // eax
    unsigned int v17;  // 4144
    unsigned int v18;  // edi
    int v19;  // edi
    int v0;  // [bp-0x3d0]
    int v1;  // [bp-0x3cc]
    int v2;  // [bp-0x3c8]
    int v3;  // [bp-0x3c4]
    unsigned short v4;  // [bp-0x3be]
    unsigned short v5;  // [bp-0x3bc]
    unsigned short v6;  // [bp-0x3ba]
    unsigned int v7;  // [bp-0x3b8]
    int v8;  // [bp-0x3b4]
    char v9;  // [bp-0x3b0]

    g_43c62c = mem_lock(g_front_buffer, v0, v1, v2, v3);
    g_43c63c = g_43c62c + 40;
    i = 128;
    do
    {
        v11 = i + 1;
        *(unsigned short *)&g_43c63c[i] = 229;
        i = v11;
    } while (i < 228);
    j = 236;
    do
    {
        v13 = j + 1;
        *(unsigned short *)&g_43c63c[j] = 229;
        j = v13;
    } while (j < 0x100);
    mem_unlock(g_front_buffer);
    pal_copy_all(&v9, &g_pal_cur);
    pal_set_entry(&g_434a80, 0, 0, 0);
    if (a1 == 1)
        pal_set_black();
    else
        pal_scale(g_pal_steps * 10 / 15, 0);
    v14 = _ccall(5, g_force_fade, 1, 0);
    v4 = -(-(v14 & 1));
    if (g_bpp > 8)
        v4 = 0;
    v7 = mem_lock(g_front_buffer) + 1064;
    v15 = mem_lock(g_back_buffer);
    v16 = mem_wire(g_msg_data);
    msg_overlay_init(16, 10, v16 + *(short *)(v16 + a0 * 2 + 2), 229, 228);
    v17 = _ccall(5, a1, 1, 0);
    v6 = -(-(v17 & 1));
    v19 = (a1 == 1 ? _INSERT(v18, 0, 0) : _INSERT(v18, 0, g_pal_steps * 10 / 15));
    if (a1 == 2)
    {
        g_wave_h_amp = 0;
        g_wave_h_phase = 0;
    }
    else
    {
        g_wave_h_amp = 128;
    }
    while (1)
    {
        v20 = 0;
        v21 = 0;
        v8 = tick();
        v5 = 0;
        do
        {
            v22 = _INSERT(CONCAT(g_wave_h_phase, 0), 0, g_wave_h_phase + v20);
            v20 += 1;
            v23 = sin_deg(v22);
            v24 = v21 + 640;
            wave_blit_line_h(v7 + v21, v21 + v15 + 1064, (short)(g_wave_h_amp * v23 >> 15));
            v21 += 640;
        } while (v20 < 480);
        g_wave_h_phase = g_wave_h_phase + 2;
        if (g_wave_h_phase >= 360)
            g_wave_h_phase = g_wave_h_phase - 360;
        if (!v6)
        {
            if (a1 == 1)
            {
                if ((short)v19 < g_pal_steps)
                {
                    v19 = (g_bpp <= 8 ? _INSERT(v19, 0, (unsigned short)v19 + 3) : _INSERT(v19, 0, (unsigned short)v19 + 6));
                    if ((short)v19 >= g_pal_steps)
                        *(unsigned short *)&v19 = g_pal_steps;
                    pal_scale(v19, 0);
                    if (g_bpp > 8)
                        v5 = 1;
                }
                else
                {
                    v6 = 1;
                }
            }
            else
            {
                if (a1 != 2)
                {
                    v6 = 1;
                }
                else if (g_wave_h_amp >= 128)
                {
                    g_wave_h_amp = 128;
                    v6 = 1;
                }
                else if (v4)
                {
                    g_wave_h_amp = g_wave_h_amp + 1;
                }
                else
                {
                    g_wave_h_amp = g_wave_h_amp + 4;
                }
            }
        }
        else
        {
            if (!g_msg_overlay_active && v6 == 1)
            {
                buf_clear_hi_bit(g_front_buffer);
                v6 = 2;
            }
            else if (v6 == 2)
            {
                if (a2 == 1)
                {
                    if (!(unsigned short)v19)
                        break;
                    v19 = (g_bpp <= 8 ? _INSERT(v19, 0, (unsigned short)v19 - 3) : _INSERT(v19, 0, (unsigned short)v19 - 6));
                    if ((short)v19 < 0)
                        *(unsigned short *)&v19 = 0;
                    pal_scale_all(v19, 0);
                    if (g_bpp > 8)
                        v5 = 1;
                }
                else
                {
                    if (a2 != 2)
                        break;
                    if (g_wave_h_amp <= 0)
                    {
                        g_wave_h_amp = 0;
                        break;
                    }
                    else if (v4)
                    {
                        g_wave_h_amp = g_wave_h_amp - 2;
                    }
                    else
                    {
                        g_wave_h_amp = g_wave_h_amp - 8;
                    }
                }
            }
        }
        if (g_msg_overlay_active)
        {
            msg_overlay_step();
        }
        else if (g_skip == 1 || g_auto_skip == 1 && g_can_skip == 1)
        {
            break;
        }
        if (!v5)
            blit_back_to_front(0);
        wait_since(v8, 1);
    }
    mem_unwire(g_msg_data);
    mem_unlock(g_front_buffer);
    mem_unlock(g_back_buffer);
    g_43c62c = mem_lock(g_front_buffer);
    g_43c63c = g_43c62c + 40;
    k = 128;
    do
    {
        *(short *)&g_43c63c[k] = k;
        k += 1;
    } while (k < 228);
    l = 236;
    do
    {
        v27 = l + 1;
        *(unsigned short *)&g_43c63c[l] = 0;
        l = v27;
    } while (l < 0x100);
    mem_unlock(g_front_buffer);
    if (!a2)
    {
        pal_copy_all(&g_pal_cur, &v9);
        buf_clear_hi_bit(g_front_buffer);
        g_disp_state = 3;
        blit_back_to_front(0);
        return;
    }
    else if (a2 == 1)
    {
        pal_copy_all(&g_pal_cur, &v9);
        pal_set_black();
        bg_load(0);
        buf_clear_show(g_front_buffer);
        pal_fade_black_to_dim(1);
        return;
    }
    else
    {
        if (a2 != 2)
            return;
        buf_copy(g_front_buffer, g_back_buffer);
        pal_copy_all(&g_pal_cur, &v9);
        pal_scale(g_pal_steps * 10 / 15, 0);
        g_disp_state = 3;
        blit_back_to_front(0);
        return;
    }
}
