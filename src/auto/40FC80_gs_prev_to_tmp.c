/* gs_prev_to_tmp @ 0x40FC80 -- copy previous/loaded game state (g_gs_prev) to temporary buffer (g_gs_tmp) */
typedef struct st_40fc80_0 {
    char field_0;
} st_40fc80_0;

extern st_40fc80_0 *g_gs_prev;
extern st_40fc80_0 *g_gs_tmp;

void gs_prev_to_tmp(unsigned int a0, unsigned int a1, unsigned int a2)
{
    short i;  // dx
    short v1;  // dx

    i = 0;
    do
    {
        v1 = i + 1;
        *(char *)&g_gs_tmp[i] = *(char *)&g_gs_prev[i];
        i = v1;
    } while ((unsigned short)i < 9028);
    return;
}
