/* sub_40bc90 @ 0x40BC90 */
void sub_40bc90(int a0, unsigned int a1)
{
    char *v2;  // eax
    unsigned int i;  // edx
    unsigned int v4;  // edx
    int v0;  // [bp-0x8]
    int v1;  // [bp-0x4]

    v2 = sub_41cdb0(a0, v0, v1);
    i = 0;
    do
    {
        v4 = i + 1;
        *(char *)(a1 + v4 - 1) = v2[i];
        i = v4;
    } while (i < 24);
    sub_41cdd0(a0);
    return;
}
