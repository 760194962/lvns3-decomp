/* chr_fade_b @ 0x419820 -- bytecode 44 02: character fade (palette) */
typedef struct ustruct_3 {
    int field_0;
    unsigned int field_4;
    int field_8;
    unsigned int field_c;
} ustruct_3;

extern unsigned short g_429fa0[];
extern unsigned short g_429fc8[];
extern int g_43487c;
extern char g_434a7c;
extern char g_434a7d;
extern char g_434a7e;
extern unsigned int g_434a80;
extern char g_434d30;
extern char g_434d5a;
extern unsigned short g_436f84;
extern unsigned short g_43b628;
extern unsigned short g_43b62e;
extern int g_43b630;
extern int g_43b638;
extern int g_43b63c;
extern unsigned short g_43b652;
extern unsigned short g_43bdfc;
extern int g_43be28;
extern int g_43be2c;
extern unsigned short g_43be70;
extern unsigned short g_43c264;
extern unsigned short g_43ca08;
extern char g_43ca40;

void chr_fade_b(char a0, unsigned int a1)
{
    unsigned int v23;  // d
    unsigned int v29;  // ac
    unsigned int v31;  // edx
    unsigned int v32;  // ecx
    unsigned int v33;  // cc_op
    unsigned int v34;  // cc_dep1
    unsigned int v35;  // cc_dep2
    unsigned int v36;  // cc_ndep
    unsigned int v37;  // 4162
    char *iter;  // edi
    int idx;  // esi
    char *node;  // esi
    unsigned int j;  // ebx
    unsigned int v41;  // ebx
    unsigned int l;  // ecx
    unsigned int v43;  // ecx
    unsigned int v45;  // 4097
    unsigned int v46;  // eax
    int k;  // esi
    unsigned int v26;  // ebx
    unsigned int v27;  // edi
    unsigned int v28;  // id
    unsigned int v0;  // [bp-0x358]
    int v1;  // [bp-0x354]
    char *v2;  // [bp-0x350]
    char *v3;  // [bp-0x34c]
    unsigned int v4;  // [bp-0x348]
    unsigned int v5;  // [bp-0x344]
    unsigned int v6;  // [bp-0x340]
    char *v7;  // [bp-0x33c]
    ustruct_3 *v8;  // [bp-0x338], Other Possible Types: unsigned int
    char v9[195];  // [bp-0x32b]
    char v10;  // [bp-0x268]
    char v11[195];  // [bp-0x1ab]
    char v12;  // [bp-0xe8]
    unsigned int v13;  // [bp-0x28]
    unsigned int v14;  // [bp-0x24]
    char *v15;  // [bp-0x20]
    char *v16;  // [bp-0x1c]
    unsigned int v17;  // [bp-0x18]
    unsigned int v18;  // [bp-0x14]
    unsigned int v19;  // [bp-0x10]
    int i;  // [bp-0xc]
    unsigned int v21;  // [bp-0x8]
    char v22;  // [bp-0x4]

    v23 = 1;
    if (g_43be70 != 1 && g_436f84 != 1 && (g_43c264 != 1 || g_43bdfc != 1))
    {
        if (g_43b628 > 8)
            a1 *= 2;
        g_43b62e = 1;
        v21 = g_434d30;
        if (g_434d30)
        {
            g_43b652 = 1;
            sub_4165d0();
        }
        v13 = sub_41cdb0(g_43487c) + 1064;
        v19 = 0;
        v14 = sub_41cdb0(g_43b630) + 1064;
        if (g_43b638 != -0x1)
        {
            chr_palette(&v11[3], (int)(g_43b638 + (g_43b638 >> 31 & 0xff)) >> 8);
            if (g_43be28 != -0x1 && g_43be28 != g_43b638)
            {
                chr_palette(&v9[3], (int)(g_43be28 + (g_43be28 >> 31 & 0xff)) >> 8);
                v19 = 1;
            }
            else
            {
                chr_palette(&v9[3], (int)(g_43b638 + (g_43b638 >> 31 & 0xff)) >> 8);
            }
        }
        else if (g_43be28 != -0x1)
        {
            idx = (int)(g_43be28 + (g_43be28 >> 31 & 0xff)) >> 8;
            chr_palette(&v11[3], idx);
            chr_palette(&v9[3], idx);
            sub_403a20(&g_434a80, &v11[3], 0, 48);
        }
        if (g_43b63c != -0x1)
        {
            chr_palette(&v12, (int)(g_43b63c + (g_43b63c >> 31 & 0xff)) >> 8);
            if (g_43be2c != -0x1 && g_43be2c != g_43b63c)
            {
                chr_palette(&v10, (int)(g_43be2c + (g_43be2c >> 31 & 0xff)) >> 8);
                v19 = 1;
            }
            else
            {
                chr_palette(&v10, (int)(g_43b63c + (g_43b63c >> 31 & 0xff)) >> 8);
            }
        }
        else if (g_43be2c != -0x1)
        {
            idx = (int)(g_43be2c + (g_43be2c >> 31 & 0xff)) >> 8;
            chr_palette(&v12, idx);
            chr_palette(&v10, idx);
            sub_403a20(&g_434a80, &v11[3], 48, 48);
        }
        if (!v19)
        {
            if (g_434d5a)
                sub_406160(g_434d5a, 0);
            pal_restore();
        }
        i = 0;
        v18 = &g_429fc8[(char)(a0 % 3)];
        do
        {
            v17 = sub_403ff0();
            v31 = g_429fa0[i];
            v32 = v31 + *(short *)v18;
            v15 = v32 + v13;
            v16 = v32 + v14;
            v37 = _ccall(v33, v34, v35, v36);
            v8 = v37 | 0x202 | v23 & 0x400 | v28 * 0x200000 & 0x200000 | v29 * 0x40000 & 0x40000;
            v7 = v16;
            v6 = v32;
            v5 = v31;
            v4 = v26;
            v3 = &v8;
            v2 = &v22;
            v1 = idx;
            v0 = v27;
            iter = v15;
            node = v16;
            j = 120;
            do
            {
                v41 = j;
                l = 80;
                do
                {
                    v43 = l;
                    *iter = *node;
                    iter += 4;
                    node += 4;
                    l = v43 - 1;
                } while (l);
                iter += 2240;
                node += 2240;
                j = v41 - 1;
            } while (j);
            idx = v1;
            v27 = v0;
            v45 = v8;
            v23 = (v45 >> 10 & 1 ? 0xffffffff : 1);
            v28 = v45 >> 21 & 1;
            v29 = v45 >> 18 & 1;
            if (v21)
            {
                g_43ca08 = 1;
                g_434d30 = v21;
                sub_4165d0();
            }
            if (g_43b628 > 8 && !((char)i & 1))
                continue;
            v46 = *(short *)v18;
            sub_403a70(&g_43ca40, v46, 0, v46 + 320, 480);
            if (v19)
            {
                k = 0;
                v26 = 15 - i;
                do
                {
                    v27 = 15;
                    idx = k + 4;
                    (&g_434a7c)[idx] = (i * v9[3 + k] + v26 * v11[3 + k]) / 15;
                    (&g_434a7d)[idx] = (i * v9[idx] + v26 * v11[idx]) / 15;
                    (&g_434a7e)[idx] = (i * v9[1 + idx] + v26 * v11[1 + idx]) / 15;
                    k = idx;
                } while (k < 384);
                pal_restore();
                if (g_43b628 > 8)
                    continue;
                if (v21)
                {
                    v8 = NULL;
                    goto LABEL_419c51;
                }
            }
            else if (v21)
            {
                v8 = NULL;
                goto LABEL_419c51;
            }
            v8 = &g_43ca40;
LABEL_419c51:
            blit_back_to_front(v8);
            if (v21)
            {
                g_43b652 = 1;
                g_434d30 = v21;
                sub_4165d0();
            }
            if (g_43b628 <= 8 || (char)i & 1)
                wait_since(v17, a1);
            i += 1;
        } while (i < 16);
        sub_41cdd0(g_43487c);
        sub_41cdd0(g_43b630);
        if (v21)
        {
            g_43ca08 = 1;
            g_434d30 = v21;
            sub_4165d0();
        }
        g_43b62e = 0;
        return;
    }
    pal_restore();
    sub_418c10(a0);
    return;
}
