/* Leaf logo, opening movie, start menu */
#include "match.h"

typedef struct {
    WORD x, y, w, h;
} NameHdr;

extern PALETTEENTRY g_pal_cur[];
extern BYTE g_start_enable[];
extern DWORD g_op_credit_mask[16][4];
extern BYTE g_save_slot;
extern HWND g_hwnd;
extern BYTE g_disp_state;
extern HGLOBAL g_event_data;
#include "state.h"
extern DWORD g_op_clock;
extern WORD g_logo_deltas[5][3];
extern int g_op_flare_vel[3][2];
extern HGLOBAL g_op_name_buf;
extern WORD g_force_fade;
extern WORD g_weather_erase;
extern WORD g_script_stop;
extern BYTE g_prev_empty;
extern int g_op_credit_step;
extern BYTE * g_start_items[];
extern int g_op_flare_wh[3][2];
extern DWORD g_op_t2_title;
extern HGLOBAL g_op_flares[3];
extern WORD g_game_mode;
extern WORD g_pal_steps;
extern WORD g_in_transition;
extern NameHdr g_op_name_hdr;
extern WORD g_bpp;
extern WORD g_can_skip;
extern WORD g_weather_draw_only;
extern int g_op_flare_whitened;

// SYMBOL 0x434C40 g_state
// SYMBOL 0x43948F g_prev_empty
// SYMBOL 0x429150 g_start_items
// SYMBOL 0x425B78 g_start_enable
// SYMBOL 0x425B80 g_logo_deltas
// SYMBOL 0x43DCA4 g_op_clock
// SYMBOL 0x425C28 g_op_t2_title
// SYMBOL 0x43DCA0 g_op_name_buf
// SYMBOL 0x43DC9C g_op_credit_step
// SYMBOL 0x43DC78 g_op_name_hdr
// SYMBOL 0x425E60 g_op_credit_mask
// SYMBOL 0x425E10 g_op_flare_wh
// SYMBOL 0x425E40 g_op_flare_vel
// SYMBOL 0x425E58 g_op_flare_whitened
// SYMBOL 0x43DC90 g_op_flares

#define MSG_X (*(WORD *)&g_state.vars[212])
#define MSG_Y (*(WORD *)&g_state.vars[214])
#define DIB_PIXELS 0x428

HGLOBAL mem_alloc(DWORD size, char *tag);
HGLOBAL pak_load(char *name, DWORD *size, int which);
DWORD   tick(void);
void    wait_ticks(short n);
void    wait_since(DWORD t0, short n);
void    input_clear(void);
void    handle_free(HGLOBAL *h);
void    lfg_decode_handle(HGLOBAL buf, HGLOBAL img, short x, short y);
void    blit_back_to_front(RECT *r);
void    buf_fill_rect(HGLOBAL h, short x0, short y0, short x1, short y1, WORD c);
void    buf_copy(HGLOBAL dst, HGLOBAL src);
void    buf_clear_show(HGLOBAL h);
void    fill_buffer(HGLOBAL h);
void    pal_copy_all(PALETTEENTRY *dst, PALETTEENTRY *src);
void    pal_set_black(void);
void    pal_restore(void);
void    pal_dim(void);
void    pal_whiten(short a, short b);
void    pal_fade_to_white(short units);
void    pal_fade_from_white(short units);
void    pal_fade_to_black(short units);
void    pal_fade_from_black(short units);
void    pal_fade_dim_to_black(int units);
void    cd_play(BYTE track, int loop);
void    cd_fade_out(void);
void    weather_set(BYTE mode);
void    weather_redraw(void);
void    weather_stop(void);
void    opening_flares(int row);
void    opening_credit(int row);
void    title_logo(void);
void    trans_in(short n);
void    trans_out(short n);
void    trans_in_fade(void);
void    trans_out_fade(void);
void    show_back(void);
void    bg_load(BYTE id);
void    name_entry(void);
void    game_load(int which);
void    script_load(WORD n, int keep);
void    script_run(void);
short   save_slot_menu(int saving);
short   save_read_slot(WORD slot);
void    save_inherit_flags(void);
void    sys_load_merge(void);
short   menu_run(BYTE **items, WORD n, BYTE *en, int def, int a, int b, int c);

CTX(13, 1, leaf_logo_cycle)


// FUNCTION 0x4067B0
void leaf_logo_cycle(PALETTEENTRY *p, short step)
{
    int n;

    if (step < 0) {
        p->peRed = p->peGreen = p->peBlue = 255;
        return;
    }
    n = (short)(step / 5);
    if (n < 5) {
        p->peRed += g_logo_deltas[n][0];
        p->peGreen += g_logo_deltas[n][1];
        p->peBlue += g_logo_deltas[n][2];
    }
}

CTX(6, 5, leaf_logo)


// FUNCTION 0x406810
void leaf_logo(void)
{
    short n;
    DWORD size;
    short j;
    HGLOBAL lfg;
    short m;
    short d;
    DWORD t0;
    short i;
    PALETTEENTRY save[236];

    pal_set_black();
    lfg = pak_load("LEAF.LFG", &size, 0);
    buf_fill_rect(g_front_buffer, 0, 0, 639, 479, 15);
    lfg_decode_handle(g_front_buffer, lfg, 0, 40);
    handle_free(&lfg);
    blit_back_to_front(NULL);
    pal_copy_all(save, g_pal_cur);
    for (i = 0; i < 16; i++)
        g_pal_cur[i].peBlue = g_pal_cur[i].peGreen = g_pal_cur[i].peRed = 0;
    cd_play(0, 0);
    pal_fade_to_white(2);
    wait_ticks(10);
    pal_copy_all(g_pal_cur, save);
    for (i = 5; i < 16; i++)
        g_pal_cur[i].peBlue = g_pal_cur[i].peGreen = g_pal_cur[i].peRed = 255;
    pal_fade_from_white(2);
    for (n = 0; n < 80; n++) {
        t0 = tick();
        if (n == 50)
            g_pal_cur[14].peBlue = g_pal_cur[14].peGreen = g_pal_cur[14].peRed = 208;
        for (j = 5; j < 14; j++) {
            d = n + j - 20;
            if (d & 1)
                leaf_logo_cycle(&g_pal_cur[j], (short)(d / 2));
        }
        pal_restore();
        wait_since(t0, 5);
    }
    for (m = 0; m < 150; m += 6) {
        t0 = tick();
        for (j = 0; j < 6; j++) {
            d = m - j * 5;
            if (d >= 0) {
                buf_fill_rect(g_front_buffer, 0, d, 639, d, 0);
                buf_fill_rect(g_front_buffer, 0, (short)(479 - d), 639, (short)(479 - d), 0);
            }
        }
        wait_since(t0, 1);
        blit_back_to_front(NULL);
    }
    wait_ticks(90);
    pal_fade_to_black(2);
    buf_clear_show(g_front_buffer);
}
