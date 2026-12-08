/* text_clear @ 0x416690 -- clear front-buffer text/UI overlay by calling show_back */
void text_clear(void)
{
    show_back();
    return;
}
