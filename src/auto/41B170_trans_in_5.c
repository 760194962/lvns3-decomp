/* trans_in_5 @ 0x41B170 -- in 5: pal_restore + dither */
void trans_in_5(void)
{
    pal_restore();
    trans_in_dither();
    return;
}
