/* Shared declarations for the byte-matching sources (Visual C++ 4.2). */
#include <windows.h>
#include <stdlib.h>

extern WORD    g_skip;
extern WORD    g_input_flags;
extern RECT    g_dirty_rect;
extern HGLOBAL g_front_buffer;
extern HGLOBAL g_back_buffer;

void  pump_messages(void);
void *mem_lock(HGLOBAL h);
void  mem_unlock(HGLOBAL h);

/* CTX(tens, units, name): that many unused declarations before a function.
 * The compiler's register choice depends on what it has already seen in the
 * file; the count is found by search and stands in for the original's unknown
 * headers and neighbouring functions. */
#define CTX_10(p) extern int p##0, p##1, p##2, p##3, p##4, p##5, p##6, p##7, p##8, p##9;
#define CTX_T0(p)
#define CTX_T1(p) CTX_T0(p) CTX_10(p##a)
#define CTX_T2(p) CTX_T1(p) CTX_10(p##b)
#define CTX_T3(p) CTX_T2(p) CTX_10(p##c)
#define CTX_T4(p) CTX_T3(p) CTX_10(p##d)
#define CTX_T5(p) CTX_T4(p) CTX_10(p##e)
#define CTX_T6(p) CTX_T5(p) CTX_10(p##f)
#define CTX_T7(p) CTX_T6(p) CTX_10(p##g)
#define CTX_T8(p) CTX_T7(p) CTX_10(p##h)
#define CTX_T9(p) CTX_T8(p) CTX_10(p##i)
#define CTX_T10(p) CTX_T9(p) CTX_10(p##j)
#define CTX_T11(p) CTX_T10(p) CTX_10(p##k)
#define CTX_T12(p) CTX_T11(p) CTX_10(p##l)
#define CTX_T13(p) CTX_T12(p) CTX_10(p##m)
#define CTX_T14(p) CTX_T13(p) CTX_10(p##n)
#define CTX_T15(p) CTX_T14(p) CTX_10(p##o)
#define CTX_U0(p)
#define CTX_U1(p) CTX_U0(p) extern int p##1;
#define CTX_U2(p) CTX_U1(p) extern int p##2;
#define CTX_U3(p) CTX_U2(p) extern int p##3;
#define CTX_U4(p) CTX_U3(p) extern int p##4;
#define CTX_U5(p) CTX_U4(p) extern int p##5;
#define CTX_U6(p) CTX_U5(p) extern int p##6;
#define CTX_U7(p) CTX_U6(p) extern int p##7;
#define CTX_U8(p) CTX_U7(p) extern int p##8;
#define CTX_U9(p) CTX_U8(p) extern int p##9;
#define CTX(t, u, name) CTX_T##t(name##_t) CTX_U##u(name##_u)

/* CTX_TYPES(n): n unused struct types ahead of the globals (same idea; the
 * number of types defined before a pointer type also steers the compiler). */
#define CTX_Y0
#define CTX_Y1 CTX_Y0 typedef struct { int a; } CtxT0;
#define CTX_Y2 CTX_Y1 typedef struct { int a; } CtxT1;
#define CTX_Y3 CTX_Y2 typedef struct { int a; } CtxT2;
#define CTX_Y4 CTX_Y3 typedef struct { int a; } CtxT3;
#define CTX_Y5 CTX_Y4 typedef struct { int a; } CtxT4;
#define CTX_Y6 CTX_Y5 typedef struct { int a; } CtxT5;
#define CTX_Y7 CTX_Y6 typedef struct { int a; } CtxT6;
#define CTX_Y8 CTX_Y7 typedef struct { int a; } CtxT7;
#define CTX_Y9 CTX_Y8 typedef struct { int a; } CtxT8;
#define CTX_Y10 CTX_Y9 typedef struct { int a; } CtxT9;
#define CTX_Y11 CTX_Y10 typedef struct { int a; } CtxT10;
#define CTX_Y12 CTX_Y11 typedef struct { int a; } CtxT11;
#define CTX_Y13 CTX_Y12 typedef struct { int a; } CtxT12;
#define CTX_Y14 CTX_Y13 typedef struct { int a; } CtxT13;
#define CTX_Y15 CTX_Y14 typedef struct { int a; } CtxT14;
#define CTX_Y16 CTX_Y15 typedef struct { int a; } CtxT15;
#define CTX_Y17 CTX_Y16 typedef struct { int a; } CtxT16;
#define CTX_Y18 CTX_Y17 typedef struct { int a; } CtxT17;
#define CTX_Y19 CTX_Y18 typedef struct { int a; } CtxT18;
#define CTX_Y20 CTX_Y19 typedef struct { int a; } CtxT19;
#define CTX_Y21 CTX_Y20 typedef struct { int a; } CtxT20;
#define CTX_Y22 CTX_Y21 typedef struct { int a; } CtxT21;
#define CTX_Y23 CTX_Y22 typedef struct { int a; } CtxT22;
#define CTX_Y24 CTX_Y23 typedef struct { int a; } CtxT23;
#define CTX_Y25 CTX_Y24 typedef struct { int a; } CtxT24;
#define CTX_Y26 CTX_Y25 typedef struct { int a; } CtxT25;
#define CTX_Y27 CTX_Y26 typedef struct { int a; } CtxT26;
#define CTX_Y28 CTX_Y27 typedef struct { int a; } CtxT27;
#define CTX_Y29 CTX_Y28 typedef struct { int a; } CtxT28;
#define CTX_Y30 CTX_Y29 typedef struct { int a; } CtxT29;
#define CTX_Y31 CTX_Y30 typedef struct { int a; } CtxT30;
#define CTX_Y32 CTX_Y31 typedef struct { int a; } CtxT31;
#define CTX_TYPES(n) CTX_Y##n
