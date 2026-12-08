/* sub_41cee0 @ 0x41CEE0 */
extern unsigned short g_430732;
extern unsigned short g_430734;
extern unsigned short g_430736;
extern unsigned short g_430738;
extern unsigned short g_43073a;
extern unsigned short g_43073c;
extern unsigned short g_43073e;
extern unsigned short g_430740;
extern unsigned short g_430742;
extern unsigned short g_430744;
extern unsigned short g_430746;
extern char g_430748;
extern unsigned short g_43074a;
extern char g_43074c;
extern unsigned int g_43b634;
extern char g_43b645;
extern HGLOBAL g_43be80;

void sub_41cee0(unsigned short a0, unsigned short a1, unsigned short a2, unsigned short a3, unsigned short a4)
{
    g_430746 = a2 - (sub_41cdf0(g_43be80) & 0xffff);
    g_430740 = a0;
    g_43073e = a0;
    g_430742 = a1;
    g_430744 = a1;
    g_430738 = a3;
    g_430748 = 0;
    g_430732 = a4;
    g_43074c = 0;
    g_43073a = 0;
    g_43b634 = sub_41cf80;
    g_43b645 = 1;
    g_43074a = 0;
    g_430734 = 0;
    g_43073c = 0;
    g_430736 = 0;
    sub_404180();
    return;
}
