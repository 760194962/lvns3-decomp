/* claw_effect @ 0x408920 -- bytecode 97: CLAW01W..04W.LFG + SE 18 */
typedef struct ustruct_3 {
    int field_0;
    unsigned int field_4;
    int field_8;
    unsigned int field_c;
} ustruct_3;

extern unsigned int g_front_buffer;
extern unsigned short g_pal_steps;

void claw_effect(void)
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
    pal_fade_dim_to_black(3);
    bg_free();
    buf_clear_show(g_front_buffer);
    se_load(18);
    i = 0;
    se_play(1, 0);
    do
    {
        v7 = tick();
        v8 = i + 1;
        str_format(&v4, "CLAW%02dW.LFG", i + 1);
        v2 = pak_load(&v4, &v3, 0);
        lfg_decode_handle(g_front_buffer, v2, 0, 0);
        handle_free(&v2);
        pal_restore();
        wait_since(v7, 2);
        blit_back_to_front(NULL);
        i = v8;
    } while (i < 4);
    pal_fade_to_black(1);
    se_wait_end();
    se_unload();
    bg_load(0);
    v9 = (unsigned int)buf_clear_show(g_front_buffer);
    v10 = _INSERT(v9, 0, g_pal_steps);
    pal_scale(v10, 0);
    return;
}
