/* sub_41ce70 @ 0x41CE70 */
extern unsigned short g_43074e;
extern HGLOBAL g_430750[];
extern unsigned int g_430754[];
extern char g_430758;

unsigned int sub_41ce70(void)
{
    unsigned int v1;  // edi
    unsigned int v2;  // edi
    unsigned int v3;  // eax
    unsigned int idx;  // ebp

    v1 = 0;
    if ((short)g_43074e <= 0)
        return 1;
    do
    {
        v2 = _INSERT(v1, 0, (unsigned short)v1 + 1);
        v3 = (short)v1 * 7;
        idx = v3 * 4;
        sub_41ccb0(g_430750[v3]);
        *(unsigned int *)(idx + (char *)&g_430750[0]) = 0;
        *(unsigned int *)(idx + (char *)&g_430754[0]) = 0;
        memset(&(&g_430758)[idx], 32, 16);
        v1 = v2;
    } while ((unsigned short)v1 < g_43074e);
    return 1;
}
