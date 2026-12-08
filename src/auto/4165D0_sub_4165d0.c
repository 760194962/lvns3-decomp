/* sub_4165d0 @ 0x4165D0 */
extern char g_434d30;
extern unsigned short g_43b652;
extern unsigned short g_43b668;
extern HANDLE g_43be6c;
extern unsigned short g_43ca08;
extern unsigned int g_43ca30;

void sub_4165d0(void)
{
    int v0;  // [bp-0x4]

    if (!g_43ca30)
    {
        return;
    }
    else if (!g_434d30)
    {
        return;
    }
    else if (!g_43b668)
    {
        if (g_434d30 == 3 || g_434d30 == 6)
            g_434d30 = 0;
        g_43b652 = 0;
        g_43ca08 = 0;
        return;
    }
    else
    {
        WaitForSingleObject(g_43be6c, 0xffffffff);
        switch (g_434d30)
        {
        case 1: case 2: case 3:
            sub_4166a0();
            break;
        case 4: case 5: case 6:
            v0 = 0;
            goto LABEL_416653;
        case 7: case 8: case 9:
            v0 = 1;
LABEL_416653:
            sub_416990(v0);
            break;
        }
        ReleaseSemaphore(g_43be6c, 1, NULL);
        return;
    }
}
