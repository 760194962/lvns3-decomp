/* gs_commit_prev @ 0x40FC50 -- copy temporary buffer to previous-choice snapshot (0x4392E0) */
typedef struct st_40fc50_0 {
    char field_0;
} st_40fc50_0;

extern st_40fc50_0 *g_gs_prev;
extern st_40fc50_0 *g_gs_tmp;

void gs_commit_prev(void)
{
    short i;  // dx
    short v2;  // dx

    i = 0;
    do
    {
        v2 = i + 1;
        *(char *)&g_gs_prev[i] = *(char *)&g_gs_tmp[i];
        i = v2;
    } while ((unsigned short)i < 9028);
    return;
}
