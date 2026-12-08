/* sub_41cdf0 @ 0x41CDF0 */
void* sub_41cdf0(HGLOBAL a0)
{
    void* v0;  // eax

    v0 = GlobalLock(a0);
    if (GlobalUnlock(a0))
        return v0;
    return GlobalLock(a0);
}
