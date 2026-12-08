/* mem_lock_once @ 0x41CDF0 -- return GlobalLock pointer without incrementing lock count if already locked */
void* mem_lock_once(HGLOBAL a0)
{
    void* v0;  // eax

    v0 = GlobalLock(a0);
    if (GlobalUnlock(a0))
        return v0;
    return GlobalLock(a0);
}
