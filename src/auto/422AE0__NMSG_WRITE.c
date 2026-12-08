/* _NMSG_WRITE @ 0x422AE0 -- MSVC 4.2 CRT (crt0msg.c): look up runtime error in rterrs[] and display via __crtMessageBoxA or stderr */
typedef struct st_422ae0_1 {
    char padding_0[16];
    HANDLE field_10;
} st_422ae0_1;

typedef struct OVERLAPPED {
    UIntPtr Internal;
    UIntPtr InternalHigh;
    union {
        struct {
            unsigned int Offset;
            unsigned int OffsetHigh;
        } Anonymous;
        void* Pointer;
    } Anonymous;
    HANDLE hEvent;
} OVERLAPPED;

typedef struct st_422ae0_0 {
    char field_0;
} st_422ae0_0;

extern unsigned int g_42e5bc;
extern unsigned int g_42e5c0;
extern unsigned int g_42e898[];
extern struct st_422ae0_0 *g_42e89c[];
extern unsigned int g_42e928;
extern st_422ae0_1 *g_43fdc0;

unsigned int * _NMSG_WRITE(unsigned int a0)
{
    unsigned int v6;  // ecx
    unsigned int *v7;  // eax
    char *v16;  // edi
    unsigned int v17;  // ecx
    char *v18;  // edi
    void* j;  // esi
    void* iter;  // edi
    unsigned int v21;  // ecx
    unsigned int v22;  // ecx
    char *v23;  // edi
    unsigned int v24;  // ecx
    void* iter1;  // edi
    unsigned int idx;  // ebx
    unsigned int v26;  // edx
    unsigned int v27;  // ecx
    void* v28;  // edi
    void* v29;  // edi
    void* node;  // edi
    unsigned int v31;  // ecx
    unsigned int v32;  // ecx
    char *v33;  // edi
    unsigned int v34;  // ecx
    char *v35;  // edi
    void* i;  // esi
    unsigned int v36;  // ecx
    void* iter2;  // edi
    unsigned int v38;  // edx
    unsigned int v39;  // ecx
    void* v40;  // edi
    void* v41;  // edi
    void* v42;  // edi
    unsigned int v43;  // ecx
    unsigned int v44;  // ecx
    char *v45;  // edi
    void* v10;  // edi
    unsigned int v46;  // ecx
    char *v47;  // edi
    unsigned int v48;  // ecx
    void* m;  // edi
    unsigned int v50;  // edx
    void* v51;  // edi
    unsigned int v52;  // ecx
    void* v53;  // edi
    void* v54;  // edi
    unsigned int v55;  // ecx
    unsigned int v11;  // ecx
    unsigned int v56;  // ecx
    HANDLE v57;  // esi
    char *v58;  // edx
    unsigned int v59;  // ecx
    char *v60;  // edi
    char *v12;  // ebp
    char *v13;  // edi
    unsigned int v14;  // ecx
    char *v15;  // edi
    unsigned int v0;  // [bp-0x1c0]
    unsigned int v1;  // [bp-0x1bc]
    unsigned int v2;  // [bp-0x1a8]
    char v3;  // [bp-0x1a4]
    char v4;  // [bp-0x140]
    uint24_t v5;  // [bp-0x104]

    v6 = 0;
    v7 = &g_42e898[0];
    do
    {
        if (*v7 == a0)
            break;
        v7 += 2;
        v6 += 1;
    } while (v7 < &g_42e928);
    idx = v6 * 8;
    if (g_42e898[2 * v6] != a0)
        return v7;
    if (g_42e5bc != 1 && (g_42e5bc || g_42e5c0 != 1))
    {
        if (a0 != 252)
        {
            if (!GetModuleFileNameA(NULL, &v5, 260))
            {
                i = "<program name unknown>";
                v10 = &v5;
                for (v11 = 5; v11; i += 4)
                {
                    v11 -= 1;
                    *(int *)v10 = *(int *)i;
                    v10 += 4;
                }
                *(short *)v10 = *(short *)i;
                *(char *)&v10[2] = (char)i[2];
            }
            v12 = &v5;
            v13 = &v5;
            v14 = 0xffffffff;
            do
            {
                v15 = v13;
                if (!v14)
                    break;
                v14 -= 1;
                v13 = v15 + 1;
            } while (*v15);
            if (~v14 > 60)
            {
                v16 = &v5;
                v17 = 0xffffffff;
                v1 = 3;
                do
                {
                    v18 = v16;
                    if (!v17)
                        break;
                    v17 -= 1;
                    v16 = v18 + 1;
                } while (*v18);
                v12 = &(&v4)[~v17];
                strncpy(v12, "...");
            }
            j = "Runtime Error!\n\nProgram: ";
            iter = &v3;
            for (v21 = 6; v21; j += 4)
            {
                v21 -= 1;
                *(int *)iter = *(int *)j;
                iter += 4;
            }
            *(short *)iter = *(short *)j;
            v22 = 0xffffffff;
            do
            {
                v23 = v12;
                if (!v22)
                    break;
                v22 -= 1;
                v12 = v23 + 1;
            } while (*v23);
            v24 = ~v22;
            iter1 = &v12[-1 * v24];
            v26 = v24;
            v27 = 0xffffffff;
            v28 = &v3;
            do
            {
                v29 = v28;
                if (!v27)
                    break;
                v27 -= 1;
                v28 = v29 + 1;
            } while (*(char *)v29);
            node = v28 - 1;
            for (v31 = v26 >> 2; v31; iter1 += 4)
            {
                v31 -= 1;
                *(int *)node = *(int *)iter1;
                node += 4;
            }
            for (v32 = v26 & 3; v32; iter1 += 1)
            {
                v32 -= 1;
                *(char *)node = *(char *)iter1;
                node += 1;
            }
            v33 = "\n\n";
            v34 = 0xffffffff;
            do
            {
                v35 = v33;
                if (!v34)
                    break;
                v34 -= 1;
                v33 = v35 + 1;
            } while (*v35);
            v36 = ~v34;
            iter2 = &v33[-1 * v36];
            v38 = v36;
            v39 = 0xffffffff;
            v40 = &v3;
            do
            {
                v41 = v40;
                if (!v39)
                    break;
                v39 -= 1;
                v40 = v41 + 1;
            } while (*(char *)v41);
            v42 = v40 - 1;
            for (v43 = v38 >> 2; v43; iter2 += 4)
            {
                v43 -= 1;
                *(int *)v42 = *(int *)iter2;
                v42 += 4;
            }
            for (v44 = v38 & 3; v44; iter2 += 1)
            {
                v44 -= 1;
                *(char *)v42 = *(char *)iter2;
                v42 += 1;
            }
            v45 = *(int *)(idx + (char *)&g_42e89c[0]);
            v46 = 0xffffffff;
            do
            {
                v47 = v45;
                if (!v46)
                    break;
                v46 -= 1;
                v45 = v47 + 1;
            } while (*v47);
            v48 = ~v46;
            m = &v45[-1 * v48];
            v50 = v48;
            v51 = &v3;
            v52 = 0xffffffff;
            do
            {
                v53 = v51;
                if (!v52)
                    break;
                v52 -= 1;
                v51 = v53 + 1;
            } while (*(char *)v53);
            v54 = v51 - 1;
            for (v55 = v50 >> 2; v55; m += 4)
            {
                v55 -= 1;
                *(int *)v54 = *(int *)m;
                v54 += 4;
            }
            v1 = 73744;
            v56 = v50 & 3;
            for (v0 = "Microsoft Visual C++ Runtime Library"; v56; m += 1)
            {
                v56 -= 1;
                *(char *)v54 = *(char *)m;
                v54 += 1;
            }
            return __crtMessageBoxA(&v3);
        }
        else
        {
            return v7;
        }
    }
    if (!g_43fdc0 || (v57 = g_43fdc0->field_10, g_43fdc0->field_10 == 0xffffffff))
        v57 = GetStdHandle(STD_ERROR_HANDLE);
    v58 = *(int *)(idx + (char *)&g_42e89c[0]);
    v59 = 0xffffffff;
    do
    {
        v60 = v58;
        if (!v59)
            break;
        v59 -= 1;
        v58 = v60 + 1;
    } while (*v60);
    return WriteFile(v57, *(int *)(idx + (char *)&g_42e89c[0]), ~v59 - 1, &v2, NULL);
}
