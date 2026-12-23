#include "match.h"

// SYMBOL 0x42F398 g_rand_state
// SYMBOL 0x43BA30 g_window_mode
// SYMBOL 0x436F88 g_menu_height
// SYMBOL 0x432384 g_hwnd
// SYMBOL 0x4324F6 g_mouse_x
// SYMBOL 0x4324F0 g_mouse_y

extern WORD  g_rand_state;
extern HWND  g_hwnd;
extern WORD  g_window_mode;
extern short g_menu_height;
extern WORD  g_mouse_x, g_mouse_y;

DWORD tick(void);
void  rect_expand(RECT *r, int left, int top, int right, int bottom);

#define DIB_PIXELS 0x428

// FUNCTION 0x4039E0
void pal_copy_all(PALETTEENTRY *dst, PALETTEENTRY *src)
{
    int i;

    for (i = 0; i < 236; i++) {
        dst[i].peRed = src[i].peRed;
        dst[i].peGreen = src[i].peGreen;
        dst[i].peBlue = src[i].peBlue;
        dst[i].peFlags = src[i].peFlags = PC_RESERVED;
    }
}

// FUNCTION 0x403A20
void pal_copy_range(PALETTEENTRY *dst, PALETTEENTRY *src, int first, int count)
{
    int i;

    for (i = 0; i < count; i++) {
        dst[first + i].peRed = src[first + i].peRed;
        dst[first + i].peGreen = src[first + i].peGreen;
        dst[first + i].peBlue = src[first + i].peBlue;
        dst[first + i].peFlags = src[first + i].peFlags = PC_RESERVED;
    }
}

// FUNCTION 0x403B60
void buf_fill_rect(HGLOBAL dib, short x0, short y0, short x1, short y1, WORD color)
{
    BYTE *dst;
    int   w, h;
    DWORD fill;
    short t;

    if (x1 < x0) {
        t = x0;
        x0 = x1;
        x1 = t;
    }
    if (y1 < y0) {
        t = y0;
        y0 = y1;
        y1 = t;
    }
    if (x1 >= 640)
        x1 = 639;
    if (y1 >= 480)
        y1 = 479;
    color *= 0x101;
    fill = color + (color << 16);
    w = x1 - x0 + 1;
    h = y1 - y0 + 1;
    dst = (BYTE *)mem_lock(dib) + DIB_PIXELS;
    dst += (479 - y0) * 640 + x0;
    __asm {
        pushfd
        pushad
        cld
        mov     edi, dst
        mov     eax, fill
        mov     edx, h
    row:
        push    edi
        mov     ecx, w
        shr     ecx, 1
        jnc     L1
        stosb
    L1:
        shr     ecx, 1
        jnc     L2
        stosw
    L2:
        rep stosd
        pop     edi
        sub     edi, 640
        dec     edx
        jnz     row
        popad
        popfd
    }
    mem_unlock(dib);
}

// FUNCTION 0x403C40
void buf_clear_show(HGLOBAL dib)
{
    BYTE *dst;

    dst = (BYTE *)mem_lock(dib) + DIB_PIXELS;
    __asm {
        pushfd
        pushad
        cld
        mov     ecx, 640 * 480 / 4
        mov     edi, dst
        mov     eax, 0xE4E4E4E4
        rep stosd
        popad
        popfd
    }
    mem_unlock(dib);
    InvalidateRect(g_hwnd, NULL, FALSE);
    UpdateWindow(g_hwnd);
}

// FUNCTION 0x403CB0
void fill_buffer(HGLOBAL dib)
{
    BYTE *dst;

    dst = (BYTE *)mem_lock(dib) + DIB_PIXELS;
    __asm {
        pushfd
        pushad
        cld
        mov     ecx, 640 * 480 / 4
        mov     edi, dst
        mov     eax, 0xE4E4E4E4
        rep stosd
        popad
        popfd
    }
    mem_unlock(dib);
}

// FUNCTION 0x403D00
void buf_copy(HGLOBAL dst_dib, HGLOBAL src_dib)
{
    BYTE *src, *dst;

    dst = (BYTE *)mem_lock(dst_dib) + DIB_PIXELS;
    src = (BYTE *)mem_lock(src_dib) + DIB_PIXELS;
    __asm {
        pushfd
        pushad
        cld
        mov     ecx, 640 * 480 / 4
        mov     edi, dst
        mov     esi, src
        rep movsd
        popad
        popfd
    }
    mem_unlock(dst_dib);
    mem_unlock(src_dib);
}

// FUNCTION 0x403D70
void buf_copy_rect(HGLOBAL dst_dib, HGLOBAL src_dib, RECT *r)
{
    int   w, h, off;
    BYTE *src, *dst;

    off = (479 - r->top) * 640 + r->left;
    w = r->right - r->left + 1;
    h = r->bottom - r->top + 1;
    dst = (BYTE *)mem_lock(dst_dib) + off + DIB_PIXELS;
    src = (BYTE *)mem_lock(src_dib) + off + DIB_PIXELS;
    __asm {
        pushfd
        pushad
        cld
        mov     ecx, 640 * 480 / 4
        mov     edi, dst
        mov     esi, src
        mov     edx, w
        mov     eax, w
        add     edx, 640
        mov     ebx, h
    row:
        mov     ecx, eax
        shr     ecx, 1
        jnc     L1
        movsb
    L1:
        shr     ecx, 1
        jnc     L2
        movsw
    L2:
        rep movsd
        sub     edi, edx
        sub     esi, edx
        dec     ebx
        jnz     row
        popad
        popfd
    }
    mem_unlock(dst_dib);
    mem_unlock(src_dib);
}

// FUNCTION 0x403E30
void buf_grab_rect(HGLOBAL dst_raw, HGLOBAL src_dib, short x, short y, WORD w, WORD h)
{
    BYTE *src, *dst;

    dst = (BYTE *)mem_lock(dst_raw);
    src = (BYTE *)mem_lock(src_dib) + DIB_PIXELS + (479 - y) * 640 + x;
    __asm {
        pushfd
        pushad
        cld
        mov     edi, dst
        mov     esi, src
        xor     eax, eax
        mov     ax, w
        xor     edx, edx
        mov     dx, w
        add     edx, 640
        xor     ebx, ebx
        mov     bx, h
    row:
        mov     ecx, eax
        shr     ecx, 1
        jnc     L1
        movsb
    L1:
        shr     ecx, 1
        jnc     L2
        movsw
    L2:
        rep movsd
        sub     esi, edx
        dec     ebx
        jnz     row
        popad
        popfd
    }
    mem_unlock(dst_raw);
    mem_unlock(src_dib);
}

// FUNCTION 0x403ED0
void buf_put_rect(HGLOBAL dst_dib, HGLOBAL src_raw, short x, short y, short w, short h)
{
    BYTE *src, *dst;

    dst = (BYTE *)mem_lock(dst_dib) + DIB_PIXELS + (479 - y) * 640 + x;
    src = (BYTE *)mem_lock(src_raw);
    __asm {
        pushfd
        pushad
        cld
        mov     edi, dst
        mov     esi, src
        xor     eax, eax
        mov     ax, w
        xor     edx, edx
        mov     dx, w
        add     edx, 640
        xor     ebx, ebx
        mov     bx, h
    row:
        mov     ecx, eax
        shr     ecx, 1
        jnc     L1
        movsb
    L1:
        shr     ecx, 1
        jnc     L2
        movsw
    L2:
        rep movsd
        sub     edi, edx
        dec     ebx
        jnz     row
        popad
        popfd
    }
    mem_unlock(dst_dib);
    mem_unlock(src_raw);
    rect_expand(&g_dirty_rect, x, y, x + w, y + h);
}
CTX(2, 6, wait_ticks_or_click)

// FUNCTION 0x4040A0
int wait_ticks_or_click(int n)
{
    DWORD t0;
    int clicked = 0;

    t0 = tick();
    g_input_flags &= ~0x60;
    do {
        if (g_input_flags & 0x60) {
            clicked = 1;
            break;
        }
        pump_messages();
    } while (abs(GetTickCount() - t0) <= n * 10 && g_skip != 1);
    return clicked;
}

// FUNCTION 0x404110
void cursor_set_pos(WORD x, WORD y)
{
    POINT pt;

    pt.x = x;
    pt.y = y;
    if (g_window_mode == 40000)
        pt.y -= g_menu_height;
    ClientToScreen(g_hwnd, &pt);
    SetCursorPos(pt.x, pt.y);
    g_mouse_x = x;
    g_mouse_y = y;
}
// FUNCTION 0x403860
WORD random_byte(WORD mode)
{
    WORD r, b, t;

    if (mode == 2) {
        r = g_rand_state;
        b = ((r & 0x8000) != 0) ^ ((r & 0x10) != 0);
        r = (r << 1) + b;
        if (b & 1)
            r &= 0xFF7F;
        else
            r |= 0x80;
    } else {
        t = (WORD)GetTickCount();
        r = t;
        if (mode == 1)
            r = g_rand_state ^ t;
    }
    g_rand_state = r;
    return ((r >> 8) ^ r) & 0xFF;
}
