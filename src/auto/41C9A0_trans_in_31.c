/* trans_in_31 @ 0x41C9A0 -- in 31: copy, wait 40 ms */
typedef struct ustruct_3 {
    int field_0;
    unsigned int field_4;
    int field_8;
    unsigned int field_c;
} ustruct_3;

extern int g_43487c;
extern unsigned int g_43b630;

void trans_in_31(void)
{
    sub_40fb80();
    sub_403d00(g_43487c, g_43b630);
    blit_back_to_front(NULL);
    sub_4035d0();
    pal_fade_from_black(4);
    return;
}
