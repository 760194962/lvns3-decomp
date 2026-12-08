/* sjis_strlen @ 0x4042C0 -- return byte length of NUL-terminated Shift-JIS string a0 (called by enum_find_instance) */
unsigned short sjis_strlen(char *a0)
{
    unsigned short iter;  // ax
    char v1;  // dl
    char *v2;  // ecx
    char *v3;  // ecx

    iter = 0;
    v1 = *a0;
    v2 = a0 + 1;
    if (!*a0)
        return 0;
    do
    {
        if (v1 < 128)
        {
            iter += 1;
            v3 = v2;
        }
        else
        {
            iter += 2;
            v3 = v2 + 1;
        }
        v1 = *v3;
        v2 = v3 + 1;
    } while (*v3);
    return iter;
}
