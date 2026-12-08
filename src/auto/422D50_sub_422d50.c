/* sub_422d50 @ 0x422D50 */
unsigned int sub_422d50(int a0, unsigned int a1)
{
    int v0;  // esi
    unsigned int v1;  // eax

    v0 = a0;
    if ((unsigned int)v0 > 0xffffffe0)
        return 0;
    if (!v0)
        v0 = 1;
    while (1)
    {
        v1 = 0;
        if ((unsigned int)v0 <= 0xffffffe0)
            v1 = sub_422da0(v0);
        if (v1)
        {
            return v1;
        }
        else if (!a1)
        {
            return v1;
        }
        else if (!sub_4236e0(v0))
        {
            return 0;
        }
    }
}
