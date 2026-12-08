/* place_choice_run @ 0x410490 -- bytecode 2B: where-to-go choice */
typedef struct ustruct_3 {
    int field_0;
    unsigned int field_4;
    int field_8;
    unsigned int field_c;
} ustruct_3;

extern char g_434e10;
extern char g_434e11;
extern char g_434e1d;
extern unsigned short g_434e36;
extern unsigned short g_43be70;
extern unsigned int g_43be80;
extern unsigned short g_43c64a;
extern struct_g_43ca40 g_43ca40;

unsigned int place_choice_run(char *a0)
{
    int v6;  // esi
    short v7;  // dx
    unsigned int idx;  // ecx
    unsigned int v17;  // ebp
    unsigned int v18;  // ebx
    char *v8;  // edi
    char v9;  // al
    unsigned int v10;  // ebp
    char v11;  // cl
    unsigned int index;  // ebx
    unsigned int v13;  // ebx
    unsigned short i;  // dx
    unsigned int v15;  // 4109
    unsigned int v0;  // [bp-0x84]
    char v1[13];  // [bp-0x6d]
    char v2;  // [bp-0x60]
    char v3;  // [bp-0x54]
    char v4;  // [bp-0x48]
    char v5;  // [bp-0x30]

    v6 = 0;
    v7 = 0;
    v8 = a0 + 1;
    v9 = *(v8 - 1);
    *v1 = *v8;
    do
    {
        v10 = v7;
        v11 = (&g_434e11)[v10];
        if ((&g_434e11)[v10])
        {
            index = (short)v6;
            *(unsigned short *)&v6 = (unsigned short)v6 + 1;
            (&v3)[index] = v7;
            v1[1 + index] = v11;
            *(unsigned short *)&(&v4)[2 * index] = v9 * (&g_434e1d)[v10];
        }
        v7 += 1;
    } while (v7 < 12);
    sub_40e620(*&v1[0]);
    v13 = sub_41cdc0(g_43be80);
    sub_4121a0(16, 10, *(short *)(v13 + *&v1[0] * 2 + 2) + v13, 229, 228, 1, 1);
    blit_back_to_front(&g_43ca40.field_0);
    g_434e36 = g_434e36 + 12;
    if (g_43c64a)
    {
        sub_41cde0(g_43be80);
        return 0;
    }
    i = 0;
    v15 = _ccall(14, 14, (unsigned short)v6, 0, 0);
    if (!(v15 & 1))
    {
        do
        {
            idx = i;
            i += 1;
            v17 = *(short *)(v13 + v1[1 + idx] * 2 + 2);
            (&v2)[idx] = 1;
            *(unsigned int *)&(&v5)[4 * idx] = v17 + v13;
        } while ((short)v6 > (short)i);
    }
    g_43be70 = 0;
    v18 = sub_4157d0(&v5, v6, &v2, -0x1, 0, 1, 1) & 0xff;
    v0 = g_43be80;
    g_434e10 = (&v3)[v18];
    sub_41cde0(v0);
    g_43be70 = 0;
    if (!g_43c64a)
    {
        sub_40e620(*(int *)&v1[1 + v18]);
        return &v8[1 + *(short *)&(&v4)[2 * v18]];
    }
    return 0;
}
