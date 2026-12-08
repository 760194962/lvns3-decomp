/* bg_erase @ 0x405C40 -- bytecode 3D: erase characters */
typedef struct st_405c40_0 {
    unsigned short field_0;
    char field_2;
    char padding_3[3];
    char field_6;
    char padding_7[15];
    unsigned short field_16;
    char padding_18[2];
    unsigned short field_1a;
} st_405c40_0;

extern unsigned int g_pal_cur;
extern struct_g_434d32 g_chr_order;
extern struct_g_434d34 g_434d34;
extern struct_g_434d3e g_script_pos;
extern char g_bg_shown;
extern char g_bg_stored;
extern unsigned int g_back_buffer;
extern unsigned int g_chr_pal_slot;
extern unsigned int g_43be2c;
extern int g_bg_buf;
extern unsigned int g_pal_bg;

void bg_erase(char a0)
{
    st_405c40_0 *iter;  // eax
    st_405c40_0 *node;  // eax
    st_405c40_0 *iter1;  // eax
    st_405c40_0 *iter2;  // eax

    pal_copy_range(&g_pal_cur, &g_pal_bg, 0, 124);
    if (!g_bg_buf)
    {
        fill_buffer(g_back_buffer);
        return;
    }
    switch (a0)
    {
    case 0:
        bg_restore(g_back_buffer, g_bg_buf);
        iter = &g_chr_order.field_0;
        g_bg_shown = g_bg_stored;
        do
        {
            iter->field_0 = 0xffff;
            iter = &iter->field_2;
            iter->field_1a = 0xffff;
        } while (iter < &g_script_pos.field_0);
        goto LABEL_405d67;
    case 1:
        bg_restore_col(g_back_buffer, g_bg_buf, 0);
        node = &g_chr_order.field_0;
        do
        {
            node->field_0 = 0xffff;
            node = &node->field_6;
            node->field_16 = 0xffff;
        } while (node < &g_script_pos.field_0);
        chr_pal_gc();
        break;
    case 2:
        bg_restore_col(g_back_buffer, g_bg_buf, 320);
        iter1 = &g_434d34.field_0;
        do
        {
            iter1->field_0 = 0xffff;
            iter1 = &iter1->field_6;
            iter1->field_16 = 0xffff;
        } while (iter1 < &g_script_pos.field_0);
        chr_pal_gc();
        break;
    case 3:
        bg_restore_col(g_back_buffer, g_bg_buf, 160);
        iter2 = &g_chr_order.field_0;
        do
        {
            iter2->field_0 = 0xffff;
            iter2 = &iter2->field_2;
            iter2->field_1a = 0xffff;
        } while (iter2 < &g_script_pos.field_0);
LABEL_405d67:
        g_43be2c = 0xffffffff;
        g_chr_pal_slot = 0xffffffff;
        break;
    }
    pal_copy_range(&g_pal_cur, &g_pal_bg, 0, 124);
    return;
}
