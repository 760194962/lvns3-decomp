/* trans_in_2 @ 0x41A8F0 -- in 2 */
typedef struct ustruct_3 {
    int field_0;
    unsigned int field_4;
    int field_8;
    unsigned int field_c;
} ustruct_3;

extern unsigned short g_43235c;
extern int g_43487c;
extern char g_434d30;
extern unsigned short g_43b62e;
extern int g_43b630;
extern unsigned short g_43b652;
extern unsigned short g_43ca08;
extern unsigned int g_43ca40;

void trans_in_2(void)
{
    unsigned int v19;  // d
    unsigned int *iter;  // edi
    unsigned int v25;  // ac
    unsigned short v26;  // ax
    unsigned int v27;  // esi
    unsigned short v28;  // ax
    short v29;  // ax
    unsigned int v30;  // edi
    short v31;  // dx
    unsigned int v32;  // ecx
    unsigned int v33;  // edx
    unsigned int v34;  // eax
    unsigned int v21;  // ecx
    unsigned int v35;  // 4195
    unsigned int *v36;  // edi
    unsigned int *v37;  // esi
    unsigned int k;  // ecx
    unsigned int v39;  // ecx
    unsigned int *v40;  // edi
    unsigned int *v41;  // esi
    unsigned int *v42;  // edi
    unsigned int *v43;  // esi
    unsigned int *v44;  // edi
    unsigned int *v45;  // esi
    unsigned int v47;  // 4097
    unsigned int v48;  // eax
    unsigned int v22;  // ebx
    unsigned int v23;  // esi
    unsigned int v24;  // id
    unsigned int v0;  // [bp-0x504]
    char *v1;  // [bp-0x4fc]
    char *v2;  // [bp-0x4f8]
    unsigned int v3;  // [bp-0x4f4]
    unsigned int v4;  // [bp-0x4f0]
    unsigned int v5;  // [bp-0x4ec]
    unsigned int v6;  // [bp-0x4e8]
    unsigned int v7;  // [bp-0x4e4]
    char v8;  // [bp-0x4d4]
    unsigned int v9;  // [bp-0x24]
    unsigned int v10;  // [bp-0x20]
    unsigned int v11;  // [bp-0x1c]
    unsigned int v12;  // [bp-0x18]
    unsigned int v13;  // [bp-0x14]
    unsigned int v14;  // [bp-0x10]
    unsigned int v15;  // [bp-0xc]
    short j;  // [bp-0x6]
    char v17;  // [bp-0x4]

    v19 = 1;
    g_43b62e = 1;
    v15 = g_434d30;
    if (g_434d30)
    {
        g_43b652 = 1;
        sub_4165d0();
    }
    pal_restore();
    v9 = sub_41cdb0(g_43487c) + 1064;
    iter = &v8;
    v10 = sub_41cdb0(g_43b630) + 1064;
    sub_403860(1);
    for (v21 = 300; v21; iter += 1)
    {
        v21 -= 1;
        *iter = 0;
    }
    v14 = sub_403ff0();
    sub_403a70(&g_43ca40, 640, 480, 0, 0);
    g_43235c = 1;
    j = 0;
    do
    {
        sub_403860(2);
        v26 = sub_403860(2);
        v27 = _INSERT(v23, 0, (int)(v26 * 40 + ((int)(v26 * 40) >> 31 & 0xff)) >> 8);
        v28 = sub_403860(2);
        v29 = (int)(v28 * 30 + ((int)(v28 * 30) >> 31 & 0xff)) >> 8;
        v30 = _INSERT(CONCAT(v29 * 40, 0), 0, v29 * 40 + (unsigned short)v27);
        if ((&v8)[(unsigned short)v30])
        {
            v31 = 0;
            do
            {
                *(unsigned short *)&v30 = (unsigned short)v30 + 1;
                if ((short)v30 >= 1200)
                    *(unsigned short *)&v30 = 0;
                v22 = (short)v30;
                if (!(&v8)[v22])
                {
                    *(short *)&v27 = (short)v30 % 40;
                    v29 = (short)v30 / 40;
                    break;
                }
                v31 += 1;
            } while (v31 < 1200);
        }
        v32 = (short)v30;
        v33 = (short)v27;
        v12 = v29;
        v13 = v33;
        (&v8)[v32] = 1;
        v34 = -(v12 * 640) + v33 + 19160;
        v11 = v34 * 16;
        v35 = _ccall(24, v34 * 16, v34 * 8, 0);
        v7 = v35 | 0x202 | v19 & 0x400 | v24 * 0x200000 & 0x200000 | v25 * 0x40000 & 0x40000;
        v6 = v11;
        v5 = v32;
        v4 = v33;
        v3 = v22;
        v2 = &v7;
        v1 = &v17;
        v23 = v27;
        v0 = v30;
        v36 = v9 + v11;
        v37 = v10 + v11;
        k = 16;
        do
        {
            v39 = k;
            *v36 = *v37;
            v40 = v36 + 1;
            v41 = v37 + 1;
            *v40 = *v41;
            v42 = v40 + 1;
            v43 = v41 + 1;
            *v42 = *v43;
            v44 = v42 + 1;
            v45 = v43 + 1;
            *v44 = *v45;
            v36 = (char *)v44 - 652;
            v37 = (char *)v45 - 652;
            k = v39 - 1;
        } while (k);
        v47 = v7;
        v19 = (v47 >> 10 & 1 ? 0xffffffff : 1);
        v24 = v47 >> 21 & 1;
        v25 = v47 >> 18 & 1;
        sub_403a90(&g_43ca40, v13 * 16, v12 * 16, (v13 + 1) * 16, (v12 + 1) * 16);
        if (!((char)j & 31))
        {
            if (v15)
            {
                v23 = 1;
                wait_since(v14, 1);
                v48 = sub_403ff0();
                g_43ca08 = 1;
                *(char *)&v22 = v15;
                v14 = v48;
                g_434d30 = v15;
                sub_4165d0();
                blit_back_to_front(NULL);
                g_43b652 = 1;
                g_434d30 = v22;
                sub_4165d0();
            }
            else
            {
                wait_since(v14, 1);
                v14 = sub_403ff0();
                blit_back_to_front(&g_43ca40);
            }
        }
        j += 1;
    } while (j < 1200);
    blit_back_to_front(NULL);
    sub_41cdd0(g_43b630);
    sub_41cdd0(g_43487c);
    if (v15)
    {
        g_43ca08 = 1;
        g_434d30 = v15;
        sub_4165d0();
    }
    g_43b62e = 0;
    return;
}
