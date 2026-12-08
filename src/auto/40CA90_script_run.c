/* script_run @ 0x40CA90 -- bytecode interpreter; switch on opcode - 0x20 at 0x40CAC0 (index 0x40DC98, jumps 0x40DB08) */
typedef struct st_40ca90_0 {
    char field_0;
} st_40ca90_0;

extern st_40ca90_0 *g_428564;
extern char g_43236c;
extern int g_43487c;
extern unsigned int g_434880;
extern char g_434890;
extern unsigned short g_434d3e;
extern unsigned short g_434d40;
extern char g_434d42;
extern char g_434d60;
extern char g_434de2;
extern char g_434dec;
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
extern char g_434e3e;
extern char g_436f86;
extern char g_436f87;
extern char g_4370b0;
extern char g_43713f;
extern char g_437149;
extern char g_43714a;
extern char g_43718e;
extern int g_43b630;
extern char g_43b670;
extern unsigned short g_43bdfc;
extern int g_43be30;
extern int g_43be7c;
extern int g_43be80;
extern unsigned short g_43c64a;
extern int g_43ca40;

void script_run(void)
{
    void* v10;  // esi
    unsigned int v11;  // ebx
    char v20;  // 4135
    char v21;  // bl
    void* v23;  // esi
    char v24;  // 4135
    char v25;  // bl
    char *v27;  // edi
    char *v28;  // eax
    int v29;  // eax
    unsigned int v12;  // ebx
    int v30;  // eax
    int v35;  // edx
    unsigned short v36;  // ax
    int v37;  // eax
    char v38;  // dl
    void* iter;  // esi
    int v44;  // eax
    int v45;  // eax
    unsigned int idx;  // eax
    unsigned int idx1;  // eax
    unsigned int index;  // eax
    int v49;  // eax
    unsigned int v14;  // eax
    unsigned int v50;  // eax
    int v51;  // eax
    int v52;  // ecx
    int v53;  // edx
    int v54;  // eax
    unsigned int v55;  // eax
    int v56;  // eax
    int v57;  // ecx
    int v58;  // edx
    int v59;  // ebx
    unsigned int v60;  // edi
    short v63;  // dx
    short v64;  // dx
    int v69;  // ebx
    int v70;  // ebx
    short v71;  // cx
    short v72;  // ax
    unsigned short v73;  // ax
    unsigned int v74;  // eax
    short v75;  // dx
    char *v76;  // edi
    short v77;  // dx
    unsigned int v78;  // eax
    char v17;  // bl
    short v80;  // ax
    short v81;  // ax
    short v82;  // ax
    short v83;  // ax
    short v84;  // ax
    short v85;  // ax
    short v86;  // ax
    unsigned short v87;  // ax
    short v89;  // bx
    short v90;  // bx
    char v91;  // al
    short v94;  // di
    short v95;  // di
    unsigned int v96;  // ebp
    int v97;  // eax
    unsigned short v98;  // ax
    int v99;  // eax
    void* v19;  // esi
    int v100;  // ecx
    int v101;  // eax
    unsigned short v103;  // ax
    int v104;  // eax
    int v105;  // ecx
    int v0;  // [bp-0x1c]
    int v1;  // [bp-0x18]
    int v2;  // [bp-0x14]
    int v3;  // [bp-0x10]
    char v4;  // [bp-0xc]
    char v5;  // [bp-0xb]
    unsigned short v6;  // [bp-0xa]
    void* v7;  // [bp-0x8], Other Possible Types: char
    unsigned int v8;  // [bp-0x4]

    v7 = sub_41cdc0(g_43be30, v0, v1, v2, v3);
    v6 = 1;
    v10 = v7 + g_434d3e;
    while (1)
    {
        iter = v10 + 1;
        g_434d3e = v10 - v7;
        v4 = *((char *)iter - 1);
        v14 = *((char *)iter - 1) - 32;
        switch (v14)
        {
        case 1:
            v10 = op21_subcommand(iter);
            if (g_43c64a)
            {
                v6 = 0;
                goto LABEL_40dad6;
            }
            continue;
        case 2:
            g_434d3e = *(short *)((char *)v7 + 2 * *(char *)iter + 2);
            script_run();
            v10 = v7 + (unsigned short)(iter - v7) + 1;
            goto LABEL_40dad6;
        case 3:
            v10 = iter + 1;
            wait_ticks(_INSERT(v14, 0, *(char *)iter));
            goto LABEL_40dad6;
        case 4:
            g_434d3e = (unsigned short)(iter - v7) - 1;
            sub_40fc20();
            blit_back_to_front(&g_43ca40);
            if (g_436f87 == 1)
                pal_dim();
            if (!g_436f87)
                sub_40eb40(1);
            v10 = choice_run(iter);
            if (g_43c64a || (g_436f86 = 1, sub_40fc50(), g_43c64a))
            {
                v6 = 0;
                goto LABEL_40dad6;
            }
            continue;
        case 5:
            sub_404040();
            v10 = iter;
            goto LABEL_40dad6;
        case 6:
            g_434d3e = iter - v7;
            sub_40fce0();
            v10 = iter;
            goto LABEL_40dad6;
        case 7:
            sub_40fd10(1);
            v10 = iter;
            goto LABEL_40dad6;
        case 8:
            v7 = (char)iter[1];
            v4 = (char)iter[2];
            sub_41cde0(g_43be30);
            sub_402c70(_INSERT(CONCAT(*(char *)iter * 0x100, 0), 0, *(char *)iter * 0x100 + v7), 1);
            v7 = sub_41cdc0(g_43be30);
            g_434d3e = *(short *)((char *)v7 + 2 * v4 + 2);
            v10 = g_434d3e + v7;
            goto LABEL_40dad6;
        case 9:
            g_434d3e = *(short *)((char *)v7 + 2 * *(char *)iter + 2);
            v10 = g_434d3e + v7;
            goto LABEL_40dad6;
        case 10:
            v17 = g_434e0b + 1;
            sub_41cde0(g_43be30);
            sub_402c70(_INSERT(CONCAT(v17, 0), 0, v17 + 48), 1);
            v7 = sub_41cdc0(g_43be30);
            g_434d3e = (short)v7[4];
            v10 = v7 + g_434d3e;
            goto LABEL_40dad6;
        case 11:
            g_434d3e = (unsigned short)(iter - v7) - 1;
            sub_40fc20();
            if (g_436f87 == 1)
                pal_dim();
            if (!g_436f87)
                sub_40eb40(1);
            g_434e10 = 0;
            blit_back_to_front(&g_43ca40);
            v10 = place_choice_run(iter);
            if (g_43c64a || (g_436f86 = 1, sub_40fc50(), g_43c64a))
            {
                v6 = 0;
                goto LABEL_40dad6;
            }
            continue;
        case 12:
            sub_410610();
            v10 = iter;
            goto LABEL_40dad6;
        case 13:
            v19 = iter + 2;
            g_434e03 = *(char *)iter;
            v10 = v19 + 1;
            g_434e04 = *((char *)v19 - 1);
            v20 = *((char *)v10 - 1);
            g_434e06 = 0;
            g_434e05 = v20;
            goto LABEL_40dad6;
        case 14:
            v21 = g_434e03;
            v7 = g_434e04;
            v4 = g_434e05;
            g_434e03 = 0;
            g_434e04 = 0;
            g_434e05 = 0;
            sub_41cde0(g_43be30);
            sub_402c70(_INSERT(CONCAT(v21 * 0x100, 0), 0, v21 * 0x100 + v7), 1);
            v7 = sub_41cdc0(g_43be30);
            g_434d3e = *(short *)((char *)v7 + 2 * v4 + 2);
            v10 = g_434d3e + v7;
            goto LABEL_40dad6;
        case 15:
            v23 = iter + 2;
            g_434e07 = *(char *)iter;
            v10 = v23 + 1;
            g_434e08 = *((char *)v23 - 1);
            v24 = *((char *)v10 - 1);
            g_434e0a = 0;
            g_434e09 = v24;
            goto LABEL_40dad6;
        case 16:
            v25 = g_434e07;
            v7 = g_434e08;
            v4 = g_434e09;
            g_434e07 = 0;
            g_434e08 = 0;
            g_434e09 = 0;
            sub_41cde0(g_43be30);
            sub_402c70(_INSERT(CONCAT(v25 * 0x100, 0), 0, v25 * 0x100 + v7), 1);
            v7 = sub_41cdc0(g_43be30);
            g_434d3e = *(short *)((char *)v7 + 2 * v4 + 2);
            v10 = g_434d3e + v7;
            goto LABEL_40dad6;
        case 17:
            g_43bdfc = 1;
            v10 = iter;
            goto LABEL_40dad6;
        case 18:
            v10 = iter + 1;
            date_set(*(char *)iter);
            goto LABEL_40dad6;
        case 19:
            v10 = iter + 1;
            time_set(*(char *)iter);
            goto LABEL_40dad6;
        case 20:
            v27 = &(&g_434d60)[*(char *)iter];
            if ((int)(*v27 + (char)iter[1]) > 0xff)
            {
                v10 = iter + 2;
                *v27 = 0xff;
                goto LABEL_40dad6;
            }
            else
            {
                v10 = iter + 2;
                *v27 = *v27 + (char)iter[1];
                goto LABEL_40dad6;
            }
        case 21:
            v28 = &(&g_434d60)[*(char *)iter];
            if (*v28 <= (char)(char)iter[1])
            {
                v10 = iter + 2;
                *v28 = 0;
                goto LABEL_40dad6;
            }
            else
            {
                v10 = iter + 2;
                *v28 = *v28 - (char)iter[1];
                goto LABEL_40dad6;
            }
        case 28:
            v10 = iter + 1;
            v29 = _INSERT(iter, 0, *(char *)iter);
            bg_load(v29);
            goto LABEL_40dad6;
        case 29:
            v10 = iter + 1;
            v30 = _INSERT(iter, 0, *(char *)iter);
            bg_erase(v30);
            goto LABEL_40dad6;
        case 30:
            sub_405db0();
            v10 = iter;
            goto LABEL_40dad6;
        case 31:
            v10 = iter + 1;
            screen_fill(_INSERT(v14, 0, *(char *)iter));
            sub_403d00(g_43487c, g_43b630);
            blit_back_to_front(0);
            goto LABEL_40dad6;
        case 32:
            v10 = iter + 1;
            trans_out(_INSERT(v14, 0, *(char *)iter));
            goto LABEL_40dad6;
        case 33:
            v10 = iter + 1;
            cg_load_h(_INSERT(v14, 0, *(char *)iter));
            goto LABEL_40dad6;
        case 34:
            v10 = iter + 1;
            cg_load_v(_INSERT(v14, 0, *(char *)iter));
            goto LABEL_40dad6;
        case 35:
            *(char *)&v35 = *(char *)iter;
            v36 = (char)iter[1] * 0x100;
            v37 = _INSERT(CONCAT(v36, 0), 0, v36 + (char)iter[2]);
            v10 = iter + 3;
            chr_load(v35, v37);
            goto LABEL_40dad6;
        case 36:
            v38 = (char)iter[1];
            v10 = iter + 2;
            switch (*(char *)iter)
            {
            case 0:
                if (!v38)
                {
                    show_back();
                    break;
                }
                else
                {
                    sub_418c10(_INSERT(CONCAT(v38, 0), 0, v38 - 1));
                    break;
                }
            case 1:
                if (!v38)
                {
                    sub_418d40();
                    break;
                }
                else
                {
                    sub_418f50(_INSERT(CONCAT(v38, 0), 0, v38 - 1));
                    break;
                }
            case 2:
                if (!v38)
                {
                    chr_fade_a(4);
                    break;
                }
                else
                {
                    chr_fade_b(_INSERT(CONCAT(v38, 0), 0, v38 - 1));
                    break;
                }
            case 3:
                if (!v38)
                {
                    sub_419d10();
                    break;
                }
                else
                {
                    sub_419f30(_INSERT(CONCAT(v38, 0), 0, v38 - 1));
                    break;
                }
            default:
                break;
            }
            goto LABEL_40dad6;
        case 37:
            v10 = iter + 1;
            trans_in(_INSERT(v14, 0, *(char *)iter));
            goto LABEL_40dad6;
        case 38:
            v10 = iter + 1;
            v44 = _INSERT(iter, 0, *(char *)iter);
            sub_406160(v44, 1);
            goto LABEL_40dad6;
        case 39:
            v10 = iter + 1;
            g_434dee = *(char *)iter;
            goto LABEL_40dad6;
        case 40:
            v10 = iter + 1;
            v45 = _INSERT(iter, 0, *(char *)iter);
            sub_406160(v45, 0);
            goto LABEL_40dad6;
        case 41:
            v10 = iter + 2;
            sub_41c180(*((char *)v10 - 2), (char)iter[1]);
            goto LABEL_40dad6;
        case 42:
            v10 = iter + 1;
            sub_415f70(*(char *)iter);
            goto LABEL_40dad6;
        case 43:
            v10 = iter + 1;
            g_434e29 = *(char *)iter;
            goto LABEL_40dad6;
        case 53:
            v10 = iter + *(char *)iter + 1;
            goto LABEL_40dad6;
        case 54:
            if (*&(&g_434d60)[*(char *)iter] == (char)iter[1])
                iter += (char)iter[2];
            v10 = iter + 3;
            goto LABEL_40dad6;
        case 55:
            if (*&(&g_434d60)[*(char *)iter] != (char)iter[1])
                iter += (char)iter[2];
            v10 = iter + 3;
            goto LABEL_40dad6;
        case 56:
            if ((char)*&(&g_434d60)[*(char *)iter] > (char)(char)iter[1])
                iter += (char)iter[2];
            v10 = iter + 3;
            goto LABEL_40dad6;
        case 57:
            if ((char)*&(&g_434d60)[*(char *)iter] < (char)(char)iter[1])
                iter += (char)iter[2];
            v10 = iter + 3;
            goto LABEL_40dad6;
        case 58:
            if ((char)*&(&g_434d60)[*(char *)iter] >= (char)(char)iter[1])
                iter += (char)iter[2];
            v10 = iter + 3;
            goto LABEL_40dad6;
        case 59:
            if ((char)*&(&g_434d60)[*(char *)iter] <= (char)(char)iter[1])
                iter += (char)iter[2];
            v10 = iter + 3;
            goto LABEL_40dad6;
        case 60:
            if ((char)script_test_flag("$"))
                iter += *(char *)iter;
            v10 = iter + 1;
            goto LABEL_40dad6;
        case 61:
            if (!(char)script_test_flag("$"))
                iter += *(char *)iter;
            v10 = iter + 1;
            goto LABEL_40dad6;
        case 62:
            if (*&(&g_434d60)[*(char *)iter] & 1 << ((char)iter[1] & 31))
                iter += (char)iter[2];
            v10 = iter + 3;
            goto LABEL_40dad6;
        case 63:
            if (!(*&(&g_434d60)[*(char *)iter] & 1 << ((char)iter[1] & 31)))
                iter += (char)iter[2];
            v10 = iter + 3;
            goto LABEL_40dad6;
        case 64:
            if (g_43236c & 32)
                iter += *(char *)iter;
            v10 = iter + 1;
            goto LABEL_40dad6;
        case 65:
            v10 = iter + 2;
            *&(&g_434d60)[*(char *)iter] = (char)iter[1];
            goto LABEL_40dad6;
        case 66:
            idx = *(char *)iter;
            v10 = iter + 2;
            (&g_434d60)[idx] = (&g_434d60)[idx] + (char)iter[1];
            goto LABEL_40dad6;
        case 67:
            if ((char)iter[2])
            {
                idx1 = *(char *)iter;
                v10 = iter + 3;
                (&g_434d60)[idx1] = (&g_434d60)[idx1] | (char)(1 << ((char)iter[1] & 31));
                goto LABEL_40dad6;
            }
            else
            {
                index = *(char *)iter;
                v10 = iter + 3;
                (&g_434d60)[index] = (&g_434d60)[index] & ~(char)(1 << ((char)iter[1] & 31));
                goto LABEL_40dad6;
            }
        case 73: case 74:
            if (g_434dfd)
            {
                g_434dfd = 0;
                v49 = _INSERT(v14, 0, *(char *)iter);
                sub_40e620(v49);
                sub_41cdc0(g_43487c);
                v50 = sub_41cdc0(g_43be7c);
                v51 = _INSERT(v50, 0, g_434dff);
                *(unsigned short *)&v52 = g_434dfe;
                *(unsigned short *)&v53 = *(char *)iter;
                msg_show(v53, v52, v51);
                sub_41cde0(g_43be7c);
                v10 = iter + 1;
                sub_41cde0(g_43487c);
                goto LABEL_40dad6;
            }
            else if (g_434e00)
            {
                g_434e00 = 0;
                v54 = _INSERT(v14, 0, *(char *)iter);
                sub_40e620(v54);
                sub_41cdc0(g_43487c);
                v55 = sub_41cdc0(g_43be7c);
                v56 = _INSERT(v55, 0, g_434e02);
                *(unsigned short *)&v57 = g_434e01;
                *(unsigned short *)&v58 = *(char *)iter;
                sub_401ff0(v58, v57, v56);
                sub_41cde0(g_43be7c);
                v10 = iter + 1;
                sub_41cde0(g_43487c);
                goto LABEL_40dad6;
            }
            else
            {
                if (g_436f87 == 1)
                    pal_dim();
                if (!g_436f87)
                    sub_40eb40(1);
                v59 = _INSERT(v12, 0, *(char *)iter);
                v10 = iter + 1;
                sub_40e620(v59);
                v60 = sub_41cdc0(g_43be80);
                sub_41cdc0(g_43487c);
                sub_41cdc0(g_43be7c);
                msg_run(16, 10, v60 + *(short *)(v60 + (char)v59 * 2 + 2), 229, 228, 1, 1);
                sub_41cde0(g_43be7c);
                sub_41cde0(g_43487c);
                sub_41cde0(g_43be80);
                if (g_43c64a)
                {
                    v6 = 0;
                    goto LABEL_40dad6;
                }
                else if (v4 == 106)
                {
                    show_back();
                    goto LABEL_40dad6;
                }
            }
        case 75:
            show_back();
            v10 = iter;
            goto LABEL_40dad6;
        case 76:
            v10 = iter + 1;
            goto LABEL_40dad6;
        case 80:
            pal_restore();
            v10 = iter;
            goto LABEL_40dad6;
        case 81:
            sub_40fb80();
            v10 = iter;
            goto LABEL_40dad6;
        case 82:
            v10 = iter + 1;
            pal_fade_to_black(_INSERT(v14, 0, *(char *)iter));
            goto LABEL_40dad6;
        case 83:
            v10 = iter + 1;
            pal_fade_from_black(_INSERT(v14, 0, *(char *)iter));
            goto LABEL_40dad6;
        case 84:
            sub_40fbe0();
            v10 = iter;
            goto LABEL_40dad6;
        case 85:
            sub_40fc00();
            v10 = iter;
            goto LABEL_40dad6;
        case 86:
            v63 = 0;
            do
            {
                v64 = v63 + 1;
                memset(&(&g_434890)[4 * v63], -0x1, 3);
                v63 = v64;
            } while (v63 < 228);
            pal_restore();
            g_436f87 = 2;
            v10 = iter;
            goto LABEL_40dad6;
        case 87:
            v10 = iter + 1;
            sub_40f9b0(_INSERT(v14, 0, *(char *)iter));
            goto LABEL_40dad6;
        case 88:
            v10 = iter + 1;
            sub_40f830(_INSERT(v14, 0, *(char *)iter));
            goto LABEL_40dad6;
        case 89:
            pal_undim();
            v10 = iter;
            goto LABEL_40dad6;
        case 90:
            pal_dim();
            v10 = iter;
            goto LABEL_40dad6;
        case 91:
            v10 = iter + 1;
            sub_40eb40(_INSERT(v14, 0, *(char *)iter));
            goto LABEL_40dad6;
        case 92:
            v10 = iter + 1;
            sub_40ec20(_INSERT(v14, 0, *(char *)iter));
            goto LABEL_40dad6;
        case 93:
            v10 = iter + 1;
            sub_4218c0(*(char *)iter);
            goto LABEL_40dad6;
        case 96:
            v69 = _INSERT(v12, 0, *(char *)iter);
            v10 = iter + 1;
            if (*(char *)iter != g_434d42)
            {
                if (g_434d42 != 0xff)
                {
                    cd_mark_finish();
                    cd_fade_out();
                    cd_stop();
                }
                cd_play(v69, 1);
                goto LABEL_40dad6;
            }
            continue;
        case 97:
            cd_mark_finish();
            v10 = iter;
            goto LABEL_40dad6;
        case 98:
            cd_stop();
            v10 = iter;
            goto LABEL_40dad6;
        case 99:
            v10 = iter + 1;
            goto LABEL_40dad6;
        case 100:
            v10 = iter + 1;
            goto LABEL_40dad6;
        case 101:
            cd_fade_out();
            v10 = iter;
            goto LABEL_40dad6;
        case 102:
            cd_wait_end();
            v10 = iter;
            goto LABEL_40dad6;
        case 103:
            if (g_434d42 != *(char *)iter)
            {
                v10 = iter + 1;
                g_434dec = *(char *)iter;
                goto LABEL_40dad6;
            }
            else
            {
                g_434dec = 0;
                if (g_434880 == 2)
                    g_434880 = 1;
                v10 = iter + 1;
                goto LABEL_40dad6;
            }
        case 104:
            v70 = _INSERT(v12, 0, *(char *)iter);
            v10 = iter + 1;
            if (*(char *)iter != g_434d42)
            {
                if (g_434d42 != 0xff)
                {
                    cd_mark_finish();
                    cd_fade_out();
                    cd_stop();
                }
                cd_play(v70, 0);
                goto LABEL_40dad6;
            }
            continue;
        case 112:
            v71 = *(char *)iter * 0x100 + (char)iter[1];
            v10 = iter + 2;
            v72 = (int)(v71 + (v71 >> 31 & 7)) >> 3;
            if (v72 < 0x200)
            {
                *&(&g_434e3e)[v72] = *&(&g_434e3e)[v72] | (char)(1 << ((char)(((v71 ^ v71 >> 31) - (v71 >> 31) & 7 ^ v71 >> 31) - (v71 >> 31)) & 31));
                goto LABEL_40dad6;
            }
            continue;
        case 113:
            sub_408270();
            v10 = iter;
            goto LABEL_40dad6;
        case 114:
            v10 = iter + 1;
            sub_408280(*(char *)iter);
            goto LABEL_40dad6;
        case 115:
            v73 = sub_403860(2);
            v74 = (char)iter[1] * v73;
            v10 = iter + 2;
            *&(&g_434d60)[*((char *)v10 - 2)] = v74 + ((int)(v74) >> 31 & 0xff) >> 8;
            goto LABEL_40dad6;
        case 116:
            v8 = sub_41cbc0(9028, "save tmp");
            v75 = 0;
            v76 = sub_41cdb0(v8);
            do
            {
                v77 = v75 + 1;
                v76[v75] = *(char *)&g_428564[v75];
                v78 = v77;
                v75 = v77;
            } while (v78 < 9028);
            sub_405060(_INSERT(v78, 0, g_43b670));
            v80 = 80;
            if (v76[442] == 1)
            {
                do
                {
                    v81 = v80 + 1;
                    *&(&g_4370b0)[v80] = v76[288 + v80];
                    v80 = v81;
                } while (v80 < 140);
                v82 = 0;
                do
                {
                    v83 = v82 + 1;
                    *&(&g_43718e)[v82] = v76[0x1fe + v82];
                    v82 = v83;
                } while (v82 < 0x200);
                g_437149 = 0;
                g_43713f = 1;
            }
            else
            {
                do
                {
                    v84 = v80 + 1;
                    *&(&g_4370b0)[v80] = v76[288 + v80];
                    v80 = v84;
                } while (v80 < 140);
                v85 = 0;
                do
                {
                    v86 = v85 + 1;
                    *&(&g_43718e)[v85] = v76[0x1fe + v85];
                    v85 = v86;
                } while (v85 < 0x200);
                if (g_437149 != 0xff)
                    g_437149 = g_437149 + 1;
            }
            g_43714a = 0;
            if ((short)(g_434d40 & 0xfff8) < 0x1000)
            {
                v87 = g_434d40 >> 3;
                *&(&g_43718e)[v87] = *&(&g_43718e)[v87] | (char)(1 << ((char)g_434d40 & 7 & 31));
            }
            v89 = 0;
            sub_405220(_INSERT(CONCAT((char)(1 << ((char)g_434d40 & 7 & 31)), 0), 0, g_43b670));
            do
            {
                v90 = v89 + 1;
                *(char *)&g_428564[v89] = v76[v89];
                v89 = v90;
            } while ((unsigned short)v89 < 9028);
            sub_405630();
            sub_403500(&v8);
            v10 = iter;
            goto LABEL_40dad6;
        case 117:
            g_436f86 = 0;
            v91 = *(char *)iter;
            if (!*(char *)iter)
            {
                v10 = iter + 1;
                sub_41e4f0(_INSERT(CONCAT(v91, 0), 0, v91));
                goto LABEL_40dad6;
            }
            else
            {
                v10 = iter + 1;
                sub_41f160(_INSERT(CONCAT(v91, 0), 0, v91));
                goto LABEL_40dad6;
            }
        case 118:
            v94 = 0;
            v10 = iter + 1;
            v4 = *(char *)iter;
            v5 = 0;
            do
            {
                if (*&(&g_434de2)[(int)(v94 + (v94 >> 31 & 7)) >> 3] & 1 << ((char)(((v94 ^ v94 >> 31) - (v94 >> 31) & 7 ^ v94 >> 31) - (v94 >> 31)) & 31))
                    v5 += 1;
                v94 += 1;
            } while (v94 < 80);
            if (v4 < 80)
                *&(&g_434de2)[v4 >> 3] = *&(&g_434de2)[v4 >> 3] | (char)(1 << (v4 & 7 & 31));
            v4 = 0;
            v95 = 0;
            do
            {
                v96 = 1 << ((char)(((v95 ^ v95 >> 31) - (v95 >> 31) & 7 ^ v95 >> 31) - (v95 >> 31)) & 31);
                if (*&(&g_434de2)[(int)(v95 + (v95 >> 31 & 7)) >> 3] & v96)
                    v4 += 1;
                v95 += 1;
            } while (v95 < 80);
            g_434dfb = 0;
            if (v4 == 0x11 && v5 == 16)
            {
                g_434dfb = 1;
                goto LABEL_40dad6;
            }
            continue;
        case 119:
            sub_408920();
            v10 = iter;
            goto LABEL_40dad6;
        case 120:
            sub_40b230(1);
            v10 = iter;
            goto LABEL_40dad6;
        case 121:
            sub_4086a0(1);
            v10 = iter;
            goto LABEL_40dad6;
        case 122:
            v10 = iter + 1;
            sub_408a20(*(char *)iter);
            goto LABEL_40dad6;
        case 128:
            v10 = iter + 1;
            v97 = _INSERT(iter, 0, *(char *)iter);
            se_load(v97);
            goto LABEL_40dad6;
        case 129:
            sub_401a90();
            v10 = iter;
            goto LABEL_40dad6;
        case 130:
            v98 = (char)iter[1];
            v99 = _INSERT(CONCAT(v98, 0), 0, v98 * 20);
            v100 = _INSERT(CONCAT(*(char *)iter, 0), 0, *(char *)iter);
            v10 = iter + 2;
            se_play(v100, v99);
            goto LABEL_40dad6;
        case 131:
            sub_401930();
            v10 = iter;
            goto LABEL_40dad6;
        case 132:
            v10 = iter + 1;
            v101 = _INSERT(iter, 0, *(char *)iter);
            sub_401ad0(v101);
            goto LABEL_40dad6;
        case 133:
            v10 = iter + 1;
            sub_401ae0(_INSERT(v14, 0, *(char *)iter));
            goto LABEL_40dad6;
        case 134:
            sub_401af0();
            v10 = iter;
            goto LABEL_40dad6;
        case 135:
            v103 = (char)iter[1];
            v104 = _INSERT(CONCAT(v103, 0), 0, v103 * 20);
            v105 = _INSERT(CONCAT(*(char *)iter, 0), 0, *(char *)iter);
            v10 = iter + 2;
            sub_401d00(v105, v104);
            goto LABEL_40dad6;
        case 136:
            sub_401d20();
            v10 = iter;
        case 0:
            v6 = 0;
            g_43c64a = 1;
            v10 = iter;
        case 22: case 23: case 24: case 25: case 26: case 27: case 44: case 45: case 46: case 47: case 48: case 49: case 50: case 51: case 52: case 68: case 69: case 70: case 71: case 72: case 77: case 78: case 79: case 94: case 95: case 105: case 106: case 107: case 108: case 109: case 110: case 111: case 123: case 124: case 125: case 126: case 127:
LABEL_40dad6:
            sub_403860(1);
            sub_4035d0();
            v11 = v11;
            if (!v6)
                goto LABEL_40daf1;
            continue;
            continue;
        default:
            v10 = iter;
            goto LABEL_40dad6;
        }
    }
LABEL_40daf1:
    sub_41cde0(g_43be30);
    return;
}
