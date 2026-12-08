/* save_encode @ 0x405300 -- encrypt 9028-byte save block in place (179-byte random key, byte-sum checksum at +0x11C, add key[k%179]+k) */
typedef struct st_405300_0 {
    char field_0;
    char field_1;
    char padding_2[282];
    unsigned int field_11c;
    char padding_120[8739];
    char field_2343;
} st_405300_0;

void save_encode(st_405300_0 *a0)
{
    int i;  // esi
    unsigned int v1;  // esi
    char v2;  // al
    st_405300_0 *v3;  // edx
    unsigned int j;  // eax
    unsigned int v5;  // eax
    st_405300_0 *v6;  // edx
    int k;  // ecx

    i = 0;
    random_byte(1);
    do
    {
        i += 1;
        *(&(&a0->field_0)[i] - 1) = random_byte(2);
    } while (i < 179);
    random_byte(1);
    v1 = 0;
    v2 = random_byte(2);
    v3 = a0;
    a0->field_11c = 0;
    a0->field_2343 = v2;
    j = 9028;
    do
    {
        v5 = j;
        v6 = &v3->field_1;
        v1 += v3->field_0;
        v3 = v6;
        j = v5 - 1;
    } while (j);
    k = 179;
    do
    {
        (&a0->field_0)[k] = (&a0->field_0)[k] + (&a0->field_0)[k % 179] + (char)k;
        k += 1;
    } while ((unsigned int)k < 9028);
    a0->field_11c = v1;
    return;
}
