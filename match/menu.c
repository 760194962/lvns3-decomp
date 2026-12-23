/* Choices, confirm box, album menu, music room, claw effect */
#include "match.h"
extern BYTE g_msg_music_playing[];
extern HGLOBAL g_msg_data;
extern BYTE g_msg_music_line[];
extern char g_name_claw[];
extern BYTE g_place_result;
extern WORD g_pal_steps;
extern HGLOBAL g_font;
extern BYTE g_choice_result;
extern BYTE g_music_enable[];
extern BYTE g_place_jumps[12];
extern BYTE g_msg_music_title[];
extern BYTE * g_album_items[];
extern WORD g_script_stop;
extern BYTE g_msg_music_select[];
extern BYTE g_place_msgs[12];
extern BYTE g_msg_album_title[];
extern BYTE g_album_enable[];
extern BYTE g_msg_yes_no[];
extern BYTE g_confirm_enable[];
#include "state.h"
extern BYTE * g_confirm_items[];
extern BYTE g_music_room_list[];
extern BYTE * g_music_items[];

// SYMBOL 0x434C40 g_state
// SYMBOL 0x434DF0 g_choice_result
// SYMBOL 0x434E10 g_place_result
// SYMBOL 0x434E11 g_place_msgs
// SYMBOL 0x434E1D g_place_jumps
// SYMBOL 0x4293A0 g_confirm_items
// SYMBOL 0x42783C g_confirm_enable
// SYMBOL 0x429370 g_msg_yes_no
// SYMBOL 0x429028 g_msg_album_title
// SYMBOL 0x429548 g_album_items
// SYMBOL 0x427840 g_album_enable
// SYMBOL 0x429768 g_msg_music_title
// SYMBOL 0x429788 g_msg_music_playing
// SYMBOL 0x429798 g_msg_music_select
// SYMBOL 0x4297A8 g_msg_music_line
// SYMBOL 0x429860 g_music_items
// SYMBOL 0x425BEC g_music_enable
// SYMBOL 0x428EB8 g_name_claw


#define MSG_X (*(WORD *)&g_state.vars[212])
#define MSG_Y (*(WORD *)&g_state.vars[214])

void    msg_run(short x, short y, BYTE *msg, WORD fg, WORD shadow, int a, int b);
short   menu_run(BYTE **items, WORD n, BYTE *enable, short def, int a, int b, int c);
void    history_push(BYTE msg);
BYTE   *mem_wire(HGLOBAL h);
void    mem_unwire(HGLOBAL h);
void    msg_show(WORD msg, WORD a, WORD b);
void    msg_show_wave_v(WORD msg, WORD a, WORD b);
void    title2_card(void);
BYTE   *op21_wait_ms(BYTE *p);
void    blit_back_to_front(RECT *r);
void    buf_copy(HGLOBAL dst, HGLOBAL src);
void    buf_clear_show(HGLOBAL h);
void    show_back(void);
void    bg_load(BYTE n);
void    bg_free(void);
void    trans_in(short n);
void    trans_out(short n);
void    wait_ticks(int n);
int     wait_ticks_or_click(int n);
int     wait_since(int from, int n);
int     tick(void);
void    pal_dim(void);
void    pal_restore(void);
void    pal_scale(short mul, short add);
void    pal_fade_to_black(short n);
void    pal_fade_dim_to_black(int n);
void    weather_set(int kind);
void    weather_stop(void);
void    cd_play(BYTE track, int loop);
void    cd_stop(void);
void    cd_fade_out(void);
void    se_load(BYTE n);
void    se_play(WORD loops, WORD param);
void    se_wait_end(void);
void    se_unload(void);
void    album_viewer(void);
void    album_sort(void);
void    album_init(void);
void    album_date_setting(void);
void    album_rate(void);
void    music_room_draw_track(WORD n, WORD y);
int     str_format(char *buf, char *fmt, ...);
HGLOBAL pak_load(char *name, DWORD *size, int which);
void    lfg_decode_handle(HGLOBAL buf, HGLOBAL img, short x, short y);
void    handle_free(HGLOBAL *h);

CTX(2, 7, op21_subcommand)


// FUNCTION 0x401D30
BYTE *op21_subcommand(BYTE *p)
{
    switch (*p++) {
    case 0:
        g_script_stop = 1;
        break;
    case 1:
        history_push(*p);
        mem_wire(g_front_buffer);
        mem_wire(g_font);
        msg_show(p[0], p[1], p[2]);
        mem_unwire(g_font);
        mem_unwire(g_front_buffer);
        p += 3;
        break;
    case 2:
        history_push(*p);
        mem_wire(g_front_buffer);
        mem_wire(g_font);
        msg_show_wave_v(p[0], p[1], p[2]);
        mem_unwire(g_font);
        mem_unwire(g_front_buffer);
        p += 3;
        break;
    case 3:
        title2_card();
        break;
    case 8:
        p = op21_wait_ms(p);
        break;
    }
    return p;
}

CTX(2, 8, music_room)


// FUNCTION 0x406C70
int music_room(void)
{
    short track, r;

    track = 0;
    bg_load(11);
    cd_stop();
    cd_play(0, 0);
    weather_set(4);
    trans_in(0);
    wait_ticks(30);
    pal_dim();
    msg_run(260, 80, g_msg_music_title, 0xE5, 0xE4, 0, 0);
    blit_back_to_front(&g_dirty_rect);
    msg_run(96, 150, g_msg_music_playing, 0xE5, 0xE4, 0, 0);
    msg_run(96, 180, g_msg_music_line, 0xE5, 0xE4, 0, 0);
    blit_back_to_front(&g_dirty_rect);
    music_room_draw_track(0, 150);
    msg_run(96, 250, g_msg_music_select, 0xE5, 0xE4, 0, 0);
    msg_run(96, 280, g_msg_music_line, 0xE5, 0xE4, 0, 0);
    blit_back_to_front(&g_dirty_rect);
    music_room_draw_track(0, 250);
    for (;;) {
        r = menu_run(g_music_items, 4, g_music_enable, -1, 1, 0, 0);
        if (r == -1)
            break;
        switch (r) {
        case 0:
            track--;
            if (track < 0)
                track = 33;
            music_room_draw_track(track, 250);
            break;
        case 1:
            music_room_draw_track(track, 150);
            cd_stop();
            cd_play(g_music_room_list[track], 0);
            break;
        case 2:
            cd_fade_out();
            break;
        case 3:
            track++;
            if (track >= 34)
                track = 0;
            music_room_draw_track(track, 250);
            break;
        }
    }
    trans_out(0);
    cd_stop();
    weather_stop();
    return 1;
}


// FUNCTION 0x408920
void claw_effect(void)
{
    int t;
    DWORD len;
    HGLOBAL h;
    char name[80];
    short i;

    show_back();
    pal_fade_dim_to_black(3);
    bg_free();
    buf_clear_show(g_front_buffer);
    se_load(18);
    se_play(1, 0);
    for (i = 0; i < 4; i++) {
        t = tick();
        str_format(name, g_name_claw, i + 1);
        h = pak_load(name, &len, 0);
        lfg_decode_handle(g_front_buffer, h, 0, 0);
        handle_free(&h);
        pal_restore();
        wait_since(t, 2);
        blit_back_to_front(NULL);
    }
    pal_fade_to_black(1);
    se_wait_end();
    se_unload();
    bg_load(0);
    buf_clear_show(g_front_buffer);
    pal_scale(g_pal_steps, 0);
}

CTX(8, 1, confirm_dialog)

CTX(8, 0, confirm_dialog)

CTX(1, 0, confirm_dialog)


// FUNCTION 0x410240
char confirm_dialog(BYTE *msg)
{
    WORD r;

    buf_copy(g_front_buffer, g_back_buffer);
    blit_back_to_front(NULL);
    MSG_Y = 144;
    MSG_X = 224;
    msg_run(224, 144, msg, 0xE5, 0xE4, 0, 0);
    MSG_X = 224;
    msg_run(224, MSG_Y, g_msg_yes_no, 0xE5, 0xE4, 0, 0);
    blit_back_to_front(&g_dirty_rect);
    MSG_X = 272;
    MSG_Y += 8;
    r = menu_run(g_confirm_items, 2, g_confirm_enable, 1, 1, 0, 1);
    buf_copy(g_front_buffer, g_back_buffer);
    blit_back_to_front(NULL);
    return r == 0;
}

CTX(12, 4, choice_run)

CTX(8, 2, choice_run)

CTX(2, 1, choice_run)


// FUNCTION 0x410330
BYTE *choice_run(BYTE *p)
{
    BYTE *t;
    BYTE *text[12];
    short jump[12];
    short i;
    BYTE enable[12];
    short n;
    BYTE *base;
    BYTE id[12];
    BYTE msg;

    msg = *p++;
    n = *p++;
    if (n > 12)
        n = 12;
    for (i = 0; i < n; i++) {
        id[i] = *p++;
        jump[i] = (char)*p++;
    }
    history_push(msg);
    base = mem_wire(g_msg_data);
    t = base + ((WORD *)(base + 2))[msg];
    msg_run(16, 10, t, 0xE5, 0xE4, 1, 1);
    blit_back_to_front(&g_dirty_rect);
    MSG_Y += 12;
    if (g_script_stop) {
        mem_unwire(g_msg_data);
        return NULL;
    }
    for (i = 0; i < n; i++) {
        text[i] = base + ((WORD *)(base + 2))[id[i]];
        enable[i] = 1;
    }
    g_skip = 0;
    n = g_choice_result = (BYTE)menu_run(text, n, enable, -1, 0, 1, 1);
    mem_unwire(g_msg_data);
    g_skip = 0;
    if (g_script_stop)
        return NULL;
    history_push(id[n]);
    return p + jump[n];
}

CTX(13, 3, place_choice_run)

CTX(6, 7, place_choice_run)

CTX(1, 3, place_choice_run)


// FUNCTION 0x410490
BYTE *place_choice_run(BYTE *p)
{
    BYTE len;
    BYTE msg;
    BYTE place[12];
    BYTE enable[12];
    BYTE id[12];
    BYTE *text[12];
    int r;
    BYTE *t;
    short jump[12];
    short i;
    BYTE *base;
    short n;

    len = *p++;
    msg = *p++;
    n = 0;
    for (i = 0; i < 12; i++) {
        if (g_place_msgs[i]) {
            place[n] = (BYTE)i;
            id[n] = g_place_msgs[i];
            jump[n] = g_place_jumps[i] * len;
            n++;
        }
    }
    history_push(msg);
    base = mem_wire(g_msg_data);
    t = base + ((WORD *)(base + 2))[msg];
    msg_run(16, 10, t, 0xE5, 0xE4, 1, 1);
    blit_back_to_front(&g_dirty_rect);
    MSG_Y += 12;
    if (g_script_stop) {
        mem_unwire(g_msg_data);
        return NULL;
    }
    for (i = 0; i < n; i++) {
        text[i] = base + ((WORD *)(base + 2))[id[i]];
        enable[i] = 1;
    }
    g_skip = 0;
    r = (BYTE)menu_run(text, n, enable, -1, 0, 1, 1);
    g_place_result = place[r];
    mem_unwire(g_msg_data);
    g_skip = 0;
    if (g_script_stop)
        return NULL;
    history_push(id[r]);
    return p + jump[r];
}

CTX(1, 4, album_menu)

CTX(5, 9, album_menu)

CTX(4, 8, album_menu)


// FUNCTION 0x410A90
int album_menu(void)
{
    short r;
    int shown;

    cd_play(29, 1);
    shown = 0;
    r = 0;
    for (;;) {
        if (!shown) {
            bg_load(49);
            shown = 1;
            trans_in(0);
            wait_ticks_or_click(30);
            pal_dim();
        }
        msg_run(232, 128, g_msg_album_title, 0xE5, 0xE4, 0, 0);
        blit_back_to_front(&g_dirty_rect);
        MSG_X = 240;
        MSG_Y = 180;
        r = menu_run(g_album_items, 6, g_album_enable, r, 1, 0, 1);
        if (r == 5 || r == -1)
            break;
        switch (r) {
        case 0:
            shown = 0;
            album_viewer();
            break;
        case 1:
            album_sort();
            break;
        case 2:
            album_init();
            break;
        case 3:
            album_date_setting();
            break;
        case 4:
            album_rate();
            break;
        }
    }
    trans_out(0);
    cd_fade_out();
    return 1;
}
