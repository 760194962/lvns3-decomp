/* rect_copy @ 0x403B40 -- copy 4-int RECT *a1 to *a0 */
void rect_copy(unsigned int *a0, unsigned int *a1)
{
    *a0 = *a1;
    a0[1] = a1[1];
    a0[2] = a1[2];
    a0[3] = a1[3];
    return;
}
