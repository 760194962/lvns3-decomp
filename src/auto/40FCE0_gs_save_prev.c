/* gs_save_prev @ 0x40FCE0 -- bytecode 26: snapshot current state as previous choice */
typedef struct st_40fce0_0 {
    char field_0;
} st_40fce0_0;

extern st_40fce0_0 *g_gs_now;
extern st_40fce0_0 *g_gs_prev;
extern char g_have_prev;

void gs_save_prev(void)
{
    short i;  // dx
    short v2;  // dx

    i = 0;
    do
    {
        v2 = i + 1;
        *(char *)&g_gs_prev[i] = *(char *)&g_gs_now[i];
        i = v2;
    } while ((unsigned short)i < 9028);
    g_have_prev = 1;
    return;
}
