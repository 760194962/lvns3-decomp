/* show_back @ 0x418BB0 -- bytecode 44 00 00: copy back to front at once */
typedef struct ustruct_3 {
    int field_0;
    unsigned int field_4;
    int field_8;
    unsigned int field_c;
} ustruct_3;

extern int g_43487c;
extern char g_434d30;
extern unsigned short g_43b62e;
extern unsigned int g_43b630;
extern unsigned short g_43ca08;

int show_back(void)
{
    unsigned int v2;  // eax
    unsigned int v0;  // [bp-0x8]

    v0 = g_43b630;
    g_43b62e = 1;
    sub_403d00(g_43487c, v0);
    if (g_434d30)
    {
        g_43ca08 = 1;
        g_434d30 = g_434d30;
        sub_4165d0();
    }
    v2 = (unsigned int)blit_back_to_front(NULL);
    g_43b62e = 0;
    return v2;
}
