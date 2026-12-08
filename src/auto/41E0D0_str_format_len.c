/* str_format_len @ 0x41E0D0 -- compute output byte length of Shift-JIS string under current kana conversion mode */
extern unsigned short g_fmt_kana_mode;

unsigned int str_format_len(char *a0)
{
    unsigned int v0;  // eax
    unsigned short v1;  // dx
    char *iter;  // ecx

    v0 = 0;
    v1 = *a0;
    iter = a0 + 1;
    if (!v1)
        return 0;
    do
    {
        if ((short)v1 < 128)
        {
            *(unsigned short *)&v0 = (unsigned short)v0 + 1;
        }
        else if ((short)v1 >= 160 && (short)v1 <= 223)
        {
            v0 = (!g_fmt_kana_mode ? _INSERT(v0, 0, (unsigned short)v0 + 1) : _INSERT(v0, 0, (unsigned short)v0 + 2));
        }
        else
        {
            *(unsigned short *)&v0 = (unsigned short)v0 + 2;
            iter += 1;
        }
        v1 = *iter;
        iter += 1;
    } while (v1);
    return v0;
}
