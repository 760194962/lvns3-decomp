/* chr_fade_a @ 0x4193A0 -- bytecode 44 02: character fade (palette) */
typedef struct ustruct_3 {
    int field_0;
    unsigned int field_4;
    int field_8;
    unsigned int field_c;
} ustruct_3;

extern unsigned short g_429fa0[];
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

void chr_fade_a(unsigned int a0)
{
    unsigned int v22;  // d
    unsigned int v28;  // ac
    unsigned int v30;  // ecx
    unsigned int v31;  // cc_op
    unsigned int v32;  // cc_dep1
    unsigned int v33;  // cc_dep2
    unsigned int v34;  // cc_ndep
    unsigned int v35;  // 4151
    unsigned int v36;  // edx
    char *iter;  // edi
    int v24;  // esi
    char *node;  // esi
    unsigned int j;  // ebx
    unsigned int v40;  // ebx
    unsigned int l;  // ecx
    unsigned int v42;  // ecx
    unsigned int v44;  // 4097
    int k;  // ecx
    int idx;  // ecx
    unsigned int v25;  // ebx
    unsigned int v26;  // edi
    unsigned int v27;  // id
    unsigned int v0;  // [bp-0x354]
    int v1;  // [bp-0x350]
    char *v2;  // [bp-0x34c]
    char *v3;  // [bp-0x348]
    unsigned int v4;  // [bp-0x344]
    unsigned int v5;  // [bp-0x340]
    unsigned int v6;  // [bp-0x33c]
    char *v7;  // [bp-0x338]
    unsigned int v8;  // [bp-0x334]
    char v9[195];  // [bp-0x327]
    char v10;  // [bp-0x264]
    char v11[195];  // [bp-0x1a7]
    char v12;  // [bp-0xe4]
    unsigned int v13;  // [bp-0x24]
    unsigned int v14;  // [bp-0x20]
    char *v15;  // [bp-0x1c]
    char *v16;  // [bp-0x18]
    unsigned int v17;  // [bp-0x14]
    unsigned int v18;  // [bp-0x10]
    unsigned int v19;  // [bp-0xc]
    int i;  // [bp-0x8]
    char v21;  // [bp-0x4]

    v22 = 1;
    if (g_43be70 != 1 && g_436f84 != 1 && (g_43c264 != 1 || g_43bdfc != 1))
    {
        if (g_43b628 > 8)
            a0 *= 2;
        g_43b62e = 1;
        v19 = g_434d30;
        if (g_434d30)
        {
            g_43b652 = 1;
            sub_4165d0();
        }
        v13 = sub_41cdb0(g_43487c) + 1064;
        v18 = 0;
        v14 = sub_41cdb0(g_43b630) + 1064;
        if (g_43b638 != -0x1)
        {
            chr_palette(&v9[3], (int)(g_43b638 + (g_43b638 >> 31 & 0xff)) >> 8);
            if (g_43be28 != -0x1 && g_43be28 != g_43b638)
            {
                chr_palette(&v11[3], (int)(g_43be28 + (g_43be28 >> 31 & 0xff)) >> 8);
                v18 = 1;
            }
            else
            {
                chr_palette(&v11[3], (int)(g_43b638 + (g_43b638 >> 31 & 0xff)) >> 8);
            }
        }
        else if (g_43be28 != -0x1)
        {
            v24 = (int)(g_43be28 + (g_43be28 >> 31 & 0xff)) >> 8;
            chr_palette(&v9[3], v24);
            chr_palette(&v11[3], v24);
            sub_403a20(&g_434a80, &v9[3], 0, 48);
        }
        if (g_43b63c != -0x1)
        {
            chr_palette(&v10, (int)(g_43b63c + (g_43b63c >> 31 & 0xff)) >> 8);
            if (g_43be2c != -0x1 && g_43be2c != g_43b63c)
            {
                chr_palette(&v12, (int)(g_43be2c + (g_43be2c >> 31 & 0xff)) >> 8);
                v18 = 1;
            }
            else
            {
                chr_palette(&v12, (int)(g_43b63c + (g_43b63c >> 31 & 0xff)) >> 8);
            }
        }
        else if (g_43be2c != -0x1)
        {
            v24 = (int)(g_43be2c + (g_43be2c >> 31 & 0xff)) >> 8;
            chr_palette(&v10, v24);
            chr_palette(&v12, v24);
            sub_403a20(&g_434a80, &v9[3], 48, 48);
        }
        if (!v18)
        {
            if (g_434d5a)
                sub_406160(g_434d5a, 0);
            pal_restore();
        }
        GetTickCount();
        i = 0;
        do
        {
            v17 = GetTickCount();
            v30 = g_429fa0[i];
            v15 = v30 + v13;
            v16 = v30 + v14;
            v35 = _ccall(v31, v32, v33, v34);
            v8 = v35 | 0x202 | v22 & 0x400 | v27 * 0x200000 & 0x200000 | v28 * 0x40000 & 0x40000;
            v7 = v16;
            v6 = v30;
            v5 = v36;
            v4 = v25;
            v3 = &v8;
            v2 = &v21;
            v1 = v24;
            v0 = v26;
            iter = v15;
            node = v16;
            j = 120;
            do
            {
                v40 = j;
                l = 160;
                do
                {
                    v42 = l;
                    *iter = *node;
                    iter += 4;
                    node += 4;
                    l = v42 - 1;
                } while (l);
                iter += 1920;
                node += 1920;
                j = v40 - 1;
            } while (j);
            v25 = v4;
            v24 = v1;
            v26 = v0;
            v44 = v8;
            v22 = (v44 >> 10 & 1 ? 0xffffffff : 1);
            v27 = v44 >> 21 & 1;
            v28 = v44 >> 18 & 1;
            if (v19)
            {
                g_43ca08 = 1;
                g_434d30 = v19;
                sub_4165d0();
            }
            if (g_43b628 > 8 && !((char)i & 1))
                continue;
            if (v18)
            {
                k = 0;
                v26 = 15 - i;
                do
                {
                    v24 = 15;
                    idx = k + 4;
                    (&g_434a7c)[idx] = (v26 * v9[3 + k] + i * v11[3 + k]) / 15;
                    (&g_434a7d)[idx] = (v26 * v9[idx] + i * v11[idx]) / 15;
                    (&g_434a7e)[idx] = (v26 * v9[1 + idx] + i * v11[1 + idx]) / 15;
                    k = idx;
                } while (k < 384);
                pal_restore();
                if (g_43b628 > 8)
                    continue;
            }
            blit_back_to_front(NULL);
            if (v19)
            {
                g_43b652 = 1;
                g_434d30 = v19;
                sub_4165d0();
            }
            if (g_43b628 <= 8 || (char)i & 1)
                wait_since(v17, a0);
            i += 1;
        } while (i < 16);
        sub_41cdd0(g_43487c);
        sub_41cdd0(g_43b630);
        if (v19)
        {
            g_43ca08 = 1;
            g_434d30 = v19;
            sub_4165d0();
        }
        g_43b62e = 0;
        return;
    }
    pal_restore();
    show_back();
    return;
}
