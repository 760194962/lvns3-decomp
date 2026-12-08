/* op21_subcommand @ 0x401D30 -- bytecode 21: sub-commands (08 = wait u32 ms) */
extern int g_front_buffer;
extern int g_font;
extern unsigned short g_script_stop;

char * op21_subcommand(char *a0)
{
    char *v0;  // esi
    unsigned int v2;  // eax
    int v3;  // eax
    int v4;  // ecx
    unsigned int v7;  // eax
    int v8;  // eax
    int v9;  // ecx

    v0 = a0 + 1;
    switch (*a0)
    {
    case 0:
        g_script_stop = 1;
        return v0;
    case 1:
        history_push(_INSERT(a0, 0, *v0));
        mem_wire(g_front_buffer);
        v2 = mem_wire(g_font);
        v3 = _INSERT(v2, 0, v0[2]);
        *(unsigned short *)&v4 = v0[1];
        msg_show(_INSERT(0, 0, *v0), v4, v3);
        mem_unwire(g_font);
        mem_unwire(g_front_buffer);
        return v0 + 3;
    case 2:
        history_push(_INSERT(a0, 0, *v0));
        mem_wire(g_front_buffer);
        v7 = mem_wire(g_font);
        v8 = _INSERT(v7, 0, v0[2]);
        *(unsigned short *)&v9 = v0[1];
        msg_show_wave_v(_INSERT(0, 0, *v0), v9, v8);
        mem_unwire(g_font);
        mem_unwire(g_front_buffer);
        return v0 + 3;
    case 3:
        title2_card();
        return v0;
    case 4: case 5: case 6: case 7:
        return v0;
    case 8:
        return op21_wait_ms(v0);
    default:
        return v0;
    }
}
