/* chr_pal_lock @ 0x4218C0 -- bytecode 7D / msg F3: lock (a0 != 0) or clear (a0 == 0) reserved character palette banks across fades */
extern unsigned int g_chr_pal_locked;
extern unsigned int g_43b63c;
extern unsigned int g_chr_pal_slot;
extern unsigned int g_43be2c;

void chr_pal_lock(unsigned int a0)
{
    if (a0)
    {
        g_chr_pal_locked = g_chr_pal_slot;
        g_43b63c = g_43be2c;
    }
    else
    {
        g_43b63c = 0xffffffff;
        g_chr_pal_locked = 0xffffffff;
    }
    return;
}
