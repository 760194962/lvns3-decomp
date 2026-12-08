/* sub_414920 @ 0x414920 */
extern unsigned int g_4392d8;
extern unsigned short g_4392dc;
extern char g_4392de;

void sub_414920(unsigned int a0, unsigned int a1, unsigned int a2, unsigned int a3)
{
    int v1;  // ebx
    int i;  // esi
    char v0;  // [bp-0x104]

    v1 = 0;
    g_4392d8 = 0;
    g_4392dc = 0;
    g_4392de = 0;
    do
    {
        i = v1 + 1;
        sub_41dd20(&v0, "LVNS3_%02d.KNJ", i);
        *(v1 + (char *)&g_4392d8) = sub_40c2b0(&v0);
        v1 = i;
    } while (i < 7);
    return;
}
