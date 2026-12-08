/* script_run @ 0x40CA90 -- bytecode interpreter; switch on opcode - 0x20 at 0x40CAC0 (index 0x40DC98, jumps 0x40DB08) */
typedef struct ustruct_3 {
    int field_0;
    unsigned int field_4;
    int field_8;
    unsigned int field_c;
} ustruct_3;

typedef struct ustruct_5 {
    unsigned short field_0;
    char field_2;
    char padding_3[3];
    char field_6;
    char padding_7[15];
    unsigned short field_16;
    char padding_18[2];
    unsigned short field_1a;
} ustruct_5;

typedef struct st_40ca90_0 {
    char field_0;
} st_40ca90_0;

extern st_40ca90_0 *g_gs_now;
extern char g_input_flags;
extern int g_front_buffer;
extern unsigned int g_cd_state;
extern char g_pal_cur;
extern ustruct_5 *g_script_pos;
extern unsigned short g_script_num;
extern char g_cd_current;
extern char g_vars;
extern char g_434de2;
extern char g_cd_queued;
extern char g_434dee;
extern char g_434dfb;
extern char g_434dfd;
extern char g_434dfe;
extern char g_434dff;
extern char g_434e00;
extern char g_434e01;
extern char g_434e02;
extern char g_434e03;
extern char g_434e04;
extern char g_434e05;
extern char g_434e06;
extern char g_434e07;
extern char g_434e08;
extern char g_434e09;
extern char g_434e0a;
extern char g_434e0b;
extern char g_434e10;
extern char g_434e29;
extern char g_seen_flags;
extern char g_have_prev;
extern char g_disp_state;
extern char g_4370b0;
extern char g_43713f;
extern char g_437149;
extern char g_43714a;
extern char g_43718e;
extern unsigned int g_back_buffer;
extern char g_save_slot;
extern unsigned short g_can_skip;
extern int g_event_data;
extern int g_font;
extern int g_msg_data;
extern unsigned short g_script_stop;
extern struct_g_43ca40 g_dirty_rect;

void script_run(void)
{
    void* v12;  // esi
    unsigned int v13;  // ebx
    char v22;  // bl
    char *v23;  // edi
    char *v24;  // eax
    int v27;  // edx
    unsigned short v28;  // ax
    int v29;  // eax
    char v30;  // dl
    unsigned int v14;  // ebx
    unsigned int idx;  // eax
    unsigned int idx1;  // eax
    unsigned int index;  // eax
    int v39;  // eax
    int v40;  // eax
    int v41;  // ebx
    void* iter;  // esi
    unsigned int v42;  // edi
    short v45;  // dx
    short v46;  // dx
    short v51;  // cx
    unsigned int v16;  // eax
    short v52;  // ax
    unsigned short v53;  // ax
    unsigned int v54;  // eax
    short v55;  // dx
    char *v56;  // edi
    short v57;  // dx
    short v58;  // ax
    short v59;  // ax
    short v60;  // ax
    short v61;  // ax
    void* v17;  // esi
    short v62;  // ax
    short v63;  // ax
    short v64;  // ax
    unsigned short v65;  // ax
    short v66;  // bx
    short v67;  // bx
    char v68;  // al
    short v71;  // di
    char v18;  // 4135
    short v72;  // di
    unsigned int v73;  // ebp
    unsigned short v74;  // ax
    int v75;  // eax
    int v76;  // ecx
    unsigned int v77;  // eax
    char v19;  // bl
    void* v20;  // esi
    char v21;  // 4135
    unsigned int v0;  // [bp-0x20]
    int v1;  // [bp-0x1c]
    int v2;  // [bp-0x18]
    int v3;  // [bp-0x14]
    int v4;  // [bp-0x10]
    char v5;  // [bp-0xc]
    char v6;  // [bp-0xb]
    unsigned short v7;  // [bp-0xa]
    void* v8;  // [bp-0x8], Other Possible Types: char
    int v9;  // [bp-0x4]
    int v10;  // [bp+0x0]

    v8 = mem_wire(g_event_data, v1, v2, v3, v4);
    v7 = 1;
    v12 = v8 + (short)g_script_pos;
    while (1)
    {
        iter = v12 + 1;
        *(unsigned short *)&g_script_pos = v12 - v8;
        v5 = *((char *)iter - 1);
        v16 = *((char *)iter - 1) - 32;
        switch (v16)
        {
        case 1:
            v12 = op21_subcommand(iter);
            if (g_script_stop)
            {
                v7 = 0;
                goto LABEL_40dad6;
            }
            continue;
        case 2:
            *(short *)&g_script_pos = *(short *)((char *)v8 + 2 * *(char *)iter + 2);
            script_run();
            v12 = v8 + (unsigned short)(iter - v8) + 1;
            goto LABEL_40dad6;
        case 3:
            v12 = iter + 1;
            wait_ticks(*(char *)iter);
            goto LABEL_40dad6;
        case 4:
            *(unsigned short *)&g_script_pos = (unsigned short)(iter - v8) - 1;
            gs_save_tmp();
            blit_back_to_front(&g_dirty_rect.field_0);
            if (g_disp_state == 1)
                pal_dim();
            if (!g_disp_state)
                pal_fade_black_to_dim(1);
            v12 = choice_run(iter);
            if (g_script_stop || (g_have_prev = 1, gs_commit_prev(), g_script_stop))
            {
                v7 = 0;
                goto LABEL_40dad6;
            }
            continue;
        case 5:
            wait_confirm();
            v12 = iter;
            goto LABEL_40dad6;
        case 6:
            *(unsigned short *)&g_script_pos = iter - v8;
            gs_save_prev();
            v12 = iter;
            goto LABEL_40dad6;
        case 7:
            game_load(1);
            v12 = iter;
            goto LABEL_40dad6;
        case 8:
            v8 = (char)iter[1];
            v5 = (char)iter[2];
            mem_unwire(g_event_data);
            v0 = 1;
            script_load(*(char *)iter * 0x100 + v8);
            v8 = mem_wire(g_event_data);
            *(short *)&g_script_pos = *(short *)((char *)v8 + 2 * v5 + 2);
            v12 = (short)g_script_pos + v8;
            goto LABEL_40dad6;
        case 9:
            *(short *)&g_script_pos = *(short *)((char *)v8 + 2 * *(char *)iter + 2);
            v12 = (short)g_script_pos + v8;
            goto LABEL_40dad6;
        case 10:
            mem_unwire(g_event_data);
            v0 = 1;
            script_load(g_434e0b + 49);
            v8 = mem_wire(g_event_data);
            *(short *)&g_script_pos = (short)v8[4];
            v12 = v8 + (short)g_script_pos;
            goto LABEL_40dad6;
        case 11:
            *(unsigned short *)&g_script_pos = (unsigned short)(iter - v8) - 1;
            gs_save_tmp();
            if (g_disp_state == 1)
                pal_dim();
            if (!g_disp_state)
                pal_fade_black_to_dim(1);
            g_434e10 = 0;
            blit_back_to_front(&g_dirty_rect.field_0);
            v12 = place_choice_run(iter);
            if (g_script_stop || (g_have_prev = 1, gs_commit_prev(), g_script_stop))
            {
                v7 = 0;
                goto LABEL_40dad6;
            }
            continue;
        case 12:
            place_choice_clear();
            v12 = iter;
            goto LABEL_40dad6;
        case 13:
            v17 = iter + 2;
            g_434e03 = *(char *)iter;
            v12 = v17 + 1;
            g_434e04 = *((char *)v17 - 1);
            v18 = *((char *)v12 - 1);
            g_434e06 = 0;
            g_434e05 = v18;
            goto LABEL_40dad6;
        case 14:
            v19 = g_434e03;
            v8 = g_434e04;
            v5 = g_434e05;
            g_434e03 = 0;
            g_434e04 = 0;
            g_434e05 = 0;
            mem_unwire(g_event_data);
            v0 = 1;
            script_load(v19 * 0x100 + v8);
            v8 = mem_wire(g_event_data);
            *(short *)&g_script_pos = *(short *)((char *)v8 + 2 * v5 + 2);
            v12 = (short)g_script_pos + v8;
            goto LABEL_40dad6;
        case 15:
            v20 = iter + 2;
            g_434e07 = *(char *)iter;
            v12 = v20 + 1;
            g_434e08 = *((char *)v20 - 1);
            v21 = *((char *)v12 - 1);
            g_434e0a = 0;
            g_434e09 = v21;
            goto LABEL_40dad6;
        case 16:
            v22 = g_434e07;
            v8 = g_434e08;
            v5 = g_434e09;
            g_434e07 = 0;
            g_434e08 = 0;
            g_434e09 = 0;
            mem_unwire(g_event_data);
            v0 = 1;
            script_load(v22 * 0x100 + v8);
            v8 = mem_wire(g_event_data);
            *(short *)&g_script_pos = *(short *)((char *)v8 + 2 * v5 + 2);
            v12 = (short)g_script_pos + v8;
            goto LABEL_40dad6;
        case 17:
            g_can_skip = 1;
            v12 = iter;
            goto LABEL_40dad6;
        case 18:
            v12 = iter + 1;
            date_set(*(char *)iter);
            goto LABEL_40dad6;
        case 19:
            v12 = iter + 1;
            time_set(*(char *)iter);
            goto LABEL_40dad6;
        case 20:
            v23 = &(&g_vars)[*(char *)iter];
            if ((int)(*v23 + (char)iter[1]) > 0xff)
            {
                v12 = iter + 2;
                *v23 = 0xff;
                goto LABEL_40dad6;
            }
            else
            {
                v12 = iter + 2;
                *v23 = *v23 + (char)iter[1];
                goto LABEL_40dad6;
            }
        case 21:
            v24 = &(&g_vars)[*(char *)iter];
            if (*v24 <= (char)(char)iter[1])
            {
                v12 = iter + 2;
                *v24 = 0;
                goto LABEL_40dad6;
            }
            else
            {
                v12 = iter + 2;
                *v24 = *v24 - (char)iter[1];
                goto LABEL_40dad6;
            }
        case 28:
            v12 = iter + 1;
            bg_load(*(char *)iter);
            goto LABEL_40dad6;
        case 29:
            v12 = iter + 1;
            bg_erase(*(char *)iter);
            goto LABEL_40dad6;
        case 30:
            bg_free();
            v12 = iter;
            goto LABEL_40dad6;
        case 31:
            v12 = iter + 1;
            screen_fill(*(char *)iter);
            buf_copy(g_front_buffer, g_back_buffer);
            blit_back_to_front(NULL);
            goto LABEL_40dad6;
        case 32:
            v12 = iter + 1;
            trans_out(*(char *)iter);
            goto LABEL_40dad6;
        case 33:
            v12 = iter + 1;
            cg_load_h(_INSERT(v16, 0, *(char *)iter));
            goto LABEL_40dad6;
        case 34:
            v12 = iter + 1;
            cg_load_v(_INSERT(v16, 0, *(char *)iter));
            goto LABEL_40dad6;
        case 35:
            *(char *)&v27 = *(char *)iter;
            v28 = (char)iter[1] * 0x100;
            v29 = _INSERT(CONCAT(v28, 0), 0, v28 + (char)iter[2]);
            v12 = iter + 3;
            chr_load(v27, v29);
            goto LABEL_40dad6;
        case 36:
            v30 = (char)iter[1];
            v12 = iter + 2;
            switch (*(char *)iter)
            {
            case 0:
                if (!v30)
                {
                    show_back();
                    break;
                }
                else
                {
                    show_back_col(_INSERT(CONCAT(v30, 0), 0, v30 - 1));
                    break;
                }
            case 1:
                if (!v30)
                {
                    chr_wipe_all();
                    break;
                }
                else
                {
                    chr_wipe_col(_INSERT(CONCAT(v30, 0), 0, v30 - 1));
                    break;
                }
            case 2:
                if (!v30)
                {
                    chr_fade_a(4);
                    break;
                }
                else
                {
                    chr_fade_b(_INSERT(CONCAT(v30, 0), 0, v30 - 1));
                    break;
                }
            case 3:
                if (!v30)
                {
                    chr_blinds_all();
                    break;
                }
                else
                {
                    chr_blinds_col(_INSERT(CONCAT(v30, 0), 0, v30 - 1));
                    break;
                }
            default:
                break;
            }
            goto LABEL_40dad6;
        case 37:
            v12 = iter + 1;
            trans_in(_INSERT(v16, 0, *(char *)iter));
            goto LABEL_40dad6;
        case 38:
            v12 = iter + 1;
            pal_apply_filter(*(char *)iter, 1);
            goto LABEL_40dad6;
        case 39:
            v12 = iter + 1;
            g_434dee = *(char *)iter;
            goto LABEL_40dad6;
        case 40:
            v12 = iter + 1;
            pal_apply_filter(*(char *)iter, 0);
            goto LABEL_40dad6;
        case 41:
            v12 = iter + 2;
            trans_in_push(*((char *)v12 - 2), (char)iter[1]);
            goto LABEL_40dad6;
        case 42:
            v12 = iter + 1;
            weather_set(*(char *)iter);
            goto LABEL_40dad6;
        case 43:
            v12 = iter + 1;
            g_434e29 = *(char *)iter;
            goto LABEL_40dad6;
        case 53:
            v12 = iter + *(char *)iter + 1;
            goto LABEL_40dad6;
        case 54:
            if (*&(&g_vars)[*(char *)iter] == (char)iter[1])
                iter += (char)iter[2];
            v12 = iter + 3;
            goto LABEL_40dad6;
        case 55:
            if (*&(&g_vars)[*(char *)iter] != (char)iter[1])
                iter += (char)iter[2];
            v12 = iter + 3;
            goto LABEL_40dad6;
        case 56:
            if ((char)*&(&g_vars)[*(char *)iter] > (char)(char)iter[1])
                iter += (char)iter[2];
            v12 = iter + 3;
            goto LABEL_40dad6;
        case 57:
            if ((char)*&(&g_vars)[*(char *)iter] < (char)(char)iter[1])
                iter += (char)iter[2];
            v12 = iter + 3;
            goto LABEL_40dad6;
        case 58:
            if ((char)*&(&g_vars)[*(char *)iter] >= (char)(char)iter[1])
                iter += (char)iter[2];
            v12 = iter + 3;
            goto LABEL_40dad6;
        case 59:
            if ((char)*&(&g_vars)[*(char *)iter] <= (char)(char)iter[1])
                iter += (char)iter[2];
            v12 = iter + 3;
            goto LABEL_40dad6;
        case 60:
            if ((char)script_test_flag("$"))
                iter += *(char *)iter;
            v12 = iter + 1;
            goto LABEL_40dad6;
        case 61:
            if (!(char)script_test_flag("$"))
                iter += *(char *)iter;
            v12 = iter + 1;
            goto LABEL_40dad6;
        case 62:
            if (*&(&g_vars)[*(char *)iter] & 1 << ((char)iter[1] & 31))
                iter += (char)iter[2];
            v12 = iter + 3;
            goto LABEL_40dad6;
        case 63:
            if (!(*&(&g_vars)[*(char *)iter] & 1 << ((char)iter[1] & 31)))
                iter += (char)iter[2];
            v12 = iter + 3;
            goto LABEL_40dad6;
        case 64:
            if (g_input_flags & 32)
                iter += *(char *)iter;
            v12 = iter + 1;
            goto LABEL_40dad6;
        case 65:
            v12 = iter + 2;
            *&(&g_vars)[*(char *)iter] = (char)iter[1];
            goto LABEL_40dad6;
        case 66:
            idx = *(char *)iter;
            v12 = iter + 2;
            (&g_vars)[idx] = (&g_vars)[idx] + (char)iter[1];
            goto LABEL_40dad6;
        case 67:
            if ((char)iter[2])
            {
                idx1 = *(char *)iter;
                v12 = iter + 3;
                (&g_vars)[idx1] = (&g_vars)[idx1] | (char)(1 << ((char)iter[1] & 31));
                goto LABEL_40dad6;
            }
            else
            {
                index = *(char *)iter;
                v12 = iter + 3;
                (&g_vars)[index] = (&g_vars)[index] & ~(char)(1 << ((char)iter[1] & 31));
                goto LABEL_40dad6;
            }
        case 73: case 74:
            if (g_434dfd)
            {
                g_434dfd = 0;
                v39 = _INSERT(v16, 0, *(char *)iter);
                history_push(v39);
                mem_wire(g_front_buffer);
                mem_wire(g_font);
                msg_show(*(char *)iter, g_434dfe, g_434dff);
                mem_unwire(g_font);
                v12 = iter + 1;
                mem_unwire(g_front_buffer);
                goto LABEL_40dad6;
            }
            else if (g_434e00)
            {
                g_434e00 = 0;
                v40 = _INSERT(v16, 0, *(char *)iter);
                history_push(v40);
                mem_wire(g_front_buffer);
                mem_wire(g_font);
                msg_show_wave_v(*(char *)iter, g_434e01, g_434e02);
                mem_unwire(g_font);
                v12 = iter + 1;
                mem_unwire(g_front_buffer);
                goto LABEL_40dad6;
            }
            else
            {
                if (g_disp_state == 1)
                    pal_dim();
                if (!g_disp_state)
                    pal_fade_black_to_dim(1);
                v41 = _INSERT(v14, 0, *(char *)iter);
                v12 = iter + 1;
                history_push(v41);
                v42 = mem_wire(g_msg_data);
                mem_wire(g_front_buffer);
                mem_wire(g_font);
                msg_run(16, 10, v42 + *(short *)(v42 + (char)v41 * 2 + 2), 229, 228, 1, 1);
                mem_unwire(g_font);
                mem_unwire(g_front_buffer);
                mem_unwire(g_msg_data);
                if (g_script_stop)
                {
                    v7 = 0;
                    goto LABEL_40dad6;
                }
                else if (v5 == 106)
                {
                    show_back();
                    goto LABEL_40dad6;
                }
            }
        case 75:
            show_back();
            v12 = iter;
            goto LABEL_40dad6;
        case 76:
            v12 = iter + 1;
            goto LABEL_40dad6;
        case 80:
            pal_restore();
            v12 = iter;
            goto LABEL_40dad6;
        case 81:
            pal_set_black();
            v12 = iter;
            goto LABEL_40dad6;
        case 82:
            v12 = iter + 1;
            pal_fade_to_black(_INSERT(v16, 0, *(char *)iter));
            goto LABEL_40dad6;
        case 83:
            v12 = iter + 1;
            pal_fade_from_black(_INSERT(v16, 0, *(char *)iter));
            goto LABEL_40dad6;
        case 84:
            pal_save();
            v12 = iter;
            goto LABEL_40dad6;
        case 85:
            pal_load_saved();
            v12 = iter;
            goto LABEL_40dad6;
        case 86:
            v45 = 0;
            do
            {
                v46 = v45 + 1;
                memset(&(&g_pal_cur)[4 * v45], -0x1, 3);
                v45 = v46;
            } while (v45 < 228);
            pal_restore();
            g_disp_state = 2;
            v12 = iter;
            goto LABEL_40dad6;
        case 87:
            v12 = iter + 1;
            pal_fade_to_white(_INSERT(v16, 0, *(char *)iter));
            goto LABEL_40dad6;
        case 88:
            v12 = iter + 1;
            pal_fade_from_white(_INSERT(v16, 0, *(char *)iter));
            goto LABEL_40dad6;
        case 89:
            pal_undim();
            v12 = iter;
            goto LABEL_40dad6;
        case 90:
            pal_dim();
            v12 = iter;
            goto LABEL_40dad6;
        case 91:
            v12 = iter + 1;
            pal_fade_black_to_dim(_INSERT(v16, 0, *(char *)iter));
            goto LABEL_40dad6;
        case 92:
            v12 = iter + 1;
            pal_fade_dim_to_black(_INSERT(v16, 0, *(char *)iter));
            goto LABEL_40dad6;
        case 93:
            v12 = iter + 1;
            chr_pal_lock(*(char *)iter);
            goto LABEL_40dad6;
        case 96:
            v12 = iter + 1;
            if (*(char *)iter != g_cd_current)
            {
                if (g_cd_current != 0xff)
                {
                    cd_mark_finish();
                    cd_fade_out();
                    cd_stop();
                }
                v0 = 1;
                cd_play(*(char *)iter);
                goto LABEL_40dad6;
            }
            continue;
        case 97:
            cd_mark_finish();
            v12 = iter;
            goto LABEL_40dad6;
        case 98:
            cd_stop();
            v12 = iter;
            goto LABEL_40dad6;
        case 99:
            v12 = iter + 1;
            goto LABEL_40dad6;
        case 100:
            v12 = iter + 1;
            goto LABEL_40dad6;
        case 101:
            cd_fade_out();
            v12 = iter;
            goto LABEL_40dad6;
        case 102:
            cd_wait_end();
            v12 = iter;
            goto LABEL_40dad6;
        case 103:
            if (g_cd_current != *(char *)iter)
            {
                v12 = iter + 1;
                g_cd_queued = *(char *)iter;
                goto LABEL_40dad6;
            }
            else
            {
                g_cd_queued = 0;
                if (g_cd_state == 2)
                    g_cd_state = 1;
                v12 = iter + 1;
                goto LABEL_40dad6;
            }
        case 104:
            v12 = iter + 1;
            if (*(char *)iter != g_cd_current)
            {
                if (g_cd_current != 0xff)
                {
                    cd_mark_finish();
                    cd_fade_out();
                    cd_stop();
                }
                v0 = 0;
                cd_play(*(char *)iter);
                goto LABEL_40dad6;
            }
            continue;
        case 112:
            v51 = *(char *)iter * 0x100 + (char)iter[1];
            v12 = iter + 2;
            v52 = (int)(v51 + (v51 >> 31 & 7)) >> 3;
            if (v52 < 0x200)
            {
                *&(&g_seen_flags)[v52] = *&(&g_seen_flags)[v52] | (char)(1 << ((char)(((v51 ^ v51 >> 31) - (v51 >> 31) & 7 ^ v51 >> 31) - (v51 >> 31)) & 31));
                goto LABEL_40dad6;
            }
            continue;
        case 113:
            op91_nop();
            v12 = iter;
            goto LABEL_40dad6;
        case 114:
            v12 = iter + 1;
            screen_quake(*(char *)iter);
            goto LABEL_40dad6;
        case 115:
            v53 = random_byte(2);
            v54 = (char)iter[1] * v53;
            v12 = iter + 2;
            *&(&g_vars)[*((char *)v12 - 2)] = v54 + ((int)(v54) >> 31 & 0xff) >> 8;
            goto LABEL_40dad6;
        case 116:
            v9 = mem_alloc(9028, "save tmp");
            v55 = 0;
            v56 = mem_lock(v9);
            do
            {
                v57 = v55 + 1;
                v56[v55] = *(char *)&g_gs_now[v55];
                v55 = v57;
            } while ((unsigned short)v55 < 9028);
            save_read_slot(g_save_slot);
            v58 = 80;
            if (v56[442] == 1)
            {
                do
                {
                    v59 = v58 + 1;
                    *&(&g_4370b0)[v58] = v56[288 + v58];
                    v58 = v59;
                } while (v58 < 140);
                v60 = 0;
                do
                {
                    v61 = v60 + 1;
                    *&(&g_43718e)[v60] = v56[0x1fe + v60];
                    v60 = v61;
                } while (v60 < 0x200);
                g_437149 = 0;
                g_43713f = 1;
            }
            else
            {
                do
                {
                    v62 = v58 + 1;
                    *&(&g_4370b0)[v58] = v56[288 + v58];
                    v58 = v62;
                } while (v58 < 140);
                v63 = 0;
                do
                {
                    v64 = v63 + 1;
                    *&(&g_43718e)[v63] = v56[0x1fe + v63];
                    v63 = v64;
                } while (v63 < 0x200);
                if (g_437149 != 0xff)
                    g_437149 = g_437149 + 1;
            }
            g_43714a = 0;
            if ((short)(g_script_num & 0xfff8) < 0x1000)
            {
                v65 = g_script_num >> 3;
                *&(&g_43718e)[v65] = *&(&g_43718e)[v65] | (char)(1 << ((char)g_script_num & 7 & 31));
            }
            v66 = 0;
            save_write_slot(g_save_slot);
            do
            {
                v67 = v66 + 1;
                *(char *)&g_gs_now[v66] = v56[v66];
                v66 = v67;
            } while ((unsigned short)v66 < 9028);
            sys_save_merge();
            handle_free(&v10);
            v12 = iter;
            goto LABEL_40dad6;
        case 117:
            g_have_prev = 0;
            v68 = *(char *)iter;
            if (!*(char *)iter)
            {
                v12 = iter + 1;
                staff_roll_credits(_INSERT(CONCAT(v68, 0), 0, v68));
                goto LABEL_40dad6;
            }
            else
            {
                v12 = iter + 1;
                staff_roll_lyrics(_INSERT(CONCAT(v68, 0), 0, v68));
                goto LABEL_40dad6;
            }
        case 118:
            v71 = 0;
            v12 = iter + 1;
            v5 = *(char *)iter;
            v6 = 0;
            do
            {
                if (*&(&g_434de2)[(int)(v71 + (v71 >> 31 & 7)) >> 3] & 1 << ((char)(((v71 ^ v71 >> 31) - (v71 >> 31) & 7 ^ v71 >> 31) - (v71 >> 31)) & 31))
                    v6 += 1;
                v71 += 1;
            } while (v71 < 80);
            if (v5 < 80)
                *&(&g_434de2)[v5 >> 3] = *&(&g_434de2)[v5 >> 3] | (char)(1 << (v5 & 7 & 31));
            v5 = 0;
            v72 = 0;
            do
            {
                v73 = 1 << ((char)(((v72 ^ v72 >> 31) - (v72 >> 31) & 7 ^ v72 >> 31) - (v72 >> 31)) & 31);
                if (*&(&g_434de2)[(int)(v72 + (v72 >> 31 & 7)) >> 3] & v73)
                    v5 += 1;
                v72 += 1;
            } while (v72 < 80);
            g_434dfb = 0;
            if (v5 == 0x11 && v6 == 16)
            {
                g_434dfb = 1;
                goto LABEL_40dad6;
            }
            continue;
        case 119:
            claw_effect();
            v12 = iter;
            goto LABEL_40dad6;
        case 120:
            blood_drip(1);
            v12 = iter;
            goto LABEL_40dad6;
        case 121:
            blood_slash(1);
            v12 = iter;
            goto LABEL_40dad6;
        case 122:
            v12 = iter + 1;
            zoom_punch(*(char *)iter);
            goto LABEL_40dad6;
        case 128:
            v12 = iter + 1;
            se_load(*(char *)iter);
            goto LABEL_40dad6;
        case 129:
            se_unload();
            v12 = iter;
            goto LABEL_40dad6;
        case 130:
            v74 = (char)iter[1];
            v75 = _INSERT(CONCAT(v74, 0), 0, v74 * 20);
            v76 = _INSERT(CONCAT(*(char *)iter, 0), 0, *(char *)iter);
            v12 = iter + 2;
            se_play(v76, v75);
            goto LABEL_40dad6;
        case 131:
            se_stop();
            v12 = iter;
            goto LABEL_40dad6;
        case 132:
            v12 = iter + 1;
            v77 = _INSERT(iter, 0, *(char *)iter);
            se_nop_a4(v77);
            goto LABEL_40dad6;
        case 133:
            v12 = iter + 1;
            se_nop_a5(_INSERT(v16, 0, *(char *)iter));
            goto LABEL_40dad6;
        case 134:
            se_wait_end();
            v12 = iter;
            goto LABEL_40dad6;
        case 135:
            v12 = iter + 2;
            se_fade_in(*(char *)iter, (char)iter[1] * 20);
            goto LABEL_40dad6;
        case 136:
            se_fade_out();
            v12 = iter;
        case 0:
            v7 = 0;
            g_script_stop = 1;
            v12 = iter;
        case 22: case 23: case 24: case 25: case 26: case 27: case 44: case 45: case 46: case 47: case 48: case 49: case 50: case 51: case 52: case 68: case 69: case 70: case 71: case 72: case 77: case 78: case 79: case 94: case 95: case 105: case 106: case 107: case 108: case 109: case 110: case 111: case 123: case 124: case 125: case 126: case 127:
LABEL_40dad6:
            random_byte(1);
            pump_messages();
            v13 = v13;
            if (!v7)
                goto LABEL_40daf1;
            continue;
            continue;
        default:
            v12 = iter;
            goto LABEL_40dad6;
        }
    }
LABEL_40daf1:
    mem_unwire(g_event_data);
    return;
}
