/* blood_splat @ 0x408550 -- draw 1-bpp splatter mask (0x426008/0x426728/0x426CD8) */
extern char g_426008;
extern char g_426728;
extern char g_426cd8;
extern int g_dirty_rect;

void blood_splat(unsigned int a0, unsigned int a1, unsigned int a2, unsigned int idx)
{
    int v22;  // edx
    int v23;  // eax
    unsigned int v32;  // ecx
    int node;  // ebx
    char *iter;  // edi
    unsigned int i;  // ecx
    int v36;  // edx
    int j;  // ecx
    char *v38;  // esi
    unsigned int v39;  // ecx
    unsigned int v40;  // ecx
    unsigned int v24;  // ecx
    unsigned int v25;  // 4223
    unsigned int v26;  // id
    unsigned int v27;  // ac
    unsigned int v28;  // ebx
    unsigned int v29;  // esi
    unsigned int v30;  // edi
    char *v31;  // esi
    int v0;  // [bp-0x68]
    unsigned int v1;  // [bp-0x60]
    unsigned int v2;  // [bp-0x5c]
    char *v3;  // [bp-0x58]
    char *v4;  // [bp-0x54]
    unsigned int v5;  // [bp-0x50]
    int v6;  // [bp-0x4c]
    char *v7;  // [bp-0x48]
    int v8;  // [bp-0x44]
    unsigned int v9;  // [bp-0x40]
    unsigned int v10;  // [bp-0x30]
    unsigned int v11;  // [bp-0x2c]
    unsigned int v12;  // [bp-0x28]
    unsigned int v13;  // [bp-0x24]
    unsigned int v14;  // [bp-0x20]
    unsigned int v15;  // [bp-0x1c]
    int v16;  // [bp-0x18]
    char *v17;  // [bp-0x14]
    char *v18;  // [bp-0x10]
    unsigned int v19;  // [bp-0xc]
    unsigned int v20;  // [bp-0x8]
    char v21;  // [bp-0x4]

    v10 = 152;
    v14 = 128;
    v15 = 128;
    v11 = 96;
    v12 = 104;
    v13 = 112;
    v19 = (&v10)[2 * idx];
    v20 = (&v11)[2 * idx];
    v16 = (int)(v19 + ((int)(v19) >> 31 & 7)) >> 3;
    if (!idx)
    {
        v17 = &g_426008;
    }
    else if (idx == 1)
    {
        v17 = &g_426728;
    }
    else if (idx == 2)
    {
        v17 = &g_426cd8;
    }
    a0 -= (int)v19 / 2;
    v22 = (int)(v20) >> 31;
    v23 = (int)(v20 - v22) >> 1;
    a1 -= v23;
    v24 = a1 * 640 + a2;
    v18 = v24 + a0;
    v25 = _ccall(3, v24, a0, 0);
    v9 = v25 | 0x202 | v26 * 0x200000 & 0x200000 | v27 * 0x40000 & 0x40000;
    v8 = v23;
    v7 = v18;
    v6 = v22;
    v5 = v28;
    v4 = &v9;
    v3 = &v21;
    v2 = v29;
    v1 = v30;
    v31 = v17;
    v32 = v20;
    node = a1;
    iter = v18;
    do
    {
        if (node >= 480)
            break;
        if (node < 0)
        {
            v31 = &v31[v16];
            i = v32;
        }
        else
        {
            v36 = a0;
            i = v32;
            j = v16;
            do
            {
                if (v36 >= 640)
                {
                    v38 = &v31[j];
                    break;
                }
                v38 = v31 + 1;
                v0 = j;
                v39 = _INSERT(*v31 * 0x100, 0, 0xff);
                do
                {
                    if (v36 >= 640)
                        break;
                    if (v36 >= 0 && *(char *)((void*)&v39 + 1) & 128)
                        *iter = 0;
                    iter += 1;
                    v36 += 1;
                    v40 = v39 * 2;
                    v39 = _INSERT(v40, 0, v40);
                } while ((char)v40);
                j = v0 - 1;
                v31 = v38;
            } while (j);
            v31 = v38;
        }
        iter = v18 + 640;
        v18 = iter;
        node += 1;
        v32 = i - 1;
    } while (i != 1);
    rect_expand(&g_dirty_rect, a0, 480 - v20 - a1, a0 + v19, 480 - a1);
    return;
}
