/* sub_4220c0 @ 0x4220C0 */
typedef struct st_4220c0_0 {
    char field_0;
} st_4220c0_0;

extern unsigned int g_42e578;
extern unsigned int g_42e57c;
extern unsigned int g_42e594;
extern char g_42f430;
extern st_4220c0_0 *g_43fec4;

void sub_4220c0(void)
{
    char *v3;  // esi
    unsigned int v4;  // edi
    char v0;  // [bp-0x8], Other Possible Types: unsigned int
    char v1;  // [bp-0x4], Other Possible Types: unsigned int

    v3 = &g_42f430;
    GetModuleFileNameA(NULL, &g_42f430, 260);
    g_42e594 = &g_42f430;
    if (*(char *)g_43fec4)
        v3 = g_43fec4;
    sub_422160(v3, 0, 0, &v0, &v1);
    v4 = sub_422d30(v0 * 4 + v1);
    if (!v4)
        sub_421cc0(8);
    sub_422160(v3, v4, v4 + v0 * 4, &v0, &v1);
    g_42e57c = v4;
    g_42e578 = v0 - 1;
    return;
}
