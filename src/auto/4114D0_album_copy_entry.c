/* album_copy_entry @ 0x4114D0 -- copy one 32-byte album entry from a1 to a0 */
unsigned int album_copy_entry(char *iter, char *a1)
{
    unsigned int i;  // edx
    unsigned int v1;  // edx
    char *v2;  // ecx

    i = 32;
    do
    {
        v1 = i;
        v2 = a1 + 1;
        *iter = *a1;
        iter += 1;
        i = v1 - 1;
        a1 = v2;
    } while (i);
    return 1;
}
