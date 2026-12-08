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
extern unsigned short g_skip;
extern unsigned int g_msg_data;
extern unsigned short g_script_stop;
extern struct_g_43ca40 g_dirty_rect;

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
    history_push(*&v1[0]);
    v13 = mem_wire(g_msg_data);
    msg_run(16, 10, *(short *)(v13 + *&v1[0] * 2 + 2) + v13, 229, 228, 1, 1);
    blit_back_to_front(&g_dirty_rect.field_0);
    g_434e36 = g_434e36 + 12;
    if (g_script_stop)
    {
        mem_unwire(g_msg_data);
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
    g_skip = 0;
    v18 = menu_run(&v5, v6, &v2, -0x1, 0, 1, 1) & 0xff;
    v0 = g_msg_data;
    g_434e10 = (&v3)[v18];
    mem_unwire(v0);
    g_skip = 0;
    if (!g_script_stop)
    {
        history_push(*(int *)&v1[1 + v18]);
        return &v8[1 + *(short *)&(&v4)[2 * v18]];
    }
    return 0;
}
