/* gs_save_bookmark @ 0x40FCB0 -- copy current game state (g_gs_now) to save-slot output buffer (g_gs_save) */
typedef struct st_40fcb0_0 {
    char field_0;
} st_40fcb0_0;

extern st_40fcb0_0 *g_gs_now;
extern st_40fcb0_0 *g_gs_save;

void gs_save_bookmark(void)
{
    short i;  // dx
    short v2;  // dx

    i = 0;
    do
    {
        v2 = i + 1;
        *(char *)&g_gs_save[i] = *(char *)&g_gs_now[i];
        i = v2;
    } while ((unsigned short)i < 9028);
    return;
}
