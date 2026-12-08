/* rect_expand @ 0x403A90 -- expand RECT *a0 to include (a1, a2, a3, a4), clamped to [0..639] x [0..479] */
void rect_expand(int *a0, int a1, int a2, int a3, int a4)
{
    if (*a0 > a1)
    {
        *a0 = a1;
        if (a1 <= 0)
            *a0 = 0;
    }
    if (a0[1] > a2)
    {
        a0[1] = a2;
        if (a2 <= 0)
            a0[1] = 0;
    }
    if (a0[2] < a3)
    {
        a0[2] = a3;
        if (a3 >= 640)
            a0[2] = 639;
    }
    if (a0[3] >= a4)
        return;
    if (a4 < 480)
        a0[3] = a4;
    else
        a0[3] = 479;
    return;
}
