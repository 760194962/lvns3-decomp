/* _cinit @ 0x4219B0 -- MSVC 4.2 CRT runtime init: calls _FPinit and _initterm on __xi and __xc */
typedef struct st_4219b0_0 {
    unsigned int field_0;
} st_4219b0_0;

extern int g_425000;
extern int g_425004;
extern int g_425008;
extern int g_42500c;
extern st_4219b0_0 *g_43fed0;

void _cinit(void)
{
    if (g_43fed0)
        g_43fed0();
    _initterm(&g_425008, &g_42500c);
    _initterm(&g_425000, &g_425004);
    return;
}
