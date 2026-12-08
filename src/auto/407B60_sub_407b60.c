/* sub_407b60 @ 0x407B60 */
extern int g_434890;
extern int g_43b630;

void sub_407b60(void)
{
    int v4;  // eax
    int v0;  // [bp-0xc]
    int v1;  // [bp-0x8]
    char v2;  // [bp-0x4]

    v1 = sub_40c6b0("TITLE.LF2", &v2, 0, v0);
    v4 = sub_41cdb0(v1);
    sub_40bda0(sub_41cdb0(g_43b630) + 1064, &g_434890, v4, 640, 480, 0, 0, 0, 124, 1);
    sub_41cdd0(g_43b630);
    sub_403500(&v1);
    return;
}
