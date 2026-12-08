/* _setmbcp @ 0x4224D0 -- MSVC 4.2 CRT (mbctype.c): set multibyte code page table _mbctype from built-in CJK tables or GetCPInfo */
typedef struct CPINFO {
    unsigned int MaxCharSize;
    Byte DefaultChar[2];
    Byte LeadByte[12];
} CPINFO;

extern void g_42e670;
extern char g_42e671;
extern unsigned int g_42e774;
extern unsigned int g_42e778;
extern unsigned int g_42e780;
extern unsigned int g_42e784;
extern unsigned int g_42e788;
extern unsigned int g_42e78c;
extern char g_42e790;
extern unsigned int g_42e798;
extern unsigned int g_42e79c[];
extern char g_42e7a8[];
extern unsigned int g_42e888;

unsigned int _setmbcp(int a0)
{
    unsigned int v6;  // ebp
    unsigned int *v7;  // eax
    unsigned int v16;  // ecx
    char *v17;  // esi
    unsigned int iter;  // edx
    unsigned int idx;  // eax
    unsigned int v20;  // ebx
    unsigned int v21;  // ecx
    unsigned int v22;  // ecx
    void* iter1;  // edi
    unsigned int v9;  // ecx
    char *v10;  // esi
    unsigned int iter2;  // ecx
    unsigned int j;  // eax
    unsigned int v13;  // eax
    void* node;  // edi
    unsigned int v15;  // eax
    int v0;  // [bp-0x28]
    int v1;  // [bp-0x24]
    int v2;  // [bp-0x20]
    int v3;  // [bp-0x1c]
    unsigned int v4;  // [bp-0x18]
    CPINFO v5;  // [bp-0x14]

    v6 = crt_getSystemCP(a0, v0, v1, v2, v3);
    if (v6 == g_42e774)
    {
        return 0;
    }
    else if (!v6)
    {
        crt_setSBCS();
        return 0;
    }
    else
    {
        v4 = 0;
        v7 = &g_42e798;
        do
        {
            if (*v7 == v6)
            {
                node = &g_42e670;
                v15 = 0;
                for (v16 = 64; v16; node += 4)
                {
                    v16 -= 1;
                    *(unsigned int *)node = 0;
                }
                *(char *)node = 0;
                do
                {
                    v17 = &g_42e7a8[48 * v4 + 8 * v15];
                    if (*v17)
                    {
                        do
                        {
                            if (!v17[1])
                                break;
                            iter = *v17;
                            if (v17[1] >= iter)
                            {
                                do
                                {
                                    (&g_42e671)[iter] = (&g_42e671)[iter] | (&g_42e790)[v15];
                                    iter += 1;
                                } while (v17[1] >= iter);
                            }
                            v17 += 2;
                        } while (*v17);
                    }
                    v15 += 1;
                } while (v15 < 4);
                g_42e774 = v6;
                g_42e778 = crt_CPtoLCID(v6);
                idx = v4 * 16;
                v20 = *(int *)(3 * idx + 4384672);
                v21 = 3 * idx + (char *)&g_42e79c[0];
                v22 = *(int *)(v21 + 8);
                g_42e780 = *(int *)v21;
                g_42e784 = v20;
                g_42e788 = v22;
                return 0;
            }
            v7 += 12;
            v4 += 1;
        } while (v7 < &g_42e888);
        if (GetCPInfo(v6, &v5) == 1)
        {
            iter1 = &g_42e670;
            for (v9 = 64; v9; iter1 += 4)
            {
                v9 -= 1;
                *(unsigned int *)iter1 = 0;
            }
            *(char *)iter1 = 0;
            if (v5.MaxCharSize > 1)
            {
                v10 = &v5.LeadByte[0];
                if (*&v5.LeadByte[0])
                {
                    do
                    {
                        if (!v10[1])
                            break;
                        iter2 = *v10;
                        if (v10[1] >= iter2)
                        {
                            do
                            {
                                (&g_42e671)[iter2] = (&g_42e671)[iter2] | 4;
                                iter2 += 1;
                            } while (v10[1] >= iter2);
                        }
                        v10 += 2;
                    } while (*v10);
                }
                j = 1;
                do
                {
                    (&g_42e671)[j] = (&g_42e671)[j] | 8;
                    j += 1;
                } while (j < 0xff);
                g_42e774 = v6;
                v13 = crt_CPtoLCID(v6);
            }
            else
            {
                v13 = 0;
                g_42e774 = 0;
            }
            g_42e778 = v13;
            g_42e780 = 0;
            g_42e784 = 0;
            g_42e788 = 0;
            return 0;
        }
        else if (g_42e78c)
        {
            crt_setSBCS();
            return 0;
        }
        else
        {
            return 0xffffffff;
        }
    }
}
