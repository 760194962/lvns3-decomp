/* sub_406a40 @ 0x406A40 */
typedef struct ustruct_3 {
    int field_0;
    unsigned int field_4;
    int field_8;
    unsigned int field_c;
} ustruct_3;

extern int g_429478;
extern int g_4294a0;
extern unsigned short g_434e34;
extern unsigned short g_434e36;
extern int g_437044;
extern int g_437050;
extern int g_43705c;
extern int g_437068;
extern int g_437074;
extern void g_4370b0;
extern char g_43713f;
extern char g_43714a;
extern unsigned int g_43718e;
extern char g_43b670;
extern struct_g_43ca40 g_43ca40;

void sub_406a40(void)
{
    int k;  // ebx
    int v2;  // edi
    int v3;  // ebx
    void* iter;  // edi
    unsigned int v5;  // ecx
    unsigned int *node;  // edi
    unsigned int v7;  // ecx

    k = 0;
    g_43b670 = 0;
    show_back(v2, v3);
    if ((char)script_test_flag(&g_429478))
    {
        iter = &g_4370b0;
        sub_40fcb0();
        for (v5 = 52; v5; iter += 4)
        {
            v5 -= 1;
            *(unsigned int *)iter = 0;
        }
        *(unsigned short *)iter = 0;
        node = &g_43718e;
        for (v7 = 128; v7; node += 1)
        {
            v7 -= 1;
            *node = 0;
        }
        g_43713f = 1;
        g_43714a = 1;
        sub_41fc10(&g_437044, 0);
        sub_41fc10(&g_437050, 1);
        sub_41fc10(&g_43705c, 2);
        sub_41fc10(&g_437068, 3);
        sub_41fc10(&g_437074, 4);
        do
        {
            sub_405220(k);
            k += 1;
        } while (k < 5);
        sub_405220(99);
        show_back();
        g_434e34 = 216;
        g_434e36 = 300;
        sub_4121a0(216, 300, &g_4294a0, 229, 228, 0, 0);
        blit_back_to_front(&g_43ca40.field_0);
        sub_404040();
    }
    g_434e34 = 16;
    g_434e36 = 10;
    show_back();
    return;
}
