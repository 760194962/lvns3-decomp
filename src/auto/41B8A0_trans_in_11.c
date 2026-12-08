/* trans_in_11 @ 0x41B8A0 -- in 11: at once */
typedef struct ustruct_3 {
    int field_0;
    unsigned int field_4;
    int field_8;
    unsigned int field_c;
} ustruct_3;

extern int g_front_buffer;
extern unsigned int g_back_buffer;

void trans_in_11(void)
{
    pal_restore();
    buf_copy(g_front_buffer, g_back_buffer);
    blit_back_to_front(NULL);
    return;
}
