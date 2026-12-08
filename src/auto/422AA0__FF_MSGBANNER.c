/* _FF_MSGBANNER @ 0x422AA0 -- MSVC 4.2 CRT (crt0msg.c): print runtime error CR/LF and banner */
typedef struct st_422aa0_0 {
    unsigned int field_0;
} st_422aa0_0;

extern unsigned int g_42e5bc;
extern unsigned int g_42e5c0;
extern st_422aa0_0 *g_42e928;

void _FF_MSGBANNER(void)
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
    _NMSG_WRITE(252);
    if (g_42e928)
        g_42e928();
    _NMSG_WRITE(0xff);
    return;
}
