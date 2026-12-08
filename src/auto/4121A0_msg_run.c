/* msg_run @ 0x4121A0 -- message interpreter; text loop from 0x4122C9, control codes switch at 0x4136CC */
typedef struct ustruct_3 {
    int field_0;
    unsigned int field_4;
    int field_8;
    unsigned int field_c;
} ustruct_3;

extern char g_kinsoku[];
extern char g_4279f9[];
extern char g_input_flags;
extern char g_text_speed;
extern unsigned int g_cd_state;
extern char g_pal_cur[];
extern char g_434891[];
extern char g_434892[];
extern unsigned short g_434b4a[];
extern unsigned short g_434b4c[];
extern unsigned short g_434b4e[];
extern unsigned short g_434b50[];
extern unsigned short g_434b52[];
extern char g_cd_current;
extern char g_bg_shown;
extern char g_434d4c;
extern char g_434d4d;
extern unsigned short g_chr_id[];
extern char g_vars;
extern char g_cd_queued;
extern char g_434dee;
extern char g_434dfd;
extern char g_434dfe;
extern char g_434dff;
extern char g_434e00;
extern char g_434e01;
extern char g_434e02;
extern char g_434e29;
extern unsigned short g_434e32;
extern unsigned short g_434e34;
extern unsigned short g_434e36;
extern unsigned short g_434e38;
extern unsigned short g_434e3a;
extern unsigned short g_force_fade;
extern char g_disp_state;
extern unsigned short g_4394d2;
extern unsigned short g_4394d4;
extern unsigned short g_4394d6;
extern unsigned short g_4394d8;
extern unsigned short g_4394da;
extern unsigned short g_chr_pal_locked;
extern unsigned short g_43b63c;
extern unsigned short g_can_skip;
extern unsigned short g_skip;
extern int g_msg_data;
extern unsigned short g_auto_skip;
extern unsigned short g_script_stop;
extern struct_g_43ca40 g_dirty_rect;

char * msg_run(unsigned short a0, unsigned short a1, char *a2, unsigned short a3, unsigned short a4, unsigned int a5, int a6)
{
    char *v13;  // esi
    unsigned short v14;  // di
    unsigned int v23;  // ebp
    int v113;  // ecx
    unsigned int v24;  // ebp
    unsigned int idx;  // ebx
    unsigned int v26;  // edi
    unsigned int v27;  // ebp
    unsigned short v28;  // ax
    char *iter;  // esi
    unsigned int v30;  // eax
    unsigned int v31;  // ecx
    int v32;  // edx
    unsigned short v15;  // bx
    unsigned short v33;  // ax
    int v34;  // eax
    unsigned short v35;  // cx
    unsigned int index;  // eax
    short v42;  // dx
    unsigned short v16;  // ebp
    short v43;  // dx
    unsigned short v46;  // di
    unsigned short v47;  // di
    int v48;  // ecx
    unsigned short v49;  // ax
    unsigned int v51;  // eax
    char v17;  // 4108
    int v53;  // ecx
    int v54;  // eax
    int v55;  // edx
    int v56;  // eax
    int v57;  // ecx
    unsigned short v58;  // ax
    int v59;  // ecx
    int v60;  // eax
    int v61;  // edx
    int v62;  // eax
    unsigned short v18;  // dx
    int v63;  // ecx
    unsigned short v64;  // ax
    short v65;  // di
    unsigned int v66;  // ebp
    unsigned int v67;  // edi
    char *v68;  // esi
    unsigned short v69;  // di
    unsigned short v70;  // bx
    unsigned short v71;  // ebp
    unsigned short v72;  // di
    unsigned int v19;  // ebx
    unsigned int v73;  // eax
    unsigned int v75;  // ecx
    char *v76;  // esi
    unsigned short v77;  // ax
    unsigned int v78;  // eax
    char *v79;  // esi
    unsigned int v80;  // ebp
    unsigned int v81;  // edi
    char *v82;  // esi
    unsigned int v20;  // ebx
    unsigned short v83;  // di
    unsigned short v84;  // di
    unsigned short v85;  // ax
    unsigned short v86;  // ax
    short v88;  // cx
    short v89;  // cx
    short v90;  // di
    char *v91;  // esi
    unsigned short v92;  // ax
    unsigned int v21;  // edi
    unsigned short v93;  // dx
    int v94;  // eax
    int v95;  // edx
    unsigned short v96;  // cx
    short v97;  // di
    unsigned int v98;  // ebp
    char *v99;  // esi
    unsigned short v100;  // dx
    unsigned short v101;  // ax
    unsigned short v102;  // cx
    unsigned int v22;  // edi
    int v103;  // eax
    int v104;  // edx
    unsigned int v105;  // ecx
    unsigned int v106;  // ecx
    unsigned short v107;  // ax
    short v108;  // di
    unsigned int v109;  // eax
    int v110;  // eax
    int v111;  // ecx
    int v112;  // eax
    unsigned int v0;  // [bp-0x3e4]
    char v1;  // [bp-0x3cf]
    char v2;  // [bp-0x3ce]
    char v3;  // [bp-0x3cd]
    unsigned short v4;  // [bp-0x3cc], Other Possible Types: int
    int v5;  // [bp-0x3cc], Other Possible Types: unsigned int
    unsigned short v6;  // [bp-0x3ca]
    unsigned short v7;  // [bp-0x3c8]
    uint48_t v8;  // [bp-0x3c6], Other Possible Types: unsigned short
    uint48_t v9;  // [bp-0x3c6]
    unsigned int v10;  // [bp-0x3c0]
    char v11;  // [bp-0x3bc]
    char v12[944];  // [bp-0x3b0]

    *(unsigned int *)((char *)&v8 + 2) = 0;
    if (!g_skip)
        input_clear();
    if (a6)
    {
        v13 = a2;
        v10 = mem_lock_once(g_msg_data);
        v14 = a1;
        v15 = a3;
        g_434e32 = (unsigned short)&v13[-1 * v10];
        v16 = a4;
        g_4394d2 = g_434e32;
        g_4394d4 = a0;
        g_4394d6 = v14;
        g_4394d8 = v15;
        g_4394da = v16;
        gs_save_bookmark();
    }
    else
    {
        v14 = a1;
        v13 = a2;
        v15 = a3;
        v16 = a4;
    }
    v17 = g_text_speed;
    g_434e34 = a0;
    v2 = v17;
    v3 = 1;
    v1 = 0;
    g_434e36 = v14;
    g_434e38 = v15;
    g_434e3a = v16;
    while (1)
    {
        v20 = v19;
        v22 = v21;
        v24 = v23;
        idx = v19;
        v26 = v21;
        v27 = v23;
        if (g_skip != 1)
        {
LABEL_412299:
            if (!v1 && v2 && g_input_flags & 48)
            {
                v3 = 0;
                input_clear();
            }
            idx = v20;
            v26 = v22;
            v27 = v24;
            if (g_force_fade == 1)
            {
                v3 = 0;
                idx = v20;
                v26 = v22;
                v27 = v24;
            }
        }
        v28 = *v13;
        v9 = _INSERT(v8, 0, v28);
        iter = v13 + 1;
        if (v28 == 175)
            break;
        if (v28 >= 32)
        {
            v7 = 0;
            v30 = *(char *)&v9 - 37;
            v8 = v9;
            v13 = iter;
            switch (v30)
            {
            case 0:
                wait_confirm();
                v8 = v9;
                v13 = iter;
                goto LABEL_4134d7;
            case 23:
                v13 = iter + 1;
                bg_load(*iter);
                v8 = v9;
                goto LABEL_4134d7;
            case 24:
                v13 = iter + 1;
                bg_erase(*iter);
                v8 = v9;
                goto LABEL_4134d7;
            case 25:
                bg_free();
                v8 = v9;
                v13 = iter;
                goto LABEL_4134d7;
            case 26:
                v13 = iter + 1;
                screen_fill(*iter);
                if (!g_skip)
                    input_clear();
                v3 = 1;
                v8 = v9;
                goto LABEL_4134d7;
            case 27:
                v13 = iter + 1;
                trans_out(*iter);
                if (!g_skip)
                    input_clear();
                v3 = 1;
                v8 = v9;
                goto LABEL_4134d7;
            case 28:
                v13 = iter + 1;
                cg_load_h(*iter);
                if (!g_skip)
                    input_clear();
                v3 = 1;
                v8 = v9;
                goto LABEL_4134d7;
            case 29:
                v13 = iter + 1;
                cg_load_v(*iter);
                if (!g_skip)
                    input_clear();
                v3 = 1;
                v8 = v9;
                goto LABEL_4134d7;
            case 30:
                v32 = _INSERT(CONCAT(v18, 0), 0, *iter);
                v33 = iter[1] * 0x100;
                v34 = _INSERT(CONCAT(v33, 0), 0, v33 + iter[2]);
                v13 = iter + 3;
                chr_load(v32, v34);
                if (!g_skip)
                    input_clear();
                v3 = 1;
                v8 = v9;
                goto LABEL_4134d7;
            case 31:
                v35 = iter[1];
                v13 = iter + 2;
                switch (*iter)
                {
                case 0:
                    if (!v35)
                    {
                        show_back();
                        goto LABEL_41249f;
                    }
                    else
                    {
                        show_back_col(_INSERT(CONCAT(v35, 0), 0, (char)v35 - 1));
                        break;
                    }
                case 1:
                    if (!v35)
                    {
                        chr_wipe_all();
                        goto LABEL_41249f;
                    }
                    else
                    {
                        chr_wipe_col(_INSERT(CONCAT(v35, 0), 0, (char)v35 - 1));
                        break;
                    }
                case 2:
                    if (!v35)
                    {
                        chr_fade_a(4);
                        break;
                    }
                    else
                    {
                        chr_fade_b(_INSERT(CONCAT(v35, 0), 0, (char)v35 - 1));
                        goto LABEL_41249f;
                    }
                case 3:
                    if (!v35)
                    {
                        chr_blinds_all();
                        goto LABEL_41249f;
                    }
                    else
                    {
                        chr_blinds_col(_INSERT(CONCAT(v35, 0), 0, (char)v35 - 1));
                    }
                default:
                    goto LABEL_41249f;
                }
LABEL_41249f:
                if (!g_skip)
                    input_clear();
                v3 = 1;
                v8 = v9;
                goto LABEL_4134d7;
            case 32:
                v13 = iter + 1;
                trans_in(_INSERT(v30, 0, *iter));
                if (!g_skip)
                    input_clear();
                v3 = 1;
                v8 = v9;
                goto LABEL_4134d7;
            case 33:
                blit_back_to_front(&g_dirty_rect.field_0);
                v13 = iter + 1;
                pal_apply_filter(*iter, 1);
                if (!g_skip)
                    input_clear();
                v3 = 1;
                v8 = v9;
                goto LABEL_4134d7;
            case 34:
                v13 = iter + 1;
                g_434dee = *iter;
                v8 = v9;
                goto LABEL_4134d7;
            case 35:
                v13 = iter + 1;
                pal_apply_filter(*iter, 0);
                if (!g_skip)
                    input_clear();
                v3 = 1;
                v8 = v9;
                goto LABEL_4134d7;
            case 60:
                v13 = iter + 2;
                *&(&g_vars)[*iter] = iter[1];
                v8 = v9;
                goto LABEL_4134d7;
            case 61:
                index = *iter;
                v13 = iter + 2;
                (&g_vars)[index] = (&g_vars)[index] + iter[1];
                v8 = v9;
                goto LABEL_4134d7;
            case 75:
                pal_restore();
                v8 = v9;
                v13 = iter;
                goto LABEL_4134d7;
            case 76:
                pal_set_black();
                v8 = v9;
                v13 = iter;
                goto LABEL_4134d7;
            case 77:
                v13 = iter + 1;
                pal_fade_to_black(*iter);
                if (!g_skip)
                    input_clear();
                v3 = 1;
                v8 = v9;
                goto LABEL_4134d7;
            case 78:
                v13 = iter + 1;
                pal_fade_from_black(*iter);
                if (!g_skip)
                    input_clear();
                v3 = 1;
                v8 = v9;
                goto LABEL_4134d7;
            case 79:
                pal_save();
                v8 = v9;
                v13 = iter;
                goto LABEL_4134d7;
            case 80:
                pal_load_saved();
                v8 = v9;
                v13 = iter;
                goto LABEL_4134d7;
            case 81:
                v42 = 0;
                do
                {
                    v43 = v42 + 1;
                    memset(&g_pal_cur[4 * v42], -0x1, 3);
                    v42 = v43;
                } while (v42 < 228);
                pal_restore();
                g_disp_state = 2;
                v8 = v9;
                v13 = iter;
                goto LABEL_4134d7;
            case 82:
                v13 = iter + 1;
                pal_fade_to_white(*iter);
                if (!g_skip)
                    input_clear();
                v3 = 1;
                v8 = v9;
                goto LABEL_4134d7;
            case 83:
                v13 = iter + 1;
                pal_fade_from_white(*iter);
                if (!g_skip)
                    input_clear();
                v3 = 1;
                v8 = v9;
                goto LABEL_4134d7;
            case 84:
                pal_undim();
                if (!g_skip)
                    input_clear();
                v3 = 1;
                v8 = v9;
                v13 = iter;
                goto LABEL_4134d7;
            case 85:
                pal_dim();
                if (!g_skip)
                    input_clear();
                v3 = 1;
                v8 = v9;
                v13 = iter;
                goto LABEL_4134d7;
            case 86:
                v13 = iter + 1;
                pal_fade_black_to_dim(_INSERT(v30, 0, *iter));
                if (!g_skip)
                    input_clear();
                v3 = 1;
                v8 = v9;
                goto LABEL_4134d7;
            case 87:
                v13 = iter + 1;
                pal_fade_dim_to_black(_INSERT(v30, 0, *iter));
                if (!g_skip)
                    input_clear();
                v3 = 1;
                v8 = v9;
                goto LABEL_4134d7;
            case 91:
                v13 = iter + 1;
                v46 = *(v13 - 1);
                v8 = v9;
                if (g_cd_current != v46)
                {
                    if (g_cd_current != 0xff)
                    {
                        cd_mark_finish();
                        cd_fade_out();
                        cd_stop();
                    }
                    v0 = 1;
                    cd_play(v46);
                    v8 = v9;
                    goto LABEL_4134d7;
                }
                break;
            case 92:
                cd_mark_finish();
                v8 = v9;
                v13 = iter;
                goto LABEL_4134d7;
            case 93:
                cd_stop();
                v8 = v9;
                v13 = iter;
                goto LABEL_4134d7;
            case 94:
                v13 = iter + 1;
                v8 = v9;
                goto LABEL_4134d7;
            case 95:
                v13 = iter + 1;
                v8 = v9;
                goto LABEL_4134d7;
            case 96:
                cd_fade_out();
                if (!g_skip)
                    input_clear();
                v3 = 1;
                v8 = v9;
                v13 = iter;
                goto LABEL_4134d7;
            case 97:
                cd_wait_end();
                if (!g_skip)
                    input_clear();
                v3 = 1;
                v8 = v9;
                v13 = iter;
                goto LABEL_4134d7;
            case 98:
                if (g_cd_current != *iter)
                {
                    v13 = iter + 1;
                    g_cd_queued = *iter;
                    v8 = v9;
                    goto LABEL_4134d7;
                }
                else
                {
                    g_cd_queued = 0;
                    if (g_cd_state == 2)
                        g_cd_state = 1;
                    v13 = iter + 1;
                    v8 = v9;
                    goto LABEL_4134d7;
                }
            case 99:
                v13 = iter + 1;
                v47 = *(v13 - 1);
                v8 = v9;
                if (g_cd_current != v47)
                {
                    if (g_cd_current != 0xff)
                    {
                        cd_mark_finish();
                        cd_fade_out();
                        cd_stop();
                    }
                    v0 = 0;
                    cd_play(v47);
                    v8 = v9;
                    goto LABEL_4134d7;
                }
                break;
            case 123:
                v13 = iter + 1;
                se_load(*iter);
                v8 = v9;
                goto LABEL_4134d7;
            case 124:
                se_unload();
                v8 = v9;
                v13 = iter;
                goto LABEL_4134d7;
            case 125:
                v48 = _INSERT(v31, 0, *iter);
                v49 = iter[1];
                v13 = iter + 2;
                se_play(v48, _INSERT(CONCAT(v49, 0), 0, v49 * 20));
                v8 = v9;
                goto LABEL_4134d7;
            case 126:
                se_stop();
                v8 = v9;
                v13 = iter;
                goto LABEL_4134d7;
            case 127:
                v13 = iter + 1;
                v51 = _INSERT(iter, 0, *iter);
                se_nop_a4(v51);
                v8 = v9;
                goto LABEL_4134d7;
            case 128:
                v13 = iter + 1;
                se_nop_a5(_INSERT(v30, 0, *iter));
                v8 = v9;
                goto LABEL_4134d7;
            case 129:
                blit_back_to_front(&g_dirty_rect.field_0);
                se_wait_end();
                if (!g_skip)
                    input_clear();
                v3 = 1;
                v8 = v9;
                v13 = iter;
                goto LABEL_4134d7;
            case 130:
                v13 = iter + 2;
                se_fade_in(*iter, iter[1] * 20);
                v8 = v9;
                goto LABEL_4134d7;
            case 131:
                se_fade_out();
                v8 = v9;
                v13 = iter;
                goto LABEL_4134d7;
            case 139:
                v8 = v9;
                v13 = iter;
                if (!*(unsigned short *)((void*)&v4 + 2))
                {
                    g_434e36 = g_434e36 + 30;
                    g_434e34 = a0;
                    v8 = v9;
                    v13 = iter;
                    goto LABEL_4134d7;
                }
                break;
            case 140:
                g_434e34 = 0;
                v8 = v9;
                v13 = iter;
                if (!*(unsigned short *)((void*)&v4 + 2))
                {
                    g_434e36 = g_434e36 + 30;
                    v8 = v9;
                    v13 = iter;
                    goto LABEL_4134d7;
                }
                break;
            case 141:
                v8 = v9;
                v13 = iter;
                if (!g_force_fade)
                {
                    blit_back_to_front(&g_dirty_rect.field_0);
                    *(unsigned short *)&v53 = g_434e3a;
                    v54 = a6;
                    *(unsigned short *)&v55 = g_434e38;
                    v56 = _INSERT(v54, 0, g_434e36);
                    v57 = _INSERT(v53, 0, g_434e34);
                    v58 = wait_icon_draw(v57, v56, 250, v55, v53, v54);
                    if (g_script_stop)
                        return NULL;
                    if (v58)
                    {
                        iter -= 1;
                        msg_redraw(iter);
                    }
                    v3 = 1;
                    v8 = v9;
                    v13 = iter;
                    goto LABEL_4134d7;
                }
                break;
            case 142:
                blit_back_to_front(&g_dirty_rect.field_0);
                *(unsigned short *)&v59 = g_434e3a;
                v60 = a6;
                *(unsigned short *)&v61 = g_434e38;
                v62 = _INSERT(v60, 0, g_434e36);
                v63 = _INSERT(v59, 0, g_434e34);
                v64 = wait_icon_draw(v63, v62, 253, v61, v59, v60);
                if (g_script_stop)
                {
                    return NULL;
                }
                else if (v64)
                {
                    v13 = iter - 1;
                    msg_redraw(v13);
                    v8 = v9;
                    goto LABEL_4134d7;
                }
                else
                {
                    v3 = 1;
                    v8 = v9;
                    v13 = iter;
                    if (a6)
                    {
                        g_434e32 = (unsigned short)&iter[-1 * v10];
                        g_4394d2 = g_434e32;
                        g_434e34 = 16;
                        g_4394d4 = 16;
                        g_434e36 = 10;
                        g_4394d6 = 10;
                        g_4394d8 = g_434e38;
                        g_4394da = g_434e3a;
                        v8 = v9;
                        v13 = iter;
                        goto LABEL_4134d7;
                    }
                }
            case 143:
                v8 = *iter;
                v13 = iter + 1;
                v8 = (v8 < 8 ? _INSERT(CONCAT(v8, 0), 0, v8 + 228) : _INSERT(CONCAT(v8, 0), 0, 229));
                g_434e38 = *(unsigned short *)&v8;
                goto LABEL_4134d7;
            case 144:
                v8 = *iter;
                v13 = iter + 1;
                v8 = (v8 < 8 ? _INSERT(CONCAT(v8, 0), 0, v8 + 228) : _INSERT(CONCAT(v8, 0), 0, 229));
                g_434e3a = *(unsigned short *)&v8;
                goto LABEL_4134d7;
            case 145:
                v13 = iter + 1;
                v2 = *iter;
                v8 = v9;
                goto LABEL_4134d7;
            case 146:
                if (v3)
                {
                    if (g_can_skip != 1 || g_auto_skip != 1)
                        wait_ticks(*iter);
                    if (!g_skip)
                        input_clear();
                }
                v13 = iter + 1;
                v8 = v9;
                goto LABEL_4134d7;
            case 147:
                v1 = 1;
                v8 = v9;
                v13 = iter;
                goto LABEL_4134d7;
            case 148:
                v13 = iter + 1;
                g_434e34 = *iter * 8;
                a0 = g_434e34;
                v8 = v9;
                goto LABEL_4134d7;
            case 149:
                v13 = iter + 2;
                g_434e36 = *iter + iter[1] * 0x100;
                v8 = v9;
                goto LABEL_4134d7;
            case 150:
                blit_back_to_front(&g_dirty_rect.field_0);
                v65 = 0;
                pal_copy_all(v12, &g_pal_cur[0]);
                do
                {
                    idx = v65 * 4;
                    v65 += 1;
                    g_pal_cur[idx] = g_pal_cur[idx] * 10 / 15;
                    g_434891[idx] = g_434891[idx] * 10 / 15;
                    g_434892[idx] = g_434892[idx] * 10 / 15;
                } while (v65 < 15);
                pal_fade_to_white(1);
                wait_ticks(50);
                pal_fade_from_white(1);
                pal_copy_all(&g_pal_cur[0], v12);
                g_disp_state = 3;
                if (!g_skip)
                    input_clear();
                v3 = 1;
                v8 = v9;
                v13 = iter;
                goto LABEL_4134d7;
            case 151:
                v13 = iter + 1;
                screen_quake(*iter);
                if (!g_skip)
                    input_clear();
                v3 = 1;
                v8 = v9;
                goto LABEL_4134d7;
            case 152: case 153: case 154: case 155:
                *(unsigned short *)&idx = *iter;
                v66 = _INSERT(v27, 0, iter[1]);
                v67 = _INSERT(v26, 0, iter[2]);
                v13 = iter + 3;
                if ((*(unsigned short *)&v9 != 189 || (v8 = v9, (char)idx != g_bg_shown)) && (*(unsigned short *)&v9 != 191 || (v8 = v9, (char)idx != g_434d4c)) && (*(unsigned short *)&v9 != 192 || (v8 = v9, (char)idx != g_434d4d)))
                {
                    show_back();
                    if ((unsigned short)v66 && (unsigned short)v66 != 11)
                    {
                        pal_undim();
                        wait_ticks(20);
                    }
                    if ((unsigned short)v66 != 0xff)
                    {
                        v0 = (!g_434d4c ? 11 : v66);
                        trans_out((!g_434d4c ? 11 : (unsigned short)v66));
                    }
                    switch (*(unsigned int *)&v9 & 0xffff)
                    {
                    case 189: case 190:
                        bg_load(idx);
                        goto LABEL_412d06;
                    case 191:
                        cg_load_v((char)idx);
                        goto LABEL_412d06;
                    case 192:
                        cg_load_h((char)idx);
                    }
LABEL_412d06:
                    if (g_cd_state == 2)
                    {
                        cd_fade_out();
                        if (g_cd_queued)
                        {
                            v0 = 1;
                            cd_play(g_cd_queued);
                        }
                    }
                    g_cd_queued = 0;
                    weather_set(g_434e29);
                    g_434e29 = 0;
                    if ((unsigned short)v67 != 0xff)
                    {
                        v0 = (!g_434d4c ? 11 : v67);
                        trans_in((!g_434d4c ? 11 : v67));
                    }
                    if ((unsigned short)idx && (g_can_skip != 1 || g_auto_skip != 1))
                        wait_ticks(100);
                    pal_dim();
                    msg_redraw(v13);
                    if (!g_skip)
                        input_clear();
                    v3 = 1;
                    v8 = v9;
                    goto LABEL_4134d7;
                }
                break;
            case 156: case 157: case 158:
                v68 = iter + 1;
                chr_pal_lock(1);
                v69 = *(v68 - 1);
                v70 = *v68;
                v71 = v68[1];
                v72 = v69 & 128;
                v13 = v68 + 2;
                idx = _INSERT(CONCAT(v70 * 0x100, 0), 0, v70 * 0x100 + v71);
                *(unsigned short *)&v4 = v69 & 15;
                if (*(unsigned short *)&v9 == 195 || (v8 = v9, g_chr_id[v4 & 0xffff] != (unsigned short)idx))
                {
                    show_back();
                    pal_undim();
                    wait_ticks(20);
                    if (*(unsigned short *)&v9 == 195)
                    {
                        if ((unsigned short)idx != 0xffff && !(v73 = v4 & 0xffff, g_chr_id[v73] == 0xffff || *(char *)((void*)&g_chr_id[v73] + 1) == *(char *)((void*)&idx + 1)))
                        {
                            bg_erase(0);
                            v72 = 128;
                            chr_fade_a(4);
                            chr_pal_lock(0);
                        }
                        else
                        {
                            v72 = 128;
                            bg_erase(0);
                        }
                    }
                    else
                    {
                        if (*(unsigned short *)&v9 == 193)
                        {
                            if ((unsigned short)idx != 0xffff && g_chr_id[v4 & 0xffff] != 0xffff && *(char *)((void*)&g_chr_id[v4 & 0xffff] + 1) != *(char *)((void*)&idx + 1))
                            {
                                bg_erase((char)v4 + 1);
                                chr_fade_b(_INSERT(0, 0, v4), 4);
                                chr_pal_lock(0);
                            }
                            else
                            {
                                bg_erase((char)v4 + 1);
                            }
                        }
                    }
                    chr_load(v4, idx);
                    if (!v72)
                        chr_fade_b(v4);
                    else
                        chr_fade_a(4);
                    if (v71 != 0xff && (g_can_skip != 1 || g_auto_skip != 1))
                        wait_ticks(50);
                    pal_dim();
                    msg_redraw(v13);
                    if (!g_skip)
                        input_clear();
                    v3 = 1;
                    chr_pal_lock(0);
                    v8 = v9;
                    goto LABEL_4134d7;
                }
                break;
            case 159:
                v75 = _INSERT(v31, 0, iter[2]);
                v8 = _INSERT(v9, 0, *iter);
                v76 = iter + 1;
                v77 = *v76;
                v78 = _INSERT(CONCAT(v77, 0), 0, v77 * 0x100);
                v79 = v76 + 1;
                v80 = _INSERT(v27, 0, v79[2]);
                v81 = _INSERT(v26, 0, v79[3]);
                idx = v75 + v78;
                v82 = v79 + 1;
                *(unsigned short *)&v4 = *v82;
                show_back();
                v13 = v82 + 3;
                if ((unsigned short)v80 && (unsigned short)v80 != 11)
                {
                    pal_undim();
                    wait_ticks(20);
                }
                if ((unsigned short)v80 != 0xff)
                {
                    v0 = (!g_434d4c ? 11 : v80);
                    trans_out((!g_434d4c ? 11 : (unsigned short)v80));
                }
                bg_load(v4);
                chr_load(*(unsigned int *)&v8, idx);
                if (g_cd_state == 2)
                {
                    cd_fade_out();
                    if (g_cd_queued)
                    {
                        v0 = 1;
                        cd_play(g_cd_queued);
                    }
                }
                g_cd_queued = 0;
                weather_set(g_434e29);
                g_434e29 = 0;
                if ((unsigned short)v81 != 0xff)
                {
                    v0 = (!g_434d4c ? 11 : v81);
                    trans_in((!g_434d4c ? 11 : v81));
                }
                if (g_can_skip != 1 || g_auto_skip != 1)
                    wait_ticks(100);
                pal_dim();
                msg_redraw(v13);
                if (!g_skip)
                    input_clear();
                v3 = 1;
                goto LABEL_4134d7;
            case 160: case 161:
                chr_pal_lock(1);
                show_back();
                pal_undim();
                wait_ticks(20);
                bg_erase(0);
                if (*(unsigned short *)&v9 == 197)
                {
                    v83 = 3;
                    chr_fade_a(4);
                    do
                    {
                        v84 = v83;
                        v85 = *iter;
                        idx = _INSERT(CONCAT(v85, 0), 0, v85 & 15);
                        v4 = v85;
                        v13 = iter + 3;
                        v86 = *(v13 - 2);
                        v4 = (char)v4 & 128;
                        chr_load(idx, _INSERT(CONCAT(v86 * 0x100, 0), 0, v86 * 0x100 + iter[2]));
                        if (!(char)v4)
                            chr_fade_b(idx);
                        else
                            chr_fade_a(4);
                        v83 = v84 - 1;
                        iter = v13;
                    } while ((v84 - 1) * 0x10000);
                }
                else
                {
                    v88 = 0;
                    do
                    {
                        v89 = v88 + 1;
                        *(unsigned int *)&(&v11)[4 * v88] = 0;
                        v88 = v89;
                    } while (v88 < 3);
                    v90 = 0;
                    do
                    {
                        v91 = iter + 1;
                        v92 = *(v91 - 1);
                        v93 = v91[1];
                        v94 = _INSERT(CONCAT(v92, 0), 0, v92 & 15);
                        v95 = _INSERT(CONCAT(v93, 0), 0, v93 + *v91 * 0x100);
                        iter = v91 + 2;
                        v96 = (unsigned short)v95 & 0xff00;
                        if (v96 == g_chr_pal_locked || v96 == g_43b63c)
                        {
                            chr_load(v94, v95);
                            *(unsigned int *)&(&v11)[4 * v90] = 1;
                        }
                        v90 += 1;
                    } while (v90 < 3);
                    v13 = iter - 9;
                    v97 = 0;
                    chr_fade_a(4);
                    v98 = 0;
                    idx = 0;
                    chr_pal_lock(1);
                    do
                    {
                        v99 = v13 + 1;
                        v100 = *v99;
                        v101 = *(v99 - 1);
                        v102 = v99[1];
                        v103 = _INSERT(CONCAT(v101, 0), 0, v101 & 15);
                        v104 = _INSERT(CONCAT(v100 * 0x100, 0), 0, v100 * 0x100 + v102);
                        v13 = v99 + 2;
                        if (v102 != 0xff && !*(int *)&(&v11)[4 * v97])
                        {
                            v98 = 1;
                            chr_load(v103, v104);
                        }
                        v97 += 1;
                    } while (v97 < 3);
                    if (v98)
                        chr_fade_a(4);
                }
                if (g_can_skip != 1 || g_auto_skip != 1)
                    wait_ticks(50);
                pal_dim();
                msg_redraw(v13);
                if (!g_skip)
                    input_clear();
                v3 = 1;
                chr_pal_lock(0);
                v8 = v9;
                goto LABEL_4134d7;
            case 162:
                v1 = 0;
                v8 = v9;
                v13 = iter;
                goto LABEL_4134d7;
            case 163:
                g_434dfd = 1;
                v13 = iter + 2;
                g_434dfe = *iter;
                g_434dff = *(v13 - 1);
                v8 = v9;
                goto LABEL_4134d7;
            case 164:
                msg_redraw(iter);
                v8 = v9;
                v13 = iter;
                goto LABEL_4134d7;
            case 165:
                claw_effect();
                if (!g_skip)
                    input_clear();
                v3 = 1;
                v8 = v9;
                v13 = iter;
                goto LABEL_4134d7;
            case 166:
                blood_drip(1);
                if (!g_skip)
                    input_clear();
                v3 = 1;
                v8 = v9;
                v13 = iter;
                goto LABEL_4134d7;
            case 167:
                g_434e00 = 1;
                v13 = iter + 2;
                g_434e01 = *iter;
                g_434e02 = *(v13 - 1);
                v8 = v9;
                goto LABEL_4134d7;
            case 168:
                blood_slash(1);
                if (!g_skip)
                    input_clear();
                v3 = 1;
                v8 = v9;
                v13 = iter;
                goto LABEL_4134d7;
            case 169:
                v13 = iter + 2;
                trans_in_push(*(v13 - 2), iter[1]);
                if (!g_skip)
                    input_clear();
                v3 = 1;
                v8 = v9;
                goto LABEL_4134d7;
            case 170:
                v13 = iter + 1;
                weather_set(*iter);
                if (!g_skip)
                    input_clear();
                v3 = 1;
                v8 = v9;
                goto LABEL_4134d7;
            case 172: case 173: case 174: case 175: case 176: case 177:
                v8 = _INSERT(v9, 0, g_434b52[*(unsigned int *)&v9 & 0xffff]);
                v13 = iter;
                if (g_434b52[*(unsigned int *)&v9 & 0xffff] == 0xffff)
                    goto LABEL_4134d7;
                break;
            case 179: case 180: case 181: case 182: case 183: case 184:
                v8 = _INSERT(v9, 0, g_434b50[*(unsigned int *)&v9 & 0xffff]);
                v13 = iter;
                if (g_434b50[*(unsigned int *)&v9 & 0xffff] == 0xffff)
                    goto LABEL_4134d7;
                break;
            case 186: case 187: case 188: case 189: case 190: case 191:
                v8 = _INSERT(v9, 0, g_434b4e[*(unsigned int *)&v9 & 0xffff]);
                v13 = iter;
                if (g_434b4e[*(unsigned int *)&v9 & 0xffff] == 0xffff)
                    goto LABEL_4134d7;
                break;
            case 193: case 194: case 195: case 196: case 197: case 198:
                v8 = _INSERT(v9, 0, g_434b4c[*(unsigned int *)&v9 & 0xffff]);
                v13 = iter;
                if (g_434b4c[*(unsigned int *)&v9 & 0xffff] == 0xffff)
                    goto LABEL_4134d7;
                break;
            case 200: case 201: case 202: case 203: case 204: case 205:
                v8 = _INSERT(v9, 0, g_434b4a[*(unsigned int *)&v9 & 0xffff]);
                v13 = iter;
                if (g_434b4a[*(unsigned int *)&v9 & 0xffff] == 0xffff)
                    goto LABEL_4134d7;
                break;
            case 206:
                v13 = iter + 1;
                chr_pal_lock(*iter);
                v8 = v9;
                goto LABEL_4134d7;
            case 207:
                g_can_skip = 1;
                v8 = v9;
                v13 = iter;
                goto LABEL_4134d7;
            case 208:
                v13 = iter + 1;
                date_set(*iter);
                if (!g_skip)
                    input_clear();
                v3 = 1;
                v8 = v9;
                goto LABEL_4134d7;
            case 209:
                v13 = iter + 1;
                time_set(*iter);
                if (!g_skip)
                    input_clear();
                v3 = 1;
                v8 = v9;
                goto LABEL_4134d7;
            case 210:
                v13 = iter + 1;
                g_434e29 = *iter;
                v8 = v9;
                goto LABEL_4134d7;
            case 211:
                v13 = iter + 1;
                zoom_punch(*iter);
                if (!g_skip)
                    input_clear();
                v3 = 1;
                v8 = v9;
            default:
LABEL_4134d7:
                v24 = v23;
                if (v7)
                {
                    v5 = _INSERT(v4, 2, 0);
                    v24 = v23;
                    v106 = v105;
                    if (g_434e34 >= 592)
                    {
                        v107 = 0;
                        v24 = v23;
                        v106 = v105;
                        if (g_434e34 < 616)
                        {
                            v108 = 0;
                            idx = *(unsigned int *)&v8 & 0xffff;
                            do
                            {
                                v24 = v108 * 2;
                                v106 = g_kinsoku[v24] * 0x100 + g_4279f9[v24];
                                if (v106 == idx)
                                {
                                    v107 = 1;
                                    break;
                                }
                                v108 += 1;
                                v106 = v108;
                            } while (v106 < 37);
                        }
                        if (!v107)
                        {
                            v6 = 1;
                            g_434e36 = g_434e36 + 30;
                            g_434e34 = a0;
                        }
                    }
                    if (*(unsigned short *)&v8)
                    {
                        if (*(unsigned short *)&v8 == 0x1fff)
                            *(unsigned short *)&v8 = 0;
                        v110 = _INSERT(v109, 0, g_434e3a);
                        v111 = _INSERT(v106, 0, g_434e38);
                        v112 = _INSERT(v110, 0, g_434e36);
                        v113 = _INSERT(v111, 0, g_434e34);
                        text_draw_glyph(v113, v112, *(unsigned int *)&v8, v111, v110);
                    }
                    g_434e34 = g_434e34 + 24;
                    if (g_434e34 >= 616)
                    {
                        *(unsigned short *)((char *)&v5 + 2) = 1;
                        g_434e36 = g_434e36 + 30;
                        g_434e34 = a0;
                    }
                    if (v3 && g_skip != 1)
                    {
                        if (g_auto_skip == 1)
                        {
                            if (g_can_skip || !a5)
                                goto LABEL_41362f;
                        }
                        else
                        {
                            if (!a5)
                                goto LABEL_41362f;
                        }
                        wait_ticks(v2);
                    }
LABEL_41362f:
                    v4 = v5;
                    if (!v7 || !(*(unsigned int *)((char *)&v8 + 2) = *(unsigned int *)((void*)&v8 + 2) + 1, v4 = v5, v4 = v5, (int)*(unsigned int *)((void*)&v8 + 2) <= 100))
                        goto LABEL_413648;
                    continue;
                }
                else
                {
LABEL_413648:
                    v20 = idx;
                    pump_messages();
                    *(unsigned int *)((char *)&v8 + 2) = 0;
                    v22 = v21;
                    if (g_skip != 1)
                        goto LABEL_412299;
                    if (g_input_flags & 48)
                    {
                        g_skip = 0;
                        input_clear();
                        continue;
                    }
                }
            }
            goto LABEL_4134d0;
        }
        else
        {
            iter += 1;
            v8 = _INSERT(v9, 0, *(unsigned short *)&v9 * 0x100 + *(iter - 1));
LABEL_4134d0:
            v7 = 1;
            v13 = iter;
            goto LABEL_4134d7;
        }
    }
    if (!g_skip)
        return iter;
    if (!a5)
        return iter;
    blit_back_to_front(&g_dirty_rect.field_0);
    return iter;
}
