/* trans_in_12 @ 0x41B8D0 -- in 12: pal_restore + dither */
void trans_in_12(void)
{
    pal_restore();
    trans_in_dither();
    return;
}
