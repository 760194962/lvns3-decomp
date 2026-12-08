/* affection_check @ 0x406ED0 -- 好感度チェック: 8 heroines (0x429CB0) and vars 0x14..0x1B (0x434D74..) */
typedef struct ustruct_3 {
    int field_0;
    unsigned int field_4;
    int field_8;
    unsigned int field_c;
} ustruct_3;

extern int g_429200;
extern int g_429cb0;
extern int g_429cd0;
extern char g_434d73;
extern struct_g_43ca40 g_dirty_rect;

void affection_check(void)
{
    unsigned int v5;  // ebx
    unsigned int v6;  // esi
    int v7;  // esi
    int *i;  // edi
    int *v9;  // edi
    int v10;  // esi
    int v0;  // [bp-0x5c]
    int v1;  // [bp-0x58]
    int v2;  // [bp-0x54]
    char v3;  // [bp-0x50]

    v5 = 0;
    v7 = _INSERT(v6, 0, 120);
    i = &g_429cb0;
    msg_run(232, 60, &g_429200, 229, 228, 0, 0, v0, v1, v2);
    do
    {
        v9 = i + 1;
        v5 += 1;
        msg_run(208, v7, *i, 229, 228, 0, 0);
        str_format(&v3, "%c%c%!3d%c", 182, 0, (&g_434d73)[v5], 175);
        v10 = _INSERT((short)v7, 0, (unsigned short)v7 + 36);
        msg_run(352, v7, &v3, 229, 228, 0, 0);
        v7 = v10;
        i = v9;
    } while (i < &g_429cd0);
    blit_back_to_front(&g_dirty_rect.field_0);
    wait_click();
    return;
}
