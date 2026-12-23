/* PAK archives, LZSS and the LF2 / LFG picture decoders */
#include "match.h"

// SYMBOL 0x4323F0 g_game_dir
// SYMBOL 0x427658 g_pak_magic
// SYMBOL 0x427660 g_pak_key
// SYMBOL 0x427600 g_lf2_magic
// SYMBOL 0x42A3B8 g_lfg_magic
// SYMBOL 0x43B648 g_dat_pak_index
// SYMBOL 0x43BDF4 g_dat_pak_count
// SYMBOL 0x434874 g_scn_pak_index
// SYMBOL 0x432350 g_scn_pak_count
// SYMBOL 0x42F39C g_lf2_dst
// SYMBOL 0x42F3A0 g_lf2_width
// SYMBOL 0x42F3A4 g_lf2_src
// SYMBOL 0x42F3A8 g_lf2_rows
// SYMBOL 0x42F3AC g_lf2_height
// SYMBOL 0x42F3B0 g_lf2_ring_pos
// SYMBOL 0x42F3B4 g_lf2_pitch
// SYMBOL 0x42F3BC g_lf2_trans
// SYMBOL 0x42F3C0 g_lf2_left
// SYMBOL 0x42F3C4 g_lf2_dst_h
// SYMBOL 0x42F3C8 g_lf2_base
// SYMBOL 0x42F3CC g_lf2_cols
// SYMBOL 0x43CC50 g_lf2_ring
// SYMBOL 0x42F3D0 g_lfg_dst_h
// SYMBOL 0x42F3D4 g_lz_dst
// SYMBOL 0x42F3D8 g_lfg_dst
// SYMBOL 0x42F3DC g_lfg_trans
// SYMBOL 0x42F3E0 g_lfg_width
// SYMBOL 0x42F3E4 g_lz_ring_pos
// SYMBOL 0x42F3E8 g_lz_src
// SYMBOL 0x42F3EC g_lfg_column
// SYMBOL 0x42F3F0 g_lfg_rows
// SYMBOL 0x42F3F4 g_lfg_cols
// SYMBOL 0x42F3F8 g_lfg_left
// SYMBOL 0x42F400 g_lz_left
// SYMBOL 0x42F404 g_lfg_ring_pos
// SYMBOL 0x42F408 g_lfg_pitch
// SYMBOL 0x42F40C g_lfg_src
// SYMBOL 0x42F410 g_lfg_height
// SYMBOL 0x42F720 g_lz_ring
// SYMBOL 0x428EF8 g_lfg_nibbles


HGLOBAL mem_alloc(DWORD size, char *tag);
void    mem_free(HGLOBAL h);
void    str_format(char *out, char *fmt, ...);
void    game_exit(char *msg);
DWORD   file_size(HFILE f);
void    rect_set(RECT *r, int x0, int y0, int x1, int y1);

typedef struct {            /* LEAF256 picture */
    BYTE magic[8];
    WORD x, y, width, height;
    WORD pad;
    WORD trans, base, colours;
} Lf2Header;

typedef struct {            /* LEAFCODE picture */
    char  magic[8];
    BYTE  palette[24];
    short x0, y0, x1, y1;
    char  mode;
    BYTE  trans, pad[2];
    int   size;
} LfgHeader;

typedef struct {
    char  name[12];
    DWORD offset, size, next;
} PakEntry;
extern PALETTEENTRY g_pal_cur[];
extern BYTE *g_lfg_dst;
extern int g_lfg_left;
extern BYTE g_pak_key[11];
extern BYTE *g_lf2_dst;
extern char g_lf2_magic[8];
extern int g_lf2_ring_pos;
extern BYTE g_lf2_ring[];
extern int g_lz_left;
extern DWORD g_lf2_height;
extern int g_lfg_rows;
extern char g_lfg_magic[8];
extern WORD g_scn_pak_count;
extern BYTE g_lz_ring[];
extern HGLOBAL g_dat_pak_index;
extern BYTE *g_lz_src;
extern BYTE *g_lfg_src;
extern int g_lf2_width;
extern int g_lf2_cols;
extern int g_lfg_dst_h;
extern int g_lf2_base;
extern HWND g_hwnd;
extern BYTE *g_lf2_src;
extern BYTE g_lfg_nibbles[];
extern int g_lz_ring_pos;
extern HGLOBAL g_scn_pak_index;
extern char g_pak_magic[8];
extern int g_lf2_rows;
extern int g_lfg_width;
extern int g_lf2_trans;
extern WORD g_dat_pak_count;
extern int g_lf2_pitch;
extern int g_lfg_ring_pos;
extern char g_game_dir[];
extern int g_lf2_left;
extern BYTE g_lfg_trans;
extern int g_lfg_pitch;
extern int g_lfg_column;
extern int g_lf2_dst_h;
extern int g_lfg_cols;
extern int g_lfg_height;
extern BYTE *g_lz_dst;

#define DIB_PIXELS 0x428
#define RING_SIZE  (4096 + 17)
#define ERR_OPEN    "\203t\203@\203C\203\213\202\252\212J\202\257\202\334\202\271\202\361 : %s"  /* ファイルが開けません : %s */
#define ERR_ALLOC   "\203\201\203\202\203\212\225s\221\253\202\305\202\267 : %s"  /* メモリ不足です : %s */
#define ERR_WRONG   "\203t\203@\203C\203\213\202\252\210\341\202\242\202\334\202\267 : %s"  /* ファイルが違います : %s */
#define ERR_MISSING "\203t\203@\203C\203\213\202\252\214\251\202\302\202\251\202\350\202\334\202\271\202\361[PACK] : %s"  /* ファイルが見つかりません[PACK] : %s */
#define ERR_DATA    "\203f\201[\203^\210\331\217\355\202\305\202\267"  /* データ異常です */
#define ERR_SIZE "\203T\203C\203Y\203I\201[\203o\201[\202\305\202\267"  /* サイズオーバーです */
#define ERR_COLOURS "\203p\203\214\203b\203g\203I\201[\203o\201[\202\305\202\267"  /* パレットオーバーです */
#define ERR_MODE "\224\361\221\316\211\236\202\314\203o\201[\203W\203\207\203\223\202\305\202\267"  /* 非対応のバージョンです */
#define ERR_UNPACK "\203\201\203\202\203\212\225s\221\253\202\305\202\267 : \223W\212J\203o\203b\203t\203@"  /* メモリ不足です : 展開バッファ */


int  lf2_decode(BYTE *dst, PALETTEENTRY *pal, BYTE *img, short dst_w, short dst_h,
                short x, short y, int trans, int base, int use_offset);
int  lfg_decode(BYTE *dst, WORD *index, BYTE *img, short dst_w, short dst_h,
                short x, short y, int use_offset);
void image_shrink(BYTE *dst, BYTE *src, DWORD width, DWORD height);


// FUNCTION 0x40BC90
void lf2_read_header(HGLOBAL h, BYTE *out)
{
    BYTE *p;
    int   i;

    p = (BYTE *)mem_lock(h);
    for (i = 0; i < sizeof(Lf2Header); i++)
        out[i] = p[i];
    mem_unlock(h);
}

CTX(11, 7, lf2_draw)

// FUNCTION 0x40BCC0
int lf2_draw(HGLOBAL buf, HGLOBAL img, short x, short y, int base)
{
    int r;
    BYTE *dst;
    BYTE *src;

    src = (BYTE *)mem_lock(img);
    dst = (BYTE *)mem_lock(buf) + DIB_PIXELS;
    r = lf2_decode(dst, g_pal_cur, src, 640, 480, x, y, -1, base, 1);
    mem_unlock(buf);
    mem_unlock(img);
    return r;
}


// FUNCTION 0x40BD30
int lf2_draw_abs(HGLOBAL buf, HGLOBAL img, short x, short y, int base)
{
    BYTE *dst, *src;
    int   r;

    src = (BYTE *)mem_lock(img);
    dst = (BYTE *)mem_lock(buf) + DIB_PIXELS;
    r = lf2_decode(dst, g_pal_cur, src, 640, 480, x, y, -1, base, 0);
    mem_unlock(buf);
    mem_unlock(img);
    return r;
}

CTX(0, 7, lf2_decode)

// FUNCTION 0x40BDA0
int lf2_decode(BYTE *dst, PALETTEENTRY *pal, BYTE *img, short dst_w, short dst_h,
               short x, short y, int trans, int base, int use_offset)
{
    Lf2Header *head = (Lf2Header *)img;
    int i;

    g_lf2_dst = dst;
    g_lf2_pitch = dst_w;
    g_lf2_dst_h = dst_h;
    g_lf2_src = img + sizeof(Lf2Header);
    for (i = 0; i < 8; i++) {
        if (head->magic[i] != g_lf2_magic[i]) {
            ShowCursor(TRUE);
            MessageBox(g_hwnd, ERR_DATA, "\202k\202e\202Q\223W\212J\203G\203\211\201[", MB_ICONSTOP);
            ShowCursor(FALSE);
            return 0;
        }
    }
    if (head->base + head->colours > 236) {
        ShowCursor(TRUE);
        MessageBox(g_hwnd, ERR_COLOURS, "\202k\202e\202Q\223W\212J\203G\203\211\201[", MB_ICONSTOP);
        ShowCursor(FALSE);
        return 0;
    }
    g_lf2_width = g_lf2_cols = head->width;
    g_lf2_height = g_lf2_rows = head->height;
    if (trans == -1 && head->trans != 0xFFFF)
        trans = head->trans;
    if ((WORD)g_lf2_cols > 640 || (WORD)g_lf2_rows > 480) {
        ShowCursor(TRUE);
        MessageBox(g_hwnd, ERR_SIZE, "\202k\202e\202Q\223W\212J\203G\203\211\201[", MB_ICONSTOP);
        ShowCursor(FALSE);
        return 0;
    }
    g_lf2_left = g_lf2_cols * g_lf2_rows;
    if (g_lf2_left <= 0)
        return 0;
    if (use_offset == 1) {
        x += head->x;
        y += head->y;
    }
    rect_set(&g_dirty_rect, x, y, x + g_lf2_width, y + g_lf2_height);
    y = 480 - y - g_lf2_height;
    if (y + g_lf2_height > 480)
        y = 480 - g_lf2_height;
    g_lf2_dst += y * g_lf2_pitch + x;
    for (i = 0; i < head->colours; i++) {
        pal[base + i].peBlue = *g_lf2_src++;
        pal[base + i].peGreen = *g_lf2_src++;
        pal[base + i].peRed = *g_lf2_src++;
        pal[base + i].peFlags = PC_RESERVED;
    }
    g_lf2_ring_pos = 4096 - 18;
    memset(g_lf2_ring, 0, RING_SIZE);
    g_lf2_trans = trans;
    g_lf2_base = base;
    __asm {
        pushfd
        pushad
        push ebp
        cld
        mov edi, g_lf2_dst
        mov esi, g_lf2_src
        mov edx, g_lf2_left
        mov ebp, g_lf2_ring_pos
        mov ecx, g_lf2_cols
    group:
        lodsb
        not al
        mov ah, 0FFh
        xchg al, ah
    bit:
        shl ax, 1
        push eax
        jnc copy
        lodsb
        not al
        mov g_lf2_ring[ebp], al
        inc ebp
        and ebp, 0FFFh
        cmp g_lf2_trans, -1
        je put1
        cmp al, byte ptr g_lf2_trans
        je skip1
    put1:
        add al, byte ptr g_lf2_base
        mov [edi], al
    skip1:
        dec edx
        je done1
        inc edi
        dec ecx
        jne next
        add edi, g_lf2_pitch
        sub edi, g_lf2_width
        mov ecx, g_lf2_rows
        dec ecx
        je done1
        mov g_lf2_rows, ecx
        mov ecx, g_lf2_width
        jmp next
    copy:
        lodsw
        not ax
        movzx ebx, ax
        shr ebx, 4
        and al, 0Fh
        add al, 3
    again:
        push eax
        mov al, g_lf2_ring[ebx]
        mov g_lf2_ring[ebp], al
        inc ebx
        inc ebp
        and ebx, 0FFFh
        and ebp, 0FFFh
        cmp g_lf2_trans, -1
        je put2
        cmp al, byte ptr g_lf2_trans
        je skip2
    put2:
        add al, byte ptr g_lf2_base
        mov [edi], al
    skip2:
        dec edx
        je done2
        inc edi
        dec ecx
        jne more
        add edi, g_lf2_pitch
        sub edi, g_lf2_width
        mov ecx, g_lf2_rows
        dec ecx
        je done2
        mov g_lf2_rows, ecx
        mov ecx, g_lf2_width
    more:
        pop eax
        dec al
        jnz again
    next:
        pop eax
        cmp edx, 0
        jle done
        or al, al
        jnz bit
        jmp group
    done2:
        pop eax
    done1:
        pop eax
    done:
        pop ebp
        popad
        popfd
    }
    return 1;
}

CTX(6, 7, pak_init)

// FUNCTION 0x40C330
int pak_init(void)
{
    char      buf[80], path[256];
    OFSTRUCT  of;
    HFILE     f;
    BYTE     *p;
    PakEntry *entry;
    int       i, size;

    str_format(path, "%s\\%s", g_game_dir, "LVNS3DAT.PAK");
    f = OpenFile(path, &of, OF_READ);
    if (f == HFILE_ERROR) {
        str_format(buf, ERR_OPEN, path);
        game_exit(buf);
        return 0;
    }
    _lread(f, buf, 8);
    for (i = 0; i < 8; i++) {
        if (buf[i] != g_pak_magic[i]) {
            str_format(buf, ERR_WRONG, path);
            game_exit(buf);
            return 0;
        }
    }
    _lread(f, &g_dat_pak_count, 2);
    size = g_dat_pak_count * sizeof(PakEntry);
    g_dat_pak_index = mem_alloc(size, "PACK FILE INDEX");
    if (!g_dat_pak_index) {
        _lclose(f);
        str_format(buf, ERR_ALLOC, "LVNS3DAT.PAK");
        game_exit(buf);
        return 0;
    }
    p = (BYTE *)GlobalLock(g_dat_pak_index);
    _llseek(f, -size, 2);
    _lread(f, p, size);
    _lclose(f);
    for (i = 0; i < size; i++)
        p[i] -= g_pak_key[i % 11];
    entry = (PakEntry *)p;
    for (i = 0; i < g_dat_pak_count; i++)
        entry[i].name[11] = 0;
    mem_unlock(g_dat_pak_index);
    str_format(path, "%s\\%s", g_game_dir, "LVNS3SCN.PAK");
    f = OpenFile(path, &of, OF_READ);
    if (f == HFILE_ERROR) {
        str_format(buf, ERR_OPEN, path);
        game_exit(buf);
        return 0;
    }
    _lread(f, buf, 8);
    for (i = 0; i < 8; i++) {
        if (buf[i] != g_pak_magic[i]) {
            str_format(buf, ERR_WRONG, path);
            game_exit(buf);
            return 0;
        }
    }
    _lread(f, &g_scn_pak_count, 2);
    size = g_scn_pak_count * sizeof(PakEntry);
    g_scn_pak_index = mem_alloc(size, "SCN FILE INDEX");
    if (!g_scn_pak_index) {
        _lclose(f);
        str_format(buf, ERR_ALLOC, "LVNS3SCN.PAK");
        game_exit(buf);
        return 0;
    }
    p = (BYTE *)GlobalLock(g_scn_pak_index);
    _llseek(f, -size, 2);
    _lread(f, p, size);
    _lclose(f);
    for (i = 0; i < size; i++)
        p[i] -= g_pak_key[i % 11];
    entry = (PakEntry *)p;
    for (i = 0; i < g_scn_pak_count; i++)
        entry[i].name[11] = 0;
    mem_unlock(g_scn_pak_index);
    return 1;
}

CTX(3, 5, pak_load)

// FUNCTION 0x40C6B0
HGLOBAL pak_load(char *name, DWORD *size, int which)
{
    int j;
    HGLOBAL index;
    HGLOBAL h;
    int i;
    int n;
    int found;
    BYTE *p;
    int k;
    char *pak;
    char key[12];
    int lo;
    int mid;
    char path[256];
    char buf[80];
    PakEntry *entry;
    int count;
    int hi;
    int offset;
    OFSTRUCT of;
    char c;
    HFILE f;
    int same;

    if (which == 0) {
        index = g_dat_pak_index;
        count = g_dat_pak_count;
        pak = "LVNS3DAT.PAK";
    } else {
        index = g_scn_pak_index;
        count = g_scn_pak_count;
        pak = "LVNS3SCN.PAK";
    }
    str_format(path, "%s\\%s", g_game_dir, name);
    f = OpenFile(path, &of, OF_READ);
    if (f != HFILE_ERROR) {
        n = file_size(f);
        h = mem_alloc(n, name);
        if (!h) {
            _lclose(f);
            str_format(buf, ERR_ALLOC, name);
            game_exit(buf);
            return 0;
        }
        p = (BYTE *)mem_lock(h);
        _lread(f, p, n);
        _lclose(f);
        mem_unlock(h);
    } else {
    entry = (PakEntry *)mem_lock(index);
    for (found = 0; found < 11; found++)
        key[found] = ' ';
    i = 0;
    for (j = 0; j < 11; j++) {
        c = name[i++];
        if (c != '.') {
            if (c >= 'a' && c <= 'z')
                c -= 'a' - 'A';
            key[j] = c;
        } else {
            j = 7;
        }
    }
    found = -1;
    lo = 0;
    hi = count;
    while (lo < hi) {
        mid = (lo + hi) / 2;
        same = 1;
        for (k = 0; k < 11; k++) {
            if (entry[mid].name[k] > key[k]) {
                hi = mid;
                same = 0;
                break;
            }
            if (entry[mid].name[k] < key[k]) {
                lo = mid + 1;
                same = 0;
                break;
            }
        }
        if (same == 1) {
            found = mid;
            break;
        }
    }
    if (found == -1) {
        for (i = 0; i < count; i++) {
            same = 1;
            for (k = 0; k < 11; k++) {
                if (entry[i].name[k] != key[k]) {
                    same = 0;
                    break;
                }
            }
            if (same == 1) {
                found = i;
                break;
            }
        }
        if (found == -1) {
            mem_unlock(index);
            str_format(buf, ERR_MISSING, name);
            game_exit(buf);
            return 0;
        }
    }
    offset = entry[found].offset;
    n = entry[found].size;
    str_format(buf, "pk:%s", name);
    h = mem_alloc(n, buf);
    if (!h) {
        mem_unlock(index);
        str_format(buf, ERR_ALLOC, name);
        game_exit(buf);
        return 0;
    }
    p = (BYTE *)mem_lock(h);
    str_format(path, "%s\\%s", g_game_dir, pak);
    f = OpenFile(path, &of, OF_READ);
    if (f == HFILE_ERROR) {
        mem_unlock(h);
        mem_free(h);
        mem_unlock(index);
        str_format(buf, ERR_OPEN, pak);
        game_exit(buf);
        return 0;
    }
    _llseek(f, offset, 0);
    _lread(f, p, n);
    _lclose(f);
    for (i = 0; i < n; i++)
        p[i] -= g_pak_key[i % 11];
    mem_unlock(h);
    mem_unlock(index);
    }
    *size = n;
    return h;
}

CTX(7, 2, lfg_decode_handle)

// FUNCTION 0x41D690
int lfg_decode_handle(HGLOBAL buf, HGLOBAL img, int x, short y)
{
    BYTE *p, *dst, *src;
    WORD *index;
    int   r;

    src = (BYTE *)mem_lock(img);
    p = (BYTE *)mem_lock(buf);
    dst = p + DIB_PIXELS;
    index = (WORD *)(p + sizeof(BITMAPINFOHEADER));
    r = lfg_decode(dst, index, src, 640, 480, x, y, 1);
    mem_unlock(buf);
    mem_unlock(img);
    return r;
}

CTX(0, 2, lfg_decode)

// FUNCTION 0x41D700
int lfg_decode(BYTE *dst, WORD *index, BYTE *img, short dst_w, short dst_h,
               short x, short y, int use_offset)
{
    LfgHeader *head = (LfgHeader *)img;
    BYTE rgb[48];
    int j;
    int i;

    g_lfg_dst = dst;
    g_lfg_pitch = dst_w;
    g_lfg_dst_h = dst_h;
    g_lfg_src = img + sizeof(LfgHeader);
    for (i = 0; i < 8; i++) {
        if (head->magic[i] != g_lfg_magic[i]) {
            ShowCursor(TRUE);
            MessageBox(g_hwnd, ERR_DATA, "\202f\202q\202o\223W\212J\203G\203\211\201[", MB_ICONSTOP);
            ShowCursor(FALSE);
            return 0;
        }
    }
    for (i = 0; i < 24; i++) {
        rgb[i * 2] = head->palette[i] >> 4;
        rgb[i * 2 + 1] = head->palette[i] & 0x0F;
    }
    for (i = 0; i < 16; i++) {
        for (j = 0; j < 3; j++)
            rgb[i * 3 + j] = (DWORD)rgb[i * 3 + j] * 255 / 15;
        g_pal_cur[i].peRed = rgb[i * 3];
        g_pal_cur[i].peGreen = rgb[i * 3 + 1];
        g_pal_cur[i].peBlue = rgb[i * 3 + 2];
        g_pal_cur[i].peFlags = PC_RESERVED;
    }
    g_pal_cur[15].peRed = g_pal_cur[15].peGreen = g_pal_cur[15].peBlue = 255;
    for (i = 0; i < 16; i++)
        index[i] = i;
    if (head->mode >= 2) {
        ShowCursor(TRUE);
        MessageBox(g_hwnd, ERR_MODE, "\202f\202q\202o\223W\212J\203G\203\211\201[", MB_ICONSTOP);
        ShowCursor(FALSE);
        return 0;
    }
    g_lfg_width = g_lfg_cols = (head->x1 - head->x0) * 8 + 8;
    g_lfg_height = g_lfg_rows = head->y1 - head->y0 + 1;
    g_lfg_trans = head->trans;
    g_lfg_left = head->size;
    if (g_lfg_left <= 0)
        return 0;
    g_lfg_column = g_lfg_rows * g_lfg_pitch;
    g_lfg_dst += (g_lfg_dst_h - 1) * g_lfg_pitch;
    if (use_offset == 1) {
        x += head->x0 * 8;
        y += head->y0;
    }
    g_lfg_dst += x - g_lfg_pitch * y;
    rect_set(&g_dirty_rect, x, y, x + g_lfg_width, y + g_lfg_height);
    g_lfg_ring_pos = 4096 - 18;
    memset(g_lz_ring, 0, RING_SIZE);
    if (head->mode == 0) {
        __asm {
            pushfd
            pushad
            push ebp
            cld
            mov edi, g_lfg_dst
            mov esi, g_lfg_src
            mov edx, g_lfg_left
            mov ebp, g_lfg_ring_pos
            mov ecx, g_lfg_rows
        c_group:
            lodsb
            mov ah, 0FFh
            xchg al, ah
        c_bit:
            shl ax, 1
            push eax
            jnc c_copy
            movzx eax, byte ptr [esi]
            inc esi
            lea ebx, g_lfg_nibbles
            add ebx, eax
            mov al, [ebx]
            mov g_lz_ring[ebp], al
            inc ebp
            and ebp, 0FFFh
            mov ah, al
            shr al, 4
            cmp al, g_lfg_trans
            je c_left1
            mov [edi], al
        c_left1:
            inc edi
            and ah, 0Fh
            cmp ah, g_lfg_trans
            je c_right1
            mov [edi], ah
        c_right1:
            dec edx
            je c_donea
            dec edi
            sub edi, g_lfg_pitch
            dec ecx
            jne c_next
            add edi, g_lfg_column
            add edi, 2
            mov ecx, g_lfg_cols
            sub ecx, 2
            je c_donea
            mov g_lfg_cols, ecx
            mov ecx, g_lfg_height
            jmp c_next
        c_copy:
            lodsw
            movzx ebx, ax
            shr ebx, 4
            and al, 0Fh
            add al, 3
        c_again:
            push eax
            mov al, g_lz_ring[ebx]
            mov g_lz_ring[ebp], al
            inc ebx
            inc ebp
            and ebx, 0FFFh
            and ebp, 0FFFh
            mov ah, al
            shr al, 4
            cmp al, g_lfg_trans
            je c_left2
            mov [edi], al
        c_left2:
            inc edi
            and ah, 0Fh
            cmp ah, g_lfg_trans
            je c_right2
            mov [edi], ah
        c_right2:
            dec edx
            je c_doneb
            dec edi
            sub edi, g_lfg_pitch
            dec ecx
            jne c_more
            add edi, g_lfg_column
            add edi, 2
            mov ecx, g_lfg_cols
            sub ecx, 2
            je c_doneb
            mov g_lfg_cols, ecx
            mov ecx, g_lfg_height
        c_more:
            pop eax
            dec al
            jnz c_again
        c_next:
            pop eax
            or al, al
            jnz c_bit
            cmp edx, 0
            jg c_group
            jmp c_done
        c_doneb:
            pop eax
        c_donea:
            pop eax
        c_done:
            pop ebp
            popad
            popfd
        }
    } else if (head->mode == 1) {
        __asm {
            pushfd
            pushad
            push ebp
            cld
            mov edi, g_lfg_dst
            mov esi, g_lfg_src
            mov edx, g_lfg_left
            mov ebp, g_lfg_ring_pos
            mov ecx, g_lfg_cols
        r_group:
            lodsb
            mov ah, 0FFh
            xchg al, ah
        r_bit:
            shl ax, 1
            push eax
            jnc r_copy
            movzx eax, byte ptr [esi]
            inc esi
            lea ebx, g_lfg_nibbles
            add ebx, eax
            mov al, [ebx]
            mov g_lz_ring[ebp], al
            inc ebp
            and ebp, 0FFFh
            mov ah, al
            shr al, 4
            cmp al, g_lfg_trans
            je r_left1
            mov [edi], al
        r_left1:
            inc edi
            and ah, 0Fh
            cmp ah, g_lfg_trans
            je r_right1
            mov [edi], ah
        r_right1:
            dec edx
            je r_donea
            inc edi
            sub ecx, 2
            jne r_next
            sub edi, g_lfg_pitch
            sub edi, g_lfg_width
            mov ecx, g_lfg_rows
            dec ecx
            je r_donea
            mov g_lfg_rows, ecx
            mov ecx, g_lfg_width
            jmp r_next
        r_copy:
            lodsw
            movzx ebx, ax
            shr ebx, 4
            and al, 0Fh
            add al, 3
        r_again:
            push eax
            mov al, g_lz_ring[ebx]
            mov g_lz_ring[ebp], al
            inc ebx
            inc ebp
            and ebx, 0FFFh
            and ebp, 0FFFh
            mov ah, al
            shr al, 4
            cmp al, g_lfg_trans
            je r_left2
            mov [edi], al
        r_left2:
            inc edi
            and ah, 0Fh
            cmp ah, g_lfg_trans
            je r_right2
            mov [edi], ah
        r_right2:
            dec edx
            je r_doneb
            inc edi
            sub ecx, 2
            jne r_more
            sub edi, g_lfg_pitch
            sub edi, g_lfg_width
            mov ecx, g_lfg_rows
            dec ecx
            je r_doneb
            mov g_lfg_rows, ecx
            mov ecx, g_lfg_width
        r_more:
            pop eax
            dec al
            jnz r_again
        r_next:
            pop eax
            or al, al
            jnz r_bit
            cmp edx, 0
            jg r_group
            jmp r_done
        r_doneb:
            pop eax
        r_donea:
            pop eax
        r_done:
            pop ebp
            popad
            popfd
        }
    }
    return 1;
}


// FUNCTION 0x41DBD0
int lzss_decode(BYTE *dst, BYTE *src)
{
    g_lz_dst = dst;
    g_lz_src = src;
    g_lz_left = *(int *)g_lz_src;
    g_lz_src += 4;
    if (g_lz_left <= 0)
        return 0;
    g_lz_ring_pos = 4096 - 18;
    memset(g_lz_ring, 0, RING_SIZE);
    __asm {
        pushfd
        pushad
        push ebp
        cld
        mov edi, g_lz_dst
        mov esi, g_lz_src
        mov edx, g_lz_left
        mov ebp, g_lz_ring_pos
    group:
        lodsb
        mov ah, 0FFh
        xchg al, ah
        mov cx, ax
    bit:
        shl cx, 1
        jc copy
        lodsb
        not al
        mov g_lz_ring[ebp], al
        inc ebp
        and ebp, 0FFFh
        stosb
        dec edx
        jz done
        jmp next
    copy:
        lodsw
        not ax
        movzx ebx, ax
        shr ebx, 4
        and al, 0Fh
        add al, 3
    again:
        push eax
        mov al, g_lz_ring[ebx]
        mov g_lz_ring[ebp], al
        inc ebx
        inc ebp
        and ebx, 0FFFh
        and ebp, 0FFFh
        stosb
        dec edx
        jz donea
        pop eax
        dec al
        jnz again
    next:
        or cl, cl
        jnz bit
        cmp edx, 0
        jg group
        jmp done
    donea:
        pop eax
    done:
        pop ebp
        popad
        popfd
    }
    return 1;
}


// FUNCTION 0x41DCB0
HGLOBAL lzss_decode_alloc(BYTE *src, char *tag)
{
    char    buf[80];
    HGLOBAL h;
    BYTE   *p;

    h = mem_alloc(*(DWORD *)src, tag);
    if (!h) {
        str_format(buf, ERR_UNPACK);
        game_exit(buf);
        return 0;
    }
    p = (BYTE *)mem_lock(h);
    lzss_decode(p, src);
    mem_unlock(h);
    return h;
}


// FUNCTION 0x41EE10
void image_shrink(BYTE *dst, BYTE *src, DWORD width, DWORD height)
{
    __asm {
        pushfd
        pushad
        cld
        mov esi, src
        mov edi, dst
        mov ebx, height
        mov edx, 480
        mov ecx, 480
    row:
        sub edx, ebx
        ja skiprow
        add edx, 480
        push esi
        push edi
        push ecx
        push ebx
        push edx
        mov ebx, width
        mov edx, 640
        mov ecx, 640
    dot:
        sub edx, ebx
        ja skipdot
        add edx, 640
        movsb
        loop dot
        jmp rowdone
    skipdot:
        inc esi
        loop dot
    rowdone:
        pop edx
        pop ebx
        pop ecx
        pop edi
        pop esi
        sub edi, 640
    skiprow:
        sub esi, 640
        loop row
        popad
        popfd
    }
}
