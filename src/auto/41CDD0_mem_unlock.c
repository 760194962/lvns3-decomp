/* mem_unlock @ 0x41CDD0 -- GlobalUnlock wrapper */
void mem_unlock(HGLOBAL a0)
{
    GlobalUnlock(a0);
    return;
}
