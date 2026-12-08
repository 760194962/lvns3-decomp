/* sub_416570 @ 0x416570 */
extern char g_434d30;
extern unsigned short g_43b652;
extern unsigned short g_43b668;
extern unsigned short g_43ca08;

unsigned int sub_416570(void)
{
    unsigned short i;  // cx
    unsigned int v2;  // eax
    unsigned int v3;  // 4109

    i = g_43b668;
    v2 = 0;
    if (!g_43b668)
    {
        g_43b652 = 0;
        g_43ca08 = 0;
        g_434d30 = 0;
        return 0;
    }
    v3 = g_434d30;
    g_43b652 = 1;
    if (!(char)v3)
        return 0;
    while (i)
    {
        v2 = sub_4035d0();
        i = g_43b668;
        if (!g_434d30)
            return v2;
    }
    return v2;
}
