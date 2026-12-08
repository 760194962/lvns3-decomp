/* sub_406160 @ 0x406160 */
extern unsigned int g_434890;
extern char g_434d5a;
extern char g_43b680;
extern unsigned int g_43bea0;

void sub_406160(char a0, char a1)
{
    short i;  // cx
    unsigned int v13;  // eax
    char *v14;  // edi
    unsigned int v15;  // ecx
    short v16;  // dx
    short l;  // si
    unsigned int v18;  // eax
    char *v19;  // ecx
    unsigned int v20;  // edi
    short v21;  // dx
    short m;  // cx
    unsigned int v5;  // esi
    unsigned int idx;  // eax
    unsigned int v24;  // esi
    short n;  // si
    unsigned int index;  // eax
    unsigned int v27;  // edi
    unsigned int v6;  // edi
    short j;  // si
    unsigned int v8;  // eax
    char *v9;  // ecx
    unsigned int v10;  // edi
    short v11;  // dx
    short k;  // si
    char v0;  // [bp-0x3b0]
    char v1;  // [bp-0x3af]
    char v2;  // [bp-0x3ae]

    sub_4039e0(&v0, &g_43b680);
    if (!a0)
    {
        if (a1)
            goto LABEL_40642b;
    }
    else
    {
        if (a0 == 1)
        {
            i = 0;
            do
            {
                v5 = i * 4;
                v6 = (short)(((&v1)[v5] * 59 + (&v2)[v5] * 11 + (&v0)[v5] * 30 + 50) / 100);
                (&v0)[v5] = v6 * 0xff / 0xff;
                (&v1)[v5] = v6 * 230 / 0xff;
                (&v2)[v5] = v6 * 150 / 0xff;
                i += 1;
            } while (i < 228);
            if (a1)
                goto LABEL_40642b;
        }
        else if (a0 == 2)
        {
            j = 0;
            do
            {
                v8 = j;
                j += 1;
                v9 = &(&v2)[4 * v8];
                v10 = v8 * 4;
                v11 = (&v1)[v10] * 59 + *v9 * 11 + (&v0)[v10] * 30;
                (&v0)[v10] = (v11 + 50) / 100;
                *v9 = 0;
                (&v1)[v10] = 0;
            } while (j < 228);
            if (a1)
                goto LABEL_40642b;
        }
        else if (a0 == 3)
        {
            k = 0;
            do
            {
                v13 = k;
                k += 1;
                v14 = &(&v0)[4 * v13];
                v15 = v13 * 4;
                v16 = (&v1)[v15] * 59 + (&v2)[v15] * 11 + *v14 * 30;
                (&v1)[v15] = (v16 + 50) / 100;
                (&v2)[v15] = 0;
                *v14 = 0;
            } while (k < 228);
            if (a1)
                goto LABEL_40642b;
        }
        else if (a0 == 4)
        {
            l = 0;
            do
            {
                v18 = l;
                l += 1;
                v19 = &(&v0)[4 * v18];
                v20 = v18 * 4;
                v21 = (&v1)[v20] * 59 + (&v2)[v20] * 11 + *v19 * 30;
                (&v2)[v20] = (v21 + 50) / 100;
                (&v1)[v20] = 0;
                *v19 = 0;
            } while (l < 228);
            if (a1)
                goto LABEL_40642b;
        }
        else if (a0 == 5)
        {
            m = 0;
            do
            {
                idx = m;
                v24 = idx * 4;
                m += 1;
                (&v0)[4 * idx] = 0xff - (&v0)[4 * idx];
                (&v1)[v24] = 0xff - (&v1)[v24];
                (&v2)[v24] = 0xff - (&v2)[v24];
            } while (m < 228);
            if (a1)
                goto LABEL_40642b;
        }
        else
        {
            if (a0 != 6)
            {
                g_434d5a = a0;
                return;
            }
            n = 0;
            do
            {
                index = n;
                v27 = index * 4;
                n += 1;
                (&v0)[4 * index] = (&v0)[4 * index] * 10 / 15;
                (&v1)[v27] = (&v1)[v27] * 10 / 15;
                (&v2)[v27] = (&v2)[v27] * 10 / 15;
            } while (n < 228);
            if (a1)
            {
LABEL_40642b:
                sub_40e790(&g_434890, &v0, 1);
            }
        }
    }
    sub_403a20(&g_434890, &v0, 0, 228);
    sub_403a20(&g_43bea0, &v0, 0, 228);
    g_434d5a = a0;
    return;
}
