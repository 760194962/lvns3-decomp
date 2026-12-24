/* The qsort() of the C library that Visual C++ 4.2 came with, written after its
 * observed behaviour. LINK sorts the imports with it and all functions of one DLL
 * compare equal, so the order they end up in depends on these exact steps. */
#include <stddef.h>

typedef int (__cdecl *CMP)(const void *, const void *);

static void swap(char *a, char *b, size_t w)
{
    char t;

    if (a != b)
        while (w--) {
            t = *a;
            *a++ = *b;
            *b++ = t;
        }
}

void __cdecl old_qsort(void *base, size_t n, size_t w, CMP cmp)
{
    char *lo = base, *hi, *l, *h, *p, *m;

    while (n > 8) {
        hi = lo + (n - 1) * w;
        swap(lo + n / 2 * w, lo, w);
        l = lo;
        h = hi + w;
        for (;;) {
            do l += w; while (l <= hi && cmp(l, lo) <= 0);
            do h -= w; while (h > lo && cmp(h, lo) >= 0);
            if (h < l)
                break;
            swap(l, h, w);
        }
        swap(lo, h, w);
        old_qsort(lo, (h - lo) / w, w, cmp);
        if (l >= hi)
            return;
        lo = l;
        n = (hi - l) / w + 1;
    }
    if (n < 2)
        return;
    for (hi = lo + (n - 1) * w; hi > lo; hi -= w) {
        for (m = lo, p = lo + w; p <= hi; p += w)
            if (cmp(p, m) > 0)
                m = p;
        swap(m, hi, w);
    }
}
