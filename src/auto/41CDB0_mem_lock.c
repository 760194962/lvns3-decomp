/* mem_lock @ 0x41CDB0 -- GlobalLock wrapper */
void* mem_lock(HGLOBAL a0)
{
    return GlobalLock(a0);
}
