#include "match.h"

// FLAGS /O2 /Gy /Op

// SYMBOL 0x43074E g_mem_count
// SYMBOL 0x430750 g_mem_table
// SYMBOL 0x41DD20 str_format
// SYMBOL 0x403530 game_exit

typedef struct {
    HGLOBAL h;
    DWORD   size;
    char    tag[17];
} MemSlot;

extern short   g_mem_count;
extern MemSlot g_mem_table[256];

int  str_format(char *buf, char *fmt, ...);
void game_exit(char *msg);

// FUNCTION 0x41CB60
int mem_init(void)
{
    short i;

    g_mem_count = 0;
    for (i = 0; i < 256; i++) {
        g_mem_table[i].h = 0;
        g_mem_table[i].size = 0;
        memset(g_mem_table[i].tag, ' ', 16);
        g_mem_table[i].tag[16] = 0;
    }
    return 1;
}
CTX(0, 7, mem_alloc)

// FUNCTION 0x41CBC0
HGLOBAL mem_alloc(DWORD size, char *tag)
{
    short i;
    int more;
    HGLOBAL h;
    char buf[80];

    if (g_mem_count >= 256) {
        str_format(buf, "\203n\203\223\203h\203\213\203I\201[\203o\201[\202\305\202\267");  /* ハンドルオーバーです */
        game_exit(buf);
        return 0;
    }
    h = GlobalAlloc(0x2002, size);
    if (!h) {
        str_format(buf, "\203\201\203\202\203\212\225s\221\253\202\305\202\267");  /* メモリ不足です */
        game_exit(buf);
        return 0;
    }
    g_mem_table[g_mem_count].h = h;
    g_mem_table[g_mem_count].size = size;
    more = 1;
    for (i = 0; i < 16; i++) {
        if (more == 1 && tag[i] != 0) {
            g_mem_table[g_mem_count].tag[i] = tag[i];
        } else {
            g_mem_table[g_mem_count].tag[i] = ' ';
            more = 0;
        }
    }
    g_mem_count++;
    return h;
}
// FUNCTION 0x41CCB0
int mem_free(HGLOBAL h)
{
    int   freed = 0;
    short i, j;

    for (i = 0; i < g_mem_count; i++) {
        if (g_mem_table[i].h == h) {
            for (; i < g_mem_count - 1; i++) {
                g_mem_table[i].h = g_mem_table[i + 1].h;
                g_mem_table[i].size = g_mem_table[i + 1].size;
                for (j = 0; j < 16; j++)
                    g_mem_table[i].tag[j] = g_mem_table[i + 1].tag[j];
            }
            g_mem_table[i].h = 0;
            g_mem_table[i].size = 0;
            for (j = 0; j < 16; j++)
                g_mem_table[i].tag[j] = ' ';
            g_mem_count--;
            break;
        }
    }
    while (GlobalUnlock(h))
        ;
    if (!GlobalFree(h))
        freed = 1;
    return freed;
}

// FUNCTION 0x41CDB0
void *mem_lock(HGLOBAL h)
{
    return GlobalLock(h);
}

// FUNCTION 0x41CDC0
void *mem_wire(HGLOBAL h)
{
    return GlobalWire(h);
}

// FUNCTION 0x41CDD0
void mem_unlock(HGLOBAL h)
{
    GlobalUnlock(h);
}

// FUNCTION 0x41CDE0
void mem_unwire(HGLOBAL h)
{
    GlobalUnWire(h);
}

// FUNCTION 0x41CDF0
void *mem_lock_once(HGLOBAL h)
{
    void *p;

    p = GlobalLock(h);
    if (!GlobalUnlock(h))
        p = GlobalLock(h);
    return p;
}
CTX(2, 5, mem_size)

// FUNCTION 0x41CE20
DWORD mem_size(HGLOBAL h)
{
    DWORD n = 0;
    short i;

    for (i = 0; i < g_mem_count; i++) {
        if (g_mem_table[i].h == h) {
            n = g_mem_table[i].size;
            break;
        }
    }
    return n;
}
CTX(1, 0, mem_free_all)

// FUNCTION 0x41CE70
int mem_free_all(void)
{
    short i, j;

    for (i = 0; i < g_mem_count; i++) {
        mem_free(g_mem_table[i].h);
        g_mem_table[i].h = 0;
        g_mem_table[i].size = 0;
        for (j = 0; j < 16; j++)
            g_mem_table[i].tag[j] = ' ';
    }
    return 1;
}
