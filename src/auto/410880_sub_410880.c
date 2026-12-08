/* sub_410880 @ 0x410880 */
extern char g_43dcaf;
extern unsigned int g_43dd94;

unsigned int sub_410880(void)
{
    unsigned int i;  // esi
    char *v5;  // eax
    unsigned int v6;  // esi
    char *v0;  // [bp-0x10]
    char v1;  // [bp-0x8], Other Possible Types: unsigned int
    int v2;  // [bp-0x4]

    i = 0;
    v0 = &v1;
    v2 = sub_40c110("LVNS3.ALB");
    if (v1 == 0x2100)
    {
        v5 = sub_41cdb0(v2);
        if (v1 > 0)
        {
            do
            {
                v6 = i + 1;
                (&g_43dcaf)[v6] = v5[i];
                i = v6;
            } while ((int)i < (int)v1);
        }
        i = sub_410710();
    }
    if (!i)
        g_43dd94 = 0;
    sub_403500(&v2);
    return i;
}
