/* sub_40bcc0 @ 0x40BCC0 */
extern int g_434890;

unsigned int sub_40bcc0(int a0, int a1, unsigned short a2, unsigned short a3, int a4)
{
    int v3;  // eax
    int v4;  // edx
    int v5;  // ecx
    unsigned int v6;  // eax
    int v0;  // [bp-0xc]
    int v1;  // [bp-0x8]
    int v2;  // [bp-0x4]

    v3 = sub_41cdb0(a1, v0, v1, v2);
    *(unsigned short *)&v4 = a3;
    v5 = _INSERT(a4, 0, a2);
    v6 = sub_40bda0(sub_41cdb0(a0) + 1064, &g_434890, v3, 640, 480, v5, v4, -0x1, a4, 1);
    sub_41cdd0(a0);
    sub_41cdd0(a1);
    return v6;
}
