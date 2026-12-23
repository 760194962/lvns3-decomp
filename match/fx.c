/* Screen shake, zoom punch, blood, sound effect fade-out, text line blit */
#include "match.h"
#include <mmsystem.h>

typedef struct {
    short x, y;
} XYs;

extern DWORD g_se_saved_vol;
extern XYs g_quake_1[];
extern WORD g_can_skip;
extern XYs g_quake_2[];
#include "state.h"
extern BYTE g_blood_mask_0[];
extern WORD g_auto_skip;
extern XYs g_quake_3[];
extern WORD g_se_enabled;
extern short g_frame_w;
extern HPALETTE g_hpal;
extern volatile WORD g_client_h;
extern WORD g_in_transition;
extern DWORD g_chr_pal_slot[2];
extern WORD g_weather_erase;
extern HGLOBAL g_bg_buf;
extern BYTE g_blood_mask_1[];
extern PALETTEENTRY g_pal_cur[];
extern volatile HWAVEOUT g_waveout;
extern BITMAPINFO * g_front_bmi;
extern WORD g_window_mode;
extern short g_caption_h;
extern PALETTEENTRY g_pal_bg[];
extern WORD g_fb_width;
extern BYTE g_blood_mask_2[];
extern WORD g_fb_height;
extern PALETTEENTRY g_pal_base[];
extern XYs g_quake_none[];
extern volatile WORD g_client_w;
extern short g_frame_h;
extern BYTE * g_front_pixels;
extern WORD g_weather_draw_only;
extern XYs g_quake_0[];
extern HWND g_hwnd;

// SYMBOL 0x434C40 g_state
// SYMBOL 0x425F88 g_quake_none
// SYMBOL 0x425F90 g_quake_0
// SYMBOL 0x425FC8 g_quake_1
// SYMBOL 0x425FE8 g_quake_2
// SYMBOL 0x425FF8 g_quake_3
// SYMBOL 0x426008 g_blood_mask_0
// SYMBOL 0x426728 g_blood_mask_1
// SYMBOL 0x426CD8 g_blood_mask_2
// SYMBOL 0x43B640 g_frame_h
// SYMBOL 0x43B642 g_frame_w
// SYMBOL 0x43BE90 g_caption_h
// SYMBOL 0x43C62C g_front_bmi

#define DIB_PIXELS 0x428

HGLOBAL mem_alloc(DWORD size, char *tag);
int     mem_free(HGLOBAL h);
DWORD   tick(void);
void    wait_ticks(short n);
void    wait_since(DWORD t0, short n);
void    input_clear(void);
void    blit_back_to_front(RECT *r);
void    buf_copy(HGLOBAL dst, HGLOBAL src);
void    buf_clear_show(HGLOBAL h);
void    show_back(void);
void    rect_expand(RECT *r, int left, int top, int right, int bottom);
void    weather_redraw(void);
void    pal_set_entry(PALETTEENTRY *p, BYTE r, BYTE g, BYTE b);
void    pal_copy_all(PALETTEENTRY *dst, PALETTEENTRY *src);
void    pal_copy_range(PALETTEENTRY *dst, PALETTEENTRY *src, int first, int count);
void    pal_restore(void);
void    pal_dim(void);
void    pal_fade_dim_to_black(int units);
void    bg_free(void);
void    bg_backup(HGLOBAL dst, HGLOBAL src);
WORD    random_byte(WORD mode);
short   sin_deg(WORD deg);
short   cos_deg(WORD deg);
void    se_load(BYTE n);
void    se_play(WORD loops, WORD param);
void    se_stop(void);
void    se_unload(void);
void    se_wait_end(void);
void    blood_splat(int x, int y, BYTE *pix, int kind);

CTX(9, 3, se_wait_end)

CTX(12, 5, se_wait_end)


// FUNCTION 0x401AF0
void se_wait_end(void)
{
    DWORD r;
    DWORD l;
    int i;

    if (g_se_enabled != 1 || g_state.se_state != 1)
        return;
    if (g_skip != 1 && (g_auto_skip != 1 || g_can_skip != 1)) {
        if (g_state.se_loops == 0) {
            waveOutGetVolume(g_waveout, &g_se_saved_vol);
            if (g_se_saved_vol) {
                r = HIWORD(g_se_saved_vol);
                l = LOWORD(g_se_saved_vol);
                for (i = 31; i >= 0; i--) {
                    waveOutSetVolume(g_waveout, (r * i / 32 << 16) + l * i / 32);
                    wait_ticks(3);
                }
            }
            waveOutReset(g_waveout);
            if (g_se_saved_vol)
                waveOutSetVolume(g_waveout, g_se_saved_vol);
            se_stop();
        } else {
            input_clear();
            g_state.se_state = 3;
            waveOutGetVolume(g_waveout, &g_se_saved_vol);
            while (g_state.se_state) {
                pump_messages();
                if (g_skip == 1) {
                    se_stop();
                    return;
                }
                if (g_input_flags & 0x30) {
                    waveOutGetVolume(g_waveout, &g_se_saved_vol);
                    if (g_se_saved_vol) {
                        r = HIWORD(g_se_saved_vol);
                        l = LOWORD(g_se_saved_vol);
                        for (i = 31; i >= 0; i--) {
                            if (g_state.se_state == 0 || g_skip == 1)
                                break;
                            waveOutSetVolume(g_waveout, (r * i / 32 << 16) + l * i / 32);
                            wait_ticks(3);
                        }
                    }
                    waveOutReset(g_waveout);
                    if (g_se_saved_vol)
                        waveOutSetVolume(g_waveout, g_se_saved_vol);
                    se_stop();
                    input_clear();
                    return;
                }
            }
        }
    } else {
        se_stop();
    }
}

CTX(4, 2, wave_blit_line_h)


// FUNCTION 0x401ED0
void wave_blit_line_h(BYTE *dst, BYTE *src, int shift)
{
    __asm {
        pushfd
        pushad
        cld
        mov     edi, dst
        mov     esi, src
        mov     ecx, 640
        mov     ebx, shift
        cmp     ebx, 0
        jl      left
        jg      right
        shr     ecx, 1
        jnc     a1
        and     byte ptr [edi], 80h
        lodsb
        or      [edi], al
        inc     edi
    a1:
        shr     ecx, 1
        jnc     a2
        and     word ptr [edi], 8080h
        lodsw
        or      [edi], ax
        add     edi, 2
    a2:
        or      ecx, ecx
        jz      a4
    a3:
        and     dword ptr [edi], 80808080h
        lodsd
        or      [edi], eax
        add     edi, 4
        loop    a3
    a4:
        popad
        popfd
        jmp     done
    left:
        neg     ebx
        sub     ecx, ebx
        xor     eax, eax
        xchg    ebx, ecx
        shr     ecx, 1
        jnc     b1
        and     byte ptr [edi], 80h
        inc     edi
    b1:
        shr     ecx, 1
        jnc     b2
        and     word ptr [edi], 8080h
        add     edi, 2
    b2:
        or      ecx, ecx
        jz      b4
    b3:
        and     dword ptr [edi], 80808080h
        add     edi, 4
        loop    b3
    b4:
        xchg    ebx, ecx
        shr     ecx, 1
        jnc     b5
        and     byte ptr [edi], 80h
        lodsb
        or      [edi], al
        inc     edi
    b5:
        shr     ecx, 1
        jnc     b6
        and     word ptr [edi], 8080h
        lodsw
        or      [edi], ax
        add     edi, 2
    b6:
        or      ecx, ecx
        jz      b8
    b7:
        and     dword ptr [edi], 80808080h
        lodsd
        or      [edi], eax
        add     edi, 4
        loop    b7
    b8:
        popad
        popfd
        jmp     done
    right:
        sub     ecx, ebx
        add     esi, ebx
        shr     ecx, 1
        jnc     c1
        and     byte ptr [edi], 80h
        lodsb
        or      [edi], al
        inc     edi
    c1:
        shr     ecx, 1
        jnc     c2
        and     word ptr [edi], 8080h
        lodsw
        or      [edi], ax
        add     edi, 2
    c2:
        or      ecx, ecx
        jz      c4
    c3:
        and     dword ptr [edi], 80808080h
        lodsd
        or      [edi], eax
        add     edi, 4
        loop    c3
    c4:
        xchg    ebx, ecx
        shr     ecx, 1
        jnc     c5
        and     byte ptr [edi], 80h
        inc     edi
    c5:
        shr     ecx, 1
        jnc     c6
        and     word ptr [edi], 8080h
        add     edi, 2
    c6:
        or      ecx, ecx
        jz      c8
    c7:
        and     dword ptr [edi], 80808080h
        add     edi, 4
        loop    c7
    c8:
        popad
        popfd
    done:
    }
}

CTX(5, 5, screen_quake)

CTX(3, 0, screen_quake)


// FUNCTION 0x408280
void screen_quake(int mode)
{
    BYTE    se;
    int     weather;
    HGLOBAL tmp;
    XYs    *q;
    int     dy0, dx0;
    BYTE   *buf;
    DWORD   t0;
    int     ofs;
    XYs    *tbl;
    BYTE    n;

    g_in_transition = 1;
    weather = g_state.weather;
    if (weather) {
        g_weather_erase = 1;
        weather_redraw();
    }
    g_front_bmi = (BITMAPINFO *)mem_lock(g_front_buffer);
    g_front_pixels = (BYTE *)g_front_bmi + DIB_PIXELS;
    tmp = mem_alloc(640 * 480, "quake buf");
    buf = (BYTE *)mem_lock(tmp);
    __asm {
        pushfd
        pushad
        cld
        mov     ecx, 640 * 480 / 4
        mov     edi, buf
        mov     esi, g_front_pixels
        rep movsd
        popad
        popfd
    }
    if (g_skip == 1)
        tbl = g_quake_none;
    else if (mode % 10 == 0)
        tbl = g_quake_0;
    else if (mode % 10 == 1)
        tbl = g_quake_1;
    else if (mode % 10 == 2)
        tbl = g_quake_2;
    else if (mode % 10 == 3)
        tbl = g_quake_3;
    else
        tbl = g_quake_none;
    if (g_skip == 1)
        n = 0xFF;
    else if (mode / 10 == 0)
        n = 0xFF;
    else if (mode / 10 == 1)
        n = 18;
    else if (mode / 10 == 2)
        n = 31;
    else if (mode / 10 == 3)
        n = 3;
    else if (mode / 10 == 4)
        n = 2;
    else if (mode / 10 == 5)
        n = 1;
    else
        n = 39;
    se = 0xFF;
    if (!g_state.se_state && n != 0xFF) {
        se = g_state.se_current;
        se_load(n);
        se_play(1, 0);
    }
    for (q = tbl; ; q++) {
        t0 = tick();
        dx0 = q->x;
        dy0 = q->y;
        ofs = dy0 * 640 + dx0;
        __asm {
            pushfd
            pushad
            cld
            mov     ecx, 640 * 480 / 4
            mov     edi, g_front_pixels
            mov     esi, buf
            mov     eax, ofs
            cmp     eax, 0
            jl      L1
            add     esi, eax
            shr     eax, 2
            sub     ecx, eax
            jmp     L2
        L1:
            neg     eax
            add     edi, eax
            shr     eax, 2
            sub     ecx, eax
        L2:
            rep movsd
            mov     eax, 0E4E4E4E4h
            mov     edi, g_front_pixels
            mov     ecx, 480
            mov     edx, dx0
            cmp     edx, 0
            je      L4
            jl      L3
            add     edi, 640 - 16
        L3:
            stosd
            stosd
            stosd
            stosd
            add     edi, 640 - 16
            loop    L3
        L4:
            mov     eax, 0E4E4E4E4h
            mov     edi, g_front_pixels
            mov     ecx, 16 * 640 / 4
            mov     edx, dy0
            cmp     edx, 0
            je      L6
            jl      L5
            add     edi, (480 - 16) * 640
        L5:
            rep stosd
        L6:
            popad
            popfd
        }
        if (weather) {
            g_weather_draw_only = 1;
            g_state.weather = weather;
            weather_redraw();
        }
        blit_back_to_front(NULL);
        if (weather) {
            g_weather_erase = 1;
            g_state.weather = weather;
            weather_redraw();
        }
        if (dx0 == 0 && dy0 == 0)
            break;
        wait_since(t0, 4);
    }
    mem_unlock(g_front_buffer);
    mem_unlock(tmp);
    mem_free(tmp);
    if (weather) {
        g_weather_draw_only = 1;
        g_state.weather = weather;
        weather_redraw();
    }
    g_in_transition = 0;
    if (g_state.se_current != 0xFF) {
        se_wait_end();
        se_unload();
    }
    if (se != 0xFF)
        se_load(se);
}


// FUNCTION 0x408550
void blood_splat(int x, int y, BYTE *pix, int kind)
{
    int   h, w;
    BYTE *dst;
    BYTE *mask;
    int   stride;
    int   dims[3][2] = { { 152, 96 }, { 104, 112 }, { 128, 128 } };

    w = dims[kind][0];
    h = dims[kind][1];
    stride = w / 8;
    switch (kind) {
    case 0:
        mask = g_blood_mask_0;
        break;
    case 1:
        mask = g_blood_mask_1;
        break;
    case 2:
        mask = g_blood_mask_2;
        break;
    }
    x -= w / 2;
    y -= h / 2;
    dst = pix + y * 640 + x;
    __asm {
        pushfd
        pushad
        cld
        mov     esi, mask
        mov     ecx, h
        mov     ebx, y
        mov     edi, dst
    line:
        cmp     ebx, 480
        jge     done
        cmp     ebx, 0
        jge     inside
        add     esi, stride
        jmp     next
    inside:
        mov     edx, x
        push    ecx
        mov     ecx, stride
    byte_:
        cmp     edx, 640
        jl      L1
        add     esi, ecx
        jmp     L5
    L1:
        lodsb
        push    ecx
        xor     ecx, ecx
        mov     ch, al
        mov     cl, 0FFh
        mov     al, 0
    bit:
        cmp     edx, 640
        jge     L4
        cmp     edx, 0
        jl      L3
        test    ch, 80h
        jz      L3
        mov     [edi], al
    L3:
        inc     edi
        inc     edx
        shl     ecx, 1
        or      cl, cl
        jnz     bit
    L4:
        pop     ecx
        loop    byte_
    L5:
        pop     ecx
    next:
        mov     edi, dst
        add     edi, 640
        mov     dst, edi
        inc     ebx
        dec     ecx
        jz      done
        jmp     line
    done:
        popad
        popfd
    }
    rect_expand(&g_dirty_rect, x, 480 - h - y, x + w, 480 - y);
}

CTX(11, 4, blood_slash)

CTX(8, 5, blood_slash)


// FUNCTION 0x4086A0
void blood_slash(int animate)
{
    int x;
    BYTE *pix;
    int y;
    int i;
    int radius;
    DWORD t0;

    if (animate == 1) {
        show_back();
        pal_fade_dim_to_black(1);
        bg_free();
        g_state.cg_v = 0xFF;
        g_state.cg_h = 0xFF;
        for (i = 0; i < 6; i++) {
            g_state.chr_order[i] = 0xFFFF;
            g_state.chr_id[i] = 0xFFFF;
        }
        g_state.color_filter = 0;
        g_chr_pal_slot[0] = g_chr_pal_slot[1] = 0xFFFFFFFF;
    }
    buf_clear_show(g_front_buffer);
    pal_set_entry(&g_pal_cur[0], 255, 0, 0);
    pal_restore();
    pix = (BYTE *)mem_lock(g_front_buffer) + DIB_PIXELS;
    t0 = tick();
    x = 64000;
    radius = 100;
    y = 480;
    do {
        
        for (i = 0; i < radius / 25 + 1; i++)
            blood_splat(x / 100 + (short)(sin_deg(random_byte(2) * 360 / 256) >> 8) * radius / 100,
                        y + (short)(cos_deg(random_byte(2) * 360 / 256) >> 8) * radius / 100,
                        pix, random_byte(2) * 3 / 256);
        x -= 6400;
        radius -= 10;
        if (animate == 1) {
            wait_since(t0, 1);
            blit_back_to_front(&g_dirty_rect);
            t0 = tick();
        }
        y -= 48;
    } while (y >= 0);
    mem_unlock(g_front_buffer);
    buf_copy(g_back_buffer, g_front_buffer);
    if (animate == 1) {
        g_bg_buf = mem_alloc(640 * 480, "BACK GRP");
        bg_backup(g_bg_buf, g_back_buffer);
        g_state.bg_shown = 252;
        g_state.bg_stored = 252;
        pal_copy_all(g_pal_bg, g_pal_cur);
        pal_copy_range(g_pal_base, g_pal_cur, 0, 124);
    }
    if (animate == 1) {
        wait_ticks(30);
        pal_dim();
    }
}

CTX(5, 9, zoom_punch)


// FUNCTION 0x408A20
void zoom_punch(int mode)
{
    DWORD t0;
    int run;
    int x;
    int b;
    int w;
    int t;
    HDC dc;
    int weather;
    int a;
    int total;
    int h;
    int t2;
    int s;
    BYTE se;
    int y;
    DWORD start;

    if (mode == 0)
        total = g_skip == 1 ? 120 : 1200;
    else
        total = g_skip == 1 ? 200 : 2000;
    g_in_transition = 1;
    weather = g_state.weather;
    if (weather) {
        g_weather_erase = 1;
        weather_redraw();
    }
    if (g_window_mode == 40000)
        dc = GetWindowDC(g_hwnd);
    else
        dc = GetDC(g_hwnd);
    SelectPalette(dc, g_hpal, FALSE);
    RealizePalette(dc);
    g_front_bmi = (BITMAPINFO *)mem_lock(g_front_buffer);
    g_front_pixels = (BYTE *)g_front_bmi + DIB_PIXELS;
    se = 0xFF;
    if (!g_state.se_state) {
        se = g_state.se_current;
        if (mode == 0)
            se_load(24);
        else
            se_load(40);
        se_play(1, 0);
    }
    run = 1;
    start = GetTickCount();
    do {
        t2 = GetTickCount();
        t0 = tick();
        t = t2 - start;
        if (t > total) {
            s = 0;
            run = 0;
        } else {
            s = sin_deg(t * 180 / total);
        }
        switch (mode) {
        case 0:
            x = s * 160 / 32768;
            y = s * 120 / 32768;
            w = g_fb_width - x * 2;
            h = g_fb_height - y * 2;
            break;
        case 1:
            x = 0;
            y = s * 240 / 32768;
            w = g_fb_width - s * 320 / 32768;
            h = g_fb_height - y;
            break;
        case 2:
            x = s * 320 / 32768;
            y = s * 240 / 32768;
            w = g_fb_width - x;
            h = g_fb_height - y;
            break;
        case 3:
            a = s * 320 / 32768;
            y = s * 240 / 32768;
            w = g_fb_width - a;
            h = g_fb_height - y;
            x = a / 2;
            break;
        case 4:
            a = s * 320 / 32768;
            w = g_fb_width - a;
            h = g_fb_height - s * 240 / 32768;
            x = a / 2;
            y = 0;
            break;
        case 5:
            a = s * 320 / 32768;
            b = s * 240 / 32768;
            w = g_fb_width - a;
            h = g_fb_height - b;
            x = a / 2;
            y = b / 2;
            break;
        }
        if (weather) {
            g_weather_draw_only = 1;
            g_state.weather = weather;
            weather_redraw();
        }
        if (g_window_mode == 40000)
            StretchDIBits(dc, g_frame_w, g_caption_h + g_frame_h, g_client_w, g_client_h,
                          x, y, w, h, g_front_pixels, g_front_bmi, DIB_PAL_COLORS, SRCCOPY);
        else
            StretchDIBits(dc, 0, 0, g_client_w, g_client_h,
                          x, y, w, h, g_front_pixels, g_front_bmi, DIB_PAL_COLORS, SRCCOPY);
        wait_since(t0, 2);
        if (weather) {
            g_weather_erase = 1;
            g_state.weather = weather;
            weather_redraw();
        }
    } while (run);
    mem_unlock(g_front_buffer);
    ReleaseDC(g_hwnd, dc);
    DrawMenuBar(g_hwnd);
    if (weather) {
        g_weather_draw_only = 1;
        g_state.weather = weather;
        weather_redraw();
    }
    g_in_transition = 0;
    if (g_state.se_current != 0xFF) {
        se_wait_end();
        se_unload();
    }
    if (se != 0xFF)
        se_load(se);
}
