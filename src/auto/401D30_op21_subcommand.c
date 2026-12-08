/* op21_subcommand @ 0x401D30 -- bytecode 21: sub-commands (08 = wait u32 ms) */
extern int g_43487c;
extern int g_43be7c;
extern unsigned short g_43c64a;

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
        g_43c64a = 1;
        return v0;
    case 1:
        sub_40e620(_INSERT(a0, 0, *v0));
        sub_41cdc0(g_43487c);
        v2 = sub_41cdc0(g_43be7c);
        v3 = _INSERT(v2, 0, v0[2]);
        *(unsigned short *)&v4 = v0[1];
        msg_show(_INSERT(0, 0, *v0), v4, v3);
        sub_41cde0(g_43be7c);
        sub_41cde0(g_43487c);
        return v0 + 3;
    case 2:
        sub_40e620(_INSERT(a0, 0, *v0));
        sub_41cdc0(g_43487c);
        v7 = sub_41cdc0(g_43be7c);
        v8 = _INSERT(v7, 0, v0[2]);
        *(unsigned short *)&v9 = v0[1];
        sub_401ff0(_INSERT(0, 0, *v0), v9, v8);
        sub_41cde0(g_43be7c);
        sub_41cde0(g_43487c);
        return v0 + 3;
    case 3:
        sub_402ba0();
        return v0;
    case 4: case 5: case 6: case 7:
        return v0;
    case 8:
        return sub_401e60(v0);
    default:
        return v0;
    }
}
