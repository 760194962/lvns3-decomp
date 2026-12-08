/* opening_flares @ 0x407F00 -- three lens flares from LIGHT.LFG, index arithmetic on the sky, fade from white */
extern char g_425e10;
extern char g_425e14;
extern char g_425e40;
extern char g_425e44;
extern unsigned int g_425e58;
extern int g_front_buffer;
extern unsigned short g_pal_steps;
extern int g_43dc90;
extern int g_43dc9c;

void opening_flares(int a0)
{
    unsigned int v25;  // d
    unsigned int v33;  // ac
    unsigned int idx;  // ecx
    int v35;  // edx
    unsigned int v36;  // ecx
    unsigned int v37;  // eax
    unsigned int v38;  // 4311
    char v39;  // ah
    char *iter;  // edi
    char *node;  // esi
    int v27;  // eax
    int v42;  // ecx
    unsigned int v43;  // ebx
    int j;  // ecx
    int v45;  // ecx
    unsigned int v46;  // ebx
    int v47;  // ecx
    char *v48;  // esi
    char v49;  // al
    char v50;  // dl
    unsigned int v51;  // 4097
    int v28;  // esi
    unsigned int v29;  // edi
    int v30;  // edi
    unsigned int v31;  // ebx
    unsigned int v32;  // id
    unsigned int v0;  // [bp-0x70]
    int v1;  // [bp-0x6c]
    char *v2;  // [bp-0x68]
    char *v3;  // [bp-0x64]
    int v4;  // [bp-0x60]
    int v5;  // [bp-0x5c]
    char *v6;  // [bp-0x58]
    char *v7;  // [bp-0x54]
    unsigned int v8;  // [bp-0x50]
    int v9;  // [bp-0x4c]
    unsigned int v10;  // [bp-0x48]
    char *v11;  // [bp-0x44]
    unsigned int v12;  // [bp-0x40]
    unsigned int v13;  // [bp-0x30]
    char *v14;  // [bp-0x2c]
    char *v15;  // [bp-0x28]
    unsigned int v16;  // [bp-0x24]
    int v17;  // [bp-0x20]
    unsigned int v18;  // [bp-0x1c]
    unsigned int v19;  // [bp-0x18]
    int v20;  // [bp-0x14]
    int *i;  // [bp-0x10]
    unsigned int v22;  // [bp-0xc]
    int v23;  // [bp-0x8]
    char v24;  // [bp-0x4]

    v25 = 1;
    if (a0 > 70)
    {
        if (!g_425e58)
            return;
        pal_whiten(_INSERT(0, 0, g_pal_steps), 0);
        g_425e58 = 0;
        return;
    }
    else
    {
        v16 = mem_lock(g_front_buffer) + 1064;
        v27 = a0;
        v16 += 306560;
        if (v27 >= 70)
            v27 = 70;
        v28 = 70;
        v23 = v27;
        v13 = v27 * 15 / 70;
        if (v23 && v23 < 60)
        {
            v30 = _INSERT(v29, 0, g_pal_steps);
            v28 = (unsigned short)v30 * (60 - v23) / 60;
            pal_whiten(v30, v28);
            if (v28)
                g_425e58 = 1;
        }
        v22 = 0;
        i = &g_43dc90;
        do
        {
            idx = v22;
            v15 = mem_lock(*i);
            v20 = *(int *)&(&g_425e10)[idx];
            v17 = *(int *)&(&g_425e14)[idx];
            v19 = (int)(v23 * *(int *)&(&g_425e40)[idx] / 70) - v20 / 2 + 531;
            v35 = v17 >> 31;
            v36 = (int)(v23 * *(int *)&(&g_425e44)[v22] / 70) - (v17 - v35 >> 1) - a0 + 37;
            v18 = v36;
            v37 = -(v36 * 640) + v16;
            v14 = v37 + v19;
            v38 = _ccall(3, v37, v19, 0);
            v12 = v38 | 0x202 | v25 & 0x400 | v32 * 0x200000 & 0x200000 | v33 * 0x40000 & 0x40000;
            v11 = v14;
            v10 = v36;
            v9 = v35;
            v8 = v31;
            v7 = &v12;
            v6 = &v24;
            v5 = v28;
            v4 = v30;
            v39 = v13;
            iter = v14;
            node = v15;
            v42 = v17;
            v43 = v18;
            do
            {
                j = v42;
                if (v43 < 480)
                {
                    v3 = node;
                    v2 = iter;
                    v1 = v42;
                    v0 = v43;
                    v45 = v20;
                    v46 = v19;
                    do
                    {
                        v47 = v45;
                        v48 = node + 1;
                        v49 = *node - v39;
                        if (*node != v39 && v49 < 16 && v46 < 640)
                        {
                            if (*iter >= 45 || (v50 = *iter - v49, *iter == v49 || v50 >= 45))
                                v50 = 1;
                            *iter = v50;
                        }
                        iter += 1;
                        v46 += 1;
                        v45 = v47 - 1;
                        node = v48;
                    } while (v47 != 1);
                    v43 = v0;
                    j = v1;
                    iter = v2;
                    node = v3;
                }
                node = &node[v20];
                iter -= 640;
                v43 += 1;
                v42 = j - 1;
            } while (j != 1);
            v31 = v8;
            v28 = v5;
            v30 = v4;
            v51 = v12;
            v25 = (v51 >> 10 & 1 ? 0xffffffff : 1);
            v32 = v51 >> 21 & 1;
            v33 = v51 >> 18 & 1;
            mem_unlock(*i);
            v22 += 8;
            i += 1;
        } while (i < &g_43dc9c);
        mem_unlock(g_front_buffer);
        return;
    }
}
