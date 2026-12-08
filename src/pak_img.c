/* File I/O, PAK archives, LZSS, LF2/LFG image decoding, DIB buffer/rect
 * primitives, trig tables, and str_format.
 *
 * Addresses:
 *   0x403A70-0x403ED0, 0x404190  rect & 640x480 bottom-up DIB primitives
 *   0x40BC90-0x40BDA0            LF2 ("LEAF256") 256-colour image decoder
 *   0x40C110-0x40C6B0            loose file I/O & LEAFPACK (.PAK) archives
 *   0x41C9E0-0x41CB00            Q15 fixed-point sin/cos quarter-wave tables
 *   0x41D690-0x41D700            LFG ("LEAFCODE") 16-colour image decoder
 *   0x41DBD0-0x41DCB0            bit-inverted LZSS decompressor
 *   0x41DD20-0x41E280            str_format (Shift-JIS kana + fullwidth sprintf)
 *   0x41EE10                     nearest-neighbor 640x480 image downscaler
 *
 * Hand-cleaned from src/auto/. Format notes: docs/opening.md.
 */
#include "lvns3.h"
#include <string.h>

#define LZSS_RING_SIZE   4096
#define LZSS_RING_BUF    4113   /* 4096 + 18 - 1 (0x404 dwords + 1 byte) */
#define LZSS_RING_INIT   0xFEE  /* 4078 */

/* 24-byte decrypted LEAFPACK directory entry */
typedef struct PakEntry {
    char  name[12];  /* 11-byte space-padded uppercase 8.3 name + NUL at [11] */
    DWORD offset;
    DWORD size;
    DWORD next_offset;
} PakEntry;

/* On-disk 24-byte LF2 ("LEAF256\0") header as read by lf2_decode (0x40BDA0) */
typedef struct Lf2RawHeader {
    char magic[8];
    WORD x, y;
    WORD w, h;
    BYTE flags;
    BYTE pad11;
    WORD trans_idx;  /* 0x12: transparent index (0xFFFF = none)               */
    WORD pal_base;   /* 0x14: base palette index (checked: pal_base+colors<=236) */
    WORD colors;     /* 0x16: number of 3-byte BGR palette entries at +0x18   */
} Lf2RawHeader;

/* On-disk 48-byte LFG ("LEAFCODE") header as read by lfg_decode (0x41D700) */
typedef struct LfgHeader {
    char  magic[8];
    BYTE  pal_nibbles[24]; /* 0x08: 16 RGB colours packed as 48 4-bit nibbles */
    short x0, y0;          /* 0x20: top-left (x0 in 8-px units)               */
    short x1, y1;          /* 0x24: bottom-right (x1 in 8-px units)           */
    BYTE  mode;            /* 0x28: 0 = 2-px vertical cols, 1 = horizontal    */
    BYTE  trans_idx;       /* 0x29: transparent 4-bit colour index            */
    BYTE  pad[2];
    int   decoded_bytes;   /* 0x2C: decompressed byte count (2 pixels/byte)   */
} LfgHeader;

/* Module globals with original LVNS3.EXE virtual addresses */
extern char        g_game_dir[256];      /* 0x4323F0 game directory path */
extern const BYTE  g_pak_key[11];        /* 0x427660 11-byte PAK subtraction key */
extern HGLOBAL     g_dat_pak_index;      /* 0x43B648 LVNS3DAT.PAK directory */
extern WORD        g_dat_pak_count;      /* 0x43BDF4 LVNS3DAT.PAK entry count */
extern HGLOBAL     g_scn_pak_index;      /* 0x434874 LVNS3SCN.PAK directory */
extern WORD        g_scn_pak_count;      /* 0x432350 LVNS3SCN.PAK entry count */

extern BYTE        g_lzss_ring[LZSS_RING_BUF];     /* 0x42F720 LZSS/LFG ring */
extern BYTE        g_lf2_lzss_ring[LZSS_RING_BUF]; /* 0x43CC50 LF2 ring */
extern const BYTE  g_lfg_nibble_tbl[256];          /* 0x428EF8 LFG literal LUT */
extern RECT        g_invalid_rect;                 /* 0x432510 scaled paint rect */
extern const WORD  g_sin_table[361];               /* 0x42A050 Q15 sin(0..90 deg, 0.25 step) */

extern WORD        g_fmt_kana_mode;       /* 0x42A3F8 0 raw, 1 kata, 2 hira */
extern const WORD  g_hira_table[64];      /* 0x42A400 0xA0..0xDF -> SJIS hira */
extern const WORD  g_kata_table[64];      /* 0x42A488 0xA0..0xDF -> SJIS kata */
extern const WORD  g_fmt_fw_digits[18];   /* 0x429B80 fullwidth 0..F, -(16 @ 0x429BA0), sp(17) */
extern const char  g_fmt_ascii_digits[18];/* 0x42A510 "0123456789ABCDEF " */
extern BYTE        g_fmt_digits[12];      /* 0x42F418 integer digit scratch */
extern BYTE       *g_fmt_va;              /* 0x42F424 current vararg pointer */
extern short       g_fmt_out_pos;         /* 0x42F428 str_format output index */
extern short       g_fmt_in_pos;          /* 0x42F42C str_format input index */

/* Read-only magic & error strings in .rdata / .data */
extern const char s_lf2_magic[8];         /* 0x427600 "LEAF256\0" */
extern const char s_err_lf2_title[];      /* 0x427608 */
extern const char s_err_lf2_size[];       /* 0x42761C */
extern const char s_err_lf2_colors[];     /* 0x427630 */
extern const char s_err_img_magic[];      /* 0x427648 */
extern const char s_pak_magic[8];         /* 0x427658 "LEAFPACK" */
extern const char s_err_mem_alloc[];      /* 0x42766C */
extern const char s_err_file_open[];      /* 0x427680 */
extern const char s_err_pak_magic[];      /* 0x4276C4 */
extern const char s_err_pak_not_found[];  /* 0x4276E4 */
extern const char s_err_lfg_title[];      /* 0x42A3A0 */
extern const char s_lfg_magic[8];         /* 0x42A3B8 "LEAFCODE" */
extern const char s_err_lfg_mode[];       /* 0x42A3C0 */
extern const char s_err_lzss_alloc[];     /* 0x42A3D8 */

/* Cross-module & internal prototypes */
void  game_exit(const char *msg);         /* 0x403530 */
LONG  file_size(HFILE hf);
void  rect_set(RECT *r, int left, int top, int right, int bottom);
void  rect_expand(RECT *r, int left, int top, int right, int bottom);
int   lf2_decode(BYTE *dst_pixels, PALETTEENTRY *pal, const void *src,
                 short dst_w, short dst_h, short x, short y,
                 int trans_idx, int pal_base, int use_offset);
int   lfg_decode(BYTE *dst_pixels, WORD *dib_pal, const void *src,
                 short dst_w, short dst_h, short x, short y, int use_offset);
void  str_format(char *dst, const char *fmt, ...);
void  str_format_spec(char *dst, const char *fmt);
WORD  str_format_len(const char *s);
void  str_format_str(char *dst, const char *s, int width, WORD flags);
void  str_format_int(char *dst, WORD ndigits, int width, WORD flags);

/* ============================================================================
 * File I/O (0x40C110-0x40C300)
 * ============================================================================ */

/* 0x40C110: read a loose file from g_game_dir into a newly allocated HGLOBAL */
HGLOBAL file_load(const char *name, DWORD *out_size)
{
    char     err[80];
    char     path[256];
    OFSTRUCT of;
    HFILE    hf;
    DWORD    size;
    HGLOBAL  h;
    void    *ptr;

    str_format(path, "%s\\%s", g_game_dir, name);
    hf = OpenFile(path, &of, OF_READ);
    if (hf == HFILE_ERROR) {
        str_format(err, s_err_file_open, name);
        game_exit(err);
        return NULL;
    }
    size = (DWORD)file_size(hf);
    *out_size = size;
    h = mem_alloc(size, name);
    if (h) {
        ptr = mem_lock(h);
        _lread(hf, ptr, *out_size);
        _lclose(hf);
        mem_unlock(h);
        return h;
    }
    _lclose(hf);
    str_format(err, s_err_mem_alloc, name);
    game_exit(err);
    return NULL;
}

/* 0x40C210: create/overwrite a file in g_game_dir and write buf[0..size-1] */
int file_save(const char *name, const void *buf, DWORD size)
{
    char     err[80];
    char     path[256];
    OFSTRUCT of;
    HFILE    hf;

    str_format(path, "%s\\%s", g_game_dir, name);
    hf = OpenFile(path, &of, OF_CREATE);
    if (hf != HFILE_ERROR) {
        _lwrite(hf, (LPCSTR)buf, size);
        _lclose(hf);
        return 1;
    }
    str_format(err, s_err_file_open, name);
    game_exit(err);
    return 0;
}

/* 0x40C2B0: return 1 if name exists in g_game_dir (OpenFile OF_EXIST), else 0 */
int file_exists(const char *name)
{
    char     path[256];
    OFSTRUCT of;

    str_format(path, "%s\\%s", g_game_dir, name);
    return OpenFile(path, &of, OF_EXIST) != HFILE_ERROR;
}

/* 0x40C300: return byte length of an open HFILE while preserving its position */
LONG file_size(HFILE hf)
{
    LONG pos = _llseek(hf, 0, FILE_CURRENT);
    LONG end = _llseek(hf, 0, FILE_END);
    _llseek(hf, pos, FILE_BEGIN);
    return end;
}

/* ============================================================================
 * LEAFPACK (.PAK) archives (0x40C330-0x40C6B0)
 * ============================================================================ */

/* Helper shared by the two halves of pak_init (0x40C330) */
static int pak_load_index(const char *pak_name, const char *tag,
                          HGLOBAL *out_index, WORD *out_count)
{
    char      err[80];
    char      path[256];
    OFSTRUCT  of;
    HFILE     hf;
    int       i, size;
    BYTE     *raw;
    PakEntry *entries;

    str_format(path, "%s\\%s", g_game_dir, pak_name);
    hf = OpenFile(path, &of, OF_READ);
    if (hf == HFILE_ERROR) {
        str_format(err, s_err_file_open, path);
        game_exit(err);
        return 0;
    }
    _lread(hf, err, 8);
    for (i = 0; i < 8; i++) {
        if (s_pak_magic[i] != err[i]) {
            str_format(err, s_err_pak_magic, path);
            game_exit(err);
            return 0;
        }
    }
    _lread(hf, out_count, 2);
    size = (*out_count) * (int)sizeof(PakEntry); /* 24 bytes per entry */
    *out_index = mem_alloc((DWORD)size, tag);
    if (!*out_index) {
        _lclose(hf);
        str_format(err, s_err_mem_alloc, pak_name);
        game_exit(err);
        return 0;
    }
    raw = (BYTE *)GlobalLock(*out_index);
    _llseek(hf, -size, FILE_END);
    _lread(hf, raw, (UINT)size);
    _lclose(hf);

    for (i = 0; i < size; i++)
        raw[i] = (BYTE)(raw[i] - g_pak_key[i % 11]);

    entries = (PakEntry *)raw;
    for (i = 0; i < (int)(*out_count); i++)
        entries[i].name[11] = '\0';

    mem_unlock(*out_index);
    return 1;
}

/* 0x40C330: load and decrypt LVNS3DAT.PAK and LVNS3SCN.PAK directory indices */
int pak_init(void)
{
    if (!pak_load_index("LVNS3DAT.PAK", "PACK FILE INDEX",
                        &g_dat_pak_index, &g_dat_pak_count))
        return 0;
    if (!pak_load_index("LVNS3SCN.PAK", "SCN FILE INDEX",
                        &g_scn_pak_index, &g_scn_pak_count))
        return 0;
    return 1;
}

/* 0x40C690: release both PAK directory index handles */
void pak_close(void)
{
    handle_free(&g_dat_pak_index);
    handle_free(&g_scn_pak_index);
}

/* 0x40C6B0: load file from g_game_dir (override) or PAK (which: 0=DAT, 1=SCN) */
HGLOBAL pak_load(const char *name, DWORD *out_size, int which)
{
    const char *pak_name;
    HGLOBAL     idx_h;
    int         count;
    char        key[12];
    char        err[80];
    char        path[256];
    OFSTRUCT    of;
    HFILE       hf;
    HGLOBAL     h;
    DWORD       size, offset;
    PakEntry   *entries;
    BYTE       *dst;
    int         src_i, dst_i, lo, hi, mid, found, i, c, match;

    if (!which) {
        pak_name = "LVNS3DAT.PAK";
        idx_h    = g_dat_pak_index;
        count    = g_dat_pak_count;
    } else {
        pak_name = "LVNS3SCN.PAK";
        idx_h    = g_scn_pak_index;
        count    = g_scn_pak_count;
    }

    /* Check for a loose override file in g_game_dir first */
    str_format(path, "%s\\%s", g_game_dir, name);
    hf = OpenFile(path, &of, OF_READ);
    if (hf != HFILE_ERROR) {
        size = (DWORD)file_size(hf);
        h = mem_alloc(size, name);
        if (!h) {
            _lclose(hf);
            str_format(err, s_err_mem_alloc, name);
            game_exit(err);
            return NULL;
        }
        _lread(hf, mem_lock(h), size);
        _lclose(hf);
        mem_unlock(h);
        *out_size = size;
        return h;
    }

    /* Format name into 11-byte uppercase space-padded 8.3 lookup key */
    entries = (PakEntry *)mem_lock(idx_h);
    strncpy(key, "           ", 11);
    src_i = 0;
    dst_i = 0;
    do {
        char ch = name[src_i++];
        if (ch != '.') {
            if (ch >= 'a' && ch <= 'z')
                ch = (char)(ch - 32);
            key[dst_i] = ch;
        } else {
            dst_i = 7; /* next iteration writes extension at index 8 */
        }
        dst_i++;
    } while (dst_i < 11);

    /* Binary search over sorted directory */
    lo = 0;
    hi = count;
    found = -1;
    while (lo < hi) {
        match = 1;
        mid = (lo + hi) / 2;
        for (c = 0; c < 11; c++) {
            if (entries[mid].name[c] > key[c]) {
                hi = mid;
                match = 0;
                break;
            } else if (entries[mid].name[c] < key[c]) {
                lo = mid + 1;
                match = 0;
                break;
            }
        }
        if (match) {
            found = mid;
            break;
        }
    }

    /* Linear fallback if directory was not strictly sorted */
    if (found == -1) {
        for (i = 0; i < count; i++) {
            match = 1;
            for (c = 0; c < 11; c++) {
                if (entries[i].name[c] != key[c]) {
                    match = 0;
                    break;
                }
            }
            if (match) {
                found = i;
                break;
            }
        }
        if (found == -1) {
            mem_unlock(idx_h);
            str_format(err, s_err_pak_not_found, name);
            game_exit(err);
            return NULL;
        }
    }

    size   = entries[found].size;
    offset = entries[found].offset;

    str_format(err, "pk:%s", name);
    h = mem_alloc(size, err);
    if (!h) {
        mem_unlock(idx_h);
        str_format(err, s_err_mem_alloc, name);
        game_exit(err);
        return NULL;
    }
    dst = (BYTE *)mem_lock(h);
    str_format(path, "%s\\%s", g_game_dir, pak_name);
    hf = OpenFile(path, &of, OF_READ);
    if (hf == HFILE_ERROR) {
        mem_unlock(h);
        mem_free(h);
        mem_unlock(idx_h);
        str_format(err, s_err_file_open, pak_name);
        game_exit(err);
        return NULL;
    }
    _llseek(hf, (LONG)offset, FILE_BEGIN);
    _lread(hf, dst, size);
    _lclose(hf);

    for (i = 0; i < (int)size; i++)
        dst[i] = (BYTE)(dst[i] - g_pak_key[i % 11]);

    mem_unlock(h);
    mem_unlock(idx_h);
    *out_size = size;
    return h;
}

/* ============================================================================
 * LZSS decompression (0x41DBD0-0x41DCB0)
 * ============================================================================ */

/* 0x41DBD0: Leaf bit-inverted LZSS decompressor.
 * Input begins with u32 unpacked byte size. Every compressed byte is bitwise
 * inverted (~b): raw flag bit 0 = literal (~in), 1 = u16 LE match (~in) with
 * 12-bit ring position (pair >> 4) and length ((pair & 15) + 3), MSB-first.
 * Ring buffer g_lzss_ring (0x42F720) is zero-filled, write cursor starts 0xFEE.
 */
int lzss_decode(BYTE *dst, const void *src)
{
    const BYTE *in = (const BYTE *)src;
    int         remaining = *(const int *)in;
    int         ring_pos = LZSS_RING_INIT;
    BYTE       *out = dst;
    WORD        flags;

    in += 4;
    if (remaining <= 0)
        return 0;

    memset(g_lzss_ring, 0, LZSS_RING_BUF);

    while (remaining > 0) {
        /* Original asm: mov ch, [esi++]; mov cl, 0xFF; shl cx, 1; ... while (cl) */
        flags = (WORD)(((WORD)(*in++) << 8) | 0xFF);
        do {
            int carry = (flags & 0x8000) != 0;
            flags <<= 1;
            if (!carry) {
                /* Raw bit 0 = literal byte (bitwise inverted) */
                BYTE b = (BYTE)~(*in++);
                g_lzss_ring[ring_pos] = b;
                ring_pos = (ring_pos + 1) & 0xFFF;
                *out++ = b;
                if (--remaining == 0)
                    return 1;
            } else {
                /* Raw bit 1 = 16-bit LE back-reference (bitwise inverted) */
                WORD pair = (WORD)~(*(const WORD *)in);
                int  ref_pos = pair >> 4;
                int  len = (pair & 0x0F) + 3;
                in += 2;
                do {
                    BYTE b = g_lzss_ring[ref_pos];
                    g_lzss_ring[ring_pos] = b;
                    ref_pos  = (ref_pos + 1) & 0xFFF;
                    ring_pos = (ring_pos + 1) & 0xFFF;
                    *out++ = b;
                    if (--remaining == 0)
                        return 1;
                } while (--len > 0);
            }
        } while ((BYTE)flags != 0);
    }
    return 1;
}

/* 0x41DCB0: allocate *(DWORD *)src bytes via mem_alloc and decompress into it */
HGLOBAL lzss_decode_alloc(const void *src, const char *tag)
{
    char    err[80];
    HGLOBAL h = mem_alloc(*(const DWORD *)src, tag);

    if (h) {
        lzss_decode((BYTE *)mem_lock(h), src);
        mem_unlock(h);
        return h;
    }
    str_format(err, s_err_lzss_alloc);
    game_exit(err);
    return NULL;
}

/* ============================================================================
 * LF2 ("LEAF256") 256-colour image decoder (0x40BC90-0x40BDA0)
 * ============================================================================ */

/* 0x40BC90: copy 24-byte LF2 header out of a locked HGLOBAL */
void lf2_read_header(HGLOBAL lf2, Lf2Header *hdr)
{
    const BYTE *src = (const BYTE *)mem_lock(lf2);
    memcpy(hdr, src, 24);
    mem_unlock(lf2);
}

/* 0x40BCC0: decode LF2 HGLOBAL into 640x480 DIB at (x, y) + header offset */
int lf2_draw(HGLOBAL dib, HGLOBAL lf2, short x, short y, int pal_base)
{
    const void *src = mem_lock(lf2);
    BYTE       *dst = (BYTE *)mem_lock(dib) + LVNS3_DIB_PIXELS;
    int         ret = lf2_decode(dst, g_pal_cur, src, LVNS3_WIDTH, LVNS3_HEIGHT,
                                 x, y, -1, pal_base, 1);
    mem_unlock(dib);
    mem_unlock(lf2);
    return ret;
}

/* 0x40BD30: decode LF2 HGLOBAL into 640x480 DIB at exact (x, y) */
int lf2_draw_abs(HGLOBAL dib, HGLOBAL lf2, short x, short y, int pal_base)
{
    const void *src = mem_lock(lf2);
    BYTE       *dst = (BYTE *)mem_lock(dib) + LVNS3_DIB_PIXELS;
    int         ret = lf2_decode(dst, g_pal_cur, src, LVNS3_WIDTH, LVNS3_HEIGHT,
                                 x, y, -1, pal_base, 0);
    mem_unlock(dib);
    mem_unlock(lf2);
    return ret;
}

/* 0x40BDA0: decode LEAF256 image into bottom-up DIB pixel buffer.
 * Palette entries at +0x18 are stored as 3-byte B,G,R triplets and loaded into
 * pal[pal_base .. pal_base+colors-1]. Pixels are bit-inverted LZSS stored
 * bottom-to-top, left-to-right (matching DIB scanline order).
 */
int lf2_decode(BYTE *dst_pixels, PALETTEENTRY *pal, const void *src,
               short dst_w, short dst_h, short x, short y,
               int trans_idx, int pal_base, int use_offset)
{
    const Lf2RawHeader *hdr = (const Lf2RawHeader *)src;
    const BYTE         *in  = (const BYTE *)(hdr + 1);
    int                 img_w, img_h, total_px, remaining, col_rem, row_rem;
    int                 ring_pos, i;
    short               start_row;
    BYTE               *dst;
    WORD                flags;

    (void)dst_h; /* 480 is hardcoded in the bottom-up row clamp */

    for (i = 0; i < 8; i++) {
        if (hdr->magic[i] != s_lf2_magic[i]) {
            ShowCursor(TRUE);
            MessageBoxA(g_hwnd, s_err_img_magic, s_err_lf2_title, MB_ICONSTOP);
            ShowCursor(FALSE);
            return 0;
        }
    }
    if ((int)(hdr->pal_base + hdr->colors) > PAL_COUNT) {
        ShowCursor(TRUE);
        MessageBoxA(g_hwnd, s_err_lf2_colors, s_err_lf2_title, MB_ICONSTOP);
        ShowCursor(FALSE);
        return 0;
    }

    img_w = hdr->w;
    img_h = hdr->h;
    if (trans_idx == -1 && hdr->trans_idx != 0xFFFF)
        trans_idx = hdr->trans_idx;

    if (img_w > LVNS3_WIDTH || img_h > LVNS3_HEIGHT) {
        ShowCursor(TRUE);
        MessageBoxA(g_hwnd, s_err_lf2_size, s_err_lf2_title, MB_ICONSTOP);
        ShowCursor(FALSE);
        return 0;
    }

    total_px = img_w * img_h;
    if (total_px <= 0)
        return 0;

    if (use_offset == 1) {
        x = (short)(x + hdr->x);
        y = (short)(y + hdr->y);
    }
    rect_set(&g_dirty_rect, x, y, x + img_w, y + img_h);

    /* Bottom-up DIB starting row (lowest scanline of the image) */
    start_row = (short)(LVNS3_HEIGHT - y - img_h);
    if ((unsigned int)(start_row + img_h) > LVNS3_HEIGHT)
        start_row = (short)(LVNS3_HEIGHT - img_h);
    dst = dst_pixels + start_row * dst_w + x;

    /* Load B,G,R palette entries into pal[pal_base..] */
    for (i = 0; i < (int)hdr->colors; i++) {
        pal[pal_base + i].peBlue  = *in++;
        pal[pal_base + i].peGreen = *in++;
        pal[pal_base + i].peRed   = *in++;
        pal[pal_base + i].peFlags = PC_RESERVED;
    }

    memset(g_lf2_lzss_ring, 0, LZSS_RING_BUF);
    ring_pos  = LZSS_RING_INIT;
    remaining = total_px;
    col_rem   = img_w;
    row_rem   = img_h;

    for (;;) {
        /* Bit-inverted LZSS: inverted flag bit 1 = literal, 0 = match (MSB first) */
        flags = (WORD)(((WORD)((BYTE)~(*in++)) << 8) | 0xFF);
        do {
            int carry = (flags & 0x8000) != 0;
            flags <<= 1;
            if (carry) {
                BYTE px = (BYTE)~(*in++);
                g_lf2_lzss_ring[ring_pos] = px;
                ring_pos = (ring_pos + 1) & 0xFFF;
                if (trans_idx == -1 || px != (BYTE)trans_idx)
                    *dst = (BYTE)(px + pal_base);
                if (--remaining == 0)
                    return 1;
                dst++;
                if (--col_rem == 0) {
                    dst += dst_w - img_w;
                    if (--row_rem == 0)
                        return 1;
                    col_rem = img_w;
                }
            } else {
                WORD pair = (WORD)~(*(const WORD *)in);
                int  ref_pos = pair >> 4;
                int  len = (pair & 0x0F) + 3;
                in += 2;
                do {
                    BYTE px = g_lf2_lzss_ring[ref_pos];
                    g_lf2_lzss_ring[ring_pos] = px;
                    ref_pos  = (ref_pos + 1) & 0xFFF;
                    ring_pos = (ring_pos + 1) & 0xFFF;
                    if (trans_idx == -1 || px != (BYTE)trans_idx)
                        *dst = (BYTE)(px + pal_base);
                    if (--remaining == 0)
                        return 1;
                    dst++;
                    if (--col_rem == 0) {
                        dst += dst_w - img_w;
                        if (--row_rem == 0)
                            return 1;
                        col_rem = img_w;
                    }
                } while (--len > 0);
            }
            if (remaining <= 0)
                return 1;
        } while ((BYTE)flags != 0);
    }
}

/* ============================================================================
 * LFG ("LEAFCODE") 16-colour image decoder (0x41D690-0x41D700)
 * ============================================================================ */

/* 0x41D690: lock DIB and raw LFG handles and decode at (x, y) + header offset */
int lfg_decode_handle(HGLOBAL dib, HGLOBAL lfg, short x, short y)
{
    const void *src     = mem_lock(lfg);
    BYTE       *dib_ptr = (BYTE *)mem_lock(dib);
    int         ret     = lfg_decode(dib_ptr + LVNS3_DIB_PIXELS,
                                     (WORD *)(dib_ptr + 40),
                                     src, LVNS3_WIDTH, LVNS3_HEIGHT, x, y, 1);
    mem_unlock(dib);
    mem_unlock(lfg);
    return ret;
}

/* 0x41D700: decode LEAFCODE 16-colour image (un-inverted LZSS, nibble LUT
 * g_lfg_nibble_tbl @ 0x428EF8, 2 pixels/byte). Mode 0 fills 2-pixel vertical
 * columns top-to-bottom; mode 1 fills 2-pixel horizontal rows top-to-bottom.
 */
int lfg_decode(BYTE *dst_pixels, WORD *dib_pal, const void *src,
               short dst_w, short dst_h, short x, short y, int use_offset)
{
    const LfgHeader *hdr = (const LfgHeader *)src;
    const BYTE      *in  = (const BYTE *)(hdr + 1);
    BYTE             rgb[48];
    int              img_w, img_h, col_stride, remaining;
    int              ring_pos, col_rem, row_rem, i, j;
    BYTE             trans_idx;
    short            px_x, px_y;
    BYTE            *dst;
    WORD             flags;

    for (i = 0; i < 8; i++) {
        if (hdr->magic[i] != s_lfg_magic[i]) {
            ShowCursor(TRUE);
            MessageBoxA(g_hwnd, s_err_img_magic, s_err_lfg_title, MB_ICONSTOP);
            ShowCursor(FALSE);
            return 0;
        }
    }

    /* Unpack 24 bytes -> 48 4-bit RGB nibbles, scale 0..15 to 0..255 */
    for (i = 0; i < 24; i++) {
        rgb[i * 2]     = (BYTE)(hdr->pal_nibbles[i] >> 4);
        rgb[i * 2 + 1] = (BYTE)(hdr->pal_nibbles[i] & 0x0F);
    }
    for (i = 0; i < 16; i++) {
        for (j = 0; j < 3; j++)
            rgb[i * 3 + j] = (BYTE)(rgb[i * 3 + j] * 0xFF / 15);
        g_pal_cur[i].peRed   = rgb[i * 3];
        g_pal_cur[i].peGreen = rgb[i * 3 + 1];
        g_pal_cur[i].peBlue  = rgb[i * 3 + 2];
        g_pal_cur[i].peFlags = PC_RESERVED;
    }
    /* Entry 15 (0x4348CC..0x4348CE) forced white */
    g_pal_cur[15].peRed   = 0xFF;
    g_pal_cur[15].peGreen = 0xFF;
    g_pal_cur[15].peBlue  = 0xFF;

    for (i = 0; i < 16; i++)
        dib_pal[i] = (WORD)i;

    if ((signed char)hdr->mode >= 2) {
        ShowCursor(TRUE);
        MessageBoxA(g_hwnd, s_err_lfg_mode, s_err_lfg_title, MB_ICONSTOP);
        ShowCursor(FALSE);
        return 0;
    }

    img_w     = (hdr->x1 - hdr->x0) * 8 + 8;
    img_h     = hdr->y1 - hdr->y0 + 1;
    trans_idx = hdr->trans_idx;
    remaining = hdr->decoded_bytes;
    if (remaining <= 0)
        return 0;

    col_stride = dst_w * img_h;
    if (use_offset == 1) {
        px_x = (short)(x + hdr->x0 * 8);
        px_y = (short)(y + hdr->y0);
    } else {
        px_x = x;
        px_y = y;
    }
    dst = dst_pixels + dst_w * (dst_h - 1) + px_x - px_y * dst_w;
    rect_set(&g_dirty_rect, px_x, px_y, px_x + img_w, px_y + img_h);

    memset(g_lzss_ring, 0, LZSS_RING_BUF);
    ring_pos = LZSS_RING_INIT;

    if (hdr->mode == 0) {
        /* Mode 0: 2-pixel vertical columns top-to-bottom, left-to-right */
        row_rem = img_h;
        col_rem = img_w;
        do {
            flags = (WORD)(((WORD)(*in++) << 8) | 0xFF);
            do {
                int carry = (flags & 0x8000) != 0;
                flags <<= 1;
                if (carry) {
                    BYTE b = g_lfg_nibble_tbl[*in++];
                    g_lzss_ring[ring_pos] = b;
                    ring_pos = (ring_pos + 1) & 0xFFF;
                    if ((BYTE)(b >> 4) != trans_idx)
                        dst[0] = (BYTE)(b >> 4);
                    if ((BYTE)(b & 0x0F) != trans_idx)
                        dst[1] = (BYTE)(b & 0x0F);
                    if (--remaining == 0)
                        return 1;
                    dst -= dst_w;
                    if (--row_rem == 0) {
                        dst += col_stride + 2;
                        if (col_rem == 2)
                            return 1;
                        col_rem -= 2;
                        row_rem = img_h;
                    }
                } else {
                    WORD pair = *(const WORD *)in;
                    int  ref_pos = pair >> 4;
                    int  len = (pair & 0x0F) + 3;
                    in += 2;
                    do {
                        BYTE b = g_lzss_ring[ref_pos];
                        g_lzss_ring[ring_pos] = b;
                        ref_pos  = (ref_pos + 1) & 0xFFF;
                        ring_pos = (ring_pos + 1) & 0xFFF;
                        if ((BYTE)(b >> 4) != trans_idx)
                            dst[0] = (BYTE)(b >> 4);
                        if ((BYTE)(b & 0x0F) != trans_idx)
                            dst[1] = (BYTE)(b & 0x0F);
                        if (--remaining == 0)
                            return 1;
                        dst -= dst_w;
                        if (--row_rem == 0) {
                            dst += col_stride + 2;
                            if (col_rem == 2)
                                return 1;
                            col_rem -= 2;
                            row_rem = img_h;
                        }
                    } while (--len > 0);
                }
            } while ((BYTE)flags != 0);
        } while (remaining > 0);
        return 1;
    } else if (hdr->mode == 1) {
        /* Mode 1: 2-pixel horizontal rows top-to-bottom, left-to-right */
        col_rem = img_w;
        row_rem = img_h;
        do {
            flags = (WORD)(((WORD)(*in++) << 8) | 0xFF);
            do {
                int carry = (flags & 0x8000) != 0;
                flags <<= 1;
                if (carry) {
                    BYTE b = g_lfg_nibble_tbl[*in++];
                    g_lzss_ring[ring_pos] = b;
                    ring_pos = (ring_pos + 1) & 0xFFF;
                    if ((BYTE)(b >> 4) != trans_idx)
                        dst[0] = (BYTE)(b >> 4);
                    if ((BYTE)(b & 0x0F) != trans_idx)
                        dst[1] = (BYTE)(b & 0x0F);
                    if (--remaining == 0)
                        return 1;
                    dst += 2;
                    col_rem -= 2;
                    if (col_rem == 0) {
                        dst -= dst_w + img_w;
                        if (--row_rem == 0)
                            return 1;
                        col_rem = img_w;
                    }
                } else {
                    WORD pair = *(const WORD *)in;
                    int  ref_pos = pair >> 4;
                    int  len = (pair & 0x0F) + 3;
                    in += 2;
                    do {
                        BYTE b = g_lzss_ring[ref_pos];
                        g_lzss_ring[ring_pos] = b;
                        ref_pos  = (ref_pos + 1) & 0xFFF;
                        ring_pos = (ring_pos + 1) & 0xFFF;
                        if ((BYTE)(b >> 4) != trans_idx)
                            dst[0] = (BYTE)(b >> 4);
                        if ((BYTE)(b & 0x0F) != trans_idx)
                            dst[1] = (BYTE)(b & 0x0F);
                        if (--remaining == 0)
                            return 1;
                        dst += 2;
                        col_rem -= 2;
                        if (col_rem == 0) {
                            dst -= dst_w + img_w;
                            if (--row_rem == 0)
                                return 1;
                            col_rem = img_w;
                        }
                    } while (--len > 0);
                }
            } while ((BYTE)flags != 0);
        } while (remaining > 0);
        return 1;
    }
    return 1;
}

/* ============================================================================
 * Rect & bottom-up 640x480 DIB buffer primitives (0x403A70-0x403ED0, 0x404190)
 * ============================================================================ */

/* 0x403A70: assign {left, top, right, bottom} to *r */
void rect_set(RECT *r, int left, int top, int right, int bottom)
{
    r->left   = left;
    r->top    = top;
    r->right  = right;
    r->bottom = bottom;
}

/* 0x403A90: expand *r to include (left, top, right, bottom), clamped to 640x480 */
void rect_expand(RECT *r, int left, int top, int right, int bottom)
{
    if (r->left > left)
        r->left = (left <= 0) ? 0 : left;
    if (r->top > top)
        r->top = (top <= 0) ? 0 : top;
    if (r->right < right)
        r->right = (right >= LVNS3_WIDTH) ? (LVNS3_WIDTH - 1) : right;
    if (r->bottom < bottom)
        r->bottom = (bottom < LVNS3_HEIGHT) ? bottom : (LVNS3_HEIGHT - 1);
}

/* 0x403B00: expand *dst to include *src (unclamped) */
void rect_union(RECT *dst, const RECT *src)
{
    if (dst->left > src->left)     dst->left   = src->left;
    if (dst->top > src->top)       dst->top    = src->top;
    if (dst->right < src->right)   dst->right  = src->right;
    if (dst->bottom < src->bottom) dst->bottom = src->bottom;
}

/* 0x403B40: copy RECT *src to *dst */
void rect_copy(RECT *dst, const RECT *src)
{
    dst->left   = src->left;
    dst->top    = src->top;
    dst->right  = src->right;
    dst->bottom = src->bottom;
}

/* 0x403B60: fill inclusive rect (x0, y0)-(x1, y1) in bottom-up 640x480 DIB */
void buf_fill_rect(HGLOBAL dib, WORD x0, WORD y0, WORD x1, WORD y1, WORD color)
{
    WORD  tmp;
    int   w, h;
    BYTE *row;

    if (x1 < x0) { tmp = x0; x0 = x1; x1 = tmp; }
    if (y1 < y0) { tmp = y0; y0 = y1; y1 = tmp; }
    if ((short)x1 >= LVNS3_WIDTH)  x1 = LVNS3_WIDTH - 1;
    if ((short)y1 >= LVNS3_HEIGHT) y1 = LVNS3_HEIGHT - 1;

    w = x1 - x0 + 1;
    h = y1 - y0 + 1;
    row = (BYTE *)mem_lock(dib) + LVNS3_DIB_PIXELS
          + (LVNS3_HEIGHT - 1 - y0) * LVNS3_WIDTH + x0;

    /* Original asm replicates (BYTE)color across 32 bits and uses rep stosd */
    do {
        memset(row, (BYTE)color, (size_t)w);
        row -= LVNS3_WIDTH;
    } while (--h);

    mem_unlock(dib);
}

/* 0x403C40: clear 640x480 DIB buffer to 0xE4 (black) and repaint immediately */
void buf_clear_show(HGLOBAL dib)
{
    BYTE *pix = (BYTE *)mem_lock(dib) + LVNS3_DIB_PIXELS;
    memset(pix, PAL_TEXT_BLACK, LVNS3_WIDTH * LVNS3_HEIGHT); /* 0x12C00 dwords */
    mem_unlock(dib);
    InvalidateRect(g_hwnd, NULL, FALSE);
    UpdateWindow(g_hwnd);
}

/* 0x403CB0: clear 640x480 DIB buffer to 0xE4 (black) */
void fill_buffer(HGLOBAL dib)
{
    BYTE *pix = (BYTE *)mem_lock(dib) + LVNS3_DIB_PIXELS;
    memset(pix, PAL_TEXT_BLACK, LVNS3_WIDTH * LVNS3_HEIGHT); /* 0x12C00 dwords */
    mem_unlock(dib);
}

/* 0x403D00: copy all 640x480 pixels (0x12C00 dwords) between DIB handles */
void buf_copy(HGLOBAL dst_dib, HGLOBAL src_dib)
{
    BYTE       *dst = (BYTE *)mem_lock(dst_dib) + LVNS3_DIB_PIXELS;
    const BYTE *src = (const BYTE *)mem_lock(src_dib) + LVNS3_DIB_PIXELS;
    memcpy(dst, src, LVNS3_WIDTH * LVNS3_HEIGHT);
    mem_unlock(dst_dib);
    mem_unlock(src_dib);
}

/* 0x403D70: copy inclusive RECT *r from bottom-up 640x480 DIB src to dst */
void buf_copy_rect(HGLOBAL dst_dib, HGLOBAL src_dib, const RECT *r)
{
    int         off = (LVNS3_HEIGHT - 1 - r->top) * LVNS3_WIDTH + r->left;
    int         w   = r->right - r->left + 1;
    int         h   = r->bottom - r->top + 1;
    BYTE       *dst = (BYTE *)mem_lock(dst_dib) + LVNS3_DIB_PIXELS + off;
    const BYTE *src = (const BYTE *)mem_lock(src_dib) + LVNS3_DIB_PIXELS + off;

    do {
        memcpy(dst, src, (size_t)w);
        dst -= LVNS3_WIDTH;
        src -= LVNS3_WIDTH;
    } while (--h);

    mem_unlock(dst_dib);
    mem_unlock(src_dib);
}

/* 0x403E30: extract (x, y, w, h) from bottom-up 640x480 DIB into top-down raw */
void buf_grab_rect(HGLOBAL dst_raw, HGLOBAL src_dib,
                   short x, short y, WORD w, WORD h)
{
    BYTE       *dst = (BYTE *)mem_lock(dst_raw);
    const BYTE *src = (const BYTE *)mem_lock(src_dib) + LVNS3_DIB_PIXELS
                      + (LVNS3_HEIGHT - 1 - y) * LVNS3_WIDTH + x;
    int         rows = h;

    do {
        memcpy(dst, src, w);
        dst += w;
        src -= LVNS3_WIDTH;
    } while (--rows);

    mem_unlock(dst_raw);
    mem_unlock(src_dib);
}

/* 0x403ED0: blit top-down raw (w x h) into bottom-up DIB at (x, y), mark dirty */
void buf_put_rect(HGLOBAL dst_dib, HGLOBAL src_raw,
                  short x, short y, WORD w, WORD h)
{
    BYTE       *dst = (BYTE *)mem_lock(dst_dib) + LVNS3_DIB_PIXELS
                      + (LVNS3_HEIGHT - 1 - y) * LVNS3_WIDTH + x;
    const BYTE *src = (const BYTE *)mem_lock(src_raw);
    int         rows = h;

    do {
        memcpy(dst, src, w);
        src += w;
        dst -= LVNS3_WIDTH;
    } while (--rows);

    mem_unlock(dst_dib);
    mem_unlock(src_raw);
    rect_expand(&g_dirty_rect, x, y, x + w, y + h);
}

/* 0x404190: invalidate full window (dirty == NULL) or scaled dirty rect & paint */
void blit_back_to_front(RECT *dirty)
{
    if (!dirty) {
        InvalidateRect(g_hwnd, NULL, FALSE);
    } else {
        if (dirty->right < dirty->left || dirty->top > dirty->bottom)
            return;

        g_invalid_rect.left  = (dirty->left  * g_client_w) / g_fb_width;
        g_invalid_rect.right = (dirty->right * g_client_w) / g_fb_width + 1;
        if (g_window_mode == 40000) {
            /* Fullscreen mode offsets client y by SM_CYMENU */
            g_invalid_rect.top    = (g_client_h * (dirty->top    - g_menu_height)) / g_fb_height;
            g_invalid_rect.bottom = (g_client_h * (dirty->bottom - g_menu_height)) / g_fb_height + 1;
        } else {
            g_invalid_rect.top    = (dirty->top    * g_client_h) / g_fb_height;
            g_invalid_rect.bottom = (dirty->bottom * g_client_h) / g_fb_height + 1;
        }
        InvalidateRect(g_hwnd, &g_invalid_rect, FALSE);
        dirty->left   = LVNS3_WIDTH;
        dirty->top    = LVNS3_HEIGHT;
        dirty->right  = 0;
        dirty->bottom = 0;
    }
    UpdateWindow(g_hwnd);
}

/* 0x41EE10: nearest-neighbor DDA downscale of 640x480 bottom-up image to w x h.
 * Both dst and src start at the top scanline and step downward by -640 bytes.
 */
void image_shrink(BYTE *dst, const BYTE *src, DWORD w, DWORD h)
{
    DWORD ey = LVNS3_HEIGHT;
    int   row;

    for (row = LVNS3_HEIGHT; row > 0; row--) {
        if (ey <= h) {
            BYTE       *d  = dst;
            const BYTE *s  = src;
            DWORD       ex = LVNS3_WIDTH;
            int         col;

            ey = ey - h + LVNS3_HEIGHT;
            for (col = LVNS3_WIDTH; col > 0; col--) {
                if (ex <= w) {
                    ex = ex - w + LVNS3_WIDTH;
                    *d++ = *s++;
                } else {
                    ex -= w;
                    s++;
                }
            }
            dst -= LVNS3_WIDTH;
        } else {
            ey -= h;
        }
        src -= LVNS3_WIDTH;
    }
}

/* ============================================================================
 * Q15 fixed-point trig tables (0x41C9E0-0x41CB00)
 * ============================================================================ */

/* 0x41C9E0: Q15 sine for integer degrees (g_sin_table step 4 = 1.0 deg) */
short sin_deg(WORD deg)
{
    WORD  a = deg, idx;
    short val;

    if ((short)a > 360)
        a = (WORD)(a - ((WORD)(a - 1) / 360) * 360);
    idx = ((short)a > 180) ? (WORD)(a - 180) : a;
    if ((short)idx > 90)
        idx = (WORD)(180 - idx);
    val = (short)g_sin_table[idx * 4];
    if ((short)a > 180)
        val = (short)-val;
    return val;
}

/* 0x41CA40: Q15 cosine for integer degrees (sin(deg + 90)) */
short cos_deg(WORD deg)
{
    WORD  a = (WORD)(deg + 90), idx;
    short val;

    if ((short)a > 360)
        a = (WORD)(a - ((WORD)(a - 1) / 360) * 360);
    idx = ((short)a > 180) ? (WORD)(a - 180) : a;
    if ((short)idx > 90)
        idx = (WORD)(180 - idx);
    val = (short)g_sin_table[idx * 4];
    if ((short)a > 180)
        val = (short)-val;
    return val;
}

/* 0x41CAA0: Q15 sine for half-degrees 0..720 (g_sin_table step 2 = 0.5 deg) */
short sin_half_deg(WORD half_deg)
{
    WORD  a = half_deg, idx;
    short val;

    if ((short)a > 720)
        a = (WORD)(a - ((WORD)(a - 1) / 720) * 720);
    idx = ((short)a > 360) ? (WORD)(a - 360) : a;
    if ((short)idx > 180)
        idx = (WORD)(360 - idx);
    val = (short)g_sin_table[idx * 2];
    if ((short)a > 360)
        val = (short)-val;
    return val;
}

/* 0x41CB00: Q15 cosine for half-degrees (sin_half_deg(half_deg + 180)) */
short cos_half_deg(WORD half_deg)
{
    WORD  a = (WORD)(half_deg + 180), idx;
    short val;

    if ((short)a > 720)
        a = (WORD)(a - ((WORD)(a - 1) / 720) * 720);
    idx = ((short)a > 360) ? (WORD)(a - 360) : a;
    if ((short)idx > 180)
        idx = (WORD)(360 - idx);
    val = (short)g_sin_table[idx * 2];
    if ((short)a > 360)
        val = (short)-val;
    return val;
}

/* ============================================================================
 * str_format: custom Shift-JIS / halfwidth-kana sprintf (0x41DD20-0x41E280)
 * ============================================================================ */

/* Format flags parsed by str_format_spec */
#define FMT_FULLWIDTH 0x01  /* '!' fullwidth Shift-JIS digits */
#define FMT_LEFT      0x02  /* '-' left-align                 */
#define FMT_LONG      0x04  /* 'l' 32-bit integer (always set on Win32) */
#define FMT_ZERO      0x08  /* '0' zero-pad                   */

/* 0x41DD20: custom sprintf with kana modes ('&' raw, '@' kata, '#' hira, '^' esc) */
void str_format(char *dst, const char *fmt, ...)
{
    WORD ch;

    g_fmt_va        = (BYTE *)(&fmt + 1); /* x86 cdecl varargs start */
    g_fmt_kana_mode = 0;
    g_fmt_in_pos    = 0;
    g_fmt_out_pos   = 0;

    ch = (BYTE)fmt[g_fmt_in_pos++];
    while (ch) {
        if (ch == '^') {
            dst[g_fmt_out_pos++] = fmt[g_fmt_in_pos++];
        } else if (ch == '%') {
            str_format_spec(dst, fmt);
        } else if (ch == '&') {
            g_fmt_kana_mode = 0;
        } else if (ch == '@') {
            g_fmt_kana_mode = 1;
        } else if (ch == '#') {
            g_fmt_kana_mode = 2;
        } else if (ch < 0x80) {
            dst[g_fmt_out_pos++] = (char)ch;
        } else if (ch < 0xA0 || ch > 0xDF) {
            /* 2-byte Shift-JIS character */
            dst[g_fmt_out_pos++] = (char)ch;
            dst[g_fmt_out_pos++] = fmt[g_fmt_in_pos++];
        } else if (!g_fmt_kana_mode) {
            dst[g_fmt_out_pos++] = (char)ch;
        } else {
            WORD sjis = (g_fmt_kana_mode == 1)
                        ? g_kata_table[ch - 0xA0]
                        : g_hira_table[ch - 0xA0];
            *(WORD *)(dst + g_fmt_out_pos) = sjis;
            g_fmt_out_pos = (short)(g_fmt_out_pos + 2);
        }
        ch = (BYTE)fmt[g_fmt_in_pos++];
    }
    dst[g_fmt_out_pos] = '\0';
}

/* 0x41DED0: parse a '%' conversion specifier (c/s/d/x, flags !/-/l/0, width) */
void str_format_spec(char *dst, const char *fmt)
{
    WORD flags = 0;
    int  width = -1;
    WORD ch, base, ndigits;

    for (;;) {
        ch = (BYTE)fmt[g_fmt_in_pos++];
        if (ch > 'a' - 1)
            ch = (WORD)(ch - 32);

        if (ch == 'C') {
            dst[g_fmt_out_pos++] = *(const char *)g_fmt_va;
            g_fmt_va += 4;
            return;
        }
        if (ch == 'S') {
            str_format_str(dst, *(const char *const *)g_fmt_va, width, flags);
            g_fmt_va += 4;
            return;
        }
        if (ch == '!') {
            flags |= FMT_FULLWIDTH;
            continue;
        }
        if (ch == '-') {
            flags |= FMT_LEFT;
            continue;
        }
        if (ch == 'L') {
            flags |= FMT_LONG;
            continue;
        }
        if (ch >= '0' && ch <= '9') {
            WORD d;
            if (ch == '0')
                flags |= FMT_ZERO;
            width = ch - '0';
            d = (BYTE)fmt[g_fmt_in_pos++];
            while (d >= '0' && d <= '9') {
                width = width * 10 + (d - '0');
                d = (BYTE)fmt[g_fmt_in_pos++];
            }
            g_fmt_in_pos--;
            continue;
        }
        if (ch == 'D' || ch == 'X')
            break;
    }

    base   = (ch == 'D') ? 10 : 16;
    flags |= FMT_LONG; /* Win32 32-bit build forces 32-bit int args */

    if (flags & FMT_LONG) {
        DWORD val = *(const DWORD *)g_fmt_va;
        ndigits = 0;
        for (;;) {
            DWORD q = val / base;
            g_fmt_digits[ndigits++] = (BYTE)(val - q * base);
            if (!q)
                break;
            val = q;
        }
        str_format_int(dst, ndigits, width, flags);
        g_fmt_va += 4;
    } else {
        /* 16-bit fallback retained from PC-98 source */
        WORD val = *(const WORD *)g_fmt_va;
        ndigits = 0;
        for (;;) {
            WORD q = (WORD)(val / base);
            g_fmt_digits[ndigits++] = (BYTE)(val - q * base);
            if (!q)
                break;
            val = q;
        }
        str_format_int(dst, ndigits, width, flags);
        g_fmt_va += 2;
    }
}

/* 0x41E0D0: compute output byte length of Shift-JIS string under g_fmt_kana_mode */
WORD str_format_len(const char *s)
{
    WORD        len = 0;
    const BYTE *p   = (const BYTE *)s;
    BYTE        ch  = *p++;

    while (ch) {
        if (ch < 0x80) {
            len++;
        } else if (ch >= 0xA0 && ch <= 0xDF) {
            len = (WORD)(len + (g_fmt_kana_mode ? 2 : 1));
        } else {
            len = (WORD)(len + 2);
            p++;
        }
        ch = *p++;
    }
    return len;
}

/* 0x41E120: emit width-padded %s string with kana conversion */
void str_format_str(char *dst, const char *s, int width, WORD flags)
{
    WORD        start = (WORD)g_fmt_out_pos;
    WORD        len   = str_format_len(s);
    const BYTE *p     = (const BYTE *)s;
    WORD        pad;

    if (!(flags & FMT_LEFT)) {
        for (pad = len; (short)pad < width; pad++)
            dst[g_fmt_out_pos++] = ' ';
    }

    for (;;) {
        BYTE ch = *p++;
        if (!ch)
            break;
        if (ch < 0x80) {
            dst[g_fmt_out_pos++] = (char)ch;
        } else if (ch < 0xA0 || ch > 0xDF) {
            dst[g_fmt_out_pos++] = (char)ch;
            dst[g_fmt_out_pos++] = (char)(*p++);
        } else if (!g_fmt_kana_mode) {
            dst[g_fmt_out_pos++] = (char)ch;
        } else {
            WORD sjis = (g_fmt_kana_mode == 1)
                        ? g_kata_table[ch - 0xA0]
                        : g_hira_table[ch - 0xA0];
            *(WORD *)(dst + g_fmt_out_pos) = sjis;
            g_fmt_out_pos = (short)(g_fmt_out_pos + 2);
        }
        if (width > 0 && (WORD)(g_fmt_out_pos - start) >= width)
            break;
    }

    if (flags & FMT_LEFT) {
        for (pad = len; (short)pad < width; pad++)
            dst[g_fmt_out_pos++] = ' ';
    }
}

/* 0x41E280: emit formatted digits from g_fmt_digits with ASCII or fullwidth glyphs */
void str_format_int(char *dst, WORD ndigits, int width, WORD flags)
{
    int  i;
    WORD pad;

    /* Width overflow: fill field with '-' or fullwidth '-' (0x429BA0 = [16]) */
    if (width != -1 && (short)ndigits > width) {
        if (flags & FMT_FULLWIDTH) {
            for (i = 0; i < width; i++) {
                *(WORD *)(dst + g_fmt_out_pos) = g_fmt_fw_digits[16];
                g_fmt_out_pos = (short)(g_fmt_out_pos + 2);
            }
        } else {
            for (i = 0; i < width; i++)
                dst[g_fmt_out_pos++] = '-';
        }
        return;
    }

    /* Right-aligned leading padding: index 0 = '0'/'０', index 17 = ' '/'　' */
    if (!(flags & FMT_LEFT)) {
        WORD pad_idx = (flags & FMT_ZERO) ? 0 : 17;
        if (flags & FMT_FULLWIDTH) {
            for (pad = ndigits; (short)pad < width; pad++) {
                *(WORD *)(dst + g_fmt_out_pos) = g_fmt_fw_digits[pad_idx];
                g_fmt_out_pos = (short)(g_fmt_out_pos + 2);
            }
        } else {
            for (pad = ndigits; (short)pad < width; pad++)
                dst[g_fmt_out_pos++] = g_fmt_ascii_digits[pad_idx];
        }
    }

    /* Emit digits from most-significant to least-significant */
    for (i = (short)ndigits - 1; i >= 0; i--) {
        BYTE d = g_fmt_digits[i];
        if (flags & FMT_FULLWIDTH) {
            *(WORD *)(dst + g_fmt_out_pos) = g_fmt_fw_digits[d];
            g_fmt_out_pos = (short)(g_fmt_out_pos + 2);
        } else {
            dst[g_fmt_out_pos++] = g_fmt_ascii_digits[d];
        }
    }

    /* Left-aligned trailing spaces (2 ASCII spaces per column for fullwidth) */
    if (flags & FMT_LEFT) {
        for (pad = ndigits; (short)pad < width; pad++)
            dst[g_fmt_out_pos++] = ' ';
        if (flags & FMT_FULLWIDTH) {
            for (pad = ndigits; (short)pad < width; pad++)
                dst[g_fmt_out_pos++] = ' ';
        }
    }
}
