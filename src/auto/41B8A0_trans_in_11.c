/* trans_in_11 @ 0x41B8A0 -- in 11: at once */
typedef struct ustruct_3 {
    int field_0;
    unsigned int field_4;
    int field_8;
    unsigned int field_c;
} ustruct_3;

extern int g_43487c;
extern unsigned int g_43b630;

void trans_in_11(void)
{
    pal_restore();
    sub_403d00(g_43487c, g_43b630);
    blit_back_to_front(NULL);
    return;
}
