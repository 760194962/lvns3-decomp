/* sub_4031f0 @ 0x4031F0 */
typedef struct st_4031f0_0 {
    unsigned short field_0;
    char field_2;
    char padding_3[23];
    unsigned short field_1a;
} st_4031f0_0;

extern char g_4285b8;
extern char g_428968;
extern unsigned int g_432354;
extern unsigned short g_43235c;
extern unsigned int g_432364;
extern unsigned short g_43236c;
extern unsigned int g_43238c;
extern unsigned short g_4324f2;
extern unsigned short g_4324f4;
extern unsigned short g_434878;
extern int g_434890;
extern struct_g_434d32 g_434d32;
extern struct_g_434d3e g_434d3e;
extern char g_434d43;
extern char g_434d44;
extern char g_434d4a;
extern char g_434d4b;
extern char g_434d4c;
extern char g_434d4d;
extern void g_434d60;
extern unsigned int g_434e3e;
extern unsigned short g_43503e;
extern unsigned short g_435040;
extern unsigned short g_436f84;
extern char g_436f86;
extern char g_436f87;
extern void g_4370b0;
extern unsigned int g_43718e;
extern unsigned short g_43b626;
extern unsigned short g_43b62a;
extern unsigned short g_43b62c;
extern unsigned short g_43b62e;
extern unsigned int g_43b638;
extern unsigned int g_43b63c;
extern unsigned int g_43b648;
extern unsigned int g_43b64c;
extern unsigned short g_43b650;
extern unsigned int g_43b654;
extern unsigned int g_43b658;
extern unsigned short g_43b65c;
extern char g_43b65e;
extern unsigned short g_43b660;
extern unsigned int g_43b664;
extern unsigned short g_43b668;
extern unsigned int g_43ba34;
extern unsigned short g_43bdfc;
extern unsigned int g_43be28;
extern unsigned int g_43be2c;
extern unsigned int g_43be30;
extern unsigned short g_43be70;
extern unsigned int g_43be74;
extern unsigned int g_43be7c;
extern unsigned int g_43be80;
extern unsigned short g_43be84;
extern int g_43bea0;
extern unsigned short g_43c250;
extern unsigned short g_43c264;
extern unsigned int g_43c620;
extern char g_43c636;
extern unsigned short g_43c638;
extern unsigned int g_43c640;
extern unsigned short g_43c648;
extern unsigned short g_43c64a;
extern unsigned int g_43c64c;
extern unsigned short g_43ca00;
extern unsigned short g_43ca0a;
extern unsigned int g_43ca30;
extern char g_43ca34;
extern unsigned int g_43ca38;

void sub_4031f0(void)
{
    st_4031f0_0 *iter;  // ecx
    void* node;  // edi
    unsigned int v3;  // ecx
    void* iter1;  // edi
    unsigned int v5;  // ecx
    unsigned int *iter2;  // edi
    unsigned int v7;  // ecx
    unsigned int *m;  // edi
    unsigned int v9;  // ecx
    char *n;  // eax

    g_43ca0a = 0;
    g_43c250 = 1;
    g_43ca38 = 0;
    g_43c264 = 0;
    g_43b65c = 1;
    g_43c648 = 1;
    g_43c638 = 1;
    g_43b668 = 1;
    g_43b658 = 0;
    g_43b650 = 1;
    g_436f84 = 0;
    g_43b626 = 0;
    g_43236c = 0;
    g_43b65e = 0;
    g_43c64a = 0;
    g_43ca34 = 0;
    g_4324f2 = 640;
    g_432364 = 0;
    g_43b62a = 640;
    g_43b664 = 0;
    g_43b660 = 0;
    g_4324f4 = 480;
    g_43b62c = 480;
    g_43be84 = 0;
    g_436f87 = 0;
    g_43be70 = 0;
    g_43c636 = 0;
    g_43bdfc = 0;
    g_43238c = 0;
    g_43ca00 = 0;
    g_43be74 = 0;
    g_43235c = 0;
    g_43be7c = 0;
    g_434878 = 1;
    g_43b648 = 0;
    g_43b62e = 0;
    g_43c64c = 0;
    g_43c620 = 0;
    g_43be80 = 0;
    g_43be30 = 0;
    g_43c640 = 0;
    g_43ca30 = 0;
    g_43b654 = 0;
    g_43b64c = 0;
    g_432354 = 0;
    g_43ba34 = 0;
    iter = &g_434d32.field_0;
    g_434d4d = 0xff;
    g_434d4c = 0xff;
    g_434d4b = 0xff;
    g_434d4a = 0xff;
    do
    {
        iter->field_0 = 0xffff;
        iter = &iter->field_2;
        iter->field_1a = 0xffff;
    } while (iter < &g_434d3e.field_0);
    g_43be2c = 0xffffffff;
    g_43be28 = 0xffffffff;
    g_43b63c = 0xffffffff;
    g_43b638 = 0xffffffff;
    g_434d43 = 0xff;
    node = &g_434d60;
    g_435040 = 0;
    v3 = 52;
    g_43503e = 0;
    g_436f86 = 0;
    for (g_434d44 = 0; v3; node += 4)
    {
        v3 -= 1;
        *(unsigned int *)node = 0;
    }
    *(unsigned short *)node = 0;
    iter1 = &g_4370b0;
    for (v5 = 52; v5; iter1 += 4)
    {
        v5 -= 1;
        *(unsigned int *)iter1 = 0;
    }
    *(unsigned short *)iter1 = 0;
    iter2 = &g_434e3e;
    for (v7 = 128; v7; iter2 += 1)
    {
        v7 -= 1;
        *iter2 = 0;
    }
    m = &g_43718e;
    for (v9 = 128; v9; m += 1)
    {
        v9 -= 1;
        *m = 0;
    }
    n = &g_4285b8;
    do
    {
        *n = 0xff;
        n += 4;
        *(n - 3) = 0xff;
        *(n - 2) = 0xff;
        *(n - 1) = 1;
    } while (n < &g_428968);
    pal_set_text_colors();
    sub_4039e0(&g_434890, &g_4285b8);
    sub_4039e0(&g_428968, &g_434890);
    sub_4039e0(&g_43bea0, &g_434890);
    sub_406fa0();
    return;
}
