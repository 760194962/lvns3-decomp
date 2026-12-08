/* gs_save_tmp @ 0x40FC20 -- copy current game state to temporary buffer (before choice) */
typedef struct st_40fc20_0 {
    char field_0;
} st_40fc20_0;

extern st_40fc20_0 *g_gs_now;
extern st_40fc20_0 *g_gs_tmp;

void gs_save_tmp(void)
{
    short i;  // dx
    short v2;  // dx

    i = 0;
    do
    {
        v2 = i + 1;
        *(char *)&g_gs_tmp[i] = *(char *)&g_gs_now[i];
        i = v2;
    } while ((unsigned short)i < 9028);
    return;
}
