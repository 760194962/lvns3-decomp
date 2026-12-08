/* font_next @ 0x4148F0 -- フォント変更: next available font */
extern int g_font_choice;
extern char g_4392d7;

int font_next(void)
{
    int v1;  // ecx

    v1 = g_font_choice;
    do
    {
        v1 += 1;
        if (v1 > 7)
        {
            v1 = 0;
            break;
        }
    } while ((&g_4392d7)[v1] != 1);
    if (v1 == g_font_choice)
        return v1;
    g_font_choice = v1;
    return (unsigned int)font_select();
}
