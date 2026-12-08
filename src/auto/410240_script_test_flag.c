/* script_test_flag @ 0x410240 -- bytecode 5C/5D condition */
typedef struct ustruct_3 {
    int field_0;
    unsigned int field_4;
    int field_8;
    unsigned int field_c;
} ustruct_3;

extern int g_42783c;
extern int g_429370;
extern int g_4293a0;
extern int g_43487c;
extern unsigned short g_434e34;
extern unsigned short g_434e36;
extern unsigned int g_43b630;
extern struct_g_43ca40 g_43ca40;

char script_test_flag(int a0)
{
    unsigned int v0;  // eax
    int v1;  // eax
    unsigned short v2;  // ax
    unsigned int v3;  // 4122

    sub_403d00(g_43487c, g_43b630);
    blit_back_to_front(NULL);
    g_434e34 = 224;
    g_434e36 = 144;
    v0 = sub_4121a0(224, 144, a0, 229, 228, 0, 0);
    g_434e34 = 224;
    v1 = _INSERT(v0, 0, g_434e36);
    sub_4121a0(224, v1, &g_429370, 229, 228, 0, 0);
    blit_back_to_front(&g_43ca40.field_0);
    g_434e34 = 272;
    g_434e36 = g_434e36 + 8;
    v2 = sub_4157d0(&g_4293a0, 2, &g_42783c, 1, 1, 0, 1);
    sub_403d00(g_43487c, g_43b630);
    blit_back_to_front(NULL);
    v3 = _ccall(5, v2, 1, 0);
    return -(-((char)v3 & 1));
}
