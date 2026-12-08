/* sub_405f80 @ 0x405F80 */
extern int g_434c00;
extern int g_434c04;
extern int g_434c08;
extern int g_434c0c;
extern int g_434c10;
extern int g_434c14;
extern int g_434c18;
extern int g_434c1c;
extern char g_434d30;
extern char g_434d4a;

void sub_405f80(unsigned int a0, unsigned int a1, unsigned int a2)
{
    if (g_434d30 < 1)
    {
        return;
    }
    else if (g_434d30 <= 1)
    {
        if ((char)(g_434d4a / 50) < 2)
        {
            sub_40e770(&g_434c00, 0xff, 0xff, 0xff);
            sub_40e770(&g_434c04, 239, 247, 0xff);
            sub_40e770(&g_434c08, 223, 239, 0xff);
            sub_40e770(&g_434c0c, 207, 231, 0xff);
            sub_40e770(&g_434c10, 191, 223, 0xff);
            sub_40e770(&g_434c14, 175, 215, 0xff);
            sub_40e770(&g_434c18, 159, 207, 0xff);
            sub_40e770(&g_434c1c, 143, 199, 0xff);
        }
        else
        {
            sub_40e770(&g_434c00, 159, 159, 159);
            sub_40e770(&g_434c04, 149, 154, 159);
            sub_40e770(&g_434c08, 139, 149, 159);
            sub_40e770(&g_434c0c, 129, 144, 159);
            sub_40e770(&g_434c10, 0x77, 139, 159);
            sub_40e770(&g_434c14, 109, 134, 159);
            sub_40e770(&g_434c18, 99, 129, 159);
            sub_40e770(&g_434c1c, 89, 124, 159);
        }
        return;
    }
    else
    {
        return;
    }
}
