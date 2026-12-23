#include "match.h"

// FUNCTION 0x403A70
void rect_set(RECT *r, int left, int top, int right, int bottom)
{
    r->left = left;
    r->top = top;
    r->right = right;
    r->bottom = bottom;
}

// FUNCTION 0x403A90
void rect_expand(RECT *r, int left, int top, int right, int bottom)
{
    if (r->left > left) {
        if (left > 0)
            r->left = left;
        else
            r->left = 0;
    }
    if (r->top > top) {
        if (top > 0)
            r->top = top;
        else
            r->top = 0;
    }
    if (r->right < right) {
        if (right < 640)
            r->right = right;
        else
            r->right = 639;
    }
    if (r->bottom < bottom) {
        if (bottom < 480)
            r->bottom = bottom;
        else
            r->bottom = 479;
    }
}

// FUNCTION 0x403B00
void rect_union(RECT *dst, RECT *src)
{
    if (dst->left > src->left)
        dst->left = src->left;
    if (dst->top > src->top)
        dst->top = src->top;
    if (dst->right < src->right)
        dst->right = src->right;
    if (dst->bottom < src->bottom)
        dst->bottom = src->bottom;
}

// FUNCTION 0x403B40
void rect_copy(RECT *dst, RECT *src)
{
    dst->left = src->left;
    dst->top = src->top;
    dst->right = src->right;
    dst->bottom = src->bottom;
}
