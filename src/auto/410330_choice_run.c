/* choice_run @ 0x410330 -- bytecode 24: choice */
typedef struct ustruct_3 {
    int field_0;
    unsigned int field_4;
    int field_8;
    unsigned int field_c;
} ustruct_3;

extern char g_choice_result;
extern unsigned short g_434e36;
extern unsigned short g_skip;
extern unsigned int g_msg_data;
extern unsigned short g_script_stop;
extern struct_g_43ca40 g_dirty_rect;

unsigned int choice_run(char *a0)
{
    char *v5;  // esi
    unsigned int v6;  // edi
    unsigned int v15;  // ebp
    unsigned short j;  // dx
    unsigned int v17;  // 4109
    unsigned int index;  // ecx
    unsigned int v19;  // ebx
    char v20;  // al
    int v7;  // edi
    char v8;  // bl
    char *v9;  // esi
    unsigned short i;  // dx
    unsigned int v11;  // 4109
    char v12;  // 4106
    char *v13;  // esi
    unsigned int idx;  // ecx
    unsigned int v0;  // [bp-0x74]
    char v1;  // [bp-0x60]
    char v2;  // [bp-0x54]
    char v3;  // [bp-0x48]
    char v4;  // [bp-0x30]

    v5 = a0 + 1;
    v7 = _INSERT(v6, 0, *v5);
    v8 = *(v5 - 1);
    v9 = v5 + 1;
    if ((short)v7 > 12)
        *(unsigned short *)&v7 = 12;
    i = 0;
    v11 = _ccall(14, 14, (unsigned short)v7, 0, 0);
    if (!(v11 & 1))
    {
        do
        {
            v12 = *v9;
            v13 = v9 + 1;
            idx = i;
            i += 1;
            v9 = v13 + 1;
            *(short *)&(&v3)[2 * idx] = *v13;
            (&v1)[idx] = v12;
        } while ((short)v7 > (short)i);
    }
    history_push(v8);
    v15 = mem_wire(g_msg_data);
    msg_run(16, 10, *(short *)(v15 + v8 * 2 + 2) + v15, 229, 228, 1, 1);
    blit_back_to_front(&g_dirty_rect.field_0);
    g_434e36 = g_434e36 + 12;
    if (g_script_stop)
    {
        mem_unwire(g_msg_data);
        return 0;
    }
    j = 0;
    v17 = _ccall(14, 14, (unsigned short)v7, 0, 0);
    if (!(v17 & 1))
    {
        do
        {
            index = j;
            j += 1;
            v19 = *(short *)(v15 + (&v1)[index] * 2 + 2);
            (&v2)[index] = 1;
            *(unsigned int *)&(&v4)[4 * index] = v19 + v15;
        } while ((short)v7 > (short)j);
    }
    g_skip = 0;
    v20 = menu_run(&v4, v7, &v2, -0x1, 0, 1, 1);
    v0 = g_msg_data;
    g_choice_result = v20;
    mem_unwire(v0);
    g_skip = 0;
    if (!g_script_stop)
    {
        history_push(*(int *)&(&v1)[g_choice_result]);
        return &v9[*(short *)&(&v3)[2 * g_choice_result]];
    }
    return 0;
}
