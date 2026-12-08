/* pal_set_text_colors @ 0x403430 -- palette: 0xE4 black, 0xE5 white, 0xE6 grey */
extern int g_428948;
extern int g_42894c;
extern int g_428950;
extern int g_428954;
extern int g_428958;
extern int g_42895c;
extern int g_428960;
extern int g_428964;

void pal_set_text_colors(void)
{
    pal_set_entry(&g_428948, 0, 0, 0);
    pal_set_entry(&g_42894c, 0xff, 0xff, 0xff);
    pal_set_entry(&g_428950, 127, 127, 127);
    pal_set_entry(&g_428950, 159, 159, 159);
    pal_set_entry(&g_428954, 63, 63, 63);
    pal_set_entry(&g_428958, 0xff, 0, 0);
    pal_set_entry(&g_42895c, 0, 127, 0xff);
    pal_set_entry(&g_428960, 0, 0xff, 0);
    pal_set_entry(&g_428964, 0xff, 0xff, 0);
    return;
}
