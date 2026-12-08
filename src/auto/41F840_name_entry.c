/* name_entry @ 0x41F840 -- four names (0,1,3 kana,2), summary, katakana copy as name 4 */
typedef struct ustruct_3 {
    int field_0;
    unsigned int field_4;
    int field_8;
    unsigned int field_c;
} ustruct_3;

extern char g_429370;
extern char *g_4293a0;
extern char g_42ab9d;
extern char g_42abb5;
extern char g_42abcd;
extern char g_42abe5;
extern unsigned int g_hero_names;
extern unsigned int g_434cf8;
extern unsigned int g_434cfc;
extern unsigned int g_434d00;
extern unsigned int g_434d04;
extern unsigned int g_434d08;
extern unsigned int g_434d0c;
extern unsigned int g_434d10;
extern unsigned int g_434d14;
extern unsigned int g_434d18;
extern unsigned int g_434d1c;
extern unsigned int g_434d20;
extern char g_434d24;
extern unsigned short g_434e34;
extern unsigned short g_434e36;
extern char g_437044;
extern char g_437050;
extern char g_43705c;
extern char g_437068;
extern char g_437072;
extern char g_439394;
extern char g_4393a0;
extern char g_4393ac;
extern char g_4393b8;
extern char g_4393c2;
extern char g_save_slot;
extern struct_g_43ca40 g_dirty_rect;

void name_entry(void)
{
    unsigned int i;  // edi
    unsigned short v13;  // bx
    unsigned short v22;  // ax
    unsigned short v23;  // ax
    unsigned int node;  // eax
    int j;  // ebp
    unsigned int v15;  // eax
    unsigned int v16;  // eax
    unsigned int v17;  // eax
    unsigned int v18;  // eax
    int iter;  // ecx
    unsigned short v20;  // ax
    unsigned short v21;  // ax
    unsigned int v0;  // [bp-0x48]
    char v1;  // [bp-0x32]
    char v2;  // [bp-0x31]
    unsigned short v3;  // [bp-0x30]
    unsigned int v4;  // [bp-0x28]
    unsigned short v5;  // [bp-0x24]
    unsigned int v6;  // [bp-0x1c]
    unsigned short v7;  // [bp-0x18]
    unsigned int v8;  // [bp-0x10]
    unsigned short v9;  // [bp-0xc]
    unsigned int v10;  // [bp-0x4]

    v1 = 1;
    v2 = 1;
    ShowCursor(1);
    while (1)
    {
        v9 = CONCAT(g_434d1c, g_434d18);
        v10 = g_434d20;
        v7 = CONCAT(g_434d10, g_434d0c);
        v8 = g_434d14;
        v5 = CONCAT(g_434d04, g_434d00);
        v6 = g_434d08;
        i = 0;
        v3 = CONCAT(g_434cf8, g_hero_names);
        v4 = g_434cfc;
        do
        {
            text_clear();
            if (name_input(&v3, 0, 0) != 1 || i)
                break;
            do
            {
                text_clear();
                if (name_input(&v5, 1, 0) != 1 || i)
                    break;
                do
                {
                    text_clear();
                    if (name_input(&v9, 3, 1) != 1)
                        break;
                    text_clear();
                    if (name_input(&v7, 2, 0) == 1)
                        i = 1;
                } while (!i);
            } while (!i);
        } while (!i);
        text_clear();
        if (!i)
            break;
        msg_run(176, 90, &g_42ab9d, 229, 228, 0, 0);
        msg_run(176, 130, &g_42abb5, 229, 228, 0, 0);
        msg_run(176, 0xaa, &g_42abe5, 229, 228, 0, 0);
        v13 = 320;
        j = 0;
        msg_run(176, 210, &g_42abcd, 229, 228, 0, 0);
        do
        {
            v15 = *(int *)((char *)&v3 + j) & 0xffff;
            if (v15 != 0xffff)
                text_draw_glyph(v13, 90, v15, 229, 228);
            v16 = *(int *)((char *)&v5 + j) & 0xffff;
            if (v16 != 0xffff)
                text_draw_glyph(v13, 130, v16, 229, 228);
            v17 = *(int *)((char *)&v9 + j) & 0xffff;
            if (v17 != 0xffff)
                text_draw_glyph(v13, 0xaa, v17, 229, 228);
            v18 = *(int *)((char *)&v7 + j) & 0xffff;
            if (v18 != 0xffff)
                text_draw_glyph(v13, 210, v18, 229, 228);
            v13 += 24;
            j += 2;
        } while (j < 12);
        msg_run(224, 280, &g_429370, 229, 228, 0, 0);
        blit_back_to_front(&g_dirty_rect.field_0);
        g_434e34 = 272;
        g_434e36 = g_434e36 + 8;
        v0 = 1;
        if (!menu_run(&g_4293a0, 2, &v1, 1, 0, 0) && i)
        {
            iter = 0;
            do
            {
                v20 = *(short *)((char *)&v3 + iter);
                *(unsigned short *)(iter + (char *)&g_hero_names) = v20;
                *(unsigned short *)&(&g_439394)[iter] = v20;
                *(unsigned short *)&(&g_437044)[iter] = v20;
                v21 = *(short *)((char *)&v5 + iter);
                *(unsigned short *)(iter + (char *)&g_434d00) = v21;
                *(unsigned short *)&(&g_4393a0)[iter] = v21;
                *(unsigned short *)&(&g_437050)[iter] = v21;
                v22 = *(short *)((char *)&v7 + iter);
                *(unsigned short *)(iter + (char *)&g_434d0c) = v22;
                *(unsigned short *)&(&g_4393ac)[iter] = v22;
                *(unsigned short *)&(&g_43705c)[iter] = v22;
                v23 = *(short *)((char *)&v9 + iter);
                *(unsigned short *)(iter + (char *)&g_434d18) = v23;
                *(unsigned short *)&(&g_4393b8)[iter] = v23;
                *(unsigned short *)&(&g_437068)[iter] = v23;
                node = v23;
                if ((int)node >= 64 && (int)node <= 143)
                {
                    node += 81;
                }
                else if ((int)node >= 145 && (int)node <= 224)
                {
                    node -= 81;
                }
                *(unsigned short *)&(&g_434d24)[iter] = node;
                iter += 2;
                *(unsigned short *)&(&g_4393c2)[iter] = node;
                *(unsigned short *)&(&g_437072)[iter] = node;
            } while (iter < 12);
        }
    }
    text_clear();
    ShowCursor(0);
    if (g_save_slot < 5)
        save_update_names(g_save_slot);
    return;
}
