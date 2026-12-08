/* sub_405390 @ 0x405390 */
typedef struct st_405390_0 {
    char field_0;
    char field_1;
    char padding_2[282];
    unsigned int field_11c;
} st_405390_0;

int sub_405390(st_405390_0 *a0)
{
    st_405390_0 *v0;  // ecx
    int i;  // ebx
    unsigned int v2;  // esi
    unsigned int v3;  // edi
    unsigned int j;  // eax
    unsigned int v5;  // eax
    st_405390_0 *v6;  // ecx

    v0 = a0;
    i = 179;
    v2 = v0->field_11c;
    do
    {
        (&v0->field_0)[i] = (&v0->field_0)[i] - ((&v0->field_0)[i % 179] + (char)i);
        i += 1;
    } while ((unsigned int)i < 9028);
    v3 = 0;
    j = 9028;
    v0->field_11c = 0;
    do
    {
        v5 = j;
        v6 = &v0->field_1;
        v3 += v0->field_0;
        v0 = v6;
        j = v5 - 1;
    } while (j);
    return -(-(v3 - v2 < 1));
}
