/* sub_406b60 @ 0x406B60 */
extern short g_425ba8[];
extern int g_429778;
extern char g_429781;
extern char g_429783;
extern int g_429808[];
extern int g_429af8[];
extern char g_429b81;
extern int g_43487c;
extern int g_43b630;
extern char g_43ca40;

void sub_406b60(unsigned short a0, unsigned short a1)
{
    int v0;  // esi
    unsigned int v1;  // edi
    int v2;  // esi

    g_429781 = g_429b81 + (char)(a0 / 10);
    v0 = _INSERT(CONCAT(10, 0), 0, a1);
    g_429783 = g_429b81 + (char)(a0 % 10);
    sub_403a70(&g_43ca40, 240, (unsigned short)v0, 602, (unsigned short)v0 + 55);
    sub_403d70(g_43487c, g_43b630, &g_43ca40);
    v1 = a0;
    sub_4121a0(240, v0, &g_429778, 229, 228, 0, 0);
    sub_4121a0(384, v0, g_429af8[v1], 229, 228, 0, 0);
    v2 = _INSERT(v0, 0, (unsigned short)v0 + 30);
    sub_4121a0(240, v2, g_429808[g_425ba8[v1]], 229, 228, 0, 0);
    blit_back_to_front(&g_43ca40);
    return;
}
