/* _ioinit @ 0x4227A0 -- MSVC 4.2 CRT (ioinit.c): allocate __pioinfo, inherit startup handles, init stdin/stdout/stderr */
typedef struct st_4227a0_1 {
    HANDLE field_0;
    char field_4;
} st_4227a0_1;

typedef struct STARTUPINFOA {
    unsigned int cb;
    PSTR lpReserved;
    PSTR lpDesktop;
    PSTR lpTitle;
    unsigned int dwX;
    unsigned int dwY;
    unsigned int dwXSize;
    unsigned int dwYSize;
    unsigned int dwXCountChars;
    unsigned int dwYCountChars;
    unsigned int dwFillAttribute;
    enum STARTUPINFOW_FLAGS dwFlags;
    unsigned short wShowWindow;
    unsigned short cbReserved2;
    Byte *lpReserved2;
    HANDLE hStdInput;
    HANDLE hStdOutput;
    HANDLE hStdError;
} STARTUPINFOA;

typedef struct st_4227a0_0 {
    char padding_0[248];
    unsigned int field_f8;
    char padding_fc[1];
    char field_fd;
    char padding_fe[2];
    char field_100;
    char padding_101[3];
    char field_104;
} st_4227a0_0;

extern st_4227a0_0 *g_43fdc0;
extern void* g_43fdc4;
extern unsigned int g_43fec0;

void _ioinit(void)
{
    void* iter;  // esi
    unsigned int j;  // esi
    enum STD_HANDLE v16;  // eax
    HANDLE v17;  // ebp
    enum FILE_TYPE v18;  // eax
    unsigned int v19;  // eax
    char *v8;  // edi
    HANDLE *v9;  // ebx
    void* *iter1;  // ebp
    void* node;  // eax
    unsigned int v12;  // ebp
    st_4227a0_1 *v13;  // ecx
    int v14;  // esi
    st_4227a0_1 *v15;  // edi
    int v0;  // [bp-0x54]
    int v1;  // [bp-0x50]
    int v2;  // [bp-0x4c]
    int v3;  // [bp-0x48]
    STARTUPINFOA v4;  // [bp-0x44]

    iter = malloc(0x100, v0, v1, v2, v3);
    if (!iter)
        _amsg_exit(27);
    g_43fdc0 = iter;
    g_43fec0 = 32;
    if (iter + 0x100 > iter)
    {
        do
        {
            *(char *)&iter[4] = 0;
            iter += 8;
            *(unsigned int *)((char *)iter - 8) = 0xffffffff;
            *((char *)iter - 3) = 10;
        } while (&g_43fdc0->field_100 > iter);
    }
    GetStartupInfoA(&v4);
    if (v4.cbReserved2 && v4.lpReserved2)
    {
        j = *(int *)v4.lpReserved2;
        v8 = v4.lpReserved2 + 4;
        v9 = &v8[j];
        if ((int)j >= 0x800)
            j = 0x800;
        if ((int)g_43fec0 < (int)j)
        {
            iter1 = &g_43fdc4;
            do
            {
                node = malloc(0x100);
                if (!node)
                {
                    j = g_43fec0;
                    break;
                }
                *iter1 = node;
                g_43fec0 = g_43fec0 + 32;
                if (node + 0x100 > node)
                {
                    do
                    {
                        *(char *)&node[4] = 0;
                        node += 8;
                        *(unsigned int *)((char *)node - 8) = 0xffffffff;
                        *((char *)node - 3) = 10;
                    } while (*iter1 + 0x100 > node);
                }
                iter1 += 1;
            } while ((int)g_43fec0 < (int)j);
        }
        v12 = 0;
        if ((int)j > FILE_TYPE_UNKNOWN)
        {
            do
            {
                if (*v9 != 0xffffffff && *v8 & 1 && (*v8 & 8 || GetFileType(*v9)))
                {
                    v13 = *(int *)(((int)(v12 & 0xffffffe7) >> 3) + (char *)&g_43fdc0) + (v12 & 31) * 8;
                    v13->field_0 = *v9;
                    v13->field_4 = *v8;
                }
                v12 += 1;
                v8 += 1;
                v9 += 1;
            } while ((int)v12 < (int)j);
        }
    }
    v14 = 0;
    do
    {
        v15 = &g_43fdc0->padding_0[8 * v14];
        if (v15->field_0 == 0xffffffff)
        {
            v16 = STD_INPUT_HANDLE;
            v15->field_4 = 129;
            if (v14)
                v16 = (enum STD_HANDLE)(0xfffffff4 + ((unsigned int)(v14 - 1) < 1));
            v17 = GetStdHandle(v16);
            if (v17 != 0xffffffff && !(v18 = GetFileType(v17), !v18))
            {
                v19 = (unsigned int)(v18 & 0xff);
                v15->field_0 = v17;
                if (v19 == 2)
                {
                    v15->field_4 = v15->field_4 | 64;
                }
                else if (v19 == 3)
                {
                    v15->field_4 = v15->field_4 | 8;
                }
            }
            else
            {
                v15->field_4 = v15->field_4 | 64;
            }
        }
        else
        {
            v15->field_4 = v15->field_4 | 128;
        }
        v14 += 1;
    } while (v14 < 3);
    SetHandleCount(g_43fec0);
    return;
}
