/* sub_40c300 @ 0x40C300 */
int sub_40c300(int a0)
{
    int v0;  // eax
    int v1;  // eax

    v0 = _llseek(a0, 0, 1);
    v1 = _llseek(a0, 0, 2);
    _llseek(a0, v0, 0);
    return v1;
}
