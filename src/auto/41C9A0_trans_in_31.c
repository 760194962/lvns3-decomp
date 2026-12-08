/* trans_in_31 @ 0x41C9A0 -- in 31: black, copy, slow fade from black (4 units) */
typedef struct ustruct_3 {
    int field_0;
    unsigned int field_4;
    int field_8;
    unsigned int field_c;
} ustruct_3;

extern int g_front_buffer;
extern unsigned int g_back_buffer;

void trans_in_31(void)
{
    pal_set_black();
    buf_copy(g_front_buffer, g_back_buffer);
    blit_back_to_front(NULL);
    pump_messages();
    pal_fade_from_black(4);
    return;
}
