/* album_save @ 0x4108F0 -- encrypt and write LVNS3.ALB */
extern unsigned int g_album_buf;
extern unsigned int g_43dd94;

unsigned int album_save(void)
{
    unsigned int v0;  // [bp-0x8]
    unsigned int v1;  // [bp-0x4]

    if (album_encode())
    {
        v1 = 0x2100;
        v0 = &g_album_buf;
        file_save("LVNS3.ALB");
        album_decode();
    }
    else
    {
        g_43dd94 = 0;
    }
    return 1;
}
