/* sub_41cb60 @ 0x41CB60 */
extern unsigned short g_43074e;
extern unsigned int g_430750[];
extern unsigned int g_430754[];
extern char g_430758;
extern char g_430768[];

unsigned int sub_41cb60(void)
{
    unsigned int v1;  // esi
    unsigned int v2;  // esi
    unsigned int idx;  // eax

    v1 = 0;
    g_43074e = 0;
    do
    {
        v2 = _INSERT(v1, 0, (unsigned short)v1 + 1);
        idx = (short)v1 * 28;
        *(unsigned int *)(idx + (char *)&g_430750[0]) = 0;
        *(unsigned int *)(idx + (char *)&g_430754[0]) = 0;
        memset(&(&g_430758)[idx], 32, 16);
        g_430768[idx] = 0;
        v1 = v2;
    } while ((short)v1 < 0x100);
    return 1;
}
