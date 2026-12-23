#include "match.h"

CTX_TYPES(1)

// SYMBOL 0x434C40 g_state
// SYMBOL 0x4392E0 g_state_prev
// SYMBOL 0x436F86 g_have_prev

#define KEY_LEN 179

typedef struct {
    BYTE  key[0xB4];
    WORD  names[5][6];
    BYTE  f0[0x2C];
    DWORD checksum;
    BYTE  vars[210];
    BYTE  clears[12];
    BYTE  seen[512];
    BYTE  rest[0x2344 - 0x3FE];
} GameState;

typedef struct {
    BYTE b[sizeof(GameState)];
} GsBytes;

extern GameState  g_state, g_state_prev;
extern GsBytes   *g_gs_now, *g_gs_prev, *g_gs_tmp, *g_gs_save;
extern BYTE       g_have_prev;

WORD    random_byte(WORD mode);
int     str_format(char *buf, char *fmt, ...);
HGLOBAL file_load(char *name, DWORD *size);
int     file_save(char *name, void *data, DWORD size);
void    handle_free(HGLOBAL *h);
// FUNCTION 0x405300
void save_encode(BYTE *s)
{
    int   i;
    BYTE *p;
    DWORD sum;

    random_byte(1);
    for (i = 0; i < KEY_LEN; i++)
        s[i] = (BYTE)random_byte(2);
    random_byte(1);
    s[sizeof(GameState) - 1] = (BYTE)random_byte(2);
    ((GameState *)s)->checksum = 0;
    sum = 0;
    p = s;
    for (i = 0; i < sizeof(GameState); i++)
        sum += *p++;
    for (i = KEY_LEN; i < sizeof(GameState); i++)
        s[i] += s[i % KEY_LEN] + i;
    ((GameState *)s)->checksum = sum;
}
CTX(1, 3, save_decode)

// FUNCTION 0x405390
short save_decode(BYTE *s)
{
    DWORD old;
    DWORD sum;
    int i;

    old = ((GameState *)s)->checksum;
    for (i = KEY_LEN; i < sizeof(GameState); i++)
        s[i] -= s[i % KEY_LEN] + i;
    sum = 0;
    ((GameState *)s)->checksum = 0;
    for (i = 0; i < sizeof(GameState); i++)
        sum += *s++;
    return !(sum - old);
}

// FUNCTION 0x4053F0
void save_inherit_flags(void)
{
    memcpy(g_state.vars, g_state_prev.vars, sizeof(g_state.vars));
    memset(g_state.vars, 0, 80);
    memcpy(g_state.seen, g_state_prev.seen, sizeof(g_state.seen));
}
// FUNCTION 0x405820
int save_update_names(int slot)
{
    HGLOBAL    h;
    DWORD      size;
    char       name[64];
    short      i, ok = 0;
    GameState *s;

    str_format(name, "LVNS3_%02d.SAV", slot);
    h = file_load(name, &size);
    s = mem_lock(h);
    if (size != sizeof(GameState)) {
        handle_free(&h);
        return 0;
    }
    if (save_decode((BYTE *)s)) {
        for (i = 0; i < 6; i++) {
            s->names[0][i] = g_state.names[0][i];
            s->names[1][i] = g_state.names[1][i];
            s->names[2][i] = g_state.names[2][i];
            s->names[3][i] = g_state.names[3][i];
            s->names[4][i] = g_state.names[4][i];
        }
        save_encode((BYTE *)s);
        file_save(name, s, sizeof(GameState));
        ok = 1;
    }
    handle_free(&h);
    return ok;
}

// FUNCTION 0x40FC20
void gs_save_tmp(void)
{
    short i;

    for (i = 0; i < sizeof(GameState); i++)
        g_gs_tmp->b[i] = g_gs_now->b[i];
}

// FUNCTION 0x40FC50
void gs_commit_prev(void)
{
    short i;

    for (i = 0; i < sizeof(GameState); i++)
        g_gs_prev->b[i] = g_gs_tmp->b[i];
}

// FUNCTION 0x40FC80
void gs_prev_to_tmp(void)
{
    short i;

    for (i = 0; i < sizeof(GameState); i++)
        g_gs_tmp->b[i] = g_gs_prev->b[i];
}

// FUNCTION 0x40FCB0
void gs_save_bookmark(void)
{
    short i;

    for (i = 0; i < sizeof(GameState); i++)
        g_gs_save->b[i] = g_gs_now->b[i];
}

// FUNCTION 0x40FCE0
void gs_save_prev(void)
{
    short i;

    for (i = 0; i < sizeof(GameState); i++)
        g_gs_prev->b[i] = g_gs_now->b[i];
    g_have_prev = 1;
}
