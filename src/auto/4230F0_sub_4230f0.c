/* sub_4230f0 @ 0x4230F0 */
typedef struct st_4230f0_0 {
    char padding_0[16];
    char field_10;
    char padding_11[1023];
    char field_410;
    char padding_411[1023];
    unsigned int field_810;
} st_4230f0_0;

extern unsigned int g_42f378;

void sub_4230f0(st_4230f0_0 *a0, unsigned int a1, char *a2)
{
    st_4230f0_0 *v0;  // ecx

    v0 = &a0->padding_0[(int)(a1 - a0->field_810) >> 12];
    v0->field_10 = v0->field_10 + *a2;
    *a2 = 0;
    v0->field_410 = 241;
    if (v0->field_10 != 240)
        return;
    g_42f378 = g_42f378 + 1;
    if (g_42f378 != 32)
        return;
    sub_422fb0(16);
    return;
}
