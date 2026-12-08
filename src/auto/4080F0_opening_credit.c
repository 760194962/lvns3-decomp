/* opening_credit @ 0x4080F0 -- OP_NAME.LF2 song credit, dithered out between rows 270 and 300 (masks 0x425E60) */
typedef struct st_4080f0_0 {
    char field_0;
} st_4080f0_0;

extern unsigned int g_425e60[];
extern int g_front_buffer;
extern unsigned short g_43dc78;
extern unsigned short g_43dc7a;
extern unsigned short g_43dc7c;
extern unsigned short g_43dc7e;
extern st_4080f0_0 *g_43dc9c;
extern int g_43dca0;

void opening_credit(int a0)
{
    unsigned int v15;  // d
    int v16;  // esi
    unsigned int v25;  // eax
    unsigned int v26;  // 4140
    unsigned int v27;  // id
    unsigned int v28;  // ac
    void* iter;  // edi
    unsigned int v32;  // ebx
    unsigned int v33;  // edx
    unsigned int v34;  // esi
    unsigned int v17;  // eax
    unsigned int k;  // ecx
    unsigned int v36;  // ecx
    unsigned int v38;  // ebx
    unsigned int v39;  // esi
    unsigned int l;  // ecx
    unsigned int v41;  // ecx
    unsigned int v43;  // ebx
    unsigned int m;  // ecx
    unsigned int v18;  // ecx
    unsigned int v45;  // ecx
    unsigned int i;  // ebx
    unsigned int n;  // ecx
    unsigned int v49;  // ecx
    unsigned int v51;  // 4097
    unsigned int v52;  // id
    unsigned int v53;  // ac
    unsigned int v54;  // 4114
    char *v19;  // eax
    char *node;  // edi
    void* v56;  // esi
    unsigned int j;  // ebx
    unsigned int v58;  // ebx
    unsigned int v59;  // ecx
    void* v60;  // esi
    unsigned int v61;  // ecx
    unsigned int v62;  // ecx
    unsigned int v20;  // cc_op
    unsigned int v21;  // cc_dep1
    unsigned int v22;  // cc_dep2
    unsigned int v23;  // eax
    unsigned int v24;  // edx
    int v1;  // [bp-0x44]
    char *v2;  // [bp-0x40]
    char *v3;  // [bp-0x3c]
    unsigned int v5;  // [bp-0x34]
    unsigned int v6;  // [bp-0x30]
    char *v7;  // [bp-0x2c]
    unsigned int v8;  // [bp-0x28]
    unsigned int v9;  // [bp-0x18]
    char *v10;  // [bp-0x14]
    void* v11;  // [bp-0x10]
    unsigned int v12;  // [bp-0xc]
    unsigned int v13;  // [bp-0x8]
    char v14;  // [bp-0x4]

    v15 = 1;
    v16 = a0;
    if (v16 < 0)
    {
        return;
    }
    else if (v16 <= 300)
    {
        v12 = g_43dc7c;
        v13 = g_43dc7e;
        v11 = mem_lock(g_43dca0);
        v17 = mem_lock(g_front_buffer);
        v18 = g_43dc78;
        v19 = v17 - g_43dc7a * 640 + g_43dc78 + 307624;
        v20 = 6;
        v21 = v16;
        v22 = 270;
        v10 = v19;
        if (v16 > 270)
        {
            v18 = 480;
            v23 = (v16 - 270) * 0x100;
            v19 = (int)(v23 / 480);
            v24 = v23 % 480;
            if (v19 > 0xf)
                v19 = 0xf;
            v20 = 6;
            v21 = v19;
            v22 = g_43dc9c;
            if (v19 > g_43dc9c)
            {
                g_43dc9c = v19;
                v25 = v19 * 16;
                v9 = v25 + (char *)&g_425e60[0];
                v26 = _ccall(3, v25, &g_425e60[0], 0);
                v8 = v26 | 0x202 | v27 * 0x200000 & 0x200000 | v28 * 0x40000 & 0x40000;
                v19 = v9;
                v18 = 480;
                v3 = &v8;
                v2 = &v14;
                iter = v11;
                v32 = v13;
                v33 = v12;
                do
                {
                    v34 = v9 + 4;
                    k = v33 >> 2;
                    if (k)
                    {
                        do
                        {
                            v36 = k;
                            *(int *)iter = *(int *)iter | *(int *)v9;
                            iter += 4;
                            k = v36 - 1;
                        } while (k);
                    }
                    v38 = v32 - 1;
                    if (v32 == 1)
                        break;
                    v39 = v34 + 4;
                    l = v33 >> 2;
                    if (l)
                    {
                        do
                        {
                            v41 = l;
                            *(int *)iter = *(int *)iter | *(int *)v34;
                            iter += 4;
                            l = v41 - 1;
                        } while (l);
                    }
                    v43 = v38 - 1;
                    if (v38 == 1)
                        break;
                    m = v33 >> 2;
                    if (m)
                    {
                        do
                        {
                            v45 = m;
                            *(int *)iter = *(int *)iter | *(int *)v39;
                            iter += 4;
                            m = v45 - 1;
                        } while (m);
                    }
                    i = v43 - 1;
                    if (v43 == 1)
                        break;
                    n = v33 >> 2;
                    if (n)
                    {
                        do
                        {
                            v49 = n;
                            *(int *)iter = *(int *)iter | *(int *)(v39 + 4);
                            iter += 4;
                            n = v49 - 1;
                        } while (n);
                    }
                    v32 = i - 1;
                } while (i != 1);
                v51 = v8;
                v20 = 0;
                v22 = 0;
                v21 = v51 & 2261;
                v15 = (v51 >> 10 & 1 ? 0xffffffff : 1);
                v52 = v51 >> 21 & 1;
                v53 = v51 >> 18 & 1;
            }
        }
        v54 = _ccall(v20, v21, v22, 0);
        v8 = v54 | 0x202 | v15 & 0x400 | v52 * 0x200000 & 0x200000 | v53 * 0x40000 & 0x40000;
        v7 = v19;
        v6 = v18;
        v5 = v24;
        v3 = &v8;
        v2 = &v14;
        v1 = v16;
        node = v10;
        v56 = v11;
        j = v13;
        do
        {
            v58 = j;
            v59 = v12;
            v60 = v56;
            v61 = v59;
            while (1)
            {
                v62 = v61;
                v56 = v60 + 1;
                if ((char)*(char *)v60 < 2)
                {
                    *node = *(char *)v60;
                    node += 1;
                    v61 = v62 - 1;
                    v60 = v56;
                    if (v62 == 1)
                        break;
                }
                else
                {
                    node += 1;
                    v61 = v62 - 1;
                    v60 = v56;
                    if (v62 == 1)
                        break;
                }
            }
            node = &node[-1 * v59] - 640;
            j = v58 - 1;
        } while (j);
        mem_unlock(g_front_buffer);
        mem_unlock(g_43dca0);
        return;
    }
    else
    {
        return;
    }
}
