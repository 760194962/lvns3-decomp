/* sub_403150 @ 0x403150 */
extern HWND g_432384;
extern int g_43be30;
extern HANDLE g_43be6c;
extern int g_43be74;
extern int g_43be7c;
extern int g_43be80;
extern int g_43c620;
extern int g_43c640;
extern int g_43c64c;
extern int g_43ca30;

void sub_403150(void)
{
    KillTimer(g_432384, 0x1);
    sub_403500(&g_43be7c);
    sub_403500(&g_43be74);
    sub_403500(&g_43be30);
    sub_403500(&g_43be80);
    sub_403500(&g_43c620);
    sub_403500(&g_43c64c);
    CloseHandle(g_43be6c);
    sub_403500(&g_43ca30);
    sub_403500(&g_43c640);
    sub_40c690();
    sub_401140();
    sub_41ce70();
    return;
}
