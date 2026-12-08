/* chr_palette @ 0x4218F0 -- palette from CHR_PAL.DAT (char*5 + time) */
extern char g_bg_shown;
extern void g_chr_pal;

void chr_palette(char *a0, int a1)
{
    unsigned int v0;  // ebx
    unsigned int v2;  // eax
    unsigned int v3;  // esi
    char *v4;  // edx
    char *iter;  // ecx
    unsigned int v6;  // eax
    unsigned int i;  // eax
    unsigned int v8;  // eax

    v0 = (char)(g_bg_shown / 50);
    if ((char)(g_bg_shown % 50) == 25 || ((char)(g_bg_shown % 50) == 27 || (char)(g_bg_shown % 50) == 37 || (char)(g_bg_shown % 50) == 28) && v0 == 3)
        v0 = 0;
    if (a1 < 0)
        return;
    v2 = mem_size(*(int *)&g_chr_pal);
    v3 = (a1 * 5 + v0) * 144;
    if (!v2)
    {
        return;
    }
    else if ((int)(v3 + 144) <= (int)v2)
    {
        v4 = v3 + mem_lock(*(int *)&g_chr_pal);
        iter = a0 + 2;
        v6 = 48;
        do
        {
            i = v6;
            *iter = *v4;
            v4 += 3;
            iter += 4;
            v8 = i - 1;
            *(iter - 5) = *(v4 - 2);
            *(iter - 6) = *(v4 - 1);
            v6 = v8;
        } while (i != 1);
        mem_unlock(*(int *)&g_chr_pal);
        return;
    }
    else
    {
        return;
    }
}
