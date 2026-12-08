/* confirm_dialog @ 0x410240 -- はい/いいえ confirmation box (0x429370 よろしいですか？, 0x4293A0) */
typedef struct ustruct_3 {
    int field_0;
    unsigned int field_4;
    int field_8;
    unsigned int field_c;
} ustruct_3;

extern int g_42783c;
extern int g_429370;
extern int g_4293a0;
extern int g_front_buffer;
extern unsigned short g_434e34;
extern unsigned short g_434e36;
extern unsigned int g_back_buffer;
extern struct_g_43ca40 g_dirty_rect;

char script_test_flag(int a0)
{
    unsigned int v0;  // eax
    int v1;  // eax
    unsigned short v2;  // ax
    unsigned int v3;  // 4122

    buf_copy(g_front_buffer, g_back_buffer);
    blit_back_to_front(NULL);
    g_434e34 = 224;
    g_434e36 = 144;
    v0 = msg_run(224, 144, a0, 229, 228, 0, 0);
    g_434e34 = 224;
    v1 = _INSERT(v0, 0, g_434e36);
    msg_run(224, v1, &g_429370, 229, 228, 0, 0);
    blit_back_to_front(&g_dirty_rect.field_0);
    g_434e34 = 272;
    g_434e36 = g_434e36 + 8;
    v2 = menu_run(&g_4293a0, 2, &g_42783c, 1, 1, 0, 1);
    buf_copy(g_front_buffer, g_back_buffer);
    blit_back_to_front(NULL);
    v3 = _ccall(5, v2, 1, 0);
    return -(-((char)v3 & 1));
}
