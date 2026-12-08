/* sub_408920 @ 0x408920 */
typedef struct ustruct_3 {
    int field_0;
    unsigned int field_4;
    int field_8;
    unsigned int field_c;
} ustruct_3;

extern unsigned int g_43487c;
extern unsigned short g_43c624;

void sub_408920(void)
{
    short i;  // di
    unsigned int v7;  // eax
    short v8;  // di
    unsigned int v9;  // eax
    int v10;  // eax
    int v0;  // [bp-0x60]
    int v1;  // [bp-0x5c]
    int v2;  // [bp-0x58]
    char v3;  // [bp-0x54]
    char v4;  // [bp-0x50]

    show_back(v0, v1);
    sub_40ec20(3);
    sub_405db0();
    sub_403c40(g_43487c);
    se_load(18);
    i = 0;
    se_play(1, 0);
    do
    {
        v7 = sub_403ff0();
        v8 = i + 1;
        sub_41dd20(&v4, "CLAW%02dW.LFG", i + 1);
        v2 = sub_40c6b0(&v4, &v3, 0);
        sub_41d690(g_43487c, v2, 0, 0);
        sub_403500(&v2);
        pal_restore();
        wait_since(v7, 2);
        blit_back_to_front(NULL);
        i = v8;
    } while (i < 4);
    pal_fade_to_black(1);
    sub_401af0();
    sub_401a90();
    bg_load(0);
    v9 = (unsigned int)sub_403c40(g_43487c);
    v10 = _INSERT(v9, 0, g_43c624);
    pal_scale(v10, 0);
    return;
}
