/* name_draw @ 0x420ED0 -- six glyphs at (176,24), cursor 0xE8 */
void name_draw(short *a0, unsigned int a1)
{
    int i;  // edi
    unsigned short v1;  // ebp
    short *v2;  // ebx
    int v3;  // edi
    unsigned short v4;  // ebp

    i = 0;
    v1 = 176;
    do
    {
        v2 = a0 + 1;
        v3 = i + 1;
        v4 = v1 + 24;
        text_draw_glyph(v1, 24, *a0, (i - a1 < 1 ? 232 : 229), 228);
        a0 = v2;
        i = v3;
        v1 = v4;
    } while (i < 6);
    return;
}
