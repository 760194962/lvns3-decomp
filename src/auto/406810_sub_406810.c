/* sub_406810 @ 0x406810 */
typedef struct ustruct_3 {
    int field_0;
    unsigned int field_4;
    int field_8;
    unsigned int field_c;
} ustruct_3;

extern unsigned int g_43487c;
extern char g_434890;
extern char g_4348c8;
extern char g_4348c9;
extern char g_4348ca;

void sub_406810(void)
{
    short i;  // cx
    short v10;  // cx
    short k;  // bx
    unsigned int v19;  // eax
    unsigned short v20;  // si
    unsigned int v21;  // eax
    unsigned short v22;  // si
    short j;  // cx
    short v12;  // cx
    unsigned int v13;  // esi
    unsigned int v14;  // esi
    unsigned int v15;  // edi
    unsigned int v16;  // eax
    short v17;  // ax
    unsigned int v0;  // [bp-0x3cc]
    int v1;  // [bp-0x3c8]
    int v2;  // [bp-0x3c4]
    int v3;  // [bp-0x3c0]
    int v4;  // [bp-0x3bc]
    int v5;  // [bp-0x3b8]
    char v6;  // [bp-0x3b4]
    char v7[944];  // [bp-0x3b0]

    sub_40fb80(v1, v2, v3, v4);
    v5 = sub_40c6b0("LEAF.LFG", &v6, 0);
    sub_403b60(g_43487c, 0, 0, 639, 479, 15);
    sub_41d690(g_43487c, v5, 0, 40);
    sub_403500(&v5);
    blit_back_to_front(NULL);
    sub_4039e0(v7, &g_434890);
    i = 0;
    do
    {
        v10 = i + 1;
        memset(&(&g_434890)[4 * i], 0, 3);
        i = v10;
    } while (i < 16);
    v0 = 0;
    cd_play(0);
    sub_40f9b0(2);
    wait_ticks(10);
    sub_4039e0(&g_434890, v7);
    j = 5;
    do
    {
        v12 = j + 1;
        memset(&(&g_434890)[4 * j], -0x1, 3);
        j = v12;
    } while (j < 16);
    v14 = _INSERT(v13, 0, 0);
    sub_40f830(2);
    do
    {
        v16 = sub_403ff0();
        if ((unsigned short)v14 == 50)
        {
            g_4348c8 = 208;
            g_4348c9 = 208;
            g_4348ca = 208;
        }
        *(unsigned short *)&v15 = 5;
        do
        {
            v17 = (unsigned short)(v14 + v15) - 20;
            if ((char)v17 & 1)
                sub_4067b0(&(&g_434890)[4 * (unsigned short)v15], v17 / 2);
            *(unsigned short *)&v15 = (unsigned short)v15 + 1;
        } while ((short)v15 < 14);
        *(unsigned short *)&v14 = (unsigned short)v14 + 1;
        pal_restore();
        wait_since(v16, 5);
    } while ((short)v14 < 80);
    k = 0;
    do
    {
        *(short *)&v15 = k;
        v19 = sub_403ff0();
        v20 = 6;
        v21 = g_43487c;
        do
        {
            v22 = v20;
            if ((short)v15 >= 0)
            {
                sub_403b60(v21, 0, v15, 639, v15, 0);
                sub_403b60(g_43487c, 0, 479 - (unsigned short)v15, 639, 479 - (unsigned short)v15, 0);
                v21 = g_43487c;
            }
            v15 = _INSERT((short)v15, 0, (unsigned short)v15 - 5);
            v20 = v22 - 1;
        } while ((v22 - 1) * 0x10000);
        k += 6;
        wait_since(v19, 1);
        blit_back_to_front(NULL);
    } while (k < 150);
    wait_ticks(90);
    pal_fade_to_black(2);
    sub_403c40(g_43487c);
    return;
}
