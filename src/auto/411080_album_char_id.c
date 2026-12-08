/* album_char_id @ 0x411080 -- classify album entry into heroine 0..7 or 8 (other) */
typedef struct st_411080_0 {
    char field_0;
    char field_1;
    char field_2;
    char padding_3[5];
    unsigned short field_8;
} st_411080_0;

int album_char_id(st_411080_0 *a0)
{
    int v0;  // edx
    unsigned short *v1;  // ecx
    int v2;  // eax

    if (a0->field_0 != 0xff)
    {
        v0 = 0;
        v1 = &a0->field_8;
        do
        {
            v2 = *v1 >> 8;
            if (v2 == 18 || v2 == 26 || v2 == 29)
                v2 = 1;
            if (v2 == 19)
                v2 = 2;
            if (v2 == 22)
                v2 = 6;
            if (v2 == 10 || v2 == 0x11)
                v2 = 8;
            if (v2)
            {
                v2 -= 1;
                if (v2 < 0)
                    continue;
            }
            else
            {
                if (v2 < 0)
                    continue;
            }
            if (v2 < 8)
            {
                if ((unsigned int)v2 > 8)
                    return 8;
                return v2;
            }
        } while ((v1 += 1, v0 += 1, v0 < 6));
    }
    else if (a0->field_2 != 0xff)
    {
        v2 = (a0->field_2 >> 4) - 1;
    }
    else
    {
        v2 = (a0->field_1 >> 4) - 1;
    }
    if ((unsigned int)v2 <= 8)
        return v2;
    return 8;
}
