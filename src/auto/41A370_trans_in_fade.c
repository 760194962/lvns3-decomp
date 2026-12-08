/* trans_in_fade @ 0x41A370 -- in 0/19/20/21: black, copy, fade from black */
void trans_in_fade(void)
{
    sub_40fb80();
    show_back();
    sub_4035d0();
    pal_fade_from_black(1);
    return;
}
