/* trans_in_fade @ 0x41A370 -- in 0/19/20/21: black, copy, fade from black */
void trans_in_fade(void)
{
    pal_set_black();
    show_back();
    pump_messages();
    pal_fade_from_black(1);
    return;
}
