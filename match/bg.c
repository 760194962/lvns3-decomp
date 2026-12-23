#include "match.h"
extern WORD g_game_mode;
extern BYTE g_date_shown;
extern RECT g_blit_rect;
extern HGLOBAL g_msg_data;
extern HGLOBAL g_event_data;
extern char g_bg_time_suffix[];
extern short g_menu_height;
extern PALETTEENTRY g_pal_prev[];
extern WORD g_fb_width;
extern WORD g_can_skip;
extern WORD g_fb_height;
extern HGLOBAL g_bg_buf;
#include "state.h"
extern WORD g_window_mode;
extern int g_cd_state;
extern PALETTEENTRY g_pal_bg[];
extern PALETTEENTRY g_pal_base[];
extern PALETTEENTRY g_pal_cur[];
extern volatile WORD g_client_h;
extern DWORD g_chr_pal_slot[2];
extern volatile WORD g_client_w;
extern HWND g_hwnd;

// SYMBOL 0x425B60 g_bg_time_suffix
// SYMBOL 0x434890 g_pal_cur
// SYMBOL 0x43C270 g_pal_prev
// SYMBOL 0x43BEA0 g_pal_bg
// SYMBOL 0x43B680 g_pal_base
// SYMBOL 0x43BE28 g_chr_pal_slot
// SYMBOL 0x43BE84 g_game_mode
// SYMBOL 0x434C40 g_state
// SYMBOL 0x4324F9 g_date_shown
// SYMBOL 0x432510 g_blit_rect
// SYMBOL 0x43BA30 g_window_mode
// SYMBOL 0x436F88 g_menu_height
// SYMBOL 0x41DD20 str_format
// SYMBOL 0x434880 g_cd_state


int     str_format(char *buf, char *fmt, ...);
void    game_exit(char *msg);
HGLOBAL pak_load(char *name, DWORD *size, int which);
HGLOBAL mem_alloc(DWORD size, char *tag);
int     mem_free(HGLOBAL h);
void    handle_free(HGLOBAL *h);
void    pal_copy_all(PALETTEENTRY *dst, PALETTEENTRY *src);
void    pal_copy_range(PALETTEENTRY *dst, PALETTEENTRY *src, int first, int count);
void    pal_apply_filter(BYTE kind, int fade);
void    pal_set_entry(PALETTEENTRY *p, BYTE r, BYTE g, BYTE b);
void    pal_fade_to_white(short units);
void    pal_fade_from_white(short units);
void    blood_slash(int mode);
void    fill_buffer(HGLOBAL h);
void    buf_fill_rect(HGLOBAL h, int x0, int y0, int x1, int y1, short colour);
int     lf2_draw(HGLOBAL dib, HGLOBAL lf2, short x, short y, int base);
void    weather_set_palette(BYTE bg, PALETTEENTRY *pal);
void    weather_set(BYTE mode);
void    weather_stop(void);
void    show_back(void);
void    wait_ticks(short n);
void    chr_pal_gc(void);
void    chr_pal_lock(int mode);
void    screen_fill(WORD colour);
void    bg_backup(HGLOBAL dst, HGLOBAL src);
void    bg_restore(HGLOBAL dst, HGLOBAL src);
void    bg_restore_col(HGLOBAL dst, HGLOBAL src, short x);
HGLOBAL lzss_decode_alloc(BYTE *src, char *tag);
void    cd_fade_out(void);

#define DIB_PIXELS 0x428


// FUNCTION 0x402B50
void buf_clear_hi_bit(HGLOBAL h)
{
    BYTE *p;

    p = (BYTE *)mem_lock(h) + DIB_PIXELS;
    __asm {
        pushfd
        pushad
        cld
        mov ecx, 76800
        mov edi, p
        mov eax, 7F7F7F7Fh
    next:
        and dword ptr [edi], eax
        add edi, 4
        loop next
        popad
        popfd
    }
    mem_unlock(h);
}


// FUNCTION 0x402BA0
void title2_card(void)
{
    HGLOBAL h;
    DWORD   len;

    pal_fade_to_white(1);
    pal_set_entry(g_pal_cur, 255, 254, 253);
    buf_fill_rect(g_back_buffer, 0, 0, 639, 479, 0);
    h = pak_load("title2.lf2", &len, 0);
    lf2_draw(g_back_buffer, h, 0, 0, 124);
    handle_free(&h);
    show_back();
    wait_ticks(100);
    weather_set(4);
    pal_fade_from_white(2);
    wait_ticks(300);
    pal_fade_to_white(2);
    weather_stop();
}

CTX(9, 3, script_load)


// FUNCTION 0x402C70
void script_load(WORD n, BYTE start)
{
    DWORD len;
    HGLOBAL h;
    BYTE *p;
    HMENU menu;
    char name[32];

    if (!(g_state.seen[(WORD)(n >> 3)] & (1 << (n & 7))) && (n < 0x20 || n >= 0x80)) {
        menu = GetMenu(g_hwnd);
        EnableMenuItem(menu, 40030, MF_GRAYED | MF_DISABLED);
        DrawMenuBar(g_hwnd);
        g_skip = g_can_skip = 0;
    } else {
        menu = GetMenu(g_hwnd);
        EnableMenuItem(menu, 40030, MF_ENABLED);
        DrawMenuBar(g_hwnd);
        g_can_skip = 1;
    }
    if ((g_state.script_num & ~7) < 0x1000)
        g_state.seen[(WORD)(g_state.script_num >> 3)] |= 1 << (g_state.script_num & 7);
    if (g_state.script_num != n) {
        handle_free(&g_event_data);
        handle_free(&g_msg_data);
        str_format(name, "%04x.SCN", n);
        h = pak_load(name, &len, 1);
        p = mem_lock(h);
        g_event_data = lzss_decode_alloc(p + ((WORD *)p)[0] * 16, "EVENT DATA");
        g_msg_data = lzss_decode_alloc(p + ((WORD *)p)[1] * 16, "MESSAGE DATA");
        mem_unlock(h);
        mem_free(h);
        g_state.script_num = n;
    }
    if (start) {
        g_date_shown = 0;
        if (g_cd_state != 1)
            cd_fade_out();
        g_state.script_pos = ((WORD *)mem_lock(g_event_data))[1];
        mem_unlock(g_event_data);
        g_state.vars[0x8D] = 1;
    }
}

CTX(13, 9, script_unload)


// FUNCTION 0x402E50
void script_unload(WORD n)
{
    if (g_state.script_num != n) {
        handle_free(&g_event_data);
        handle_free(&g_msg_data);
        g_state.script_num = 0xFFFF;
    }
}


// FUNCTION 0x404190
void blit_back_to_front(RECT *r)
{
    if (!r) {
        InvalidateRect(g_hwnd, NULL, FALSE);
    } else {
        if (r->left > r->right || r->top > r->bottom)
            return;
        g_blit_rect.left = g_client_w * r->left / g_fb_width;
        g_blit_rect.right = g_client_w * r->right / g_fb_width + 1;
        if (g_window_mode == 40000) {
            g_blit_rect.top = (r->top - g_menu_height) * g_client_h / g_fb_height;
            g_blit_rect.bottom = (r->bottom - g_menu_height) * g_client_h / g_fb_height + 1;
        } else {
            g_blit_rect.top = g_client_h * r->top / g_fb_height;
            g_blit_rect.bottom = g_client_h * r->bottom / g_fb_height + 1;
        }
        InvalidateRect(g_hwnd, &g_blit_rect, FALSE);
        r->left = 640;
        r->top = 480;
        r->right = 0;
        r->bottom = 0;
    }
    UpdateWindow(g_hwnd);
}


// FUNCTION 0x4042C0
short sjis_strlen(BYTE *s)
{
    short n;
    BYTE  c;

    n = 0;
    while ((c = *s++) != 0) {
        if (c < 0x80) {
            n++;
        } else {
            n += 2;
            s++;
        }
    }
    return n;
}

CTX(5, 1, bg_load)


// FUNCTION 0x405930
void bg_load(BYTE id)
{
    short scene;
    DWORD len;
    int i;
    char name[32];
    HGLOBAL h;
    short time;

    pal_copy_all(g_pal_prev, g_pal_cur);
    g_state.cg_v = 0xFF;
    g_state.cg_h = 0xFF;
    for (i = 0; i < 6; i++) {
        g_state.chr_order[i] = 0xFFFF;
        g_state.chr_id[i] = 0xFFFF;
    }
    g_chr_pal_slot[0] = g_chr_pal_slot[1] = 0xFFFFFFFF;
    g_state.color_filter = 0;
    g_state.bg_stored = id;
    if (g_bg_buf)
        handle_free(&g_bg_buf);
    if (id == 0) {
        g_pal_cur[0].peRed = g_pal_cur[0].peGreen = g_pal_cur[0].peBlue = 0;
        screen_fill(0);
    } else if (id == 254) {
        g_pal_cur[0].peRed = g_pal_cur[0].peGreen = g_pal_cur[0].peBlue = 255;
        screen_fill(0);
    } else if (id == 253) {
        g_pal_cur[0].peRed = 255;
        g_pal_cur[0].peGreen = g_pal_cur[0].peBlue = 0;
        screen_fill(0);
    } else if (id == 252) {
        blood_slash(0);
    } else if (id == 251) {
        g_pal_cur[0].peRed = 255;
        g_pal_cur[0].peGreen = 120;
        g_pal_cur[0].peBlue = 0;
        screen_fill(0);
    } else {
        scene = id % 50;
        time = id / 50;
        if (g_game_mode == 4) {
            if (scene != 17 && scene != 18 && scene != 33 && scene != 34) {
                if (scene == 20 || scene == 32 || scene == 35 || scene == 36) {
                    if (g_state.vars[0xAB] <= 31) {
                        scene = 36;
                        g_state.vars[0xC9] = 0;
                    } else if (g_state.vars[0xAB] <= 46) {
                        scene = 32;
                        g_state.vars[0xC9] = 4;
                    } else if (g_state.vars[0xAB] <= 58) {
                        scene = 20;
                        g_state.vars[0xC9] = 7;
                    } else {
                        scene = 35;
                        g_state.vars[0xC9] = 0;
                    }
                }
            } else {
                if (g_state.vars[0xAB] <= 31) {
                    scene = 34;
                    g_state.vars[0xC9] = 0;
                } else if (g_state.vars[0xAB] <= 46) {
                    scene = 17;
                    g_state.vars[0xC9] = 4;
                } else if (g_state.vars[0xAB] <= 58) {
                    scene = 33;
                    g_state.vars[0xC9] = 7;
                } else {
                    scene = 18;
                    g_state.vars[0xC9] = 0;
                }
            }
        }
        str_format(name, "S%02d%c.LF2", scene, g_bg_time_suffix[time]);
        h = pak_load(name, &len, 0);
        fill_buffer(g_back_buffer);
        lf2_draw(g_back_buffer, h, 0, 0, 0);
        handle_free(&h);
        weather_set_palette(id, g_pal_cur);
    }
    g_bg_buf = mem_alloc(307200, "BACK GRP");
    bg_backup(g_bg_buf, g_back_buffer);
    g_state.bg_shown = id;
    g_state.bg_stored = id;
    pal_copy_all(g_pal_bg, g_pal_cur);
    pal_copy_range(g_pal_base, g_pal_cur, 0, 124);
    if (g_state.vars[0x8E]) {
        pal_apply_filter(g_state.vars[0x8E], 0);
        g_state.vars[0x8E] = 0;
    }
}


// FUNCTION 0x405C40
void bg_erase(BYTE mode)
{
    int i;

    pal_copy_range(g_pal_cur, g_pal_bg, 0, 124);
    if (g_bg_buf) {
        switch (mode) {
        case 0:
            bg_restore(g_back_buffer, g_bg_buf);
            g_state.bg_shown = g_state.bg_stored;
            for (i = 0; i < 6; i++) {
                g_state.chr_order[i] = 0xFFFF;
                g_state.chr_id[i] = 0xFFFF;
            }
            g_chr_pal_slot[0] = g_chr_pal_slot[1] = 0xFFFFFFFF;
            break;
        case 1:
            bg_restore_col(g_back_buffer, g_bg_buf, 0);
            for (i = 0; i < 6; i += 3) {
                g_state.chr_order[i] = 0xFFFF;
                g_state.chr_id[i] = 0xFFFF;
            }
            chr_pal_gc();
            break;
        case 2:
            bg_restore_col(g_back_buffer, g_bg_buf, 320);
            for (i = 1; i < 6; i += 3) {
                g_state.chr_order[i] = 0xFFFF;
                g_state.chr_id[i] = 0xFFFF;
            }
            chr_pal_gc();
            break;
        case 3:
            bg_restore_col(g_back_buffer, g_bg_buf, 160);
            for (i = 0; i < 6; i++) {
                g_state.chr_order[i] = 0xFFFF;
                g_state.chr_id[i] = 0xFFFF;
            }
            g_chr_pal_slot[0] = g_chr_pal_slot[1] = 0xFFFFFFFF;
            break;
        }
        pal_copy_range(g_pal_cur, g_pal_bg, 0, 124);
    } else {
        fill_buffer(g_back_buffer);
    }
}


// FUNCTION 0x405DB0
void bg_free(void)
{
    handle_free(&g_bg_buf);
    g_state.bg_stored = 0xFF;
}


// FUNCTION 0x405DD0
void screen_fill(WORD colour)
{
    int i;

    for (i = 0; i < 6; i++) {
        g_state.chr_order[i] = 0xFFFF;
        g_state.chr_id[i] = 0xFFFF;
    }
    chr_pal_lock(0);
    g_chr_pal_slot[0] = g_chr_pal_slot[1] = 0xFFFFFFFF;
    buf_fill_rect(g_back_buffer, 0, 0, 639, 479, colour);
    pal_copy_range(g_pal_base, g_pal_cur, 0, 124);
}


// FUNCTION 0x405E40
void bg_backup(HGLOBAL dst, HGLOBAL src)
{
    BYTE *d, *s;

    d = mem_lock(dst);
    s = (BYTE *)mem_lock(src) + DIB_PIXELS;
    __asm {
        pushfd
        pushad
        cld
        mov edi, d
        mov esi, s
        mov ecx, 76800
        rep movsd
        popad
        popfd
    }
    mem_unlock(dst);
    mem_unlock(src);
}


// FUNCTION 0x405EA0
void bg_restore(HGLOBAL dst, HGLOBAL src)
{
    BYTE *d, *s;

    d = (BYTE *)mem_lock(dst) + DIB_PIXELS;
    s = mem_lock(src);
    __asm {
        pushfd
        pushad
        cld
        mov edi, d
        mov esi, s
        mov ecx, 76800
        rep movsd
        popad
        popfd
    }
    mem_unlock(dst);
    mem_unlock(src);
}


// FUNCTION 0x405F00
void bg_restore_col(HGLOBAL dst, HGLOBAL src, short x)
{
    BYTE *d, *s;

    d = (BYTE *)mem_lock(dst) + x + DIB_PIXELS;
    s = (BYTE *)mem_lock(src) + x;
    __asm {
        pushfd
        pushad
        cld
        mov edi, d
        mov esi, s
        mov ebx, 480
    next:
        mov ecx, 80
        rep movsd
        add edi, 320
        add esi, 320
        dec ebx
        jnz next
        popad
        popfd
    }
    mem_unlock(dst);
    mem_unlock(src);
}
