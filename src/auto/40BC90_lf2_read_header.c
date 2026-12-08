/* lf2_read_header @ 0x40BC90 -- copy 24-byte LF2 image header from locked HGLOBAL into buffer */
void lf2_read_header(int a0, unsigned int a1)
{
    char *v2;  // eax
    unsigned int i;  // edx
    unsigned int v4;  // edx
    int v0;  // [bp-0x8]
    int v1;  // [bp-0x4]

    v2 = mem_lock(a0, v0, v1);
    i = 0;
    do
    {
        v4 = i + 1;
        *(char *)(a1 + v4 - 1) = v2[i];
        i = v4;
    } while (i < 24);
    mem_unlock(a0);
    return;
}
