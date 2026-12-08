/* image_shrink @ 0x41EE10 -- nearest-neighbor downscale 640x480 into top-left w x h */
int image_shrink(char *a0, char *a1, unsigned int a2, unsigned int a3)
{
    unsigned int v12;  // ebx
    unsigned int v13;  // esi
    unsigned int v22;  // edx
    unsigned int i;  // ecx
    unsigned int v24;  // edx
    unsigned int v25;  // ecx
    unsigned int v26;  // ecx
    unsigned int v27;  // edx
    unsigned int v28;  // eax
    unsigned int v14;  // edi
    unsigned int v15;  // id
    unsigned int v16;  // ac
    char *iter;  // esi
    char *node;  // edi
    unsigned int v19;  // ebx
    unsigned int v20;  // edx
    unsigned int v21;  // ecx
    char *v0;  // [bp-0x3c]
    char *v1;  // [bp-0x38]
    unsigned int v2;  // [bp-0x34]
    unsigned int v3;  // [bp-0x30]
    char *v4;  // [bp-0x2c]
    char *v5;  // [bp-0x28]
    unsigned int v6;  // [bp-0x24]
    unsigned int v7;  // [bp-0x14]
    unsigned int v8;  // [bp-0x10]
    unsigned int v9;  // [bp-0xc]
    unsigned int v10;  // [bp-0x8]
    char v11;  // [bp-0x4]

    v10 = v12;
    v9 = v13;
    v8 = v14;
    v7 = __readeflags() & 2261 | 0x202 | v15 * 0x200000 & 0x200000 | v16 * 0x40000 & 0x40000;
    v6 = v12;
    v5 = &v7;
    v4 = &v11;
    v3 = v13;
    v2 = v14;
    iter = a1;
    node = a0;
    v19 = a3;
    v20 = 480;
    v21 = 480;
    do
    {
        v22 = v20 - v19;
        i = v21;
        if (v20 <= v19)
        {
            v1 = iter;
            v0 = node;
            i = v21;
            v22 += 480;
            v24 = 640;
            v25 = 640;
            while (1)
            {
                v26 = v25;
                v27 = v24 - a2;
                if (v24 <= a2)
                {
                    v24 = v27 + 640;
                    *node = *iter;
                    node += 1;
                    iter += 1;
                    v25 = v26 - 1;
                    if (v26 == 1)
                        break;
                }
                else
                {
                    iter += 1;
                    v25 = v26 - 1;
                    v24 = v27;
                    if (v26 == 1)
                        break;
                }
            }
            node = v0 - 640;
            iter = v1;
        }
        v20 = v22;
        iter -= 640;
        v21 = i - 1;
    } while (i != 1);
    return v28;
}
