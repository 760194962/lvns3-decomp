/* sub_4219b0 @ 0x4219B0 */
typedef struct st_4219b0_0 {
    unsigned int field_0;
} st_4219b0_0;

extern int g_425000;
extern int g_425004;
extern int g_425008;
extern int g_42500c;
extern st_4219b0_0 *g_43fed0;

void sub_4219b0(void)
{
    if (g_43fed0)
        g_43fed0();
    sub_421ad0(&g_425008, &g_42500c);
    sub_421ad0(&g_425000, &g_425004);
    return;
}
