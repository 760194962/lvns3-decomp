/* sub_422aa0 @ 0x422AA0 */
typedef struct st_422aa0_0 {
    unsigned int field_0;
} st_422aa0_0;

extern unsigned int g_42e5bc;
extern unsigned int g_42e5c0;
extern st_422aa0_0 *g_42e928;

void sub_422aa0(void)
{
    if (g_42e5bc != 1)
    {
        if (g_42e5bc)
        {
            return;
        }
        else if (g_42e5c0 != 1)
        {
            return;
        }
    }
    sub_422ae0(252);
    if (g_42e928)
        g_42e928();
    sub_422ae0(0xff);
    return;
}
