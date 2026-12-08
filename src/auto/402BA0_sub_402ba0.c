/* sub_402ba0 @ 0x402BA0 */
extern int g_434890;
extern int g_43b630;

void sub_402ba0(void)
{
    unsigned int v0;  // [bp-0x8]
    char v1;  // [bp-0x4]

    sub_40f9b0(1);
    sub_40e770(&g_434890, 0xff, 254, 253);
    sub_403b60(g_43b630, 0, 0, 639, 479, 0);
    v0 = sub_40c6b0("title2.lf2", &v1, 0);
    sub_40bcc0(g_43b630, v0, 0, 0, 124, v0);
    sub_403500(&v0);
    show_back();
    wait_ticks(100);
    sub_415f70(4);
    sub_40f830(2);
    wait_ticks(300);
    sub_40f9b0(2);
    sub_416570();
    return;
}
