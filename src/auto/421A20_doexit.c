/* doexit @ 0x421A20 -- MSVC 4.2 CRT exit handler: runs onexit/atexit table, __xp/__xt terminators, and ExitProcess */
typedef struct st_421a20_0 {
    unsigned int field_0;
} st_421a20_0;

typedef struct st_421a20_1 {
    struct st_421a20_0 *field_0;
} st_421a20_1;

extern int g_425010;
extern int g_425014;
extern int g_425018;
extern int g_42501c;
extern char g_42e59c;
extern unsigned int g_42e5a0;
extern unsigned int g_42e5a4;
extern void* g_43fec8;
extern st_421a20_1 *g_43fecc;

void doexit(unsigned int a0, unsigned int a1, unsigned int a2)
{
    st_421a20_0 **v1;  // edi

    if (g_42e5a4 == 1)
        TerminateProcess(GetCurrentProcess(), a0);
    g_42e5a0 = 1;
    g_42e59c = a2;
    if (!a1)
    {
        if (g_43fecc)
        {
            v1 = g_43fec8 - 4;
            if (v1 >= g_43fecc)
            {
                do
                {
                    if (*v1)
                        (*v1)();
                    v1 = (char *)v1 - 4;
                } while (v1 >= g_43fecc);
            }
        }
        _initterm(&g_425010, &g_425014);
    }
    _initterm(&g_425018, &g_42501c);
    if (a2)
        return;
    g_42e5a4 = 1;
    ExitProcess(a0); /* do not return */
}
