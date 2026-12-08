/* sub_41cbc0 @ 0x41CBC0 */
extern int g_42a324;
extern int g_42a334;
extern short g_43074e;
extern unsigned int g_430750[];
extern unsigned int g_430754[];
extern char g_430758;

HGLOBAL sub_41cbc0(unsigned int a0)
{
    HGLOBAL v2;  // eax
    unsigned int idx;  // edx
    unsigned int v4;  // ecx
    unsigned int v5;  // edi
    short v6;  // si
    unsigned int v7;  // ebp
    Byte v0[80];  // [bp-0x50]
    char *v1;  // [bp+0x8]

    if (g_43074e >= 0x100)
    {
        sub_41dd20(v0, &g_42a334);
        sub_403530(v0);
        return NULL;
    }
    v2 = GlobalAlloc(8194, a0);
    if (!v2)
    {
        sub_41dd20(v0, &g_42a324);
        sub_403530(v0);
        return NULL;
    }
    idx = g_43074e * 7;
    v4 = 1;
    g_430750[idx] = v2;
    v5 = idx * 4;
    *(unsigned int *)(v5 + (char *)&g_430754[0]) = a0;
    v6 = 0;
    do
    {
        if (v4 == 1 && !(v7 = v6, !v1[v7]))
        {
            (&g_430758)[v5 + v7] = v1[v7];
        }
        else
        {
            (&g_430758)[v5 + v6] = 32;
            v4 = 0;
        }
        v6 += 1;
    } while (v6 < 16);
    g_43074e = g_43074e + 1;
    return v2;
}
