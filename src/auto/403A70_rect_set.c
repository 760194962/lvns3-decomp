/* rect_set @ 0x403A70 -- store {a1, a2, a3, a4} into 4-int RECT *a0 */
void rect_set(unsigned int *a0, unsigned int a1, unsigned int a2, unsigned int a3, unsigned int a4)
{
    *a0 = a1;
    a0[1] = a2;
    a0[2] = a3;
    a0[3] = a4;
    return;
}
