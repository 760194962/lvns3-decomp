/* sub_416fd0 @ 0x416FD0 */
typedef struct st_416fd0_0 {
    char field_0;
} st_416fd0_0;

extern st_416fd0_0 *g_428598;
extern unsigned short g_429dc4;
extern unsigned short g_429dc8;
extern Byte g_432390;
extern unsigned int g_432520;
extern unsigned short g_43be68;

unsigned int sub_416fd0(unsigned int a0)
{
    unsigned int v0;  // ebx
    unsigned short v1;  // di
    int v2;  // eax
    unsigned int v3;  // 4108
    unsigned int v4;  // 4124

    v0 = 0;
    v1 = 1;
    GetWindowTextA(a0, &g_432390, 80);
    v2 = GetWindowTextLengthA(a0);
    g_429dc8 = g_429dc8 + 1;
    (&g_432390)[v2] = 0;
    v3 = _ccall(14, 14, sub_4042c0(g_428598), 0, 0);
    if (!(v3 & 1))
    {
        do
        {
            if (*(char *)&g_428598[(unsigned short)v0] != *&(&g_432390)[v0])
            {
                v1 = 0;
                break;
            }
            *(unsigned short *)&v0 = (unsigned short)v0 + 1;
        } while ((short)sub_4042c0(g_428598) > (short)v0);
    }
    if (v1 == 1)
    {
        g_429dc4 = g_429dc4 + 1;
        g_432520 = a0;
        g_43be68 = 1;
    }
    v4 = _ccall(5, g_43be68, 1, 0);
    return -(-(v4 & 1));
}
