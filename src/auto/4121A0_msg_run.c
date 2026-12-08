/* msg_run @ 0x4121A0 -- message interpreter; text loop from 0x4122C9, control codes switch at 0x4136CC */
extern char g_4279f8[];
extern char g_4279f9[];
extern char g_43236c;
extern char g_434878;
extern unsigned int g_434880;
extern char g_434890[];
extern char g_434891[];
extern char g_434892[];
extern unsigned short g_434b4a[];
extern unsigned short g_434b4c[];
extern unsigned short g_434b4e[];
extern unsigned short g_434b50[];
extern unsigned short g_434b52[];
extern char g_434d42;
extern char g_434d4a;
extern char g_434d4c;
extern char g_434d4d;
extern unsigned short g_434d4e[];
extern char g_434d60;
extern char g_434dec;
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
extern unsigned short g_436f84;
extern char g_436f87;
extern unsigned short g_4394d2;
extern unsigned short g_4394d4;
extern unsigned short g_4394d6;
extern unsigned short g_4394d8;
extern unsigned short g_4394da;
extern unsigned short g_43b638;
extern unsigned short g_43b63c;
extern unsigned short g_43bdfc;
extern unsigned short g_43be70;
extern int g_43be80;
extern unsigned short g_43c264;
extern unsigned short g_43c64a;
extern int g_43ca40;

char * msg_run(unsigned short a0, unsigned short a1, char *a2, unsigned short a3, unsigned short a4, unsigned int a5, int a6)
{
    char *v17;  // esi
    unsigned short v18;  // di
    unsigned int v27;  // ebp
    short v118;  // cx
    short v119;  // cx
    short v120;  // di
    char *v121;  // esi
    unsigned short v122;  // ax
    unsigned short v123;  // dx
    int v124;  // eax
    int v125;  // edx
    unsigned short v126;  // cx
    unsigned int v28;  // ebp
    short v127;  // di
    unsigned int v128;  // ebp
    char *v129;  // esi
    unsigned short v130;  // dx
    unsigned short v131;  // ax
    unsigned short v132;  // cx
    int v133;  // eax
    int v134;  // edx
    unsigned int v135;  // ecx
    unsigned int v136;  // ecx
    unsigned int idx;  // ebx
    unsigned short v137;  // ax
    short v138;  // di
    unsigned int v139;  // eax
    int v140;  // eax
    int v141;  // ecx
    int v142;  // eax
    int v143;  // ecx
    unsigned int v30;  // edi
    unsigned int v31;  // ebp
    unsigned short v32;  // ax
    char *iter;  // esi
    unsigned int v34;  // eax
    unsigned int v35;  // ecx
    int v36;  // eax
    unsigned short v19;  // bx
    int v37;  // eax
    int v42;  // edx
    unsigned short v43;  // ax
    int v44;  // eax
    unsigned short v45;  // cx
    unsigned short v20;  // ebp
    int v51;  // eax
    int v52;  // eax
    unsigned int index;  // eax
    short v56;  // dx
    char v21;  // 4108
    short v57;  // dx
    int v62;  // edi
    int v63;  // edi
    int v64;  // eax
    int v65;  // ecx
    unsigned short v66;  // ax
    unsigned short v22;  // dx
    int v68;  // eax
    int v70;  // ecx
    unsigned short v71;  // ax
    int v73;  // ecx
    int v74;  // eax
    int v75;  // edx
    int v76;  // eax
    unsigned int v23;  // ebx
    int v77;  // ecx
    unsigned short v78;  // ax
    int v79;  // ecx
    int v80;  // eax
    int v81;  // edx
    int v82;  // eax
    int v83;  // ecx
    unsigned short v84;  // ax
    short v86;  // di
    unsigned int v24;  // ebx
    unsigned int v87;  // ebp
    unsigned int v88;  // edi
    unsigned int v89;  // eax
    unsigned int v92;  // eax
    int v93;  // eax
    char *v94;  // esi
    unsigned short v95;  // di
    unsigned short v96;  // bx
    unsigned int v25;  // edi
    unsigned short v97;  // ebp
    unsigned short v98;  // di
    unsigned int v99;  // eax
    unsigned int v103;  // ecx
    char *v104;  // esi
    unsigned short v105;  // ax
    unsigned int v106;  // eax
    unsigned int v26;  // edi
    char *v107;  // esi
    unsigned int v108;  // ebp
    unsigned int v109;  // edi
    char *v110;  // esi
    unsigned int v111;  // eax
    int v112;  // eax
    unsigned short v113;  // di
    unsigned short v114;  // di
    unsigned short v115;  // ax
    unsigned short v116;  // ax
    unsigned int v0;  // [bp-0x3e4]
    int v1;  // [bp-0x3e0]
    int v2;  // [bp-0x3dc]
    int v3;  // [bp-0x3d8]
    int v4;  // [bp-0x3d4]
    char v5;  // [bp-0x3cf]
    char v6;  // [bp-0x3ce]
    char v7;  // [bp-0x3cd]
    unsigned short v8;  // [bp-0x3cc], Other Possible Types: int
    int v9;  // [bp-0x3cc], Other Possible Types: unsigned int
    unsigned short v10;  // [bp-0x3ca]
    unsigned short v11;  // [bp-0x3c8]
    uint48_t v12;  // [bp-0x3c6], Other Possible Types: unsigned short
    uint48_t v13;  // [bp-0x3c6]
    unsigned int v14;  // [bp-0x3c0]
    char v15;  // [bp-0x3bc]
    char v16;  // [bp-0x3b0]

    *(unsigned int *)((char *)&v12 + 2) = 0;
    if (!g_43be70)
        sub_404180(v1, v2, v3, v4);
    if (a6)
    {
        v17 = a2;
        v14 = sub_41cdf0(g_43be80);
        v18 = a1;
        v19 = a3;
        g_434e32 = (unsigned short)&v17[-1 * v14];
        v20 = a4;
        g_4394d2 = g_434e32;
        g_4394d4 = a0;
        g_4394d6 = v18;
        g_4394d8 = v19;
        g_4394da = v20;
        sub_40fcb0();
    }
    else
    {
        v18 = a1;
        v17 = a2;
        v19 = a3;
        v20 = a4;
    }
    v21 = g_434878;
    g_434e34 = a0;
    v6 = v21;
    v7 = 1;
    v5 = 0;
    g_434e36 = v18;
    g_434e38 = v19;
    g_434e3a = v20;
    while (1)
    {
        v24 = v23;
        v26 = v25;
        v28 = v27;
        idx = v23;
        v30 = v25;
        v31 = v27;
        if (g_43be70 != 1)
        {
LABEL_412299:
            if (!v5 && v6 && g_43236c & 48)
            {
                v7 = 0;
                sub_404180();
            }
            idx = v24;
            v30 = v26;
            v31 = v28;
            if (g_436f84 == 1)
            {
                v7 = 0;
                idx = v24;
                v30 = v26;
                v31 = v28;
            }
        }
        v32 = *v17;
        v13 = _INSERT(v12, 0, v32);
        iter = v17 + 1;
        if (v32 == 175)
            break;
        if (v32 >= 32)
        {
            v11 = 0;
            v34 = *(char *)&v13 - 37;
            v12 = v13;
            v17 = iter;
            switch (v34)
            {
            case 0:
                sub_404040();
                v12 = v13;
                v17 = iter;
                goto LABEL_4134d7;
            case 23:
                v17 = iter + 1;
                v36 = _INSERT(iter, 0, *iter);
                bg_load(v36);
                v12 = v13;
                goto LABEL_4134d7;
            case 24:
                v17 = iter + 1;
                v37 = _INSERT(iter, 0, *iter);
                bg_erase(v37);
                v12 = v13;
                goto LABEL_4134d7;
            case 25:
                sub_405db0();
                v12 = v13;
                v17 = iter;
                goto LABEL_4134d7;
            case 26:
                v17 = iter + 1;
                screen_fill(_INSERT(v34, 0, *iter));
                if (!g_43be70)
                    sub_404180();
                v7 = 1;
                v12 = v13;
                goto LABEL_4134d7;
            case 27:
                v17 = iter + 1;
                trans_out(_INSERT(v34, 0, *iter));
                if (!g_43be70)
                    sub_404180();
                v7 = 1;
                v12 = v13;
                goto LABEL_4134d7;
            case 28:
                v17 = iter + 1;
                cg_load_h(_INSERT(v34, 0, *iter));
                if (!g_43be70)
                    sub_404180();
                v7 = 1;
                v12 = v13;
                goto LABEL_4134d7;
            case 29:
                v17 = iter + 1;
                cg_load_v(_INSERT(v34, 0, *iter));
                if (!g_43be70)
                    sub_404180();
                v7 = 1;
                v12 = v13;
                goto LABEL_4134d7;
            case 30:
                v42 = _INSERT(CONCAT(v22, 0), 0, *iter);
                v43 = iter[1] * 0x100;
                v44 = _INSERT(CONCAT(v43, 0), 0, v43 + iter[2]);
                v17 = iter + 3;
                chr_load(v42, v44);
                if (!g_43be70)
                    sub_404180();
                v7 = 1;
                v12 = v13;
                goto LABEL_4134d7;
            case 31:
                v45 = iter[1];
                v17 = iter + 2;
                switch (*iter)
                {
                case 0:
                    if (!v45)
                    {
                        show_back();
                        goto LABEL_41249f;
                    }
                    else
                    {
                        sub_418c10(_INSERT(CONCAT(v45, 0), 0, (char)v45 - 1));
                        break;
                    }
                case 1:
                    if (!v45)
                    {
                        sub_418d40();
                        goto LABEL_41249f;
                    }
                    else
                    {
                        sub_418f50(_INSERT(CONCAT(v45, 0), 0, (char)v45 - 1));
                        break;
                    }
                case 2:
                    if (!v45)
                    {
                        chr_fade_a(4);
                        break;
                    }
                    else
                    {
                        chr_fade_b(_INSERT(CONCAT(v45, 0), 0, (char)v45 - 1));
                        goto LABEL_41249f;
                    }
                case 3:
                    if (!v45)
                    {
                        sub_419d10();
                        goto LABEL_41249f;
                    }
                    else
                    {
                        sub_419f30(_INSERT(CONCAT(v45, 0), 0, (char)v45 - 1));
                    }
                default:
                    goto LABEL_41249f;
                }
LABEL_41249f:
                if (!g_43be70)
                    sub_404180();
                v7 = 1;
                v12 = v13;
                goto LABEL_4134d7;
            case 32:
                v17 = iter + 1;
                trans_in(_INSERT(v34, 0, *iter));
                if (!g_43be70)
                    sub_404180();
                v7 = 1;
                v12 = v13;
                goto LABEL_4134d7;
            case 33:
                blit_back_to_front(&g_43ca40);
                v17 = iter + 1;
                v51 = _INSERT(iter, 0, *iter);
                sub_406160(v51, 1);
                if (!g_43be70)
                    sub_404180();
                v7 = 1;
                v12 = v13;
                goto LABEL_4134d7;
            case 34:
                v17 = iter + 1;
                g_434dee = *iter;
                v12 = v13;
                goto LABEL_4134d7;
            case 35:
                v17 = iter + 1;
                v52 = _INSERT(iter, 0, *iter);
                sub_406160(v52, 0);
                if (!g_43be70)
                    sub_404180();
                v7 = 1;
                v12 = v13;
                goto LABEL_4134d7;
            case 60:
                v17 = iter + 2;
                *&(&g_434d60)[*iter] = iter[1];
                v12 = v13;
                goto LABEL_4134d7;
            case 61:
                index = *iter;
                v17 = iter + 2;
                (&g_434d60)[index] = (&g_434d60)[index] + iter[1];
                v12 = v13;
                goto LABEL_4134d7;
            case 75:
                pal_restore();
                v12 = v13;
                v17 = iter;
                goto LABEL_4134d7;
            case 76:
                sub_40fb80();
                v12 = v13;
                v17 = iter;
                goto LABEL_4134d7;
            case 77:
                v17 = iter + 1;
                pal_fade_to_black(_INSERT(v34, 0, *iter));
                if (!g_43be70)
                    sub_404180();
                v7 = 1;
                v12 = v13;
                goto LABEL_4134d7;
            case 78:
                v17 = iter + 1;
                pal_fade_from_black(_INSERT(v34, 0, *iter));
                if (!g_43be70)
                    sub_404180();
                v7 = 1;
                v12 = v13;
                goto LABEL_4134d7;
            case 79:
                sub_40fbe0();
                v12 = v13;
                v17 = iter;
                goto LABEL_4134d7;
            case 80:
                sub_40fc00();
                v12 = v13;
                v17 = iter;
                goto LABEL_4134d7;
            case 81:
                v56 = 0;
                do
                {
                    v57 = v56 + 1;
                    memset(&g_434890[4 * v56], -0x1, 3);
                    v56 = v57;
                } while (v56 < 228);
                pal_restore();
                g_436f87 = 2;
                v12 = v13;
                v17 = iter;
                goto LABEL_4134d7;
            case 82:
                v17 = iter + 1;
                sub_40f9b0(_INSERT(v34, 0, *iter));
                if (!g_43be70)
                    sub_404180();
                v7 = 1;
                v12 = v13;
                goto LABEL_4134d7;
            case 83:
                v17 = iter + 1;
                sub_40f830(_INSERT(v34, 0, *iter));
                if (!g_43be70)
                    sub_404180();
                v7 = 1;
                v12 = v13;
                goto LABEL_4134d7;
            case 84:
                pal_undim();
                if (!g_43be70)
                    sub_404180();
                v7 = 1;
                v12 = v13;
                v17 = iter;
                goto LABEL_4134d7;
            case 85:
                pal_dim();
                if (!g_43be70)
                    sub_404180();
                v7 = 1;
                v12 = v13;
                v17 = iter;
                goto LABEL_4134d7;
            case 86:
                v17 = iter + 1;
                sub_40eb40(_INSERT(v34, 0, *iter));
                if (!g_43be70)
                    sub_404180();
                v7 = 1;
                v12 = v13;
                goto LABEL_4134d7;
            case 87:
                v17 = iter + 1;
                sub_40ec20(_INSERT(v34, 0, *iter));
                if (!g_43be70)
                    sub_404180();
                v7 = 1;
                v12 = v13;
                goto LABEL_4134d7;
            case 91:
                v17 = iter + 1;
                v62 = _INSERT(v30, 0, *(v17 - 1));
                v12 = v13;
                if (g_434d42 != (unsigned short)v62)
                {
                    if (g_434d42 != 0xff)
                    {
                        cd_mark_finish();
                        cd_fade_out();
                        cd_stop();
                    }
                    cd_play(v62, 1);
                    v12 = v13;
                    goto LABEL_4134d7;
                }
                break;
            case 92:
                cd_mark_finish();
                v12 = v13;
                v17 = iter;
                goto LABEL_4134d7;
            case 93:
                cd_stop();
                v12 = v13;
                v17 = iter;
                goto LABEL_4134d7;
            case 94:
                v17 = iter + 1;
                v12 = v13;
                goto LABEL_4134d7;
            case 95:
                v17 = iter + 1;
                v12 = v13;
                goto LABEL_4134d7;
            case 96:
                cd_fade_out();
                if (!g_43be70)
                    sub_404180();
                v7 = 1;
                v12 = v13;
                v17 = iter;
                goto LABEL_4134d7;
            case 97:
                cd_wait_end();
                if (!g_43be70)
                    sub_404180();
                v7 = 1;
                v12 = v13;
                v17 = iter;
                goto LABEL_4134d7;
            case 98:
                if (g_434d42 != *iter)
                {
                    v17 = iter + 1;
                    g_434dec = *iter;
                    v12 = v13;
                    goto LABEL_4134d7;
                }
                else
                {
                    g_434dec = 0;
                    if (g_434880 == 2)
                        g_434880 = 1;
                    v17 = iter + 1;
                    v12 = v13;
                    goto LABEL_4134d7;
                }
            case 99:
                v17 = iter + 1;
                v63 = _INSERT(v30, 0, *(v17 - 1));
                v12 = v13;
                if (g_434d42 != (unsigned short)v63)
                {
                    if (g_434d42 != 0xff)
                    {
                        cd_mark_finish();
                        cd_fade_out();
                        cd_stop();
                    }
                    cd_play(v63, 0);
                    v12 = v13;
                    goto LABEL_4134d7;
                }
                break;
            case 123:
                v17 = iter + 1;
                v64 = _INSERT(iter, 0, *iter);
                se_load(v64);
                v12 = v13;
                goto LABEL_4134d7;
            case 124:
                sub_401a90();
                v12 = v13;
                v17 = iter;
                goto LABEL_4134d7;
            case 125:
                v65 = _INSERT(v35, 0, *iter);
                v66 = iter[1];
                v17 = iter + 2;
                se_play(v65, _INSERT(CONCAT(v66, 0), 0, v66 * 20));
                v12 = v13;
                goto LABEL_4134d7;
            case 126:
                sub_401930();
                v12 = v13;
                v17 = iter;
                goto LABEL_4134d7;
            case 127:
                v17 = iter + 1;
                v68 = _INSERT(iter, 0, *iter);
                sub_401ad0(v68);
                v12 = v13;
                goto LABEL_4134d7;
            case 128:
                v17 = iter + 1;
                sub_401ae0(_INSERT(v34, 0, *iter));
                v12 = v13;
                goto LABEL_4134d7;
            case 129:
                blit_back_to_front(&g_43ca40);
                sub_401af0();
                if (!g_43be70)
                    sub_404180();
                v7 = 1;
                v12 = v13;
                v17 = iter;
                goto LABEL_4134d7;
            case 130:
                v70 = _INSERT(v35, 0, *iter);
                v71 = iter[1];
                v17 = iter + 2;
                sub_401d00(v70, _INSERT(CONCAT(v71, 0), 0, v71 * 20));
                v12 = v13;
                goto LABEL_4134d7;
            case 131:
                sub_401d20();
                v12 = v13;
                v17 = iter;
                goto LABEL_4134d7;
            case 139:
                v12 = v13;
                v17 = iter;
                if (!*(unsigned short *)((void*)&v8 + 2))
                {
                    g_434e36 = g_434e36 + 30;
                    g_434e34 = a0;
                    v12 = v13;
                    v17 = iter;
                    goto LABEL_4134d7;
                }
                break;
            case 140:
                g_434e34 = 0;
                v12 = v13;
                v17 = iter;
                if (!*(unsigned short *)((void*)&v8 + 2))
                {
                    g_434e36 = g_434e36 + 30;
                    v12 = v13;
                    v17 = iter;
                    goto LABEL_4134d7;
                }
                break;
            case 141:
                v12 = v13;
                v17 = iter;
                if (!g_436f84)
                {
                    blit_back_to_front(&g_43ca40);
                    *(unsigned short *)&v73 = g_434e3a;
                    v74 = a6;
                    *(unsigned short *)&v75 = g_434e38;
                    v76 = _INSERT(v74, 0, g_434e36);
                    v77 = _INSERT(v73, 0, g_434e34);
                    v78 = wait_icon_draw(v77, v76, 250, v75, v73, v74);
                    if (g_43c64a)
                        return NULL;
                    if (v78)
                    {
                        iter -= 1;
                        sub_413920(iter);
                    }
                    v7 = 1;
                    v12 = v13;
                    v17 = iter;
                    goto LABEL_4134d7;
                }
                break;
            case 142:
                blit_back_to_front(&g_43ca40);
                *(unsigned short *)&v79 = g_434e3a;
                v80 = a6;
                *(unsigned short *)&v81 = g_434e38;
                v82 = _INSERT(v80, 0, g_434e36);
                v83 = _INSERT(v79, 0, g_434e34);
                v84 = wait_icon_draw(v83, v82, 253, v81, v79, v80);
                if (g_43c64a)
                {
                    return NULL;
                }
                else if (v84)
                {
                    v17 = iter - 1;
                    sub_413920(v17);
                    v12 = v13;
                    goto LABEL_4134d7;
                }
                else
                {
                    v7 = 1;
                    v12 = v13;
                    v17 = iter;
                    if (a6)
                    {
                        g_434e32 = (unsigned short)&iter[-1 * v14];
                        g_4394d2 = g_434e32;
                        g_434e34 = 16;
                        g_4394d4 = 16;
                        g_434e36 = 10;
                        g_4394d6 = 10;
                        g_4394d8 = g_434e38;
                        g_4394da = g_434e3a;
                        v12 = v13;
                        v17 = iter;
                        goto LABEL_4134d7;
                    }
                }
            case 143:
                v12 = *iter;
                v17 = iter + 1;
                v12 = (v12 < 8 ? _INSERT(CONCAT(v12, 0), 0, v12 + 228) : _INSERT(CONCAT(v12, 0), 0, 229));
                g_434e38 = *(unsigned short *)&v12;
                goto LABEL_4134d7;
            case 144:
                v12 = *iter;
                v17 = iter + 1;
                v12 = (v12 < 8 ? _INSERT(CONCAT(v12, 0), 0, v12 + 228) : _INSERT(CONCAT(v12, 0), 0, 229));
                g_434e3a = *(unsigned short *)&v12;
                goto LABEL_4134d7;
            case 145:
                v17 = iter + 1;
                v6 = *iter;
                v12 = v13;
                goto LABEL_4134d7;
            case 146:
                if (v7)
                {
                    if (g_43bdfc != 1 || g_43c264 != 1)
                        wait_ticks(_INSERT(v34, 0, *iter));
                    if (!g_43be70)
                        sub_404180();
                }
                v17 = iter + 1;
                v12 = v13;
                goto LABEL_4134d7;
            case 147:
                v5 = 1;
                v12 = v13;
                v17 = iter;
                goto LABEL_4134d7;
            case 148:
                v17 = iter + 1;
                g_434e34 = *iter * 8;
                a0 = g_434e34;
                v12 = v13;
                goto LABEL_4134d7;
            case 149:
                v17 = iter + 2;
                g_434e36 = *iter + iter[1] * 0x100;
                v12 = v13;
                goto LABEL_4134d7;
            case 150:
                blit_back_to_front(&g_43ca40);
                v86 = 0;
                sub_4039e0(&v16, &g_434890[0]);
                do
                {
                    idx = v86 * 4;
                    v86 += 1;
                    g_434890[idx] = g_434890[idx] * 10 / 15;
                    g_434891[idx] = g_434891[idx] * 10 / 15;
                    g_434892[idx] = g_434892[idx] * 10 / 15;
                } while (v86 < 15);
                sub_40f9b0(1);
                wait_ticks(50);
                sub_40f830(1);
                sub_4039e0(&g_434890[0], &v16);
                g_436f87 = 3;
                if (!g_43be70)
                    sub_404180();
                v7 = 1;
                v12 = v13;
                v17 = iter;
                goto LABEL_4134d7;
            case 151:
                v17 = iter + 1;
                sub_408280(*iter);
                if (!g_43be70)
                    sub_404180();
                v7 = 1;
                v12 = v13;
                goto LABEL_4134d7;
            case 152: case 153: case 154: case 155:
                *(unsigned short *)&idx = *iter;
                v87 = _INSERT(v31, 0, iter[1]);
                v88 = _INSERT(v30, 0, iter[2]);
                v17 = iter + 3;
                if ((*(unsigned short *)&v13 != 189 || (v12 = v13, (char)idx != g_434d4a)) && (*(unsigned short *)&v13 != 191 || (v12 = v13, (char)idx != g_434d4c)) && (*(unsigned short *)&v13 != 192 || (v12 = v13, (char)idx != g_434d4d)))
                {
                    show_back();
                    if ((unsigned short)v87 && (unsigned short)v87 != 11)
                    {
                        pal_undim();
                        wait_ticks(20);
                    }
                    if ((unsigned short)v87 != 0xff)
                    {
                        v0 = (!g_434d4c ? 11 : v87);
                        trans_out((!g_434d4c ? 11 : v87));
                    }
                    v89 = (*(unsigned int *)&v13 & 0xffff) - 189;
                    switch (v89)
                    {
                    case 0: case 1:
                        bg_load(idx);
                        goto LABEL_412d06;
                    case 2:
                        cg_load_v(_INSERT(v89, 0, (char)idx));
                        goto LABEL_412d06;
                    case 3:
                        cg_load_h(_INSERT(v89, 0, (char)idx));
                    }
LABEL_412d06:
                    if (g_434880 == 2)
                    {
                        v92 = cd_fade_out();
                        if (g_434dec)
                        {
                            v93 = _INSERT(v92, 0, g_434dec);
                            cd_play(v93, 1);
                        }
                    }
                    g_434dec = 0;
                    sub_415f70(g_434e29);
                    g_434e29 = 0;
                    if ((unsigned short)v88 != 0xff)
                    {
                        v0 = (!g_434d4c ? 11 : v88);
                        trans_in((!g_434d4c ? 11 : v88));
                    }
                    if ((unsigned short)idx && (g_43bdfc != 1 || g_43c264 != 1))
                        wait_ticks(100);
                    pal_dim();
                    sub_413920(v17);
                    if (!g_43be70)
                        sub_404180();
                    v7 = 1;
                    v12 = v13;
                    goto LABEL_4134d7;
                }
                break;
            case 156: case 157: case 158:
                v94 = iter + 1;
                sub_4218c0(1);
                v95 = *(v94 - 1);
                v96 = *v94;
                v97 = v94[1];
                v98 = v95 & 128;
                v17 = v94 + 2;
                idx = _INSERT(CONCAT(v96 * 0x100, 0), 0, v96 * 0x100 + v97);
                *(unsigned short *)&v8 = v95 & 15;
                if (*(unsigned short *)&v13 == 195 || (v12 = v13, g_434d4e[v8 & 0xffff] != (unsigned short)idx))
                {
                    show_back();
                    pal_undim();
                    wait_ticks(20);
                    if (*(unsigned short *)&v13 == 195)
                    {
                        if ((unsigned short)idx != 0xffff && !(v99 = v8 & 0xffff, g_434d4e[v99] == 0xffff || *(char *)((void*)&g_434d4e[v99] + 1) == *(char *)((void*)&idx + 1)))
                        {
                            bg_erase(0);
                            v98 = 128;
                            chr_fade_a(4);
                            sub_4218c0(0);
                        }
                        else
                        {
                            v98 = 128;
                            bg_erase(0);
                        }
                    }
                    else
                    {
                        if (*(unsigned short *)&v13 == 193)
                        {
                            if ((unsigned short)idx != 0xffff && g_434d4e[v8 & 0xffff] != 0xffff && *(char *)((void*)&g_434d4e[v8 & 0xffff] + 1) != *(char *)((void*)&idx + 1))
                            {
                                bg_erase(_INSERT(CONCAT((unsigned short)v8, 0), 0, (char)v8 + 1));
                                chr_fade_b(_INSERT(0, 0, v8), 4);
                                sub_4218c0(0);
                            }
                            else
                            {
                                bg_erase(_INSERT(CONCAT((unsigned short)v8, 0), 0, (char)v8 + 1));
                            }
                        }
                    }
                    chr_load(v8, idx);
                    if (!v98)
                        chr_fade_b(v8);
                    else
                        chr_fade_a(4);
                    if (v97 != 0xff && (g_43bdfc != 1 || g_43c264 != 1))
                        wait_ticks(50);
                    pal_dim();
                    sub_413920(v17);
                    if (!g_43be70)
                        sub_404180();
                    v7 = 1;
                    sub_4218c0(0);
                    v12 = v13;
                    goto LABEL_4134d7;
                }
                break;
            case 159:
                v103 = _INSERT(v35, 0, iter[2]);
                v12 = _INSERT(v13, 0, *iter);
                v104 = iter + 1;
                v105 = *v104;
                v106 = _INSERT(CONCAT(v105, 0), 0, v105 * 0x100);
                v107 = v104 + 1;
                v108 = _INSERT(v31, 0, v107[2]);
                v109 = _INSERT(v30, 0, v107[3]);
                idx = v103 + v106;
                v110 = v107 + 1;
                *(unsigned short *)&v8 = *v110;
                show_back();
                v17 = v110 + 3;
                if ((unsigned short)v108 && (unsigned short)v108 != 11)
                {
                    pal_undim();
                    wait_ticks(20);
                }
                if ((unsigned short)v108 != 0xff)
                {
                    v0 = (!g_434d4c ? 11 : v108);
                    trans_out((!g_434d4c ? 11 : v108));
                }
                bg_load(v8);
                chr_load(*(unsigned int *)&v12, idx);
                if (g_434880 == 2)
                {
                    v111 = cd_fade_out();
                    if (g_434dec)
                    {
                        v112 = _INSERT(v111, 0, g_434dec);
                        cd_play(v112, 1);
                    }
                }
                g_434dec = 0;
                sub_415f70(g_434e29);
                g_434e29 = 0;
                if ((unsigned short)v109 != 0xff)
                {
                    v0 = (!g_434d4c ? 11 : v109);
                    trans_in((!g_434d4c ? 11 : v109));
                }
                if (g_43bdfc != 1 || g_43c264 != 1)
                    wait_ticks(100);
                pal_dim();
                sub_413920(v17);
                if (!g_43be70)
                    sub_404180();
                v7 = 1;
                goto LABEL_4134d7;
            case 160: case 161:
                sub_4218c0(1);
                show_back();
                pal_undim();
                wait_ticks(20);
                bg_erase(0);
                if (*(unsigned short *)&v13 == 197)
                {
                    v113 = 3;
                    chr_fade_a(4);
                    do
                    {
                        v114 = v113;
                        v115 = *iter;
                        idx = _INSERT(CONCAT(v115, 0), 0, v115 & 15);
                        v8 = v115;
                        v17 = iter + 3;
                        v116 = *(v17 - 2);
                        v8 = (char)v8 & 128;
                        chr_load(idx, _INSERT(CONCAT(v116 * 0x100, 0), 0, v116 * 0x100 + iter[2]));
                        if (!(char)v8)
                            chr_fade_b(idx);
                        else
                            chr_fade_a(4);
                        v113 = v114 - 1;
                        iter = v17;
                    } while ((v114 - 1) * 0x10000);
                }
                else
                {
                    v118 = 0;
                    do
                    {
                        v119 = v118 + 1;
                        *(unsigned int *)&(&v15)[4 * v118] = 0;
                        v118 = v119;
                    } while (v118 < 3);
                    v120 = 0;
                    do
                    {
                        v121 = iter + 1;
                        v122 = *(v121 - 1);
                        v123 = v121[1];
                        v124 = _INSERT(CONCAT(v122, 0), 0, v122 & 15);
                        v125 = _INSERT(CONCAT(v123, 0), 0, v123 + *v121 * 0x100);
                        iter = v121 + 2;
                        v126 = (unsigned short)v125 & 0xff00;
                        if (v126 == g_43b638 || v126 == g_43b63c)
                        {
                            chr_load(v124, v125);
                            *(unsigned int *)&(&v15)[4 * v120] = 1;
                        }
                        v120 += 1;
                    } while (v120 < 3);
                    v17 = iter - 9;
                    v127 = 0;
                    chr_fade_a(4);
                    v128 = 0;
                    idx = 0;
                    sub_4218c0(1);
                    do
                    {
                        v129 = v17 + 1;
                        v130 = *v129;
                        v131 = *(v129 - 1);
                        v132 = v129[1];
                        v133 = _INSERT(CONCAT(v131, 0), 0, v131 & 15);
                        v134 = _INSERT(CONCAT(v130 * 0x100, 0), 0, v130 * 0x100 + v132);
                        v17 = v129 + 2;
                        if (v132 != 0xff && !*(int *)&(&v15)[4 * v127])
                        {
                            v128 = 1;
                            chr_load(v133, v134);
                        }
                        v127 += 1;
                    } while (v127 < 3);
                    if (v128)
                        chr_fade_a(4);
                }
                if (g_43bdfc != 1 || g_43c264 != 1)
                    wait_ticks(50);
                pal_dim();
                sub_413920(v17);
                if (!g_43be70)
                    sub_404180();
                v7 = 1;
                sub_4218c0(0);
                v12 = v13;
                goto LABEL_4134d7;
            case 162:
                v5 = 0;
                v12 = v13;
                v17 = iter;
                goto LABEL_4134d7;
            case 163:
                g_434dfd = 1;
                v17 = iter + 2;
                g_434dfe = *iter;
                g_434dff = *(v17 - 1);
                v12 = v13;
                goto LABEL_4134d7;
            case 164:
                sub_413920(iter);
                v12 = v13;
                v17 = iter;
                goto LABEL_4134d7;
            case 165:
                sub_408920();
                if (!g_43be70)
                    sub_404180();
                v7 = 1;
                v12 = v13;
                v17 = iter;
                goto LABEL_4134d7;
            case 166:
                sub_40b230(1);
                if (!g_43be70)
                    sub_404180();
                v7 = 1;
                v12 = v13;
                v17 = iter;
                goto LABEL_4134d7;
            case 167:
                g_434e00 = 1;
                v17 = iter + 2;
                g_434e01 = *iter;
                g_434e02 = *(v17 - 1);
                v12 = v13;
                goto LABEL_4134d7;
            case 168:
                sub_4086a0(1);
                if (!g_43be70)
                    sub_404180();
                v7 = 1;
                v12 = v13;
                v17 = iter;
                goto LABEL_4134d7;
            case 169:
                v17 = iter + 2;
                sub_41c180(*(v17 - 2), iter[1]);
                if (!g_43be70)
                    sub_404180();
                v7 = 1;
                v12 = v13;
                goto LABEL_4134d7;
            case 170:
                v17 = iter + 1;
                sub_415f70(*iter);
                if (!g_43be70)
                    sub_404180();
                v7 = 1;
                v12 = v13;
                goto LABEL_4134d7;
            case 172: case 173: case 174: case 175: case 176: case 177:
                v12 = _INSERT(v13, 0, g_434b52[*(unsigned int *)&v13 & 0xffff]);
                v17 = iter;
                if (g_434b52[*(unsigned int *)&v13 & 0xffff] == 0xffff)
                    goto LABEL_4134d7;
                break;
            case 179: case 180: case 181: case 182: case 183: case 184:
                v12 = _INSERT(v13, 0, g_434b50[*(unsigned int *)&v13 & 0xffff]);
                v17 = iter;
                if (g_434b50[*(unsigned int *)&v13 & 0xffff] == 0xffff)
                    goto LABEL_4134d7;
                break;
            case 186: case 187: case 188: case 189: case 190: case 191:
                v12 = _INSERT(v13, 0, g_434b4e[*(unsigned int *)&v13 & 0xffff]);
                v17 = iter;
                if (g_434b4e[*(unsigned int *)&v13 & 0xffff] == 0xffff)
                    goto LABEL_4134d7;
                break;
            case 193: case 194: case 195: case 196: case 197: case 198:
                v12 = _INSERT(v13, 0, g_434b4c[*(unsigned int *)&v13 & 0xffff]);
                v17 = iter;
                if (g_434b4c[*(unsigned int *)&v13 & 0xffff] == 0xffff)
                    goto LABEL_4134d7;
                break;
            case 200: case 201: case 202: case 203: case 204: case 205:
                v12 = _INSERT(v13, 0, g_434b4a[*(unsigned int *)&v13 & 0xffff]);
                v17 = iter;
                if (g_434b4a[*(unsigned int *)&v13 & 0xffff] == 0xffff)
                    goto LABEL_4134d7;
                break;
            case 206:
                v17 = iter + 1;
                sub_4218c0(*iter);
                v12 = v13;
                goto LABEL_4134d7;
            case 207:
                g_43bdfc = 1;
                v12 = v13;
                v17 = iter;
                goto LABEL_4134d7;
            case 208:
                v17 = iter + 1;
                date_set(*iter);
                if (!g_43be70)
                    sub_404180();
                v7 = 1;
                v12 = v13;
                goto LABEL_4134d7;
            case 209:
                v17 = iter + 1;
                time_set(*iter);
                if (!g_43be70)
                    sub_404180();
                v7 = 1;
                v12 = v13;
                goto LABEL_4134d7;
            case 210:
                v17 = iter + 1;
                g_434e29 = *iter;
                v12 = v13;
                goto LABEL_4134d7;
            case 211:
                v17 = iter + 1;
                sub_408a20(*iter);
                if (!g_43be70)
                    sub_404180();
                v7 = 1;
                v12 = v13;
            default:
LABEL_4134d7:
                v28 = v27;
                if (v11)
                {
                    v9 = _INSERT(v8, 2, 0);
                    v28 = v27;
                    v136 = v135;
                    if (g_434e34 >= 592)
                    {
                        v137 = 0;
                        v28 = v27;
                        v136 = v135;
                        if (g_434e34 < 616)
                        {
                            v138 = 0;
                            idx = *(unsigned int *)&v12 & 0xffff;
                            do
                            {
                                v28 = v138 * 2;
                                v136 = g_4279f8[v28] * 0x100 + g_4279f9[v28];
                                if (v136 == idx)
                                {
                                    v137 = 1;
                                    break;
                                }
                                v138 += 1;
                                v136 = v138;
                            } while (v136 < 37);
                        }
                        if (!v137)
                        {
                            v10 = 1;
                            g_434e36 = g_434e36 + 30;
                            g_434e34 = a0;
                        }
                    }
                    if (*(unsigned short *)&v12)
                    {
                        if (*(unsigned short *)&v12 == 0x1fff)
                            *(unsigned short *)&v12 = 0;
                        v140 = _INSERT(v139, 0, g_434e3a);
                        v141 = _INSERT(v136, 0, g_434e38);
                        v142 = _INSERT(v140, 0, g_434e36);
                        v143 = _INSERT(v141, 0, g_434e34);
                        text_draw_glyph(v143, v142, *(unsigned int *)&v12, v141, v140);
                    }
                    g_434e34 = g_434e34 + 24;
                    if (g_434e34 >= 616)
                    {
                        *(unsigned short *)((char *)&v9 + 2) = 1;
                        g_434e36 = g_434e36 + 30;
                        g_434e34 = a0;
                    }
                    if (v7 && g_43be70 != 1)
                    {
                        if (g_43c264 == 1)
                        {
                            if (g_43bdfc || !a5)
                                goto LABEL_41362f;
                        }
                        else
                        {
                            if (!a5)
                                goto LABEL_41362f;
                        }
                        wait_ticks(_INSERT(blit_back_to_front(&g_43ca40), 0, v6));
                    }
LABEL_41362f:
                    v8 = v9;
                    if (!v11 || !(*(unsigned int *)((char *)&v12 + 2) = *(unsigned int *)((void*)&v12 + 2) + 1, v8 = v9, v8 = v9, (int)*(unsigned int *)((void*)&v12 + 2) <= 100))
                        goto LABEL_413648;
                    continue;
                }
                else
                {
LABEL_413648:
                    v24 = idx;
                    sub_4035d0();
                    *(unsigned int *)((char *)&v12 + 2) = 0;
                    v26 = v25;
                    if (g_43be70 != 1)
                        goto LABEL_412299;
                    if (g_43236c & 48)
                    {
                        g_43be70 = 0;
                        sub_404180();
                        continue;
                    }
                }
            }
            goto LABEL_4134d0;
        }
        else
        {
            iter += 1;
            v12 = _INSERT(v13, 0, *(unsigned short *)&v13 * 0x100 + *(iter - 1));
LABEL_4134d0:
            v11 = 1;
            v17 = iter;
            goto LABEL_4134d7;
        }
    }
    if (!g_43be70)
        return iter;
    if (!a5)
        return iter;
    blit_back_to_front(&g_43ca40);
    return iter;
}
