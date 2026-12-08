/* sub_4111b0 @ 0x4111B0 */
typedef struct st_4111b0_0 {
    char padding_0[5];
    char field_5;
    char field_6;
} st_4111b0_0;

extern char g_4296ec;
extern char g_4296ed;
extern int g_429d80[];

unsigned int sub_4111b0(st_4111b0_0 *a0)
{
    unsigned int v1;  // edx
    unsigned int v2;  // ecx
    unsigned int v3;  // edx
    unsigned int v4;  // edx
    unsigned int v5;  // edx
    unsigned int v6;  // ebx
    unsigned int v0;  // [bp-0x50]

    v1 = a0->field_5 - 1;
    if ((int)v1 < 31)
    {
        v2 = 3;
        v3 = v1 + 1;
    }
    else
    {
        v4 = v1 - 31;
        if ((int)v4 < 30)
        {
            v2 = 4;
            v3 = v4 + 1;
        }
        else
        {
            v5 = v4 - 30;
            if ((int)v5 <= 30)
            {
                v2 = 5;
                v3 = v5 + 1;
            }
            else
            {
                v3 = 0xff;
                v2 = v0;
            }
        }
    }
    if (v3 == 0xff)
    {
        sub_41dd20(&v0, "%c%c%!02d%c%c%!02d%c", 182, 0, 999, g_4296ec, g_4296ed, 999, 175);
        sub_4121a0(400, 450, &v0, 232, 228, 0, 0);
        sub_41dd20(&v0, "%c%c%!03d%c", 182, 0, 9999, 175);
        sub_4121a0(528, 450, &v0, 232, 228, 0, 0);
        return 1;
    }
    v6 = a0->field_6;
    if ((int)v6 >= 7)
        v6 = 0;
    sub_41dd20(&v0, "%c%c%!02d%c%c%!02d%c", 182, 0, v2, g_4296ec, g_4296ed, v3, 175);
    sub_4121a0(400, 450, &v0, 232, 228, 0, 0);
    sub_4121a0(528, 450, g_429d80[v6], 232, 228, 0, 0);
    return 1;
}
