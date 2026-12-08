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
    sub_40e770(&g_428948, 0, 0, 0);
    sub_40e770(&g_42894c, 0xff, 0xff, 0xff);
    sub_40e770(&g_428950, 127, 127, 127);
    sub_40e770(&g_428950, 159, 159, 159);
    sub_40e770(&g_428954, 63, 63, 63);
    sub_40e770(&g_428958, 0xff, 0, 0);
    sub_40e770(&g_42895c, 0, 127, 0xff);
    sub_40e770(&g_428960, 0, 0xff, 0);
    sub_40e770(&g_428964, 0xff, 0xff, 0);
    return;
}
