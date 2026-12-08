/* lzss_decode_alloc @ 0x41DCB0 -- mem_alloc(*src) and decompress into it with lzss_decode */
extern int g_42a3d8;

HGLOBAL lzss_decode_alloc(unsigned int *a0, unsigned int a1)
{
    HGLOBAL v2;  // esi
    unsigned int v0;  // [bp-0x5c]
    Byte v1[80];  // [bp-0x50]

    v0 = a1;
    v2 = mem_alloc(*a0);
    if (v2)
    {
        lzss_decode(mem_lock(v2), a0);
        mem_unlock(v2);
        return v2;
    }
    str_format(v1, &g_42a3d8);
    game_exit(v1);
    return NULL;
}
