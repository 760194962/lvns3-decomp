/* album_encode @ 0x410630 -- encrypt LVNS3.ALB (0x2100 bytes, mod-227 key, checksum at 0x20F4) */
extern char g_43dcaf;
extern char g_album_buf;
extern char g_43dd98;
extern char g_43fd9b;
extern unsigned int g_43fda4;
extern char g_43fda7;

unsigned int album_encode(void)
{
    int iter;  // esi
    int node;  // esi
    int iter1;  // esi
    int iter2;  // esi
    unsigned int v5;  // esi
    unsigned int m;  // eax
    unsigned int v7;  // eax
    int n;  // ebx

    iter = 0;
    random_byte(1);
    do
    {
        iter += 1;
        (&g_43dcaf)[iter] = random_byte(2);
    } while (iter < 227);
    node = 0;
    random_byte(1);
    do
    {
        node += 1;
        (&g_43dd98)[node] = random_byte(2);
    } while (node < 3);
    iter1 = 0;
    random_byte(1);
    do
    {
        iter1 += 1;
        (&g_43fd9b)[iter1] = random_byte(2);
    } while (iter1 < 5);
    iter2 = 0;
    random_byte(1);
    do
    {
        iter2 += 1;
        (&g_43fda7)[iter2] = random_byte(2);
    } while (iter2 < 6);
    v5 = 0;
    m = 0;
    g_43fda4 = 0;
    do
    {
        v7 = m + 1;
        v5 += (&g_album_buf)[m];
        m = v7;
    } while (m < 0x2100);
    n = 227;
    do
    {
        (&g_album_buf)[n] = (&g_album_buf)[n] + (&g_album_buf)[n % 227] + (char)n;
        n += 1;
    } while ((unsigned int)n < 0x2100);
    g_43fda4 = v5;
    return 1;
}
