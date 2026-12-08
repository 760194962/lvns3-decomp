/* wave_blit_line_h @ 0x401ED0 -- copy 640-px scanline with signed horizontal shift a2 preserving bit 7 text mask (called by msg_show) */
int wave_blit_line_h(void* a0, void* a1, unsigned int a2)
{
    unsigned int v12;  // ebx
    unsigned int v13;  // esi
    void* v22;  // esi
    unsigned int i;  // ecx
    unsigned int v24;  // 4119
    void* v25;  // esi
    unsigned int v26;  // ecx
    void* v27;  // esi
    unsigned int v29;  // eax
    unsigned int v30;  // ecx
    void* v31;  // esi
    unsigned int v14;  // edi
    unsigned int v32;  // ecx
    unsigned int v33;  // 4125
    void* v34;  // esi
    unsigned int l;  // ecx
    unsigned int v36;  // 4119
    void* v37;  // esi
    unsigned int v38;  // ecx
    void* v39;  // esi
    unsigned int v41;  // ecx
    unsigned int v15;  // id
    unsigned int v42;  // 4121
    unsigned int m;  // ecx
    unsigned int v44;  // 4119
    unsigned int v45;  // ecx
    unsigned int v47;  // eax
    unsigned int v48;  // ecx
    unsigned int v49;  // ecx
    unsigned int v50;  // 4131
    unsigned int j;  // ecx
    unsigned int v16;  // ac
    unsigned int v52;  // 4119
    unsigned int v53;  // ecx
    unsigned int v55;  // ecx
    unsigned int v56;  // ecx
    unsigned int v57;  // 4121
    void* v58;  // esi
    unsigned int k;  // ecx
    unsigned int v60;  // 4119
    void* v61;  // esi
    unsigned int v17;  // ecx
    unsigned int v62;  // ecx
    void* v63;  // esi
    unsigned int v65;  // eax
    unsigned int v18;  // edx
    void* iter;  // edi
    void* v20;  // esi
    unsigned int v21;  // 4119
    unsigned int v0;  // [bp-0x34]
    unsigned int v1;  // [bp-0x30]
    char *v2;  // [bp-0x2c]
    char *v3;  // [bp-0x28]
    unsigned int v4;  // [bp-0x24]
    unsigned int v5;  // [bp-0x20]
    unsigned int v6;  // [bp-0x1c]
    unsigned int v7;  // [bp-0x14]
    unsigned int v8;  // [bp-0x10]
    unsigned int v9;  // [bp-0xc]
    unsigned int v10;  // [bp-0x8]
    char v11;  // [bp-0x4]

    v10 = v12;
    v9 = v13;
    v8 = v14;
    v7 = __readeflags() & 2261 | 0x202 | v15 * 0x200000 & 0x200000 | v16 * 0x40000 & 0x40000;
    v6 = v17;
    v5 = v18;
    v4 = v12;
    v3 = &v7;
    v2 = &v11;
    v1 = v13;
    v0 = v14;
    iter = a0;
    v20 = a1;
    if ((int)a2 < 0)
    {
        v48 = -a2;
        v49 = v48 >> 1;
        v50 = _ccall(2, 27, v48 >> 1, v48, 0);
        if (v50 & 1)
        {
            *(char *)iter = *(char *)iter & 128;
            iter += 1;
        }
        j = v49 >> 1;
        v52 = _ccall(2, 27, v49 >> 1, v49, 0);
        if (v52 & 1)
        {
            *(unsigned short *)iter = *(short *)iter & 0x8080;
            iter += 2;
        }
        if (j)
        {
            do
            {
                v53 = j;
                *(unsigned int *)iter = *(int *)iter & 0x80808080;
                iter += 4;
                j = v53 - 1;
            } while (j);
        }
        v55 = 640 - v48;
        v56 = v55 >> 1;
        v57 = _ccall(2, 27, v55 >> 1, v55, 0);
        if (v57 & 1)
        {
            *(char *)iter = *(char *)iter & 128;
            v58 = v20 + 1;
            *(char *)iter = *(char *)iter | *(char *)v20;
            iter += 1;
            v20 = v58;
        }
        k = v56 >> 1;
        v60 = _ccall(2, 27, v56 >> 1, v56, 0);
        if (v60 & 1)
        {
            *(unsigned short *)iter = *(short *)iter & 0x8080;
            v61 = v20 + 2;
            *(short *)iter = *(short *)iter | *(short *)v20;
            iter += 2;
            v20 = v61;
        }
        if (!k)
            return v65;
        do
        {
            v62 = k;
            *(unsigned int *)iter = *(int *)iter & 0x80808080;
            v63 = v20 + 4;
            *(int *)iter = *(int *)iter | *(int *)v20;
            iter += 4;
            v20 = v63;
            k = v62 - 1;
        } while (k);
        return v65;
    }
    else if ((int)a2 <= 0)
    {
        v21 = _ccall(2, 27, 320, 640, 0);
        if (v21 & 1)
        {
            *(char *)iter = *(char *)iter & 128;
            v22 = v20 + 1;
            *(char *)iter = *(char *)iter | *(char *)v20;
            iter += 1;
            v20 = v22;
        }
        i = 160;
        v24 = _ccall(2, 27, 160, 320, 0);
        if (v24 & 1)
        {
            *(unsigned short *)iter = *(short *)iter & 0x8080;
            v25 = v20 + 2;
            *(short *)iter = *(short *)iter | *(short *)v20;
            iter += 2;
            v20 = v25;
        }
        do
        {
            v26 = i;
            *(unsigned int *)iter = *(int *)iter & 0x80808080;
            v27 = v20 + 4;
            *(int *)iter = *(int *)iter | *(int *)v20;
            iter += 4;
            v20 = v27;
            i = v26 - 1;
        } while (i);
        return v29;
    }
    else
    {
        v30 = 640 - a2;
        v31 = v20 + a2;
        v32 = v30 >> 1;
        v33 = _ccall(2, 27, v30 >> 1, v30, 0);
        if (v33 & 1)
        {
            *(char *)iter = *(char *)iter & 128;
            v34 = v31 + 1;
            *(char *)iter = *(char *)iter | *(char *)v31;
            iter += 1;
            v31 = v34;
        }
        l = v32 >> 1;
        v36 = _ccall(2, 27, v32 >> 1, v32, 0);
        if (v36 & 1)
        {
            *(unsigned short *)iter = *(short *)iter & 0x8080;
            v37 = v31 + 2;
            *(short *)iter = *(short *)iter | *(short *)v31;
            iter += 2;
            v31 = v37;
        }
        if (l)
        {
            do
            {
                v38 = l;
                *(unsigned int *)iter = *(int *)iter & 0x80808080;
                v39 = v31 + 4;
                *(int *)iter = *(int *)iter | *(int *)v31;
                iter += 4;
                v31 = v39;
                l = v38 - 1;
            } while (l);
        }
        v41 = a2 >> 1;
        v42 = _ccall(2, 27, a2 >> 1, a2, 0);
        if (v42 & 1)
        {
            *(char *)iter = *(char *)iter & 128;
            iter += 1;
        }
        m = v41 >> 1;
        v44 = _ccall(2, 27, v41 >> 1, v41, 0);
        if (v44 & 1)
        {
            *(unsigned short *)iter = *(short *)iter & 0x8080;
            iter += 2;
        }
        if (!m)
            return v47;
        do
        {
            v45 = m;
            *(unsigned int *)iter = *(int *)iter & 0x80808080;
            iter += 4;
            m = v45 - 1;
        } while (m);
        return v47;
    }
}
