/* album_decode @ 0x410710 -- decrypt and verify LVNS3.ALB checksum */
extern char g_album_buf;
extern unsigned int g_43fda4;

unsigned int album_decode(void)
{
    unsigned int v1;  // ecx
    int iter;  // ebx
    unsigned int v3;  // esi
    unsigned int v4;  // edi
    unsigned int j;  // eax
    unsigned int v6;  // eax

    v1 = g_43fda4;
    iter = 227;
    v3 = 0;
    do
    {
        (&g_album_buf)[iter] = (&g_album_buf)[iter] - ((&g_album_buf)[iter % 227] + (char)iter);
        iter += 1;
    } while ((unsigned int)iter < 0x2100);
    v4 = 0;
    j = 0;
    g_43fda4 = 0;
    do
    {
        v6 = j + 1;
        v4 += (&g_album_buf)[j];
        j = v6;
    } while (j < 0x2100);
    if (v1 == v4)
        v3 = 1;
    return v3;
}
