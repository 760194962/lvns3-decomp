/* Rain and falling petals over the picture */
#include "match.h"

// SYMBOL 0x434C40 g_state
// SYMBOL 0x43CC30 g_weather_frame
// SYMBOL 0x43CC34 g_weather_tick
// SYMBOL 0x43CC38 g_weather_anim
// SYMBOL 0x432500 g_front_dirty

#define DIB_PIXELS 0x428

typedef struct {
    int x, y;
} WPos;
extern HGLOBAL g_weather_buf;
extern BYTE g_petal_sprite_16[8][256];
extern PALETTEENTRY g_pal_base[236];
extern WORD g_weather_enable;
extern BYTE g_petal_sprite_8[8][64];
extern WPos g_weather_pos[60];
extern int g_weather_frame;
extern WORD g_auto_skip;
extern DWORD g_weather_tick;
extern WORD g_can_skip;
extern WORD g_weather_erase;
extern WORD g_pal_steps;
extern HANDLE g_weather_sem;
extern BYTE g_disp_state;
extern WORD g_in_transition;
extern int g_weather_anim;
extern WORD g_weather_draw_only;
extern WORD g_front_dirty;
extern PALETTEENTRY g_pal_cur[236];
#include "state.h"


void  pal_set_entry(PALETTEENTRY *p, BYTE r, BYTE g, BYTE b);
void  pal_copy_range(PALETTEENTRY *dst, PALETTEENTRY *src, int start, int count);
void  pal_restore(void);
void  pal_scale(short mul, short add);
WORD  random_byte(int n);
short sin_deg(WORD deg);
void  blit_back_to_front(RECT *r);
void  weather_stop(void);
void  weather_rain_step(void);
void  weather_petals_step(int few);

CTX(2, 9, weather_set_palette)


// FUNCTION 0x405F80
void weather_set_palette(void)
{
    if (g_state.weather >= 1 && g_state.weather <= 1) {
        if (g_state.bg_shown / 50 < 2) {
            pal_set_entry(&g_pal_cur[220], 255, 255, 255);
            pal_set_entry(&g_pal_cur[221], 239, 247, 255);
            pal_set_entry(&g_pal_cur[222], 223, 239, 255);
            pal_set_entry(&g_pal_cur[223], 207, 231, 255);
            pal_set_entry(&g_pal_cur[224], 191, 223, 255);
            pal_set_entry(&g_pal_cur[225], 175, 215, 255);
            pal_set_entry(&g_pal_cur[226], 159, 207, 255);
            pal_set_entry(&g_pal_cur[227], 143, 199, 255);
        } else {
            pal_set_entry(&g_pal_cur[220], 159, 159, 159);
            pal_set_entry(&g_pal_cur[221], 149, 154, 159);
            pal_set_entry(&g_pal_cur[222], 139, 149, 159);
            pal_set_entry(&g_pal_cur[223], 129, 144, 159);
            pal_set_entry(&g_pal_cur[224], 119, 139, 159);
            pal_set_entry(&g_pal_cur[225], 109, 134, 159);
            pal_set_entry(&g_pal_cur[226], 99, 129, 159);
            pal_set_entry(&g_pal_cur[227], 89, 124, 159);
        }
    }
}

CTX(5, 0, weather_set)

CTX(4, 4, weather_set)


// FUNCTION 0x415F70
void weather_set(int kind)
{
    int i;

    if (!g_weather_buf || g_state.weather == kind)
        return;
    if (kind == 0) {
        weather_stop();
        return;
    }
    if (g_skip == 1 || (g_auto_skip == 1 && g_can_skip == 1)) {
        if (g_state.weather == 3 || g_state.weather == 6)
            weather_stop();
        if (kind == 0xFF || kind == 3 || kind == 6) {
            weather_stop();
            return;
        }
    }
    if (kind == 0xFF) {
        if (g_state.weather != 3 && g_state.weather != 6) {
            weather_stop();
            return;
        }
        while (g_state.weather && g_weather_enable)
            pump_messages();
        return;
    }
    switch (kind) {
    case 1:
    case 2:
    case 3:
        if (g_state.bg_shown / 50 < 2) {
            pal_set_entry(&g_pal_cur[220], 255, 255, 255);
            pal_set_entry(&g_pal_cur[221], 239, 247, 255);
            pal_set_entry(&g_pal_cur[222], 223, 239, 255);
            pal_set_entry(&g_pal_cur[223], 207, 231, 255);
            pal_set_entry(&g_pal_cur[224], 191, 223, 255);
            pal_set_entry(&g_pal_cur[225], 175, 215, 255);
            pal_set_entry(&g_pal_cur[226], 159, 207, 255);
            pal_set_entry(&g_pal_cur[227], 143, 199, 255);
        } else {
            pal_set_entry(&g_pal_cur[220], 159, 159, 159);
            pal_set_entry(&g_pal_cur[221], 149, 154, 159);
            pal_set_entry(&g_pal_cur[222], 139, 149, 159);
            pal_set_entry(&g_pal_cur[223], 129, 144, 159);
            pal_set_entry(&g_pal_cur[224], 119, 139, 159);
            pal_set_entry(&g_pal_cur[225], 109, 134, 159);
            pal_set_entry(&g_pal_cur[226], 99, 129, 159);
            pal_set_entry(&g_pal_cur[227], 89, 124, 159);
        }
        random_byte(1);
        if (kind != 3) {
            for (i = 0; i < 60; i++) {
                g_weather_pos[i].x = random_byte(2) * 352 / 256 + (i & 1) * 640 / 2 - 32;
                g_weather_pos[i].y = -496 * i;
                if (kind != 2)
                    g_weather_pos[i].y = i * 16;
            }
            if (kind == 2)
                kind = 1;
            g_weather_draw_only = 1;
            g_weather_erase = 0;
            g_weather_anim = 0;
            g_weather_frame = 0;
        }
        g_state.weather = kind;
        break;
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
        pal_set_entry(&g_pal_cur[220], 228, 152, 178);
        pal_set_entry(&g_pal_cur[221], 231, 154, 190);
        pal_set_entry(&g_pal_cur[222], 235, 166, 200);
        pal_set_entry(&g_pal_cur[223], 239, 179, 211);
        pal_set_entry(&g_pal_cur[224], 243, 192, 222);
        pal_set_entry(&g_pal_cur[225], 247, 205, 233);
        pal_set_entry(&g_pal_cur[226], 251, 218, 244);
        pal_set_entry(&g_pal_cur[227], 255, 231, 255);
        random_byte(1);
        if (kind != 4 && kind != 5) {
            if (kind == 7 || kind == 8) {
                for (i = 0; i < 60; i++) {
                    g_weather_pos[i].x = random_byte(2) * 352 / 256 + ((i & 4) == 0) * 640 / 2 - 32;
                    g_weather_pos[i].y = -40 * i;
                    if (kind != 8)
                        g_weather_pos[i].y = i * 48;
                }
                if (kind == 8)
                    kind = 7;
                g_weather_draw_only = 1;
                g_weather_erase = 0;
                g_weather_anim = 0;
                g_weather_frame = 0;
            }
        } else {
            for (i = 0; i < 60; i++) {
                g_weather_pos[i].x = random_byte(2) * 352 / 256 + ((i & 4) == 0) * 640 / 2 - 32;
                g_weather_pos[i].y = -40 * i;
                if (kind != 5)
                    g_weather_pos[i].y = i * 16;
            }
            if (kind == 5)
                kind = 4;
            g_weather_draw_only = 1;
            g_weather_erase = 0;
            g_weather_anim = 0;
            g_weather_frame = 0;
        }
        g_state.weather = kind;
        break;
    }
    pal_copy_range(g_pal_base, g_pal_cur, 220, 8);
    if (g_disp_state != 0) {
        if (g_disp_state == 1)
            pal_restore();
        if (g_disp_state == 3)
            pal_scale(g_pal_steps * 10 / 15, 0);
    }
    g_weather_tick = GetTickCount();
}


// FUNCTION 0x416570
void weather_stop(void)
{
    if (g_weather_enable == 0) {
        g_weather_erase = 0;
        g_weather_draw_only = 0;
        g_state.weather = 0;
        return;
    }
    g_weather_erase = 1;
    while (g_state.weather && g_weather_enable)
        pump_messages();
}


// FUNCTION 0x4165D0
void weather_redraw(void)
{
    if (!g_weather_buf || g_state.weather == 0)
        return;
    if (g_weather_enable == 0) {
        if (g_state.weather == 3 || g_state.weather == 6)
            g_state.weather = 0;
        g_weather_erase = 0;
        g_weather_draw_only = 0;
        return;
    }
    WaitForSingleObject(g_weather_sem, INFINITE);
    switch (g_state.weather) {
    case 1:
    case 2:
    case 3:
        weather_rain_step();
        break;
    case 4:
    case 5:
    case 6:
        weather_petals_step(0);
        break;
    case 7:
    case 8:
    case 9:
        weather_petals_step(1);
        break;
    }
    ReleaseSemaphore(g_weather_sem, 1, NULL);
}

CTX(10, 3, weather_rain_step)

CTX(12, 5, weather_rain_step)


// FUNCTION 0x4166A0
void weather_rain_step(void)
{
    BYTE *save;
    int i;
    int y;
    int drawn;
    int move;
    DWORD now;
    int x;
    BYTE *pixels;
    BYTE *dst;
    BYTE *buf;

    buf = mem_lock(g_weather_buf);
    pixels = (BYTE *)mem_lock(g_front_buffer) + DIB_PIXELS;
    drawn = 0;
    if (g_weather_draw_only != 1) {
        save = buf;
        for (i = 0; i < 60; i++) {
            x = g_weather_pos[i].x;
            y = g_weather_pos[i].y;
            dst = pixels + (479 - y) * 640 + x;
            __asm {
                    pushfd
                    pushad
                    cld
                    mov edi, dst
                    mov esi, save
                    mov ebx, x
                    mov edx, y
                    mov ecx, 32
                erase1:
                    cmp ebx, 640
                    jae erase2
                    cmp edx, 480
                    jae erase2
                    mov al, [esi]
                    cmp al, 220
                    jae erase2
                    mov ah, [edi]
                    cmp ah, 220
                    jb erase2
                    cmp ah, 228
                    jae erase2
                    mov [edi], al
                erase2:
                    inc esi
                    sub edi, 640
                    inc edx
                    cmp ebx, 640
                    jae erase3
                    cmp edx, 480
                    jae erase3
                    mov al, [esi]
                    cmp al, 220
                    jae erase3
                    mov ah, [edi]
                    cmp ah, 220
                    jb erase3
                    cmp ah, 228
                    jae erase3
                    mov [edi], al
                erase3:
                    inc esi
                    sub edi, 639
                    inc ebx
                    inc edx
                    dec ecx
                    jnz erase1
                    popad
                    popfd
            }
            save += 256;
        }
    }
    move = 0;
    if (g_in_transition == 0) {
        move = 1;
        g_weather_tick = GetTickCount();
    } else {
        now = GetTickCount();
        if (now - g_weather_tick > 80) {
            g_weather_tick = now;
            move = 1;
        }
    }
    if (move) {
        for (i = 0; i < 60; i++) {
            x = g_weather_pos[i].x + 32;
            y = g_weather_pos[i].y + 64;
            if (x >= 672)
                x -= 704;
            if (g_state.weather != 3 && y >= 544)
                y -= 608;
            g_weather_pos[i].x = x;
            g_weather_pos[i].y = y;
        }
        g_weather_anim++;
    }
    if (g_weather_erase != 1) {
        save = buf;
        for (i = 0; i < 60; i++) {
            x = g_weather_pos[i].x;
            y = g_weather_pos[i].y;
            dst = pixels + (479 - y) * 640 + x;
            __asm {
                    pushfd
                    pushad
                    cld
                    mov edi, dst
                    mov esi, save
                    mov ebx, x
                    mov edx, y
                    mov ecx, 32
                draw1:
                    cmp ebx, 640
                    jae draw2
                    cmp edx, 480
                    jae draw2
                    mov eax, 1
                    mov drawn, eax
                    mov al, [edi]
                    mov [esi], al
                    cmp al, 220
                    jae draw2
                    mov al, cl
                    dec al
                    shr al, 2
                    add al, 220
                    mov [edi], al
                draw2:
                    inc esi
                    sub edi, 640
                    inc edx
                    cmp ebx, 640
                    jae draw3
                    cmp edx, 480
                    jae draw3
                    mov eax, 1
                    mov drawn, eax
                    mov al, [edi]
                    mov [esi], al
                    cmp al, 220
                    jae draw3
                    mov al, cl
                    dec al
                    shr al, 2
                    add al, 220
                    mov [edi], al
                draw3:
                    inc esi
                    sub edi, 639
                    inc ebx
                    inc edx
                    dec ecx
                    jnz draw1
                    popad
                    popfd
            }
            save += 256;
        }
    } else {
        g_state.weather = 0;
    }
    g_weather_draw_only = 0;
    g_weather_erase = 0;
    g_weather_frame++;
    if (!drawn && g_state.weather == 3)
        g_state.weather = 0;
    g_front_dirty = 1;
    if (g_in_transition == 0)
        blit_back_to_front(NULL);
    mem_unlock(g_front_buffer);
    mem_unlock(g_weather_buf);
}

CTX(4, 6, weather_petals_step)

CTX(10, 3, weather_petals_step)


// FUNCTION 0x416990
void weather_petals_step(int few)
{
    int move;
    int x;
    BYTE *pixels;
    DWORD now;
    short a;
    BYTE *buf;
    int y;
    BYTE *dst;
    BYTE *save;
    int drawn;
    int n;
    int i;
    BYTE *sprite;

    buf = mem_lock(g_weather_buf);
    pixels = (BYTE *)mem_lock(g_front_buffer) + DIB_PIXELS;
    n = few == 0 ? 30 : 10;
    if (g_weather_draw_only != 1) {
        save = buf;
        for (i = 0; i < n; i++) {
            x = g_weather_pos[i].x;
            y = g_weather_pos[i].y;
            dst = pixels + (479 - y) * 640 + x;
            __asm {
                    pushfd
                    pushad
                    cld
                    mov edi, dst
                    mov esi, save
                    mov ebx, x
                    mov edx, y
                    mov ecx, 16
                big1:
                    push ecx
                    mov ecx, 16
                big2:
                    cmp ebx, 640
                    jae big3
                    cmp edx, 480
                    jae big3
                    mov al, [esi]
                    cmp al, 220
                    jae big3
                    mov ah, [edi]
                    cmp ah, 220
                    jb big3
                    cmp ah, 228
                    jae big3
                    mov [edi], al
                big3:
                    inc esi
                    inc edi
                    inc ebx
                    loop big2
                    sub edi, 656
                    sub ebx, 16
                    inc edx
                    pop ecx
                    loop big1
                    popad
                    popfd
            }
            i++;
            save += 256;
            x = g_weather_pos[i].x;
            y = g_weather_pos[i].y;
            dst = pixels + (479 - y) * 640 + x;
            __asm {
                    pushfd
                    pushad
                    cld
                    mov edi, dst
                    mov esi, save
                    mov ebx, x
                    mov edx, y
                    mov ecx, 8
                small1:
                    push ecx
                    mov ecx, 8
                small2:
                    cmp ebx, 640
                    jae small3
                    cmp edx, 480
                    jae small3
                    mov al, [esi]
                    cmp al, 220
                    jae small3
                    mov ah, [edi]
                    cmp ah, 220
                    jb small3
                    cmp ah, 228
                    jae small3
                    mov [edi], al
                small3:
                    inc esi
                    inc edi
                    inc ebx
                    loop small2
                    sub edi, 648
                    sub ebx, 8
                    inc edx
                    pop ecx
                    loop small1
                    popad
                    popfd
            }
            save += 256;
        }
    }
    move = 0;
    if (g_in_transition == 0) {
        move = 1;
        g_weather_tick = GetTickCount();
    } else {
        now = GetTickCount();
        if (now - g_weather_tick > 80) {
            g_weather_tick = now;
            move = 1;
        }
    }
    if (move) {
        for (i = 0; i < n; i++) {
            x = g_weather_pos[i].x;
            y = g_weather_pos[i].y;
            switch (i & 3) {
            case 0:
                if (i / 4 & 3) {
                    x += 16;
                    y += 8;
                } else {
                    a = sin_deg((WORD)(((g_weather_anim + i / 16 * 10) * 4) % 180));
                    x += a * 20 / 32768;
                    y += a * 4 / 32768 + 4;
                }
                break;
            case 1:
                if (i / 4 & 3) {
                    x += 6;
                    y += 3;
                } else {
                    a = sin_deg((WORD)(((g_weather_anim + i / 16 * 10) * 4 + 90) % 180));
                    x += a * 8 / 32768;
                    y += a * 2 / 32768 + 2;
                }
                break;
            case 2:
                if (i / 4 & 3) {
                    x += 12;
                    y += 6;
                } else {
                    a = sin_deg((WORD)(((g_weather_anim + i / 16 * 10) * 4 + 45) % 180));
                    x += a * 15 / 32768;
                    y += a * 3 / 32768 + 3;
                }
                break;
            case 3:
                if (i / 4 & 3) {
                    x += 4;
                    y += 2;
                } else {
                    a = sin_deg((WORD)(((g_weather_anim + i / 16 * 10) * 4 + 135) % 180));
                    x += a * 5 / 32768;
                    y += a / 32768 + 1;
                }
                break;
            }
            if (g_state.weather != 6) {
                if (x >= 656)
                    x -= 672;
                if (y >= 496)
                    y -= 512;
            } else {
                x += 8;
                y += 4;
            }
            g_weather_pos[i].x = x;
            g_weather_pos[i].y = y;
        }
        g_weather_anim++;
    }
    drawn = 0;
    if (g_weather_erase != 1) {
        save = buf;
        for (i = 0; i < n; i++) {
            x = g_weather_pos[i].x;
            y = g_weather_pos[i].y;
            dst = pixels + (479 - y) * 640 + x;
            sprite = g_petal_sprite_16[(g_weather_anim / 2 + i) & 7];
            __asm {
                    pushfd
                    pushad
                    cld
                    mov edi, dst
                    mov esi, save
                    mov ebx, sprite
                    mov eax, x
                    mov edx, y
                    mov ecx, 16
                dbig1:
                    push ecx
                    mov ecx, 16
                dbig2:
                    cmp eax, 640
                    jae dbig4
                    cmp edx, 480
                    jae dbig4
                    push eax
                    mov al, [edi]
                    mov [esi], al
                    cmp al, 228
                    jae dbig3
                    mov al, [ebx]
                    or al, al
                    jz dbig3
                    add al, 219
                    mov [edi], al
                    mov eax, 1
                    mov drawn, eax
                dbig3:
                    pop eax
                dbig4:
                    inc esi
                    inc edi
                    inc eax
                    inc ebx
                    loop dbig2
                    sub edi, 656
                    sub eax, 16
                    inc edx
                    pop ecx
                    loop dbig1
                    popad
                    popfd
            }
            i++;
            save += 256;
            x = g_weather_pos[i].x;
            y = g_weather_pos[i].y;
            dst = pixels + (479 - y) * 640 + x;
            sprite = g_petal_sprite_8[(g_weather_anim / 2 + i) & 7];
            __asm {
                    pushfd
                    pushad
                    cld
                    mov edi, dst
                    mov esi, save
                    mov ebx, sprite
                    mov eax, x
                    mov edx, y
                    mov ecx, 8
                dsmall1:
                    push ecx
                    mov ecx, 8
                dsmall2:
                    cmp eax, 640
                    jae dsmall4
                    cmp edx, 480
                    jae dsmall4
                    push eax
                    mov al, [edi]
                    mov [esi], al
                    cmp al, 124
                    jae dsmall3
                    mov al, [ebx]
                    or al, al
                    jz dsmall3
                    add al, 219
                    mov [edi], al
                    mov eax, 1
                    mov drawn, eax
                dsmall3:
                    pop eax
                dsmall4:
                    inc esi
                    inc edi
                    inc eax
                    inc ebx
                    loop dsmall2
                    sub edi, 648
                    sub eax, 8
                    inc edx
                    pop ecx
                    loop dsmall1
                    popad
                    popfd
            }
            save += 256;
        }
    } else {
        g_state.weather = 0;
    }
    g_weather_draw_only = 0;
    g_weather_erase = 0;
    g_weather_frame++;
    if (!drawn && g_state.weather == 6)
        g_state.weather = 0;
    g_front_dirty = 1;
    if (g_in_transition == 0)
        blit_back_to_front(NULL);
    mem_unlock(g_front_buffer);
    mem_unlock(g_weather_buf);
}
