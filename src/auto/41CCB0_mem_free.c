/* mem_free @ 0x41CCB0 -- remove handle from g_mem_table, GlobalUnlock until 0, and GlobalFree */
extern unsigned short g_mem_count;
extern HGLOBAL g_mem_table[];
extern unsigned int g_430754[];
extern char g_430758;
extern unsigned int g_43076c[];
extern unsigned int g_430770[];
extern char g_430774;

unsigned int mem_free(HGLOBAL a0)
{
    unsigned int v1;  // ecx
    unsigned int i;  // edx
    unsigned int idx;  // edi
    short j;  // bx
    short v5;  // bx
    unsigned int index;  // eax
    unsigned int v0;  // [bp-0x4]

    v1 = 0;
    v0 = 0;
    if ((short)g_mem_count > 0)
    {
        do
        {
            if (g_mem_table[7 * (unsigned short)v1] == a0)
            {
                i = g_mem_count - 1;
                if ((short)v1 < (int)i)
                {
                    do
                    {
                        idx = (short)v1 * 28;
                        *(int *)(idx + (char *)&g_mem_table[0]) = *(int *)(idx + (char *)&g_43076c[0]);
                        *(int *)(idx + (char *)&g_430754[0]) = *(int *)(idx + (char *)&g_430770[0]);
                        j = 0;
                        do
                        {
                            v5 = j + 1;
                            (&g_430758)[idx + j] = (&g_430774)[idx + j];
                            j = v5;
                        } while (j < 16);
                        *(unsigned short *)&v1 = (unsigned short)v1 + 1;
                    } while ((short)v1 < (int)i);
                }
                index = (short)v1 * 28;
                *(unsigned int *)(index + (char *)&g_mem_table[0]) = 0;
                *(unsigned int *)(index + (char *)&g_430754[0]) = 0;
                g_mem_count = g_mem_count - 1;
                memset(&(&g_430758)[index], 32, 16);
                break;
            }
            *(unsigned short *)&v1 = (unsigned short)v1 + 1;
        } while ((short)g_mem_count > (short)v1);
    }
    do
    { } while (GlobalUnlock(a0));
    if (GlobalFree(a0))
        return v0;
    v0 = 1;
    return v0;
}
