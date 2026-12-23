/* str_format: the game's own sprintf (Shift-JIS, half-width kana, full-width digits) */
#include "match.h"

// SYMBOL 0x42A3F8 g_fmt_kana_mode
// SYMBOL 0x42A400 g_hira_table
// SYMBOL 0x42A488 g_kata_table
// SYMBOL 0x429B80 g_fmt_fw_digits
// SYMBOL 0x42A510 g_fmt_ascii_digits
// SYMBOL 0x42F418 g_fmt_digits
// SYMBOL 0x42F424 g_fmt_va
// SYMBOL 0x42F428 g_fmt_out_pos
// SYMBOL 0x42F42C g_fmt_in_pos

extern BYTE *g_fmt_va;
extern BYTE g_fmt_ascii_digits[];
extern char g_fmt_digits[];
extern WORD g_fmt_fw_digits[];
extern BYTE g_hira_table[];
extern short g_fmt_in_pos;
extern short g_fmt_out_pos;
extern BYTE g_kata_table[];
extern short g_fmt_kana_mode;

void  str_format_spec(char *out, char *fmt);
short str_format_len(char *s);
void  str_format_str(char *out, char *s, int width, short flags);
void  str_format_int(char *out, short count, int width, short flags);

#define KANA(c) ((c) >= 0xA0 && (c) <= 0xDF)
#define PUT_WORD(w)                         \
    *(WORD *)(out + g_fmt_out_pos) = (w);   \
    g_fmt_out_pos += 2;

CTX(12, 6, str_format)


// FUNCTION 0x41DD20
void str_format(char *out, char *fmt, ...)
{
    short c;

    g_fmt_va = (BYTE *)(&out + 2);
    g_fmt_kana_mode = 0;
    g_fmt_in_pos = 0;
    g_fmt_out_pos = 0;
    while ((c = (BYTE)fmt[g_fmt_in_pos++]) != 0) {
        if (c == '^') {
            c = fmt[g_fmt_in_pos++];
            out[g_fmt_out_pos++] = (char)c;
        } else if (c == '%') {
            str_format_spec(out, fmt);
        } else if (c == '&') {
            g_fmt_kana_mode = 0;
        } else if (c == '@') {
            g_fmt_kana_mode = 1;
        } else if (c == '#') {
            g_fmt_kana_mode = 2;
        } else if (c < 0x80) {
            out[g_fmt_out_pos++] = (char)c;
        } else if (KANA(c)) {
            if (g_fmt_kana_mode == 0) {
                out[g_fmt_out_pos++] = (char)c;
            } else {
                c = (c - 0xA0) * 2;
                if (g_fmt_kana_mode == 1)
                    c = *(short *)(g_kata_table + c);
                else
                    c = *(short *)(g_hira_table + c);
                PUT_WORD(c)
            }
        } else {
            out[g_fmt_out_pos++] = (char)c;
            out[g_fmt_out_pos++] = fmt[g_fmt_in_pos++];
        }
    }
    out[g_fmt_out_pos] = 0;
}

CTX(3, 3, str_format_spec)


// FUNCTION 0x41DED0
void str_format_spec(char *out, char *fmt)
{
    short flags, c, base, count;
    int   width;

    flags = 0;
    width = -1;
    for (;;) {
        c = (BYTE)fmt[g_fmt_in_pos++];
        if (c > 0x60)
            c -= 0x20;
        if (c == 'C') {
            out[g_fmt_out_pos++] = *g_fmt_va;
            g_fmt_va += 4;
            return;
        }
        if (c == 'S') {
            str_format_str(out, *(char **)g_fmt_va, width, flags);
            g_fmt_va += 4;
            return;
        }
        if (c == '!') {
            flags |= 1;
        } else if (c == '-') {
            flags |= 2;
        } else if (c == 'L') {
            flags |= 4;
        } else if (c >= '0' && c <= '9') {
            if (c == '0')
                flags |= 8;
            width = c - '0';
            for (;;) {
                c = (BYTE)fmt[g_fmt_in_pos++];
                if (c < '0' || c > '9')
                    break;
                width = width * 10 + c - '0';
            }
            g_fmt_in_pos--;
        } else if (c == 'D' || c == 'X') {
            base = c == 'D' ? 10 : 16;
            flags |= 4;
            if (flags & 4) {
                DWORD n, q;

                n = *(DWORD *)g_fmt_va;
                count = 0;
                for (;;) {
                    q = n / base;
                    g_fmt_digits[count++] = (char)(n - q * base);
                    if (q == 0)
                        break;
                    n = q;
                }
                str_format_int(out, count, width, flags);
                g_fmt_va += 4;
            } else {
                WORD n, q;

                n = *(WORD *)g_fmt_va;
                count = 0;
                for (;;) {
                    q = n / base;
                    g_fmt_digits[count++] = (char)(n - q * base);
                    if (q == 0)
                        break;
                    n = q;
                }
                str_format_int(out, count, width, flags);
                g_fmt_va += 2;
            }
            return;
        }
    }
}


// FUNCTION 0x41E0D0
short str_format_len(char *s)
{
    short c, len;

    len = 0;
    while ((c = (BYTE)*s++) != 0) {
        if (c < 0x80) {
            len++;
        } else if (KANA(c)) {
            if (g_fmt_kana_mode == 0)
                len++;
            else
                len += 2;
        } else {
            len += 2;
            s++;
        }
    }
    return len;
}


// FUNCTION 0x41E120
void str_format_str(char *out, char *s, int width, short flags)
{
    short start, len, c, i;

    start = g_fmt_out_pos;
    len = str_format_len(s);
    if (!(flags & 2)) {
        for (i = len; i < width; i++)
            out[g_fmt_out_pos++] = ' ';
    }
    while ((c = (BYTE)*s++) != 0) {
        if (c < 0x80) {
            out[g_fmt_out_pos++] = (char)c;
        } else if (KANA(c)) {
            if (g_fmt_kana_mode == 0) {
                out[g_fmt_out_pos++] = (char)c;
            } else {
                c = (c - 0xA0) * 2;
                if (g_fmt_kana_mode == 1)
                    c = *(short *)(g_kata_table + c);
                else
                    c = *(short *)(g_hira_table + c);
                PUT_WORD(c)
            }
        } else {
            out[g_fmt_out_pos++] = (char)c;
            out[g_fmt_out_pos++] = *s++;
        }
        if (width > 0 && g_fmt_out_pos - start >= width)
            break;
    }
    if (flags & 2) {
        for (i = len; i < width; i++)
            out[g_fmt_out_pos++] = ' ';
    }
}

CTX(2, 0, str_format_int)


// FUNCTION 0x41E280
void str_format_int(char *out, short count, int width, short flags)
{
    short i, c;

    if (width != -1 && count > width) {
        if (flags & 1) {
            for (i = 0; i < width; i++) {
                PUT_WORD(g_fmt_fw_digits[16])
            }
        } else {
            for (i = 0; i < width; i++)
                out[g_fmt_out_pos++] = '-';
        }
        return;
    }
    if (!(flags & 2)) {
        c = (flags & 8) ? 0 : 17;
        if (flags & 1) {
            for (i = count; i < width; i++) {
                PUT_WORD(g_fmt_fw_digits[c])
            }
        } else {
            c = g_fmt_ascii_digits[c];
            for (i = count; i < width; i++)
                out[g_fmt_out_pos++] = (char)c;
        }
    }
    for (i = count - 1; i >= 0; i--) {
        c = g_fmt_digits[i];
        if (flags & 1) {
            PUT_WORD(g_fmt_fw_digits[c])
        } else {
            out[g_fmt_out_pos++] = g_fmt_ascii_digits[c];
        }
    }
    if (flags & 2) {
        for (i = count; i < width; i++)
            out[g_fmt_out_pos++] = ' ';
        if (flags & 1) {
            for (i = count; i < width; i++)
                out[g_fmt_out_pos++] = ' ';
        }
    }
}
