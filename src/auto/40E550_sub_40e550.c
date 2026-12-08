/* sub_40e550 @ 0x40E550 */
typedef struct st_40e550_0 {
    char padding_0[2];
    unsigned short field_2;
} st_40e550_0;

extern int g_43cc3c;
extern unsigned short g_43cc40;

void sub_40e550(unsigned short a0)
{
    unsigned int v2;  // edi
    st_40e550_0 *v3;  // eax
    unsigned int v0;  // [bp-0x24]
    char v1;  // [bp-0x20]

    if (a0 == g_43cc40 && g_43cc3c)
        return;
    if (g_43cc3c)
    {
        sub_41cde0(g_43cc3c);
        sub_41ccb0(g_43cc3c);
        g_43cc3c = 0;
    }
    sub_41dd20(&v1, "%04x.SCN", a0);
    v2 = sub_40c6b0(&v1, &v0, 1);
    v3 = sub_41cdb0(v2);
    g_43cc3c = sub_41dcb0(&v3[4 * v3->field_2], "VIEW MES DATA");
    sub_41cdd0(v2);
    sub_41ccb0(v2);
    g_43cc40 = a0;
    return;
}
