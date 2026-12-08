/* _XcptFilter @ 0x421DE0 -- MSVC 4.2 CRT (winxfltr.c): dispatches Win32 exceptions via _XcptActTab signal table or UnhandledExceptionFilter */
typedef struct st_421de0_1 {
    unsigned int field_0;
} st_421de0_1;

typedef struct st_421de0_0 {
    unsigned int field_0;
    unsigned int field_4;
    struct st_421de0_1 *field_8;
} st_421de0_0;

extern char g_42e5e0;
extern int g_42e650;
extern unsigned int g_42e654;
extern unsigned int g_42e65c;
extern unsigned int g_42e660;

int _XcptFilter(int a0, unsigned int a1)
{
    st_421de0_0 *v2;  // eax
    unsigned int *v3;  // edx
    unsigned int v4;  // esi
    unsigned int *iter;  // edi
    unsigned int i;  // ecx
    unsigned int v7;  // ecx
    unsigned int v9;  // edi
    unsigned int v10;  // eax
    int v0;  // [bp-0x8]
    int v1;  // [bp-0x4]

    v2 = crt_xcptlookup(a0, v0, v1);
    if (!v2)
        return UnhandledExceptionFilter(a1);
    v3 = v2->field_8;
    if (v3)
    {
        if (v3 == 0x5)
        {
            v2->field_8 = NULL;
            return 1;
        }
        else if (v3 == 0x1)
        {
            return -0x1;
        }
        else
        {
            v4 = g_42e660;
            g_42e660 = a1;
            if (v2->field_4 == 8)
            {
                if ((int)(g_42e654 + g_42e650) > g_42e650)
                {
                    iter = &(&g_42e5e0)[12 * g_42e650];
                    i = g_42e654;
                    do
                    {
                        v7 = i;
                        *iter = 0;
                        iter += 3;
                        i = v7 - 1;
                    } while (i);
                }
                v9 = g_42e65c;
                v10 = v2->field_0;
                if (v10 == 0xc000008e)
                {
                    g_42e65c = 131;
                }
                else if (v10 == 0xc0000090)
                {
                    g_42e65c = 129;
                }
                else if (v10 == 0xc0000091)
                {
                    g_42e65c = 132;
                }
                else if (v10 == 0xc0000093)
                {
                    g_42e65c = 133;
                }
                else if (v10 == 0xc000008d)
                {
                    g_42e65c = 130;
                }
                else if (v10 == 0xc000008f)
                {
                    g_42e65c = 134;
                }
                else if (v10 == 0xc0000092)
                {
                    g_42e65c = 138;
                }
                v3(8, g_42e65c);
                g_42e65c = v9;
            }
            else
            {
                v2->field_8 = NULL;
                v3(v2->field_4);
            }
            g_42e660 = v4;
            return -0x1;
        }
    }
    return UnhandledExceptionFilter(a1);
}
