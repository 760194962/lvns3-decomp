/* album_load @ 0x410880 -- read and decrypt LVNS3.ALB */
extern char g_43dcaf;
extern unsigned int g_43dd94;

unsigned int album_load(void)
{
    unsigned int i;  // esi
    char *v5;  // eax
    unsigned int v6;  // esi
    char *v0;  // [bp-0x10]
    char v1;  // [bp-0x8], Other Possible Types: unsigned int
    int v2;  // [bp-0x4]

    i = 0;
    v0 = &v1;
    v2 = file_load("LVNS3.ALB");
    if (v1 == 0x2100)
    {
        v5 = mem_lock(v2);
        if (v1 > 0)
        {
            do
            {
                v6 = i + 1;
                (&g_43dcaf)[v6] = v5[i];
                i = v6;
            } while ((int)i < (int)v1);
        }
        i = album_decode();
    }
    if (!i)
        g_43dd94 = 0;
    handle_free(&v2);
    return i;
}
