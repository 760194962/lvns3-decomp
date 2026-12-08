/* rect_union @ 0x403B00 -- expand RECT *a0 to include RECT *a1 (unclamped) */
void rect_union(int *a0, int *a1)
{
    if (*a0 > *a1)
        *a0 = *a1;
    if (a0[1] > a1[1])
        a0[1] = a1[1];
    if (a0[2] < a1[2])
        a0[2] = a1[2];
    if (a0[3] < a1[3])
        a0[3] = a1[3];
    return;
}
