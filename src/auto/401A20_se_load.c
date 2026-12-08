/* se_load @ 0x401A20 -- load TH_VD%02d.P16 into the sound-effect buffer */
extern char g_434d43;
extern char g_434d44;
extern unsigned int g_43c620;
extern unsigned int g_43c644;

void se_load(char a0)
{
    char v0;  // [bp-0x40]

    if (g_434d44)
        sub_401930();
    if (g_434d43 != 0xff)
        sub_401a90();
    g_434d43 = a0;
    sub_41dd20(&v0, "TH_VD%02d.P16", a0);
    g_43c620 = sub_40c6b0(&v0, &g_43c644, 0);
    g_43c644 = g_43c644 & 0xfffffffe;
    return;
}
