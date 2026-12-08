/* sub_41d690 @ 0x41D690 */
unsigned int sub_41d690(HGLOBAL a0, HGLOBAL a1, int a2, unsigned short a3)
{
    unsigned int v0;  // eax
    unsigned int v1;  // eax
    unsigned int v3;  // eax

    v0 = sub_41cdb0(a1);
    v1 = sub_41cdb0(a0);
    v3 = sub_41d700(v1 + 1064, v1 + 40, v0, 640, 480, a2, _INSERT(0, 0, a3), 1);
    sub_41cdd0(a0);
    sub_41cdd0(a1);
    return v3;
}
