/* sub_411350 @ 0x411350 */
typedef struct st_4111b0_0 {
    char padding_0[5];
    char field_5;
    char field_6;
} st_4111b0_0;

extern int g_42784c;
extern unsigned int g_43487c;
extern unsigned int g_43b630;
extern char g_43dd98;

unsigned int sub_411350(st_4111b0_0 *a0)
{
    int i;  // ebx
    int v4;  // edi
    int v5;  // eax
    int v6;  // eax
    unsigned short *v7;  // ebp
    unsigned short *v0;  // [bp-0x4]

    if (a0->padding_0[0] != 0xff)
    {
        bg_load(a0->padding_0[0]);
        if ((char)(a0->padding_0[0] % 50) == 39 && !((int)(sub_403860(2) * 2 + ((int)(sub_403860(2) * 2) >> 31 & 0xff)) >> 8))
        {
            g_42784c = g_42784c + 1;
            if (g_42784c >= 10)
                g_42784c = 0;
            chr_load(0, _INSERT(g_42784c, 0, (unsigned short)g_42784c + 5889));
        }
        i = 0;
        sub_403860(1);
        v0 = &a0[1].padding_0[1];
        do
        {
            v4 = 0;
            v6 = v5;
            v7 = v0;
            do
            {
                if (v7[6] == (char)i)
                {
                    *(unsigned short *)&v6 = *v7;
                    if ((unsigned short)v6 != 0xffff)
                        v6 = chr_load(v4, v6);
                }
                v7 += 1;
                v4 += 1;
            } while (v4 < 6);
            i += 1;
        } while (i < 6);
    }
    else if (a0->padding_0[1] != 0xff)
    {
        cg_load_v(a0->padding_0[1]);
    }
    else
    {
        if (a0->padding_0[2] == 0xff)
            goto LABEL_411446;
        cg_load_h(a0->padding_0[2]);
    }
LABEL_411446:
    if (a0->padding_0[4])
        sub_406160(a0->padding_0[4], 0);
    if (!g_43dd98)
    {
        sub_403d00(g_43487c, g_43b630);
        sub_4111b0(a0);
        sub_403d00(g_43b630, g_43487c);
    }
    if (a0->padding_0[0] != 0xff)
        sub_415f70(a0->padding_0[3]);
    return 1;
}
